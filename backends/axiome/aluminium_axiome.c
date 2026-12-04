/* aluminium_axiome.c — axiomeOS custom driver backend for Aluminium.
 *
 * Implements the AlBackendVtbl on top of the axiomeOS kernel DRM/GEM
 * interface (/devices/aluminium0). Command buffers are GEM buffer objects
 * mapped CPU-visible; the application records AlCmd structures into the
 * mapped BO and submits it. The kernel executes each command and
 * page-flips the result to scanout.
 *
 * On non-axiomeOS hosts this is a compile-safe stub that reports no
 * physical devices, keeping the backend-agnostic promise.
 */

#include "aluminium_axiome.h"
#include "backend.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#ifdef __AXIOMEOS__
#include <syscall.h>
#else
/* Host stub: no syscall numbers available. */
#define SYS_open 0
#define SYS_close 0
#define SYS_ioctl 0
#define SYS_mmap 0
#define SYS_munmap 0
#endif

/* ---- kernel ioctl request structs (mirror kernel/aluminium.h) ----
 * sys_ioctl copies a 64-byte buffer in/out, so these request
 * structs are padded to 64 bytes. */

struct al_gem_create_req {
    uint64_t size;     /* in */
    uint32_t handle;   /* out */
    uint32_t pad;
    uint32_t pad2[12];
};

struct al_gem_mmap_req {
    uint32_t handle;   /* in */
    uint32_t pad;
    uint64_t offset;   /* out: (handle << 32) | byte_off */
    uint64_t size;     /* out */
    uint32_t pad2[10];
};

struct al_submit_req {
    uint32_t gem_handle;
    uint32_t cmd_count;
    uint32_t fence;
    uint32_t pad;
    uint32_t pad2[12];
};

struct al_gem_free_req {
    uint32_t handle;
    uint32_t pad;
    uint32_t pad2[14];
};

/* Run an ioctl on the /devices/aluminium0 fd (axiomeOS only). */
#ifdef __AXIOMEOS__
static int axiome_ioctl_dev(int fd, uint32_t request, void *arg)
{
    return ioctl(fd, request, arg) == 0 ? 0 : -1;
}
#else
static int axiome_ioctl_dev(int fd, uint32_t request, void *arg)
{
    (void)fd;
    (void)request;
    (void)arg;
    return -1;
}
#endif

/* Map a GEM BO into userspace via SYS_mmap (axiomeOS only). */
#ifdef __AXIOMEOS__
static void *axiome_map_dev_gem(int fd, uint64_t offset, uint64_t size)
{
    void *hint = (void *)0x200000000000ULL;
    long r = syscall(SYS_MMAP, fd, (long)offset, (long)hint,
                     (long)size, 0, 0);
    if (r != 0)
        return 0;
    return hint;
}
#else
static void *axiome_map_dev_gem(int fd, uint64_t offset, uint64_t size)
{
    (void)fd;
    (void)offset;
    (void)size;
    return 0;
}
#endif

/* ------------------------------------------------------------------ */
/* Backend global state                                               */
/* ------------------------------------------------------------------ */

typedef struct {
    int drm_fd;          /* opened /devices/aluminium0, or -1 on host */
    int available;       /* 1 if the device node exists and opened */
} AlAxiomeBackend;

typedef struct {
    int signaled;
} AlAxiomeFence;

static AlAxiomeBackend g_axiome = { .drm_fd = -1, .available = 0 };

static void *axiome_backend_create(void)
{
    AlAxiomeBackend *b = calloc(1, sizeof(*b));
    if (!b)
        return NULL;

#ifdef __AXIOMEOS__
    b->drm_fd = open(AL_AXIOME_PATH, 2 /* O_RDWR */);
    if (b->drm_fd >= 0)
        b->available = 1;
#else
    b->drm_fd = -1;
    b->available = 0;
#endif

    g_axiome = *b;
    return b;
}

static void axiome_backend_destroy(void *data)
{
    AlAxiomeBackend *b = (AlAxiomeBackend *)data;
    if (b && b->drm_fd >= 0)
        close(b->drm_fd);
    free(b);
    g_axiome.drm_fd = -1;
    g_axiome.available = 0;
}

/* ------------------------------------------------------------------ */
/* Caps                                                               */
/* ------------------------------------------------------------------ */

static void caps_fill_from_backend(AlPhysicalDeviceProperties *props);

static void axiome_get_caps(AlBackendCaps *caps)
{
    memset(caps, 0, sizeof(*caps));
    caps->name = "axiome";
    caps->priority = 50; /* preferred on axiomeOS */
    caps->pipelineStages =
        AL_PIPELINE_STAGE_TOP_OF_PIPE_BIT |
        AL_PIPELINE_STAGE_DRAW_INDIRECT_BIT |
        AL_PIPELINE_STAGE_VERTEX_INPUT_BIT |
        AL_PIPELINE_STAGE_VERTEX_SHADER_BIT |
        AL_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
        AL_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
        AL_PIPELINE_STAGE_COMPUTE_SHADER_BIT |
        AL_PIPELINE_STAGE_TRANSFER_BIT |
        AL_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    caps->accessTypes =
        AL_ACCESS_INDIRECT_COMMAND_READ_BIT |
        AL_ACCESS_INDEX_READ_BIT |
        AL_ACCESS_VERTEX_ATTRIBUTE_READ_BIT |
        AL_ACCESS_UNIFORM_READ_BIT |
        AL_ACCESS_SHADER_READ_BIT |
        AL_ACCESS_SHADER_WRITE_BIT |
        AL_ACCESS_COLOR_ATTACHMENT_READ_BIT |
        AL_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
        AL_ACCESS_TRANSFER_READ_BIT |
        AL_ACCESS_TRANSFER_WRITE_BIT |
        AL_ACCESS_HOST_READ_BIT |
        AL_ACCESS_HOST_WRITE_BIT;
    caps->textureUsage =
        AL_TEXTURE_USAGE_SAMPLED_BIT |
        AL_TEXTURE_USAGE_STORAGE_BIT |
        AL_TEXTURE_USAGE_COLOR_ATTACHMENT_BIT |
        AL_TEXTURE_USAGE_DEPTH_STENCIL_BIT |
        AL_TEXTURE_USAGE_TRANSFER_SRC_BIT |
        AL_TEXTURE_USAGE_TRANSFER_DST_BIT;
    caps->bufferUsage =
        AL_BUFFER_USAGE_TRANSFER_SRC_BIT |
        AL_BUFFER_USAGE_TRANSFER_DST_BIT |
        AL_BUFFER_USAGE_VERTEX_BUFFER_BIT |
        AL_BUFFER_USAGE_INDEX_BUFFER_BIT |
        AL_BUFFER_USAGE_UNIFORM_BUFFER_BIT |
        AL_BUFFER_USAGE_STORAGE_BUFFER_BIT |
        AL_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
    caps->queueFlags = AL_QUEUE_GRAPHICS_BIT | AL_QUEUE_COMPUTE_BIT | AL_QUEUE_TRANSFER_BIT;
    caps->maxComputeWorkGroupSize[0] = 256;
    caps->maxComputeWorkGroupSize[1] = 256;
    caps->maxComputeWorkGroupSize[2] = 64;
    caps->maxComputeWorkGroupInvocations = 1024;
    caps->maxTextureDimension1D = 4096;
    caps->maxTextureDimension2D = 4096;
    caps->maxTextureDimension3D = 1024;
    caps->maxFramebufferWidth = 4096;
    caps->maxFramebufferHeight = 4096;
    caps->maxMemoryAllocationSize = 256ull * 1024 * 1024;
    caps->minMemoryMapAlignment = 4096;

    static const char *exts[] = {
        AL_EXT_AXIOME_DISPLAY_NAME,
        AL_EXT_EXPLICIT_SYNC_NAME,
    };
    caps->extensionCount = 2;
    caps->extensions = exts;
}

/* ------------------------------------------------------------------ */
/* Physical device                                                    */
/* ------------------------------------------------------------------ */

static AlResult axiome_enumerate_physical_devices(
    void *backend_data,
    AlPhysicalDevice *devices,
    uint32_t *count)
{
    (void)backend_data;
    AlAxiomeBackend *b = &g_axiome;
    if (!b->available) {
        *count = 0;
        return AL_SUCCESS;
    }
    if (!devices) {
        *count = 1;
        return AL_SUCCESS;
    }
    if (*count < 1) {
        *count = 1;
        return AL_ERROR_NOT_READY;
    }
    *count = 1;
    return AL_SUCCESS;
}

static void axiome_get_physical_device_properties(
    void *backend_data,
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceProperties *props)
{
    (void)backend_data; (void)physicalDevice;
    memset(props, 0, sizeof(*props));
    __builtin_strcpy(props->deviceName, "axiome-dri0");
    props->vendorID = 0x1AF4; /* QEMU / virtio placeholder */
    props->deviceID = 0x1001;
    props->apiVersion = ALUMINIUM_VERSION;
    props->driverVersion = 1;
    props->pipelineStages = AL_PIPELINE_STAGE_TOP_OF_PIPE_BIT |
                            AL_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
                            AL_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                            AL_PIPELINE_STAGE_TRANSFER_BIT |
                            AL_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    caps_fill_from_backend(props);
}

static void caps_fill_from_backend(AlPhysicalDeviceProperties *props)
{
    props->accessTypes =
        AL_ACCESS_SHADER_READ_BIT |
        AL_ACCESS_SHADER_WRITE_BIT |
        AL_ACCESS_COLOR_ATTACHMENT_READ_BIT |
        AL_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
        AL_ACCESS_TRANSFER_READ_BIT |
        AL_ACCESS_TRANSFER_WRITE_BIT |
        AL_ACCESS_HOST_READ_BIT |
        AL_ACCESS_HOST_WRITE_BIT;
    props->textureUsage =
        AL_TEXTURE_USAGE_SAMPLED_BIT |
        AL_TEXTURE_USAGE_COLOR_ATTACHMENT_BIT |
        AL_TEXTURE_USAGE_TRANSFER_SRC_BIT |
        AL_TEXTURE_USAGE_TRANSFER_DST_BIT;
    props->bufferUsage =
        AL_BUFFER_USAGE_TRANSFER_SRC_BIT |
        AL_BUFFER_USAGE_TRANSFER_DST_BIT |
        AL_BUFFER_USAGE_VERTEX_BUFFER_BIT |
        AL_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
    props->queueFlags = AL_QUEUE_GRAPHICS_BIT | AL_QUEUE_TRANSFER_BIT;
    props->maxTextureDimension1D = 2048;
    props->maxTextureDimension2D = 2048;
    props->maxFramebufferWidth = 2048;
    props->maxFramebufferHeight = 2048;
    props->maxMemoryAllocationSize = 64ull * 1024 * 1024;
    props->minMemoryMapAlignment = 4096;
}

static void axiome_get_physical_device_queue_family_properties(
    void *backend_data,
    AlPhysicalDevice physicalDevice,
    AlQueueFamilyProperties *props,
    uint32_t *count)
{
    (void)backend_data; (void)physicalDevice;
    if (!props) {
        *count = 1;
        return;
    }
    *count = 1;
    props[0].queueFlags = AL_QUEUE_GRAPHICS_BIT | AL_QUEUE_COMPUTE_BIT | AL_QUEUE_TRANSFER_BIT;
    props[0].queueCount = 1;
    props[0].timestampValidBits = 64;
    props[0].minImageTransferGranularity = (AlExtent3D){1, 1, 1};
}

static void axiome_get_physical_device_memory_properties(
    void *backend_data,
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceMemoryProperties *props)
{
    (void)backend_data; (void)physicalDevice;
    memset(props, 0, sizeof(*props));
    props->memoryTypeCount = 1;
    props->memoryTypes[0].propertyFlags =
        AL_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
        AL_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
        AL_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    props->memoryTypes[0].heapIndex = 0;
    props->memoryHeapCount = 1;
    props->memoryHeaps[0].size = 64ull * 1024 * 1024;
    props->memoryHeaps[0].propertyFlags = 0;
}

/* ------------------------------------------------------------------ */
/* Device                                                             */
/* ------------------------------------------------------------------ */

typedef struct {
    AlAxiomeBackend *backend;
    int drm_fd;
} AlAxiomeDevice;

static AlResult axiome_create_device(
    void *backend_data,
    AlPhysicalDevice physicalDevice,
    const AlDeviceCreateInfo *createInfo,
    AlBackendDevice *outDevice)
{
    (void)physicalDevice; (void)createInfo;
    AlAxiomeBackend *b = (AlAxiomeBackend *)backend_data;
    if (!b || !b->available)
        return AL_ERROR_INIT_FAILED;

    AlAxiomeDevice *dev = calloc(1, sizeof(*dev));
    if (!dev)
        return AL_ERROR_OUT_OF_MEMORY;

    dev->backend = b;
    dev->drm_fd = b->drm_fd;

    *outDevice = (AlBackendDevice)dev;
    return AL_SUCCESS;
}

static void axiome_destroy_device(
    void *backend_data,
    AlBackendDevice device)
{
    (void)backend_data;
    AlAxiomeDevice *dev = (AlAxiomeDevice *)device;
    free(dev);
}

static AlResult axiome_device_wait_idle(
    void *backend_data,
    AlBackendDevice device)
{
    (void)backend_data; (void)device;
    /* No GPU command processor yet — idle immediately. */
    return AL_SUCCESS;
}

/* Command buffer handle. The backend casts AlBackendCommandBuffer
 * back to this type when reading recorded commands. */
typedef struct {
    AlAxiomeDevice *device;
    void *mapped;         /* mmap'd GEM BO for command storage */
    uint64_t size;
    uint32_t cmd_count;
    uint32_t gem_handle;  /* GEM handle when backed by a GEM BO */
} AlAxiomeCommandBuffer;

/* ------------------------------------------------------------------ */
/* Queues                                                             */
/* ------------------------------------------------------------------ */

static AlResult axiome_get_device_queue(
    void *backend_data,
    AlBackendDevice device,
    uint32_t queueFamilyIndex,
    uint32_t queueIndex,
    AlBackendQueue *outQueue)
{
    (void)backend_data; (void)device; (void)queueFamilyIndex; (void)queueIndex;
    /* Single implicit queue. */
    *outQueue = (AlBackendQueue)(uintptr_t)0;
    return AL_SUCCESS;
}

static AlResult axiome_submit_queue(
    void *backend_data,
    AlBackendQueue queue,
    uint32_t submitCount,
    const AlQueueSubmit *submits,
    AlBackendFence fence)
{
    (void)backend_data; (void)queue;
    if (submits) {
        for (uint32_t s = 0; s < submitCount; s++) {
            if (!submits[s].pCommandBuffers ||
                submits[s].commandBufferCount == 0)
                continue;
            for (uint32_t i = 0; i < submits[s].commandBufferCount; i++) {
                AlAxiomeCommandBuffer *c =
                    (AlAxiomeCommandBuffer *)submits[s].pCommandBuffers[i];
                if (!c || !c->gem_handle)
                    continue;
                struct al_submit_req sr;
                __builtin_memset(&sr, 0, sizeof(sr));
                sr.gem_handle = c->gem_handle;
                sr.cmd_count = c->cmd_count;
                if (axiome_ioctl_dev(g_axiome.drm_fd,
                                     AL_AXIOME_IOCTL_SUBMIT, &sr) < 0) {
                    if (fence)
                        ((AlAxiomeFence *)fence)->signaled = 1;
                    continue;
                }
            }
        }
    }
    /* The kernel executes submitted commands synchronously. */
    if (fence)
        ((AlAxiomeFence *)fence)->signaled = 1;
    return AL_SUCCESS;
}

static AlResult axiome_queue_wait_idle(
    void *backend_data,
    AlBackendQueue queue)
{
    (void)backend_data; (void)queue;
    return AL_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* Command buffers                                                    */
/* ------------------------------------------------------------------ */

static AlResult axiome_create_command_buffer(
    void *backend_data,
    AlBackendDevice device,
    const AlCommandBufferCreateInfo *createInfo,
    AlBackendCommandBuffer *outCb)
{
    (void)backend_data; (void)createInfo;
    AlAxiomeDevice *dev = (AlAxiomeDevice *)device;

    /* Allocate a GEM BO for command storage. On axiomeOS this is a
     * GEM_CREATE ioctl + GEM_MMAP ioctl + mmap; on host, malloc. */
    AlAxiomeCommandBuffer *cb = calloc(1, sizeof(*cb));
    if (!cb)
        return AL_ERROR_OUT_OF_MEMORY;

    cb->device = dev;
    cb->size = 4096;

    if (g_axiome.available && g_axiome.drm_fd >= 0) {
        /* GEM_CREATE */
        struct al_gem_create_req gc;
        __builtin_memset(&gc, 0, sizeof(gc));
        gc.size = cb->size;
        if (axiome_ioctl_dev(g_axiome.drm_fd,
                             AL_AXIOME_IOCTL_GEM_CREATE, &gc) < 0 ||
            gc.handle == 0) {
            free(cb);
            return AL_ERROR_NOT_READY;
        }
        cb->gem_handle = gc.handle;

        /* GEM_MMAP */
        struct al_gem_mmap_req gm;
        __builtin_memset(&gm, 0, sizeof(gm));
        gm.handle = gc.handle;
        if (axiome_ioctl_dev(g_axiome.drm_fd,
                             AL_AXIOME_IOCTL_GEM_MMAP, &gm) < 0 ||
            gm.size == 0) {
            free(cb);
            return AL_ERROR_NOT_READY;
        }
        void *mapped = axiome_map_dev_gem(g_axiome.drm_fd,
                                          gm.offset, gm.size);
        if (!mapped) {
            free(cb);
            return AL_ERROR_NOT_READY;
        }
        cb->mapped = mapped;
        cb->size = gm.size;
    } else {
        cb->mapped = malloc(cb->size);
        if (!cb->mapped) {
            free(cb);
            return AL_ERROR_OUT_OF_MEMORY;
        }
    }

    *outCb = (AlBackendCommandBuffer)cb;
    return AL_SUCCESS;
}

static void axiome_destroy_command_buffer(
    void *backend_data,
    AlBackendDevice device,
    AlBackendCommandBuffer cb)
{
    (void)backend_data; (void)device;
    AlAxiomeCommandBuffer *c = (AlAxiomeCommandBuffer *)cb;
    if (c->gem_handle) {
        /* GEM object is owned by the kernel; free it via GEM_FREE. */
        if (g_axiome.drm_fd >= 0) {
            struct al_gem_free_req gf;
            __builtin_memset(&gf, 0, sizeof(gf));
            gf.handle = c->gem_handle;
            (void)axiome_ioctl_dev(g_axiome.drm_fd,
                                   AL_AXIOME_IOCTL_GEM_FREE, &gf);
        }
    } else if (c->mapped) {
        free(c->mapped);
    }
    free(c);
}

static AlResult axiome_begin_command_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    const AlCommandBufferBeginInfo *beginInfo)
{
    (void)backend_data; (void)beginInfo;
    AlAxiomeCommandBuffer *c = (AlAxiomeCommandBuffer *)cb;
    c->cmd_count = 0;
    memset(c->mapped, 0, c->size);
    return AL_SUCCESS;
}

static AlResult axiome_end_command_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb)
{
    (void)backend_data; (void)cb;
    return AL_SUCCESS;
}

static AlResult axiome_reset_command_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlCommandBufferResetFlags flags)
{
    (void)backend_data; (void)flags;
    AlAxiomeCommandBuffer *c = (AlAxiomeCommandBuffer *)cb;
    c->cmd_count = 0;
    return AL_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* Command recording — encode into mapped GEM BO                      */
/* ------------------------------------------------------------------ */

/* Append one al_axiome_cmd entry to the mapped command buffer. */
static void axiome_cmd_append(
    AlAxiomeCommandBuffer *cb,
    uint32_t op,
    const uint32_t *args)
{
    if (!cb || !cb->mapped)
        return;
    if (cb->cmd_count >= cb->size / sizeof(struct al_axiome_cmd))
        return;
    struct al_axiome_cmd *cmd = (struct al_axiome_cmd *)
        ((uint8_t *)cb->mapped +
         cb->cmd_count * sizeof(struct al_axiome_cmd));
    cmd->op = op;
    for (uint32_t i = 0; i < 7; i++)
        cmd->args[i] = args ? args[i] : 0;
    cb->cmd_count++;
}

static void axiome_cmd_begin_render_pass(
    void *backend_data,
    AlBackendCommandBuffer cb,
    const AlRenderPassBeginInfo *beginInfo,
    AlSubpassContents contents)
{
    (void)backend_data;
    (void)beginInfo;
    (void)contents;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_end_render_pass(
    void *backend_data,
    AlBackendCommandBuffer cb)
{
    (void)backend_data;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_next_subpass(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlSubpassContents contents)
{
    (void)backend_data;
    (void)contents;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_bind_render_pipeline(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlBackendRenderPipeline pipeline)
{
    (void)backend_data;
    (void)pipeline;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_bind_compute_pipeline(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlBackendComputePipeline pipeline)
{
    (void)backend_data;
    (void)pipeline;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_bind_vertex_buffers(
    void *backend_data,
    AlBackendCommandBuffer cb,
    uint32_t firstBinding,
    uint32_t bindingCount,
    const AlBackendBuffer *buffers,
    const AlDeviceSize *offsets)
{
    (void)backend_data;
    (void)firstBinding;
    (void)bindingCount;
    (void)buffers;
    (void)offsets;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_bind_index_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlBackendBuffer buffer,
    AlDeviceSize offset,
    AlIndexType indexType)
{
    (void)backend_data;
    (void)buffer;
    (void)offset;
    (void)indexType;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_draw(
    void *backend_data,
    AlBackendCommandBuffer cb,
    uint32_t vertexCount,
    uint32_t instanceCount,
    uint32_t firstVertex,
    uint32_t firstInstance)
{
    (void)backend_data;
    (void)vertexCount;
    (void)instanceCount;
    (void)firstVertex;
    (void)firstInstance;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_draw_indexed(
    void *backend_data,
    AlBackendCommandBuffer cb,
    uint32_t indexCount,
    uint32_t instanceCount,
    uint32_t firstIndex,
    int32_t vertexOffset,
    uint32_t firstInstance)
{
    (void)backend_data;
    (void)indexCount;
    (void)instanceCount;
    (void)firstIndex;
    (void)vertexOffset;
    (void)firstInstance;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_dispatch(
    void *backend_data,
    AlBackendCommandBuffer cb,
    uint32_t groupCountX,
    uint32_t groupCountY,
    uint32_t groupCountZ)
{
    (void)backend_data;
    (void)groupCountX;
    (void)groupCountY;
    (void)groupCountZ;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_set_viewport(
    void *backend_data,
    AlBackendCommandBuffer cb,
    uint32_t firstViewport,
    uint32_t viewportCount,
    const AlViewport *viewports)
{
    (void)backend_data;
    (void)firstViewport;
    (void)viewportCount;
    (void)viewports;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_set_scissor(
    void *backend_data,
    AlBackendCommandBuffer cb,
    uint32_t firstScissor,
    uint32_t scissorCount,
    const AlRect2D *scissors)
{
    (void)backend_data;
    (void)firstScissor;
    (void)scissorCount;
    (void)scissors;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_copy_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlBackendBuffer src,
    AlBackendBuffer dst,
    uint32_t regionCount,
    const AlBufferCopy *regions)
{
    (void)backend_data;
    (void)src;
    (void)dst;
    (void)regionCount;
    (void)regions;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_fill_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlBackendBuffer dst,
    AlDeviceSize dstOffset,
    AlDeviceSize size,
    uint32_t data)
{
    (void)backend_data;
    (void)dst;
    (void)dstOffset;
    (void)size;
    (void)data;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_clear_color_texture(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlBackendTexture texture,
    AlImageLayout layout,
    const AlClearColorValue *color,
    uint32_t rangeCount,
    const AlImageSubresourceRange *ranges)
{
    (void)backend_data;
    (void)texture;
    (void)layout;
    (void)color;
    (void)rangeCount;
    (void)ranges;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

static void axiome_cmd_pipeline_barrier(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlPipelineStageFlags srcStage,
    AlPipelineStageFlags dstStage,
    AlDependencyFlags depFlags,
    uint32_t memBarrierCount,
    const AlMemoryBarrier *memBarriers,
    uint32_t bufMemBarrierCount,
    const AlBufferMemoryBarrier *bufBarriers,
    uint32_t texMemBarrierCount,
    const AlTextureMemoryBarrier *texBarriers)
{
    (void)backend_data;
    (void)srcStage;
    (void)dstStage;
    (void)depFlags;
    (void)memBarrierCount;
    (void)memBarriers;
    (void)bufMemBarrierCount;
    (void)bufBarriers;
    (void)texMemBarrierCount;
    (void)texBarriers;
    axiome_cmd_append((AlAxiomeCommandBuffer *)cb,
                      AL_AXIOME_CMD_NOP, NULL);
}

/* ------------------------------------------------------------------ */
/* Resources                                                          */
/* ------------------------------------------------------------------ */

typedef struct {
    AlAxiomeDevice *device;
    uint64_t size;
    void *cpu_ptr;     /* mmap'd pointer */
    uint64_t gem_handle;
} AlAxiomeBuffer;

typedef struct {
    AlAxiomeDevice *device;
    AlExtent3D extent;
    AlFormat format;
    uint64_t gem_handle;
    void *cpu_ptr;
} AlAxiomeTexture;

static AlResult axiome_create_buffer(
    void *backend_data,
    AlBackendDevice device,
    const AlBufferCreateInfo *createInfo,
    AlBackendBuffer *outBuffer)
{
    (void)backend_data;
    AlAxiomeDevice *dev = (AlAxiomeDevice *)device;

    AlAxiomeBuffer *buf = calloc(1, sizeof(*buf));
    if (!buf)
        return AL_ERROR_OUT_OF_MEMORY;

    buf->device = dev;
    buf->size = createInfo->size;

#ifdef __AXIOMEOS__
    /* TODO: GEM_CREATE ioctl */
#endif
    buf->cpu_ptr = malloc(createInfo->size ? createInfo->size : 4096);
    if (!buf->cpu_ptr) {
        free(buf);
        return AL_ERROR_OUT_OF_MEMORY;
    }

    *outBuffer = (AlBackendBuffer)buf;
    return AL_SUCCESS;
}

static void axiome_destroy_buffer(
    void *backend_data,
    AlBackendDevice device,
    AlBackendBuffer buffer)
{
    (void)backend_data; (void)device;
    AlAxiomeBuffer *b = (AlAxiomeBuffer *)buffer;
    free(b->cpu_ptr);
    free(b);
}

static AlResult axiome_create_texture(
    void *backend_data,
    AlBackendDevice device,
    const AlTextureCreateInfo *createInfo,
    AlBackendTexture *outTexture)
{
    (void)backend_data;
    AlAxiomeDevice *dev = (AlAxiomeDevice *)device;

    AlAxiomeTexture *t = calloc(1, sizeof(*t));
    if (!t)
        return AL_ERROR_OUT_OF_MEMORY;

    t->device = dev;
    t->extent = createInfo->extent;
    t->format = createInfo->format;
    uint64_t size = (uint64_t)createInfo->extent.width *
                    (uint64_t)createInfo->extent.height *
                    (uint64_t)createInfo->extent.depth * 4;

#ifdef __AXIOMEOS__
    /* TODO: GEM_CREATE ioctl */
#endif
    t->cpu_ptr = malloc(size ? size : 4096);
    if (!t->cpu_ptr) {
        free(t);
        return AL_ERROR_OUT_OF_MEMORY;
    }

    *outTexture = (AlBackendTexture)t;
    return AL_SUCCESS;
}

static void axiome_destroy_texture(
    void *backend_data,
    AlBackendDevice device,
    AlBackendTexture texture)
{
    (void)backend_data; (void)device;
    AlAxiomeTexture *t = (AlAxiomeTexture *)texture;
    free(t->cpu_ptr);
    free(t);
}

static AlResult axiome_create_render_pipeline(
    void *backend_data,
    AlBackendDevice device,
    const AlRenderPipelineCreateInfo *createInfo,
    AlBackendRenderPipeline *outPipeline)
{
    (void)backend_data; (void)device; (void)createInfo;
    /* Stub: pipeline object is just a handle. */
    *outPipeline = (AlBackendRenderPipeline)calloc(1, sizeof(uintptr_t));
    return *outPipeline ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}

static void axiome_destroy_render_pipeline(
    void *backend_data,
    AlBackendDevice device,
    AlBackendRenderPipeline pipeline)
{
    (void)backend_data; (void)device;
    free(pipeline);
}

static AlResult axiome_create_compute_pipeline(
    void *backend_data,
    AlBackendDevice device,
    const AlComputePipelineCreateInfo *createInfo,
    AlBackendComputePipeline *outPipeline)
{
    (void)backend_data; (void)device; (void)createInfo;
    *outPipeline = (AlBackendComputePipeline)calloc(1, sizeof(uintptr_t));
    return *outPipeline ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}

static void axiome_destroy_compute_pipeline(
    void *backend_data,
    AlBackendDevice device,
    AlBackendComputePipeline pipeline)
{
    (void)backend_data; (void)device;
    free(pipeline);
}

static AlResult axiome_create_sampler(
    void *backend_data,
    AlBackendDevice device,
    const AlSamplerCreateInfo *createInfo,
    AlBackendSampler *outSampler)
{
    (void)backend_data; (void)device; (void)createInfo;
    *outSampler = (AlBackendSampler)calloc(1, sizeof(uintptr_t));
    return *outSampler ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}

static void axiome_destroy_sampler(
    void *backend_data,
    AlBackendDevice device,
    AlBackendSampler sampler)
{
    (void)backend_data; (void)device;
    free(sampler);
}

/* ------------------------------------------------------------------ */
/* Memory                                                             */
/* ------------------------------------------------------------------ */

typedef struct {
    AlAxiomeDevice *device;
    uint64_t size;
    void *cpu_ptr;
} AlAxiomeDeviceMemory;

static AlResult axiome_allocate_memory(
    void *backend_data,
    AlBackendDevice device,
    const AlMemoryAllocateInfo *allocInfo,
    AlBackendDeviceMemory *outMem)
{
    (void)backend_data;
    AlAxiomeDevice *dev = (AlAxiomeDevice *)device;

    AlAxiomeDeviceMemory *m = calloc(1, sizeof(*m));
    if (!m)
        return AL_ERROR_OUT_OF_MEMORY;

    m->device = dev;
    m->size = allocInfo->allocationSize;
    m->cpu_ptr = malloc(allocInfo->allocationSize ? allocInfo->allocationSize : 4096);
    if (!m->cpu_ptr) {
        free(m);
        return AL_ERROR_OUT_OF_MEMORY;
    }

    *outMem = (AlBackendDeviceMemory)m;
    return AL_SUCCESS;
}

static void axiome_free_memory(
    void *backend_data,
    AlBackendDevice device,
    AlBackendDeviceMemory mem)
{
    (void)backend_data; (void)device;
    AlAxiomeDeviceMemory *m = (AlAxiomeDeviceMemory *)mem;
    free(m->cpu_ptr);
    free(m);
}

static AlResult axiome_map_memory(
    void *backend_data,
    AlBackendDevice device,
    AlBackendDeviceMemory mem,
    AlDeviceSize offset,
    AlDeviceSize size,
    AlFlags flags,
    void **ppData)
{
    (void)backend_data; (void)device; (void)offset; (void)flags;
    AlAxiomeDeviceMemory *m = (AlAxiomeDeviceMemory *)mem;
    if (size == 0) size = m->size - offset;
    *ppData = (uint8_t *)m->cpu_ptr + offset;
    return AL_SUCCESS;
}

static void axiome_unmap_memory(
    void *backend_data,
    AlBackendDevice device,
    AlBackendDeviceMemory mem)
{
    (void)backend_data; (void)device; (void)mem;
}

static AlResult axiome_bind_buffer_memory(
    void *backend_data,
    AlBackendDevice device,
    AlBackendBuffer buffer,
    AlBackendDeviceMemory mem,
    AlDeviceSize memoryOffset)
{
    (void)backend_data; (void)device; (void)memoryOffset;
    AlAxiomeBuffer *b = (AlAxiomeBuffer *)buffer;
    AlAxiomeDeviceMemory *m = (AlAxiomeDeviceMemory *)mem;
    /* Rebind: use the memory allocation as backing store. */
    free(b->cpu_ptr);
    b->cpu_ptr = (uint8_t *)m->cpu_ptr + memoryOffset;
    b->size = m->size - memoryOffset;
    return AL_SUCCESS;
}

static AlResult axiome_bind_texture_memory(
    void *backend_data,
    AlBackendDevice device,
    AlBackendTexture texture,
    AlBackendDeviceMemory mem,
    AlDeviceSize memoryOffset)
{
    (void)backend_data; (void)device; (void)memoryOffset;
    AlAxiomeTexture *t = (AlAxiomeTexture *)texture;
    AlAxiomeDeviceMemory *m = (AlAxiomeDeviceMemory *)mem;
    free(t->cpu_ptr);
    t->cpu_ptr = (uint8_t *)m->cpu_ptr + memoryOffset;
    return AL_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* Synchronization                                                    */
/* ------------------------------------------------------------------ */

static AlResult axiome_create_fence(
    void *backend_data,
    AlBackendDevice device,
    const AlFenceCreateInfo *createInfo,
    AlBackendFence *outFence)
{
    (void)backend_data; (void)device; (void)createInfo;
    AlAxiomeFence *f = calloc(1, sizeof(*f));
    if (!f)
        return AL_ERROR_OUT_OF_MEMORY;
    *outFence = (AlBackendFence)f;
    return AL_SUCCESS;
}

static void axiome_destroy_fence(
    void *backend_data,
    AlBackendDevice device,
    AlBackendFence fence)
{
    (void)backend_data; (void)device;
    free(fence);
}

static AlResult axiome_reset_fences(
    void *backend_data,
    AlBackendDevice device,
    uint32_t count,
    const AlBackendFence *fences)
{
    (void)backend_data; (void)device;
    for (uint32_t i = 0; i < count; i++) {
        AlAxiomeFence *f = (AlAxiomeFence *)fences[i];
        f->signaled = 0;
    }
    return AL_SUCCESS;
}

static AlResult axiome_get_fence_status(
    void *backend_data,
    AlBackendDevice device,
    AlBackendFence fence)
{
    (void)backend_data; (void)device;
    AlAxiomeFence *f = (AlAxiomeFence *)fence;
    return f->signaled ? AL_SUCCESS : AL_ERROR_NOT_READY;
}

static AlResult axiome_wait_for_fences(
    void *backend_data,
    AlBackendDevice device,
    uint32_t count,
    const AlBackendFence *fences,
    AlBool waitAll,
    uint64_t timeoutNanoseconds)
{
    (void)backend_data; (void)device; (void)waitAll; (void)timeoutNanoseconds;
    for (uint32_t i = 0; i < count; i++) {
        AlAxiomeFence *f = (AlAxiomeFence *)fences[i];
        if (!f->signaled)
            return AL_ERROR_NOT_READY;
    }
    return AL_SUCCESS;
}

typedef struct {
    uint64_t value;
} AlAxiomeSemaphore;

static AlResult axiome_create_semaphore(
    void *backend_data,
    AlBackendDevice device,
    const AlSemaphoreCreateInfo *createInfo,
    AlBackendSemaphore *outSem)
{
    (void)backend_data; (void)device; (void)createInfo;
    AlAxiomeSemaphore *s = calloc(1, sizeof(*s));
    if (!s)
        return AL_ERROR_OUT_OF_MEMORY;
    *outSem = (AlBackendSemaphore)s;
    return AL_SUCCESS;
}

static void axiome_destroy_semaphore(
    void *backend_data,
    AlBackendDevice device,
    AlBackendSemaphore sem)
{
    (void)backend_data; (void)device;
    free(sem);
}

static AlResult axiome_signal_semaphore(
    void *backend_data,
    AlBackendDevice device,
    AlBackendSemaphore sem,
    uint64_t value)
{
    (void)backend_data; (void)device;
    AlAxiomeSemaphore *s = (AlAxiomeSemaphore *)sem;
    s->value = value;
    return AL_SUCCESS;
}

static AlResult axiome_wait_semaphores(
    void *backend_data,
    AlBackendDevice device,
    uint32_t count,
    const AlBackendSemaphore *sems,
    const uint64_t *values,
    AlBool waitAll,
    uint64_t timeoutNanoseconds)
{
    (void)backend_data; (void)device; (void)waitAll; (void)timeoutNanoseconds;
    for (uint32_t i = 0; i < count; i++) {
        AlAxiomeSemaphore *s = (AlAxiomeSemaphore *)sems[i];
        if (s->value < values[i])
            return AL_ERROR_NOT_READY;
    }
    return AL_SUCCESS;
}

typedef struct {
    int set;
} AlAxiomeEvent;

static AlResult axiome_create_event(
    void *backend_data,
    AlBackendDevice device,
    const AlEventCreateInfo *createInfo,
    AlBackendEvent *outEvent)
{
    (void)backend_data; (void)device; (void)createInfo;
    AlAxiomeEvent *e = calloc(1, sizeof(*e));
    if (!e)
        return AL_ERROR_OUT_OF_MEMORY;
    *outEvent = (AlBackendEvent)e;
    return AL_SUCCESS;
}

static void axiome_destroy_event(
    void *backend_data,
    AlBackendDevice device,
    AlBackendEvent event)
{
    (void)backend_data; (void)device;
    free(event);
}

static AlResult axiome_get_event_status(
    void *backend_data,
    AlBackendDevice device,
    AlBackendEvent event)
{
    (void)backend_data; (void)device;
    AlAxiomeEvent *e = (AlAxiomeEvent *)event;
    return e->set ? AL_SUCCESS : AL_ERROR_NOT_READY;
}

static AlResult axiome_set_event(
    void *backend_data,
    AlBackendDevice device,
    AlBackendEvent event)
{
    (void)backend_data; (void)device;
    AlAxiomeEvent *e = (AlAxiomeEvent *)event;
    e->set = 1;
    return AL_SUCCESS;
}

static AlResult axiome_reset_event(
    void *backend_data,
    AlBackendDevice device,
    AlBackendEvent event)
{
    (void)backend_data; (void)device;
    AlAxiomeEvent *e = (AlAxiomeEvent *)event;
    e->set = 0;
    return AL_SUCCESS;
}

static AlResult axiome_wait_events(
    void *backend_data,
    AlBackendDevice device,
    uint32_t count,
    const AlBackendEvent *events,
    AlBool waitAll,
    uint64_t timeoutNanoseconds)
{
    (void)backend_data; (void)device; (void)waitAll; (void)timeoutNanoseconds;
    for (uint32_t i = 0; i < count; i++) {
        AlAxiomeEvent *e = (AlAxiomeEvent *)events[i];
        if (!e->set)
            return AL_ERROR_NOT_READY;
    }
    return AL_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* Swapchain                                                          */
/* ------------------------------------------------------------------ */

static AlResult axiome_create_swapchain(
    void *backend_data,
    AlBackendDevice device,
    const AlSwapchainCreateInfo *createInfo,
    AlBackendSwapchain *outSwapchain)
{
    (void)backend_data; (void)device; (void)createInfo;
    *outSwapchain = (AlBackendSwapchain)calloc(1, sizeof(uintptr_t));
    return *outSwapchain ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}

static void axiome_destroy_swapchain(
    void *backend_data,
    AlBackendDevice device,
    AlBackendSwapchain swapchain)
{
    (void)backend_data; (void)device;
    free(swapchain);
}

static AlResult axiome_acquire_next_image(
    void *backend_data,
    AlBackendDevice device,
    AlBackendSwapchain swapchain,
    uint64_t timeoutNanoseconds,
    AlBackendSemaphore sem,
    AlBackendFence fence,
    uint32_t *pImageIndex)
{
    (void)backend_data; (void)device; (void)swapchain;
    (void)timeoutNanoseconds; (void)sem; (void)fence;
    *pImageIndex = 0;
    return AL_SUCCESS;
}

static AlResult axiome_queue_present(
    void *backend_data,
    AlBackendQueue queue,
    uint32_t swapchainCount,
    const AlBackendSwapchain *swapchains,
    const uint32_t *imageIndices,
    uint32_t waitSemaphoreCount,
    const AlBackendSemaphore *waitSems)
{
    (void)backend_data; (void)queue; (void)swapchainCount;
    (void)swapchains; (void)imageIndices; (void)waitSemaphoreCount;
    (void)waitSems;
    return AL_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* Extensions                                                         */
/* ------------------------------------------------------------------ */

static AlProc axiome_get_device_proc_addr(
    void *backend_data,
    AlBackendDevice device,
    const char *name)
{
    (void)backend_data; (void)device;
    /* Extension entry points would be resolved here. */
    if (__builtin_strcmp(name, "alCreateAxiomeDisplay") == 0)
        return NULL; /* TODO */
    return NULL;
}

/* ------------------------------------------------------------------ */
/* Backend registration                                               */
/* ------------------------------------------------------------------ */

static const AlBackendVtbl g_axiome_vtbl = {
    .enumerate_physical_devices = axiome_enumerate_physical_devices,
    .get_physical_device_properties = axiome_get_physical_device_properties,
    .get_physical_device_queue_family_properties = axiome_get_physical_device_queue_family_properties,
    .get_physical_device_memory_properties = axiome_get_physical_device_memory_properties,
    .create_device = axiome_create_device,
    .destroy_device = axiome_destroy_device,
    .device_wait_idle = axiome_device_wait_idle,
    .get_device_queue = axiome_get_device_queue,
    .submit_queue = axiome_submit_queue,
    .queue_wait_idle = axiome_queue_wait_idle,
    .create_command_buffer = axiome_create_command_buffer,
    .destroy_command_buffer = axiome_destroy_command_buffer,
    .begin_command_buffer = axiome_begin_command_buffer,
    .end_command_buffer = axiome_end_command_buffer,
    .reset_command_buffer = axiome_reset_command_buffer,
    .cmd_begin_render_pass = axiome_cmd_begin_render_pass,
    .cmd_end_render_pass = axiome_cmd_end_render_pass,
    .cmd_next_subpass = axiome_cmd_next_subpass,
    .cmd_bind_render_pipeline = axiome_cmd_bind_render_pipeline,
    .cmd_bind_compute_pipeline = axiome_cmd_bind_compute_pipeline,
    .cmd_bind_vertex_buffers = axiome_cmd_bind_vertex_buffers,
    .cmd_bind_index_buffer = axiome_cmd_bind_index_buffer,
    .cmd_draw = axiome_cmd_draw,
    .cmd_draw_indexed = axiome_cmd_draw_indexed,
    .cmd_dispatch = axiome_cmd_dispatch,
    .cmd_set_viewport = axiome_cmd_set_viewport,
    .cmd_set_scissor = axiome_cmd_set_scissor,
    .cmd_copy_buffer = axiome_cmd_copy_buffer,
    .cmd_fill_buffer = axiome_cmd_fill_buffer,
    .cmd_clear_color_texture = axiome_cmd_clear_color_texture,
    .cmd_pipeline_barrier = axiome_cmd_pipeline_barrier,
    .create_buffer = axiome_create_buffer,
    .destroy_buffer = axiome_destroy_buffer,
    .create_texture = axiome_create_texture,
    .destroy_texture = axiome_destroy_texture,
    .create_render_pipeline = axiome_create_render_pipeline,
    .destroy_render_pipeline = axiome_destroy_render_pipeline,
    .create_compute_pipeline = axiome_create_compute_pipeline,
    .destroy_compute_pipeline = axiome_destroy_compute_pipeline,
    .create_sampler = axiome_create_sampler,
    .destroy_sampler = axiome_destroy_sampler,
    .allocate_memory = axiome_allocate_memory,
    .free_memory = axiome_free_memory,
    .map_memory = axiome_map_memory,
    .unmap_memory = axiome_unmap_memory,
    .bind_buffer_memory = axiome_bind_buffer_memory,
    .bind_texture_memory = axiome_bind_texture_memory,
    .create_fence = axiome_create_fence,
    .destroy_fence = axiome_destroy_fence,
    .reset_fences = axiome_reset_fences,
    .get_fence_status = axiome_get_fence_status,
    .wait_for_fences = axiome_wait_for_fences,
    .create_semaphore = axiome_create_semaphore,
    .destroy_semaphore = axiome_destroy_semaphore,
    .signal_semaphore = axiome_signal_semaphore,
    .wait_semaphores = axiome_wait_semaphores,
    .create_event = axiome_create_event,
    .destroy_event = axiome_destroy_event,
    .get_event_status = axiome_get_event_status,
    .set_event = axiome_set_event,
    .reset_event = axiome_reset_event,
    .wait_events = axiome_wait_events,
    .create_swapchain = axiome_create_swapchain,
    .destroy_swapchain = axiome_destroy_swapchain,
    .acquire_next_image = axiome_acquire_next_image,
    .queue_present = axiome_queue_present,
    .get_device_proc_addr = axiome_get_device_proc_addr,
};

static const AlBackend g_axiome_backend = {
    .name = "axiome",
    .priority = 50,
    .create_backend_data = axiome_backend_create,
    .destroy_backend_data = axiome_backend_destroy,
    .vtbl = &g_axiome_vtbl,
    .get_caps = axiome_get_caps,
};

void aluminium_axiome_register_backend(void)
{
    al_backend_register(&g_axiome_backend);
}

/* Constructor for shared-library builds: auto-register. */
#if defined(__GNUC__)
__attribute__((constructor))
#endif
static void axiome_backend_auto_register(void)
{
    al_backend_register(&g_axiome_backend);
}

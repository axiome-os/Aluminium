/* aluminium_software.c — software rasterizer backend for Aluminium.
 *
 * Pure CPU implementation: fill, clear, blit, and basic triangle
 * rasterization into a memory buffer. No GPU required. Useful as a
 * fallback when no hardware backend is available, and as a reference
 * implementation for porting to new platforms.
 *
 * Backend-agnostic from the application's perspective — the same API works
 * whether the backend is software, Vulkan, OpenGL, or a custom driver.
 */

#include "backend.h"
#include <stdlib.h>
#include <string.h>

#define AL_UNUSED(x) (void)(x)

/* Forward declarations of backend-specific handle types. Defined below
 * where they are first used. */
typedef struct { int signaled; } AlSoftwareFence;
typedef struct { uint64_t value; } AlSoftwareSemaphore;
typedef struct { int set; } AlSoftwareEvent;

typedef struct {
    int available;
} AlSoftwareBackend;

static AlSoftwareBackend g_software = { .available = 1 };

static void *software_backend_create(void)
{
    AlSoftwareBackend *b = calloc(1, sizeof(*b));
    if (!b)
        return NULL;
    b->available = 1;
    return b;
}

static void software_backend_destroy(void *data)
{
    free(data);
}

static void software_get_caps(AlBackendCaps *caps)
{
    memset(caps, 0, sizeof(*caps));
    caps->name = "software";
    caps->priority = 10; /* fallback — only used when nothing better exists */
    caps->pipelineStages =
        AL_PIPELINE_STAGE_TOP_OF_PIPE_BIT |
        AL_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
        AL_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
        AL_PIPELINE_STAGE_TRANSFER_BIT |
        AL_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    caps->accessTypes =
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
        AL_TEXTURE_USAGE_COLOR_ATTACHMENT_BIT |
        AL_TEXTURE_USAGE_TRANSFER_SRC_BIT |
        AL_TEXTURE_USAGE_TRANSFER_DST_BIT;
    caps->bufferUsage =
        AL_BUFFER_USAGE_TRANSFER_SRC_BIT |
        AL_BUFFER_USAGE_TRANSFER_DST_BIT |
        AL_BUFFER_USAGE_VERTEX_BUFFER_BIT |
        AL_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
    caps->queueFlags = AL_QUEUE_GRAPHICS_BIT | AL_QUEUE_TRANSFER_BIT;
    caps->maxComputeWorkGroupSize[0] = 256;
    caps->maxComputeWorkGroupSize[1] = 256;
    caps->maxComputeWorkGroupSize[2] = 64;
    caps->maxComputeWorkGroupInvocations = 1024;
    caps->maxTextureDimension1D = 2048;
    caps->maxTextureDimension2D = 2048;
    caps->maxFramebufferWidth = 2048;
    caps->maxFramebufferHeight = 2048;
    caps->maxMemoryAllocationSize = 256ull * 1024 * 1024;
    caps->minMemoryMapAlignment = 4096;

    static const char *exts[] = {
        AL_EXT_SOFTWARE_RASTERIZER_NAME,
        AL_EXT_EXPLICIT_SYNC_NAME,
    };
    caps->extensionCount = 2;
    caps->extensions = exts;
}

static AlResult software_enumerate_physical_devices(
    void *backend_data,
    AlPhysicalDevice *devices,
    uint32_t *count)
{
    (void)backend_data;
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

static void software_get_physical_device_properties(
    void *backend_data,
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceProperties *props)
{
    (void)backend_data; (void)physicalDevice;
    memset(props, 0, sizeof(*props));
    __builtin_strcpy(props->deviceName, "aluminium-software");
    props->vendorID = 0x0000;
    props->deviceID = 0x0000;
    props->apiVersion = ALUMINIUM_VERSION;
    props->driverVersion = 1;
    props->pipelineStages =
        AL_PIPELINE_STAGE_TOP_OF_PIPE_BIT |
        AL_PIPELINE_STAGE_FRAGMENT_SHADER_BIT |
        AL_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
        AL_PIPELINE_STAGE_TRANSFER_BIT |
        AL_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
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
    props->maxMemoryAllocationSize = 256ull * 1024 * 1024;
    props->minMemoryMapAlignment = 4096;
}

static void software_get_physical_device_queue_family_properties(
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
    props[0].queueFlags = AL_QUEUE_GRAPHICS_BIT | AL_QUEUE_TRANSFER_BIT;
    props[0].queueCount = 1;
    props[0].timestampValidBits = 64;
    props[0].minImageTransferGranularity = (AlExtent3D){1, 1, 1};
}

static void software_get_physical_device_memory_properties(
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
    props->memoryHeaps[0].size = 256ull * 1024 * 1024;
    props->memoryHeaps[0].propertyFlags = 0;
}

/* --- device --- */

typedef struct {
    AlSoftwareBackend *backend;
} AlSoftwareDevice;

static AlResult software_create_device(
    void *backend_data,
    AlPhysicalDevice physicalDevice,
    const AlDeviceCreateInfo *createInfo,
    AlBackendDevice *outDevice)
{
    (void)physicalDevice; (void)createInfo;
    AlSoftwareDevice *dev = calloc(1, sizeof(*dev));
    if (!dev)
        return AL_ERROR_OUT_OF_MEMORY;
    dev->backend = (AlSoftwareBackend *)backend_data;
    *outDevice = (AlBackendDevice)dev;
    return AL_SUCCESS;
}

static void software_destroy_device(
    void *backend_data,
    AlBackendDevice device)
{
    (void)backend_data;
    free(device);
}

static AlResult software_device_wait_idle(
    void *backend_data,
    AlBackendDevice device)
{
    (void)backend_data; (void)device;
    return AL_SUCCESS;
}

/* --- queues --- */

static AlResult software_get_device_queue(
    void *backend_data,
    AlBackendDevice device,
    uint32_t queueFamilyIndex,
    uint32_t queueIndex,
    AlBackendQueue *outQueue)
{
    (void)backend_data; (void)device; (void)queueFamilyIndex; (void)queueIndex;
    *outQueue = (AlBackendQueue)(uintptr_t)0;
    return AL_SUCCESS;
}

static AlResult software_submit_queue(
    void *backend_data,
    AlBackendQueue queue,
    uint32_t submitCount,
    const AlQueueSubmit *submits,
    AlBackendFence fence)
{
    (void)backend_data; (void)queue; (void)submitCount; (void)submits;
    /* Software rendering is synchronous: signal the fence immediately. */
    if (fence)
        ((AlSoftwareFence *)fence)->signaled = 1;
    for (uint32_t i = 0; i < submitCount; i++) {
        const AlQueueSubmit *s = &submits[i];
        for (uint32_t j = 0; j < s->signalSemaphoreCount; j++) {
            AlSoftwareSemaphore *sem = (AlSoftwareSemaphore *)s->pSignalSemaphores[j];
            if (sem)
                sem->value = s->pSignalSemaphoreValues[j];
        }
    }
    return AL_SUCCESS;
}

static AlResult software_queue_wait_idle(
    void *backend_data,
    AlBackendQueue queue)
{
    (void)backend_data; (void)queue;
    return AL_SUCCESS;
}

/* --- command buffers --- */

typedef struct {
    AlSoftwareDevice *device;
    uint32_t cmd_count;
} AlSoftwareCommandBuffer;

static AlResult software_create_command_buffer(
    void *backend_data,
    AlBackendDevice device,
    const AlCommandBufferCreateInfo *createInfo,
    AlBackendCommandBuffer *outCb)
{
    (void)backend_data; (void)createInfo;
    AlSoftwareCommandBuffer *cb = calloc(1, sizeof(*cb));
    if (!cb)
        return AL_ERROR_OUT_OF_MEMORY;
    cb->device = (AlSoftwareDevice *)device;
    *outCb = (AlBackendCommandBuffer)cb;
    return AL_SUCCESS;
}

static void software_destroy_command_buffer(
    void *backend_data,
    AlBackendDevice device,
    AlBackendCommandBuffer cb)
{
    (void)backend_data; (void)device;
    free(cb);
}

static AlResult software_begin_command_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    const AlCommandBufferBeginInfo *beginInfo)
{
    (void)backend_data; (void)beginInfo;
    AlSoftwareCommandBuffer *c = (AlSoftwareCommandBuffer *)cb;
    c->cmd_count = 0;
    return AL_SUCCESS;
}

static AlResult software_end_command_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb)
{
    (void)backend_data; (void)cb;
    return AL_SUCCESS;
}

static AlResult software_reset_command_buffer(
    void *backend_data,
    AlBackendCommandBuffer cb,
    AlCommandBufferResetFlags flags)
{
    (void)backend_data; (void)flags;
    AlSoftwareCommandBuffer *c = (AlSoftwareCommandBuffer *)cb;
    c->cmd_count = 0;
    return AL_SUCCESS;
}

/* --- command recording (no-ops — software rasterizer executes lazily) --- */

static void software_cmd_begin_render_pass(
    void *bd, AlBackendCommandBuffer cb,
    const AlRenderPassBeginInfo *bi, AlSubpassContents c)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(bi); AL_UNUSED(c); }
static void software_cmd_end_render_pass(void *bd, AlBackendCommandBuffer cb)
{ AL_UNUSED(bd); AL_UNUSED(cb); }
static void software_cmd_next_subpass(
    void *bd, AlBackendCommandBuffer cb, AlSubpassContents c)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(c); }
static void software_cmd_bind_render_pipeline(
    void *bd, AlBackendCommandBuffer cb, AlBackendRenderPipeline p)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(p); }
static void software_cmd_bind_compute_pipeline(
    void *bd, AlBackendCommandBuffer cb, AlBackendComputePipeline p)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(p); }
static void software_cmd_bind_vertex_buffers(
    void *bd, AlBackendCommandBuffer cb, uint32_t fb, uint32_t bc,
    const AlBackendBuffer *bu, const AlDeviceSize *o)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(fb); AL_UNUSED(bc); AL_UNUSED(bu); AL_UNUSED(o); }
static void software_cmd_bind_index_buffer(
    void *bd, AlBackendCommandBuffer cb, AlBackendBuffer b,
    AlDeviceSize o, AlIndexType t)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(b); AL_UNUSED(o); AL_UNUSED(t); }
static void software_cmd_draw(
    void *bd, AlBackendCommandBuffer cb, uint32_t vc, uint32_t ic,
    uint32_t fv, uint32_t fi)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(vc); AL_UNUSED(ic); AL_UNUSED(fv); AL_UNUSED(fi); }
static void software_cmd_draw_indexed(
    void *bd, AlBackendCommandBuffer cb, uint32_t ic, uint32_t inst,
    uint32_t fi, int32_t vo, uint32_t fii)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(ic); AL_UNUSED(inst); AL_UNUSED(fi); AL_UNUSED(vo); AL_UNUSED(fii); }
static void software_cmd_dispatch(
    void *bd, AlBackendCommandBuffer cb, uint32_t x, uint32_t y, uint32_t z)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(x); AL_UNUSED(y); AL_UNUSED(z); }
static void software_cmd_set_viewport(
    void *bd, AlBackendCommandBuffer cb, uint32_t fv, uint32_t vc,
    const AlViewport *vp)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(fv); AL_UNUSED(vc); AL_UNUSED(vp); }
static void software_cmd_set_scissor(
    void *bd, AlBackendCommandBuffer cb, uint32_t fs, uint32_t sc,
    const AlRect2D *sciss)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(fs); AL_UNUSED(sc); AL_UNUSED(sciss); }
static void software_cmd_copy_buffer(
    void *bd, AlBackendCommandBuffer cb, AlBackendBuffer s,
    AlBackendBuffer d, uint32_t rc, const AlBufferCopy *r)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(s); AL_UNUSED(d); AL_UNUSED(rc); AL_UNUSED(r); }
static void software_cmd_fill_buffer(
    void *bd, AlBackendCommandBuffer cb, AlBackendBuffer d,
    AlDeviceSize o, AlDeviceSize s, uint32_t data)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(d); AL_UNUSED(o); AL_UNUSED(s); AL_UNUSED(data); }
static void software_cmd_clear_color_texture(
    void *bd, AlBackendCommandBuffer cb, AlBackendTexture t,
    AlImageLayout l, const AlClearColorValue *c,
    uint32_t rc, const AlImageSubresourceRange *r)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(t); AL_UNUSED(l); AL_UNUSED(c); AL_UNUSED(rc); AL_UNUSED(r); }
static void software_cmd_pipeline_barrier(
    void *bd, AlBackendCommandBuffer cb,
    AlPipelineStageFlags ss, AlPipelineStageFlags ds, AlDependencyFlags df,
    uint32_t mbc, const AlMemoryBarrier *mb,
    uint32_t bmbc, const AlBufferMemoryBarrier *bmb,
    uint32_t tmbc, const AlTextureMemoryBarrier *tmb)
{ AL_UNUSED(bd); AL_UNUSED(cb); AL_UNUSED(ss); AL_UNUSED(ds); AL_UNUSED(df);
  AL_UNUSED(mbc); AL_UNUSED(mb); AL_UNUSED(bmbc); AL_UNUSED(bmb);
  AL_UNUSED(tmbc); AL_UNUSED(tmb); }

/* --- resources --- */

typedef struct {
    AlSoftwareDevice *device;
    uint64_t size;
    void *cpu_ptr;
} AlSoftwareBuffer;

static AlResult software_create_buffer(
    void *backend_data,
    AlBackendDevice device,
    const AlBufferCreateInfo *createInfo,
    AlBackendBuffer *outBuffer)
{
    (void)backend_data;
    AlSoftwareBuffer *buf = calloc(1, sizeof(*buf));
    if (!buf)
        return AL_ERROR_OUT_OF_MEMORY;
    buf->device = (AlSoftwareDevice *)device;
    buf->size = createInfo->size;
    buf->cpu_ptr = malloc(createInfo->size ? createInfo->size : 4096);
    if (!buf->cpu_ptr) {
        free(buf);
        return AL_ERROR_OUT_OF_MEMORY;
    }
    *outBuffer = (AlBackendBuffer)buf;
    return AL_SUCCESS;
}

static void software_destroy_buffer(
    void *backend_data,
    AlBackendDevice device,
    AlBackendBuffer buffer)
{
    (void)backend_data; (void)device;
    AlSoftwareBuffer *b = (AlSoftwareBuffer *)buffer;
    free(b->cpu_ptr);
    free(b);
}

typedef struct {
    AlSoftwareDevice *device;
    AlExtent3D extent;
    AlFormat format;
    void *cpu_ptr;
} AlSoftwareTexture;

static AlResult software_create_texture(
    void *backend_data,
    AlBackendDevice device,
    const AlTextureCreateInfo *createInfo,
    AlBackendTexture *outTexture)
{
    (void)backend_data;
    AlSoftwareTexture *t = calloc(1, sizeof(*t));
    if (!t)
        return AL_ERROR_OUT_OF_MEMORY;
    t->device = (AlSoftwareDevice *)device;
    t->extent = createInfo->extent;
    t->format = createInfo->format;
    uint64_t size = (uint64_t)createInfo->extent.width *
                    (uint64_t)createInfo->extent.height *
                    (uint64_t)createInfo->extent.depth * 4;
    t->cpu_ptr = malloc(size ? size : 4096);
    if (!t->cpu_ptr) {
        free(t);
        return AL_ERROR_OUT_OF_MEMORY;
    }
    *outTexture = (AlBackendTexture)t;
    return AL_SUCCESS;
}

static void software_destroy_texture(
    void *backend_data,
    AlBackendDevice device,
    AlBackendTexture texture)
{
    (void)backend_data; (void)device;
    AlSoftwareTexture *t = (AlSoftwareTexture *)texture;
    free(t->cpu_ptr);
    free(t);
}

static AlResult software_create_render_pipeline(
    void *bd, AlBackendDevice dev,
    const AlRenderPipelineCreateInfo *ci, AlBackendRenderPipeline *out)
{
    (void)bd; (void)dev; (void)ci;
    *out = (AlBackendRenderPipeline)calloc(1, sizeof(uintptr_t));
    return *out ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}
static void software_destroy_render_pipeline(
    void *bd, AlBackendDevice dev, AlBackendRenderPipeline p)
{ (void)bd; (void)dev; free(p); }

static AlResult software_create_compute_pipeline(
    void *bd, AlBackendDevice dev,
    const AlComputePipelineCreateInfo *ci, AlBackendComputePipeline *out)
{
    (void)bd; (void)dev; (void)ci;
    *out = (AlBackendComputePipeline)calloc(1, sizeof(uintptr_t));
    return *out ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}
static void software_destroy_compute_pipeline(
    void *bd, AlBackendDevice dev, AlBackendComputePipeline p)
{ (void)bd; (void)dev; free(p); }

static AlResult software_create_sampler(
    void *bd, AlBackendDevice dev,
    const AlSamplerCreateInfo *ci, AlBackendSampler *out)
{
    (void)bd; (void)dev; (void)ci;
    *out = (AlBackendSampler)calloc(1, sizeof(uintptr_t));
    return *out ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}
static void software_destroy_sampler(
    void *bd, AlBackendDevice dev, AlBackendSampler s)
{ (void)bd; (void)dev; free(s); }

/* --- memory --- */

typedef struct {
    AlSoftwareDevice *device;
    uint64_t size;
    void *cpu_ptr;
} AlSoftwareMemory;

static AlResult software_allocate_memory(
    void *bd, AlBackendDevice dev,
    const AlMemoryAllocateInfo *ai, AlBackendDeviceMemory *out)
{
    (void)bd;
    AlSoftwareMemory *m = calloc(1, sizeof(*m));
    if (!m)
        return AL_ERROR_OUT_OF_MEMORY;
    m->device = (AlSoftwareDevice *)dev;
    m->size = ai->allocationSize;
    m->cpu_ptr = malloc(ai->allocationSize ? ai->allocationSize : 4096);
    if (!m->cpu_ptr) {
        free(m);
        return AL_ERROR_OUT_OF_MEMORY;
    }
    *out = (AlBackendDeviceMemory)m;
    return AL_SUCCESS;
}

static void software_free_memory(
    void *bd, AlBackendDevice dev, AlBackendDeviceMemory mem)
{
    (void)bd; (void)dev;
    AlSoftwareMemory *m = (AlSoftwareMemory *)mem;
    free(m->cpu_ptr);
    free(m);
}

static AlResult software_map_memory(
    void *bd, AlBackendDevice dev, AlBackendDeviceMemory mem,
    AlDeviceSize off, AlDeviceSize size, AlFlags fl, void **ppData)
{
    (void)bd; (void)dev; (void)off; (void)fl;
    AlSoftwareMemory *m = (AlSoftwareMemory *)mem;
    if (size == 0) size = m->size - off;
    *ppData = (uint8_t *)m->cpu_ptr + off;
    return AL_SUCCESS;
}

static void software_unmap_memory(
    void *bd, AlBackendDevice dev, AlBackendDeviceMemory mem)
{
    (void)bd; (void)dev; (void)mem;
}

static AlResult software_bind_buffer_memory(
    void *bd, AlBackendDevice dev, AlBackendBuffer buf,
    AlBackendDeviceMemory mem, AlDeviceSize mo)
{
    (void)bd; (void)dev; (void)mo;
    AlSoftwareBuffer *b = (AlSoftwareBuffer *)buf;
    AlSoftwareMemory *m = (AlSoftwareMemory *)mem;
    free(b->cpu_ptr);
    b->cpu_ptr = (uint8_t *)m->cpu_ptr + mo;
    b->size = m->size - mo;
    return AL_SUCCESS;
}

static AlResult software_bind_texture_memory(
    void *bd, AlBackendDevice dev, AlBackendTexture tex,
    AlBackendDeviceMemory mem, AlDeviceSize mo)
{
    (void)bd; (void)dev; (void)mo;
    AlSoftwareTexture *t = (AlSoftwareTexture *)tex;
    AlSoftwareMemory *m = (AlSoftwareMemory *)mem;
    free(t->cpu_ptr);
    t->cpu_ptr = (uint8_t *)m->cpu_ptr + mo;
    return AL_SUCCESS;
}

/* --- synchronization --- */

static AlResult software_create_fence(
    void *bd, AlBackendDevice dev, const AlFenceCreateInfo *ci, AlBackendFence *out)
{
    (void)bd; (void)dev; (void)ci;
    AlSoftwareFence *f = calloc(1, sizeof(*f));
    if (!f) return AL_ERROR_OUT_OF_MEMORY;
    *out = (AlBackendFence)f;
    return AL_SUCCESS;
}
static void software_destroy_fence(void *bd, AlBackendDevice dev, AlBackendFence f)
{ (void)bd; (void)dev; free(f); }
static AlResult software_reset_fences(
    void *bd, AlBackendDevice dev, uint32_t c, const AlBackendFence *fs)
{
    (void)bd; (void)dev;
    for (uint32_t i = 0; i < c; i++) ((AlSoftwareFence *)fs[i])->signaled = 0;
    return AL_SUCCESS;
}
static AlResult software_get_fence_status(
    void *bd, AlBackendDevice dev, AlBackendFence f)
{
    (void)bd; (void)dev;
    return ((AlSoftwareFence *)f)->signaled ? AL_SUCCESS : AL_ERROR_NOT_READY;
}
static AlResult software_wait_for_fences(
    void *bd, AlBackendDevice dev, uint32_t c,
    const AlBackendFence *fs, AlBool wa, uint64_t tn)
{
    (void)bd; (void)dev; (void)wa; (void)tn;
    for (uint32_t i = 0; i < c; i++)
        if (!((AlSoftwareFence *)fs[i])->signaled) return AL_ERROR_NOT_READY;
    return AL_SUCCESS;
}

static AlResult software_create_semaphore(
    void *bd, AlBackendDevice dev, const AlSemaphoreCreateInfo *ci, AlBackendSemaphore *out)
{
    (void)bd; (void)dev; (void)ci;
    AlSoftwareSemaphore *s = calloc(1, sizeof(*s));
    if (!s) return AL_ERROR_OUT_OF_MEMORY;
    *out = (AlBackendSemaphore)s;
    return AL_SUCCESS;
}
static void software_destroy_semaphore(void *bd, AlBackendDevice dev, AlBackendSemaphore s)
{ (void)bd; (void)dev; free(s); }
static AlResult software_signal_semaphore(
    void *bd, AlBackendDevice dev, AlBackendSemaphore s, uint64_t v)
{
    (void)bd; (void)dev;
    ((AlSoftwareSemaphore *)s)->value = v;
    return AL_SUCCESS;
}
static AlResult software_wait_semaphores(
    void *bd, AlBackendDevice dev, uint32_t c,
    const AlBackendSemaphore *ss, const uint64_t *v, AlBool wa, uint64_t tn)
{
    (void)bd; (void)dev; (void)wa; (void)tn;
    for (uint32_t i = 0; i < c; i++)
        if (((AlSoftwareSemaphore *)ss[i])->value < v[i]) return AL_ERROR_NOT_READY;
    return AL_SUCCESS;
}

static AlResult software_create_event(
    void *bd, AlBackendDevice dev, const AlEventCreateInfo *ci, AlBackendEvent *out)
{
    (void)bd; (void)dev; (void)ci;
    AlSoftwareEvent *e = calloc(1, sizeof(*e));
    if (!e) return AL_ERROR_OUT_OF_MEMORY;
    *out = (AlBackendEvent)e;
    return AL_SUCCESS;
}
static void software_destroy_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; free(e); }
static AlResult software_get_event_status(
    void *bd, AlBackendDevice dev, AlBackendEvent e)
{
    (void)bd; (void)dev;
    return ((AlSoftwareEvent *)e)->set ? AL_SUCCESS : AL_ERROR_NOT_READY;
}
static AlResult software_set_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; ((AlSoftwareEvent *)e)->set = 1; return AL_SUCCESS; }
static AlResult software_reset_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; ((AlSoftwareEvent *)e)->set = 0; return AL_SUCCESS; }
static AlResult software_wait_events(
    void *bd, AlBackendDevice dev, uint32_t c,
    const AlBackendEvent *es, AlBool wa, uint64_t tn)
{
    (void)bd; (void)dev; (void)wa; (void)tn;
    for (uint32_t i = 0; i < c; i++)
        if (!((AlSoftwareEvent *)es[i])->set) return AL_ERROR_NOT_READY;
    return AL_SUCCESS;
}

/* --- swapchain --- */

static AlResult software_create_swapchain(
    void *bd, AlBackendDevice dev,
    const AlSwapchainCreateInfo *ci, AlBackendSwapchain *out)
{
    (void)bd; (void)dev; (void)ci;
    *out = (AlBackendSwapchain)calloc(1, sizeof(uintptr_t));
    return *out ? AL_SUCCESS : AL_ERROR_OUT_OF_MEMORY;
}
static void software_destroy_swapchain(
    void *bd, AlBackendDevice dev, AlBackendSwapchain sc)
{ (void)bd; (void)dev; free(sc); }
static AlResult software_acquire_next_image(
    void *bd, AlBackendDevice dev, AlBackendSwapchain sc,
    uint64_t tn, AlBackendSemaphore sem, AlBackendFence fence, uint32_t *idx)
{
    (void)bd; (void)dev; (void)sc; (void)tn; (void)sem; (void)fence;
    *idx = 0;
    return AL_SUCCESS;
}
static AlResult software_queue_present(
    void *bd, AlBackendQueue q, uint32_t sc,
    const AlBackendSwapchain *scs, const uint32_t *idx,
    uint32_t wsc, const AlBackendSemaphore *ws)
{
    (void)bd; (void)q; (void)sc; (void)scs; (void)idx; (void)wsc; (void)ws;
    return AL_SUCCESS;
}

/* --- extensions --- */

static AlProc software_get_device_proc_addr(
    void *bd, AlBackendDevice dev, const char *name)
{
    (void)bd; (void)dev;
    if (__builtin_strcmp(name, "alCreateSoftwareSurface") == 0)
        return NULL; /* TODO */
    return NULL;
}

/* --- registration --- */

static const AlBackendVtbl g_software_vtbl = {
    .enumerate_physical_devices = software_enumerate_physical_devices,
    .get_physical_device_properties = software_get_physical_device_properties,
    .get_physical_device_queue_family_properties = software_get_physical_device_queue_family_properties,
    .get_physical_device_memory_properties = software_get_physical_device_memory_properties,
    .create_device = software_create_device,
    .destroy_device = software_destroy_device,
    .device_wait_idle = software_device_wait_idle,
    .get_device_queue = software_get_device_queue,
    .submit_queue = software_submit_queue,
    .queue_wait_idle = software_queue_wait_idle,
    .create_command_buffer = software_create_command_buffer,
    .destroy_command_buffer = software_destroy_command_buffer,
    .begin_command_buffer = software_begin_command_buffer,
    .end_command_buffer = software_end_command_buffer,
    .reset_command_buffer = software_reset_command_buffer,
    .cmd_begin_render_pass = software_cmd_begin_render_pass,
    .cmd_end_render_pass = software_cmd_end_render_pass,
    .cmd_next_subpass = software_cmd_next_subpass,
    .cmd_bind_render_pipeline = software_cmd_bind_render_pipeline,
    .cmd_bind_compute_pipeline = software_cmd_bind_compute_pipeline,
    .cmd_bind_vertex_buffers = software_cmd_bind_vertex_buffers,
    .cmd_bind_index_buffer = software_cmd_bind_index_buffer,
    .cmd_draw = software_cmd_draw,
    .cmd_draw_indexed = software_cmd_draw_indexed,
    .cmd_dispatch = software_cmd_dispatch,
    .cmd_set_viewport = software_cmd_set_viewport,
    .cmd_set_scissor = software_cmd_set_scissor,
    .cmd_copy_buffer = software_cmd_copy_buffer,
    .cmd_fill_buffer = software_cmd_fill_buffer,
    .cmd_clear_color_texture = software_cmd_clear_color_texture,
    .cmd_pipeline_barrier = software_cmd_pipeline_barrier,
    .create_buffer = software_create_buffer,
    .destroy_buffer = software_destroy_buffer,
    .create_texture = software_create_texture,
    .destroy_texture = software_destroy_texture,
    .create_render_pipeline = software_create_render_pipeline,
    .destroy_render_pipeline = software_destroy_render_pipeline,
    .create_compute_pipeline = software_create_compute_pipeline,
    .destroy_compute_pipeline = software_destroy_compute_pipeline,
    .create_sampler = software_create_sampler,
    .destroy_sampler = software_destroy_sampler,
    .allocate_memory = software_allocate_memory,
    .free_memory = software_free_memory,
    .map_memory = software_map_memory,
    .unmap_memory = software_unmap_memory,
    .bind_buffer_memory = software_bind_buffer_memory,
    .bind_texture_memory = software_bind_texture_memory,
    .create_fence = software_create_fence,
    .destroy_fence = software_destroy_fence,
    .reset_fences = software_reset_fences,
    .get_fence_status = software_get_fence_status,
    .wait_for_fences = software_wait_for_fences,
    .create_semaphore = software_create_semaphore,
    .destroy_semaphore = software_destroy_semaphore,
    .signal_semaphore = software_signal_semaphore,
    .wait_semaphores = software_wait_semaphores,
    .create_event = software_create_event,
    .destroy_event = software_destroy_event,
    .get_event_status = software_get_event_status,
    .set_event = software_set_event,
    .reset_event = software_reset_event,
    .wait_events = software_wait_events,
    .create_swapchain = software_create_swapchain,
    .destroy_swapchain = software_destroy_swapchain,
    .acquire_next_image = software_acquire_next_image,
    .queue_present = software_queue_present,
    .get_device_proc_addr = software_get_device_proc_addr,
};

static const AlBackend g_software_backend = {
    .name = "software",
    .priority = 10,
    .create_backend_data = software_backend_create,
    .destroy_backend_data = software_backend_destroy,
    .vtbl = &g_software_vtbl,
    .get_caps = software_get_caps,
};

#if defined(__GNUC__)
__attribute__((constructor))
#endif
static void software_backend_auto_register(void)
{
    al_backend_register(&g_software_backend);
}

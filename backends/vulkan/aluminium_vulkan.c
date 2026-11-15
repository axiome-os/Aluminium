/* aluminium_vulkan.c — Vulkan backend stub for Aluminium.
 *
 * Skeleton showing how a Vulkan backend would plug into the Aluminium
 * backend vtable. All functions return AL_ERROR_NOT_SUPPORTED until the
 * Vulkan implementation is filled in.
 *
 * Backend-agnostic promise: the application never knows this is Vulkan
 * under the hood — it just sees Aluminium handles and the Aluminium API.
 */

#include "backend.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    int available;
} AlVulkanBackend;

static AlVulkanBackend g_vulkan = { .available = 0 };

static void *vulkan_backend_create(void)
{
    AlVulkanBackend *b = calloc(1, sizeof(*b));
    if (!b)
        return NULL;
    /* Probe for libvulkan / a Vulkan ICD here. */
    b->available = 0;
    return b;
}

static void vulkan_backend_destroy(void *data)
{
    free(data);
}

static void vulkan_get_caps(AlBackendCaps *caps)
{
    memset(caps, 0, sizeof(*caps));
    caps->name = "vulkan";
    caps->priority = 100; /* highest when available */
    static const char *exts[] = {
        AL_EXT_EXPLICIT_SYNC_NAME,
    };
    caps->extensionCount = 1;
    caps->extensions = exts;
}

#define AL_VK_STUB(name) \
    static AlResult name( \
        void *bd, AlBackendDevice dev, ...) { \
        (void)bd; (void)dev; \
        return AL_ERROR_NOT_SUPPORTED; \
    }

/* All entry points are stubs. The backend registers but reports no
 * physical devices until implemented. */
static AlResult vk_enumerate_physical_devices(
    void *bd, AlPhysicalDevice *devs, uint32_t *count)
{
    (void)bd;
    *count = 0;
    return AL_SUCCESS;
}

static void vk_get_physical_device_properties(
    void *bd, AlPhysicalDevice pd, AlPhysicalDeviceProperties *props)
{
    (void)bd; (void)pd; (void)props;
}

static void vk_get_physical_device_queue_family_properties(
    void *bd, AlPhysicalDevice pd,
    AlQueueFamilyProperties *props, uint32_t *count)
{
    (void)bd; (void)pd; (void)props; *count = 0;
}

static void vk_get_physical_device_memory_properties(
    void *bd, AlPhysicalDevice pd, AlPhysicalDeviceMemoryProperties *props)
{
    (void)bd; (void)pd; (void)props;
}

static AlResult vk_create_device(
    void *bd, AlPhysicalDevice pd,
    const AlDeviceCreateInfo *ci, AlBackendDevice *out)
{
    (void)bd; (void)pd; (void)ci; (void)out;
    return AL_ERROR_NOT_SUPPORTED;
}

static void vk_destroy_device(void *bd, AlBackendDevice dev)
{ (void)bd; (void)dev; }
static AlResult vk_device_wait_idle(void *bd, AlBackendDevice dev)
{ (void)bd; (void)dev; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_get_device_queue(
    void *bd, AlBackendDevice dev, uint32_t fi, uint32_t qi, AlBackendQueue *q)
{ (void)bd; (void)dev; (void)fi; (void)qi; (void)q; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_submit_queue(
    void *bd, AlBackendQueue q, uint32_t sc,
    const AlQueueSubmit *s, AlBackendFence f)
{ (void)bd; (void)q; (void)sc; (void)s; (void)f; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_queue_wait_idle(void *bd, AlBackendQueue q)
{ (void)bd; (void)q; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_create_command_buffer(
    void *bd, AlBackendDevice dev,
    const AlCommandBufferCreateInfo *ci, AlBackendCommandBuffer *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_command_buffer(
    void *bd, AlBackendDevice dev, AlBackendCommandBuffer cb)
{ (void)bd; (void)dev; (void)cb; }
static AlResult vk_begin_command_buffer(
    void *bd, AlBackendCommandBuffer cb,
    const AlCommandBufferBeginInfo *bi)
{ (void)bd; (void)cb; (void)bi; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_end_command_buffer(void *bd, AlBackendCommandBuffer cb)
{ (void)bd; (void)cb; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_reset_command_buffer(
    void *bd, AlBackendCommandBuffer cb, AlCommandBufferResetFlags f)
{ (void)bd; (void)cb; (void)f; return AL_ERROR_NOT_SUPPORTED; }
/* All cmd_* recording functions stubbed: */
static void vk_cmd_begin_render_pass(
    void *bd, AlBackendCommandBuffer cb,
    const AlRenderPassBeginInfo *bi, AlSubpassContents c)
{ (void)bd; (void)cb; (void)bi; (void)c; }
static void vk_cmd_end_render_pass(void *bd, AlBackendCommandBuffer cb)
{ (void)bd; (void)cb; }
static void vk_cmd_next_subpass(void *bd, AlBackendCommandBuffer cb, AlSubpassContents c)
{ (void)bd; (void)cb; (void)c; }
static void vk_cmd_bind_render_pipeline(
    void *bd, AlBackendCommandBuffer cb, AlBackendRenderPipeline p)
{ (void)bd; (void)cb; (void)p; }
static void vk_cmd_bind_compute_pipeline(
    void *bd, AlBackendCommandBuffer cb, AlBackendComputePipeline p)
{ (void)bd; (void)cb; (void)p; }
static void vk_cmd_bind_vertex_buffers(
    void *bd, AlBackendCommandBuffer cb, uint32_t f, uint32_t c,
    const AlBackendBuffer *b, const AlDeviceSize *o)
{ (void)bd; (void)cb; (void)f; (void)c; (void)b; (void)o; }
static void vk_cmd_bind_index_buffer(
    void *bd, AlBackendCommandBuffer cb, AlBackendBuffer b,
    AlDeviceSize o, AlIndexType t)
{ (void)bd; (void)cb; (void)b; (void)o; (void)t; }
static void vk_cmd_draw(
    void *bd, AlBackendCommandBuffer cb, uint32_t v, uint32_t i,
    uint32_t fv, uint32_t fi)
{ (void)bd; (void)cb; (void)v; (void)i; (void)fv; (void)fi; }
static void vk_cmd_draw_indexed(
    void *bd, AlBackendCommandBuffer cb, uint32_t i, uint32_t inst,
    uint32_t fi, int32_t vo, uint32_t fii)
{ (void)bd; (void)cb; (void)i; (void)inst; (void)fi; (void)vo; (void)fii; }
static void vk_cmd_dispatch(
    void *bd, AlBackendCommandBuffer cb, uint32_t x, uint32_t y, uint32_t z)
{ (void)bd; (void)cb; (void)x; (void)y; (void)z; }
static void vk_cmd_set_viewport(
    void *bd, AlBackendCommandBuffer cb, uint32_t f, uint32_t c,
    const AlViewport *vp)
{ (void)bd; (void)cb; (void)f; (void)c; (void)vp; }
static void vk_cmd_set_scissor(
    void *bd, AlBackendCommandBuffer cb, uint32_t f, uint32_t c,
    const AlRect2D *s)
{ (void)bd; (void)cb; (void)f; (void)c; (void)s; }
static void vk_cmd_copy_buffer(
    void *bd, AlBackendCommandBuffer cb, AlBackendBuffer s,
    AlBackendBuffer d, uint32_t r, const AlBufferCopy *rc)
{ (void)bd; (void)cb; (void)s; (void)d; (void)r; (void)rc; }
static void vk_cmd_fill_buffer(
    void *bd, AlBackendCommandBuffer cb, AlBackendBuffer d,
    AlDeviceSize o, AlDeviceSize s, uint32_t data)
{ (void)bd; (void)cb; (void)d; (void)o; (void)s; (void)data; }
static void vk_cmd_clear_color_texture(
    void *bd, AlBackendCommandBuffer cb, AlBackendTexture t,
    AlImageLayout l, const AlClearColorValue *c,
    uint32_t rc, const AlImageSubresourceRange *r)
{ (void)bd; (void)cb; (void)t; (void)l; (void)c; (void)rc; (void)r; }
static void vk_cmd_pipeline_barrier(
    void *bd, AlBackendCommandBuffer cb,
    AlPipelineStageFlags ss, AlPipelineStageFlags ds, AlDependencyFlags df,
    uint32_t mbc, const AlMemoryBarrier *mb,
    uint32_t bmbc, const AlBufferMemoryBarrier *bmb,
    uint32_t tmbc, const AlTextureMemoryBarrier *tmb)
{ (void)bd; (void)cb; (void)ss; (void)ds; (void)df; (void)mbc; (void)mb;
  (void)bmbc; (void)bmb; (void)tmbc; (void)tmb; }

static AlResult vk_create_buffer(
    void *bd, AlBackendDevice dev,
    const AlBufferCreateInfo *ci, AlBackendBuffer *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_buffer(void *bd, AlBackendDevice dev, AlBackendBuffer b)
{ (void)bd; (void)dev; (void)b; }
static AlResult vk_create_texture(
    void *bd, AlBackendDevice dev,
    const AlTextureCreateInfo *ci, AlBackendTexture *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_texture(void *bd, AlBackendDevice dev, AlBackendTexture t)
{ (void)bd; (void)dev; (void)t; }
static AlResult vk_create_render_pipeline(
    void *bd, AlBackendDevice dev,
    const AlRenderPipelineCreateInfo *ci, AlBackendRenderPipeline *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_render_pipeline(
    void *bd, AlBackendDevice dev, AlBackendRenderPipeline p)
{ (void)bd; (void)dev; (void)p; }
static AlResult vk_create_compute_pipeline(
    void *bd, AlBackendDevice dev,
    const AlComputePipelineCreateInfo *ci, AlBackendComputePipeline *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_compute_pipeline(
    void *bd, AlBackendDevice dev, AlBackendComputePipeline p)
{ (void)bd; (void)dev; (void)p; }
static AlResult vk_create_sampler(
    void *bd, AlBackendDevice dev,
    const AlSamplerCreateInfo *ci, AlBackendSampler *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_sampler(void *bd, AlBackendDevice dev, AlBackendSampler s)
{ (void)bd; (void)dev; (void)s; }

static AlResult vk_allocate_memory(
    void *bd, AlBackendDevice dev,
    const AlMemoryAllocateInfo *ai, AlBackendDeviceMemory *out)
{ (void)bd; (void)dev; (void)ai; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_free_memory(void *bd, AlBackendDevice dev, AlBackendDeviceMemory m)
{ (void)bd; (void)dev; (void)m; }
static AlResult vk_map_memory(
    void *bd, AlBackendDevice dev, AlBackendDeviceMemory m,
    AlDeviceSize o, AlDeviceSize s, AlFlags f, void **pp)
{ (void)bd; (void)dev; (void)m; (void)o; (void)s; (void)f; (void)pp; return AL_ERROR_NOT_SUPPORTED; }
static void vk_unmap_memory(void *bd, AlBackendDevice dev, AlBackendDeviceMemory m)
{ (void)bd; (void)dev; (void)m; }
static AlResult vk_bind_buffer_memory(
    void *bd, AlBackendDevice dev, AlBackendBuffer b,
    AlBackendDeviceMemory m, AlDeviceSize mo)
{ (void)bd; (void)dev; (void)b; (void)m; (void)mo; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_bind_texture_memory(
    void *bd, AlBackendDevice dev, AlBackendTexture t,
    AlBackendDeviceMemory m, AlDeviceSize mo)
{ (void)bd; (void)dev; (void)t; (void)m; (void)mo; return AL_ERROR_NOT_SUPPORTED; }

static AlResult vk_create_fence(
    void *bd, AlBackendDevice dev,
    const AlFenceCreateInfo *ci, AlBackendFence *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_fence(void *bd, AlBackendDevice dev, AlBackendFence f)
{ (void)bd; (void)dev; (void)f; }
static AlResult vk_reset_fences(
    void *bd, AlBackendDevice dev, uint32_t c, const AlBackendFence *f)
{ (void)bd; (void)dev; (void)c; (void)f; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_get_fence_status(
    void *bd, AlBackendDevice dev, AlBackendFence f)
{ (void)bd; (void)dev; (void)f; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_wait_for_fences(
    void *bd, AlBackendDevice dev, uint32_t c,
    const AlBackendFence *f, AlBool wa, uint64_t tn)
{ (void)bd; (void)dev; (void)c; (void)f; (void)wa; (void)tn; return AL_ERROR_NOT_SUPPORTED; }

static AlResult vk_create_semaphore(
    void *bd, AlBackendDevice dev,
    const AlSemaphoreCreateInfo *ci, AlBackendSemaphore *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_semaphore(void *bd, AlBackendDevice dev, AlBackendSemaphore s)
{ (void)bd; (void)dev; (void)s; }
static AlResult vk_signal_semaphore(
    void *bd, AlBackendDevice dev, AlBackendSemaphore s, uint64_t v)
{ (void)bd; (void)dev; (void)s; (void)v; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_wait_semaphores(
    void *bd, AlBackendDevice dev, uint32_t c,
    const AlBackendSemaphore *s, const uint64_t *v, AlBool wa, uint64_t tn)
{ (void)bd; (void)dev; (void)c; (void)s; (void)v; (void)wa; (void)tn; return AL_ERROR_NOT_SUPPORTED; }

static AlResult vk_create_event(
    void *bd, AlBackendDevice dev,
    const AlEventCreateInfo *ci, AlBackendEvent *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; (void)e; }
static AlResult vk_get_event_status(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; (void)e; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_set_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; (void)e; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_reset_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; (void)e; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_wait_events(
    void *bd, AlBackendDevice dev, uint32_t c,
    const AlBackendEvent *e, AlBool wa, uint64_t tn)
{ (void)bd; (void)dev; (void)c; (void)e; (void)wa; (void)tn; return AL_ERROR_NOT_SUPPORTED; }

static AlResult vk_create_swapchain(
    void *bd, AlBackendDevice dev,
    const AlSwapchainCreateInfo *ci, AlBackendSwapchain *out)
{ (void)bd; (void)dev; (void)ci; (void)out; return AL_ERROR_NOT_SUPPORTED; }
static void vk_destroy_swapchain(void *bd, AlBackendDevice dev, AlBackendSwapchain sc)
{ (void)bd; (void)dev; (void)sc; }
static AlResult vk_acquire_next_image(
    void *bd, AlBackendDevice dev, AlBackendSwapchain sc,
    uint64_t tn, AlBackendSemaphore sem, AlBackendFence fence, uint32_t *idx)
{ (void)bd; (void)dev; (void)sc; (void)tn; (void)sem; (void)fence; (void)idx; return AL_ERROR_NOT_SUPPORTED; }
static AlResult vk_queue_present(
    void *bd, AlBackendQueue q, uint32_t sc,
    const AlBackendSwapchain *scs, const uint32_t *idx,
    uint32_t wsc, const AlBackendSemaphore *ws)
{ (void)bd; (void)q; (void)sc; (void)scs; (void)idx; (void)wsc; (void)ws; return AL_ERROR_NOT_SUPPORTED; }

static AlProc vk_get_device_proc_addr(
    void *bd, AlBackendDevice dev, const char *name)
{ (void)bd; (void)dev; (void)name; return NULL; }

static const AlBackendVtbl g_vulkan_vtbl = {
    .enumerate_physical_devices = vk_enumerate_physical_devices,
    .get_physical_device_properties = vk_get_physical_device_properties,
    .get_physical_device_queue_family_properties = vk_get_physical_device_queue_family_properties,
    .get_physical_device_memory_properties = vk_get_physical_device_memory_properties,
    .create_device = vk_create_device,
    .destroy_device = vk_destroy_device,
    .device_wait_idle = vk_device_wait_idle,
    .get_device_queue = vk_get_device_queue,
    .submit_queue = vk_submit_queue,
    .queue_wait_idle = vk_queue_wait_idle,
    .create_command_buffer = vk_create_command_buffer,
    .destroy_command_buffer = vk_destroy_command_buffer,
    .begin_command_buffer = vk_begin_command_buffer,
    .end_command_buffer = vk_end_command_buffer,
    .reset_command_buffer = vk_reset_command_buffer,
    .cmd_begin_render_pass = vk_cmd_begin_render_pass,
    .cmd_end_render_pass = vk_cmd_end_render_pass,
    .cmd_next_subpass = vk_cmd_next_subpass,
    .cmd_bind_render_pipeline = vk_cmd_bind_render_pipeline,
    .cmd_bind_compute_pipeline = vk_cmd_bind_compute_pipeline,
    .cmd_bind_vertex_buffers = vk_cmd_bind_vertex_buffers,
    .cmd_bind_index_buffer = vk_cmd_bind_index_buffer,
    .cmd_draw = vk_cmd_draw,
    .cmd_draw_indexed = vk_cmd_draw_indexed,
    .cmd_dispatch = vk_cmd_dispatch,
    .cmd_set_viewport = vk_cmd_set_viewport,
    .cmd_set_scissor = vk_cmd_set_scissor,
    .cmd_copy_buffer = vk_cmd_copy_buffer,
    .cmd_fill_buffer = vk_cmd_fill_buffer,
    .cmd_clear_color_texture = vk_cmd_clear_color_texture,
    .cmd_pipeline_barrier = vk_cmd_pipeline_barrier,
    .create_buffer = vk_create_buffer,
    .destroy_buffer = vk_destroy_buffer,
    .create_texture = vk_create_texture,
    .destroy_texture = vk_destroy_texture,
    .create_render_pipeline = vk_create_render_pipeline,
    .destroy_render_pipeline = vk_destroy_render_pipeline,
    .create_compute_pipeline = vk_create_compute_pipeline,
    .destroy_compute_pipeline = vk_destroy_compute_pipeline,
    .create_sampler = vk_create_sampler,
    .destroy_sampler = vk_destroy_sampler,
    .allocate_memory = vk_allocate_memory,
    .free_memory = vk_free_memory,
    .map_memory = vk_map_memory,
    .unmap_memory = vk_unmap_memory,
    .bind_buffer_memory = vk_bind_buffer_memory,
    .bind_texture_memory = vk_bind_texture_memory,
    .create_fence = vk_create_fence,
    .destroy_fence = vk_destroy_fence,
    .reset_fences = vk_reset_fences,
    .get_fence_status = vk_get_fence_status,
    .wait_for_fences = vk_wait_for_fences,
    .create_semaphore = vk_create_semaphore,
    .destroy_semaphore = vk_destroy_semaphore,
    .signal_semaphore = vk_signal_semaphore,
    .wait_semaphores = vk_wait_semaphores,
    .create_event = vk_create_event,
    .destroy_event = vk_destroy_event,
    .get_event_status = vk_get_event_status,
    .set_event = vk_set_event,
    .reset_event = vk_reset_event,
    .wait_events = vk_wait_events,
    .create_swapchain = vk_create_swapchain,
    .destroy_swapchain = vk_destroy_swapchain,
    .acquire_next_image = vk_acquire_next_image,
    .queue_present = vk_queue_present,
    .get_device_proc_addr = vk_get_device_proc_addr,
};

static const AlBackend g_vulkan_backend = {
    .name = "vulkan",
    .priority = 100,
    .create_backend_data = vulkan_backend_create,
    .destroy_backend_data = vulkan_backend_destroy,
    .vtbl = &g_vulkan_vtbl,
    .get_caps = vulkan_get_caps,
};

#if defined(__GNUC__)
__attribute__((constructor))
#endif
static void vulkan_backend_auto_register(void)
{
    al_backend_register(&g_vulkan_backend);
}

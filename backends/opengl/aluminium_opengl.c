/* aluminium_opengl.c — OpenGL backend stub for Aluminium.
 *
 * Skeleton showing how an OpenGL backend would plug into the Aluminium
 * backend vtable. Returns AL_ERROR_NOT_SUPPORTED everywhere until
 * implemented.
 *
 * The application never knows OpenGL is under the hood — it just sees
 * Aluminium handles and the Aluminium API.
 */

#include "backend.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    int available;
} AlOpenGLBackend;

static AlOpenGLBackend g_opengl = { .available = 0 };

static void *opengl_backend_create(void)
{
    AlOpenGLBackend *b = calloc(1, sizeof(*b));
    if (!b)
        return NULL;
    b->available = 0; /* probe for GL context here */
    return b;
}

static void opengl_backend_destroy(void *data)
{
    free(data);
}

static void opengl_get_caps(AlBackendCaps *caps)
{
    memset(caps, 0, sizeof(*caps));
    caps->name = "opengl";
    caps->priority = 75;
    static const char *exts[] = {
        AL_EXT_EXPLICIT_SYNC_NAME,
    };
    caps->extensionCount = 1;
    caps->extensions = exts;
}

#define AL_GL_STUB_RESULT(x) \
    static AlResult x(void *bd, ...) { (void)bd; return AL_ERROR_NOT_SUPPORTED; }
#define AL_GL_STUB_VOID(x) \
    static void x(void *bd, ...) { (void)bd; }

/* Physical device: none until implemented. */
static AlResult ogl_enumerate_physical_devices(
    void *bd, AlPhysicalDevice *devs, uint32_t *count)
{
    (void)bd;
    *count = 0;
    return AL_SUCCESS;
}

static void ogl_get_physical_device_properties(
    void *bd, AlPhysicalDevice pd, AlPhysicalDeviceProperties *props)
{ (void)bd; (void)pd; (void)props; }

static void ogl_get_physical_device_queue_family_properties(
    void *bd, AlPhysicalDevice pd,
    AlQueueFamilyProperties *props, uint32_t *count)
{ (void)bd; (void)pd; (void)props; *count = 0; }

static void ogl_get_physical_device_memory_properties(
    void *bd, AlPhysicalDevice pd, AlPhysicalDeviceMemoryProperties *props)
{ (void)bd; (void)pd; (void)props; }

AL_GL_STUB_RESULT(ogl_create_device)
static void ogl_destroy_device(void *bd, AlBackendDevice dev)
{ (void)bd; (void)dev; }
AL_GL_STUB_RESULT(ogl_device_wait_idle)
AL_GL_STUB_RESULT(ogl_get_device_queue)
AL_GL_STUB_RESULT(ogl_submit_queue)
AL_GL_STUB_RESULT(ogl_queue_wait_idle)
AL_GL_STUB_RESULT(ogl_create_command_buffer)
static void ogl_destroy_command_buffer(void *bd, AlBackendDevice dev, AlBackendCommandBuffer cb)
{ (void)bd; (void)dev; (void)cb; }
AL_GL_STUB_RESULT(ogl_begin_command_buffer)
AL_GL_STUB_RESULT(ogl_end_command_buffer)
AL_GL_STUB_RESULT(ogl_reset_command_buffer)

/* All cmd_* stubs: */
static void ogl_cmd_begin_render_pass(void *bd, AlBackendCommandBuffer cb,
    const AlRenderPassBeginInfo *bi, AlSubpassContents c)
{ (void)bd; (void)cb; (void)bi; (void)c; }
static void ogl_cmd_end_render_pass(void *bd, AlBackendCommandBuffer cb)
{ (void)bd; (void)cb; }
static void ogl_cmd_next_subpass(void *bd, AlBackendCommandBuffer cb, AlSubpassContents c)
{ (void)bd; (void)cb; (void)c; }
static void ogl_cmd_bind_render_pipeline(void *bd, AlBackendCommandBuffer cb, AlBackendRenderPipeline p)
{ (void)bd; (void)cb; (void)p; }
static void ogl_cmd_bind_compute_pipeline(void *bd, AlBackendCommandBuffer cb, AlBackendComputePipeline p)
{ (void)bd; (void)cb; (void)p; }
static void ogl_cmd_bind_vertex_buffers(void *bd, AlBackendCommandBuffer cb, uint32_t f, uint32_t c,
    const AlBackendBuffer *b, const AlDeviceSize *o)
{ (void)bd; (void)cb; (void)f; (void)c; (void)b; (void)o; }
static void ogl_cmd_bind_index_buffer(void *bd, AlBackendCommandBuffer cb, AlBackendBuffer b,
    AlDeviceSize o, AlIndexType t)
{ (void)bd; (void)cb; (void)b; (void)o; (void)t; }
static void ogl_cmd_draw(void *bd, AlBackendCommandBuffer cb, uint32_t v, uint32_t i, uint32_t fv, uint32_t fi)
{ (void)bd; (void)cb; (void)v; (void)i; (void)fv; (void)fi; }
static void ogl_cmd_draw_indexed(void *bd, AlBackendCommandBuffer cb, uint32_t i, uint32_t inst, uint32_t fi, int32_t vo, uint32_t fii)
{ (void)bd; (void)cb; (void)i; (void)inst; (void)fi; (void)vo; (void)fii; }
static void ogl_cmd_dispatch(void *bd, AlBackendCommandBuffer cb, uint32_t x, uint32_t y, uint32_t z)
{ (void)bd; (void)cb; (void)x; (void)y; (void)z; }
static void ogl_cmd_set_viewport(void *bd, AlBackendCommandBuffer cb, uint32_t f, uint32_t c, const AlViewport *vp)
{ (void)bd; (void)cb; (void)f; (void)c; (void)vp; }
static void ogl_cmd_set_scissor(void *bd, AlBackendCommandBuffer cb, uint32_t f, uint32_t c, const AlRect2D *s)
{ (void)bd; (void)cb; (void)f; (void)c; (void)s; }
static void ogl_cmd_copy_buffer(void *bd, AlBackendCommandBuffer cb, AlBackendBuffer s, AlBackendBuffer d, uint32_t r, const AlBufferCopy *rc)
{ (void)bd; (void)cb; (void)s; (void)d; (void)r; (void)rc; }
static void ogl_cmd_fill_buffer(void *bd, AlBackendCommandBuffer cb, AlBackendBuffer d, AlDeviceSize o, AlDeviceSize s, uint32_t data)
{ (void)bd; (void)cb; (void)d; (void)o; (void)s; (void)data; }
static void ogl_cmd_clear_color_texture(void *bd, AlBackendCommandBuffer cb, AlBackendTexture t, AlImageLayout l, const AlClearColorValue *c, uint32_t rc, const AlImageSubresourceRange *r)
{ (void)bd; (void)cb; (void)t; (void)l; (void)c; (void)rc; (void)r; }
static void ogl_cmd_pipeline_barrier(void *bd, AlBackendCommandBuffer cb,
    AlPipelineStageFlags ss, AlPipelineStageFlags ds, AlDependencyFlags df,
    uint32_t mbc, const AlMemoryBarrier *mb,
    uint32_t bmbc, const AlBufferMemoryBarrier *bmb,
    uint32_t tmbc, const AlTextureMemoryBarrier *tmb)
{ (void)bd; (void)cb; (void)ss; (void)ds; (void)df; (void)mbc; (void)mb;
  (void)bmbc; (void)bmb; (void)tmbc; (void)tmb; }

AL_GL_STUB_RESULT(ogl_create_buffer)
static void ogl_destroy_buffer(void *bd, AlBackendDevice dev, AlBackendBuffer b)
{ (void)bd; (void)dev; (void)b; }
AL_GL_STUB_RESULT(ogl_create_texture)
static void ogl_destroy_texture(void *bd, AlBackendDevice dev, AlBackendTexture t)
{ (void)bd; (void)dev; (void)t; }
AL_GL_STUB_RESULT(ogl_create_render_pipeline)
static void ogl_destroy_render_pipeline(void *bd, AlBackendDevice dev, AlBackendRenderPipeline p)
{ (void)bd; (void)dev; (void)p; }
AL_GL_STUB_RESULT(ogl_create_compute_pipeline)
static void ogl_destroy_compute_pipeline(void *bd, AlBackendDevice dev, AlBackendComputePipeline p)
{ (void)bd; (void)dev; (void)p; }
AL_GL_STUB_RESULT(ogl_create_sampler)
static void ogl_destroy_sampler(void *bd, AlBackendDevice dev, AlBackendSampler s)
{ (void)bd; (void)dev; (void)s; }

AL_GL_STUB_RESULT(ogl_allocate_memory)
static void ogl_free_memory(void *bd, AlBackendDevice dev, AlBackendDeviceMemory m)
{ (void)bd; (void)dev; (void)m; }
AL_GL_STUB_RESULT(ogl_map_memory)
static void ogl_unmap_memory(void *bd, AlBackendDevice dev, AlBackendDeviceMemory m)
{ (void)bd; (void)dev; (void)m; }
AL_GL_STUB_RESULT(ogl_bind_buffer_memory)
AL_GL_STUB_RESULT(ogl_bind_texture_memory)

AL_GL_STUB_RESULT(ogl_create_fence)
static void ogl_destroy_fence(void *bd, AlBackendDevice dev, AlBackendFence f)
{ (void)bd; (void)dev; (void)f; }
AL_GL_STUB_RESULT(ogl_reset_fences)
AL_GL_STUB_RESULT(ogl_get_fence_status)
AL_GL_STUB_RESULT(ogl_wait_for_fences)

AL_GL_STUB_RESULT(ogl_create_semaphore)
static void ogl_destroy_semaphore(void *bd, AlBackendDevice dev, AlBackendSemaphore s)
{ (void)bd; (void)dev; (void)s; }
AL_GL_STUB_RESULT(ogl_signal_semaphore)
AL_GL_STUB_RESULT(ogl_wait_semaphores)

AL_GL_STUB_RESULT(ogl_create_event)
static void ogl_destroy_event(void *bd, AlBackendDevice dev, AlBackendEvent e)
{ (void)bd; (void)dev; (void)e; }
AL_GL_STUB_RESULT(ogl_get_event_status)
AL_GL_STUB_RESULT(ogl_set_event)
AL_GL_STUB_RESULT(ogl_reset_event)
AL_GL_STUB_RESULT(ogl_wait_events)

AL_GL_STUB_RESULT(ogl_create_swapchain)
static void ogl_destroy_swapchain(void *bd, AlBackendDevice dev, AlBackendSwapchain sc)
{ (void)bd; (void)dev; (void)sc; }
AL_GL_STUB_RESULT(ogl_acquire_next_image)
AL_GL_STUB_RESULT(ogl_queue_present)

static AlProc ogl_get_device_proc_addr(void *bd, AlBackendDevice dev, const char *name)
{ (void)bd; (void)dev; (void)name; return NULL; }

static const AlBackendVtbl g_opengl_vtbl = {
    .enumerate_physical_devices = ogl_enumerate_physical_devices,
    .get_physical_device_properties = ogl_get_physical_device_properties,
    .get_physical_device_queue_family_properties = ogl_get_physical_device_queue_family_properties,
    .get_physical_device_memory_properties = ogl_get_physical_device_memory_properties,
    .create_device = ogl_create_device,
    .destroy_device = ogl_destroy_device,
    .device_wait_idle = ogl_device_wait_idle,
    .get_device_queue = ogl_get_device_queue,
    .submit_queue = ogl_submit_queue,
    .queue_wait_idle = ogl_queue_wait_idle,
    .create_command_buffer = ogl_create_command_buffer,
    .destroy_command_buffer = ogl_destroy_command_buffer,
    .begin_command_buffer = ogl_begin_command_buffer,
    .end_command_buffer = ogl_end_command_buffer,
    .reset_command_buffer = ogl_reset_command_buffer,
    .cmd_begin_render_pass = ogl_cmd_begin_render_pass,
    .cmd_end_render_pass = ogl_cmd_end_render_pass,
    .cmd_next_subpass = ogl_cmd_next_subpass,
    .cmd_bind_render_pipeline = ogl_cmd_bind_render_pipeline,
    .cmd_bind_compute_pipeline = ogl_cmd_bind_compute_pipeline,
    .cmd_bind_vertex_buffers = ogl_cmd_bind_vertex_buffers,
    .cmd_bind_index_buffer = ogl_cmd_bind_index_buffer,
    .cmd_draw = ogl_cmd_draw,
    .cmd_draw_indexed = ogl_cmd_draw_indexed,
    .cmd_dispatch = ogl_cmd_dispatch,
    .cmd_set_viewport = ogl_cmd_set_viewport,
    .cmd_set_scissor = ogl_cmd_set_scissor,
    .cmd_copy_buffer = ogl_cmd_copy_buffer,
    .cmd_fill_buffer = ogl_cmd_fill_buffer,
    .cmd_clear_color_texture = ogl_cmd_clear_color_texture,
    .cmd_pipeline_barrier = ogl_cmd_pipeline_barrier,
    .create_buffer = ogl_create_buffer,
    .destroy_buffer = ogl_destroy_buffer,
    .create_texture = ogl_create_texture,
    .destroy_texture = ogl_destroy_texture,
    .create_render_pipeline = ogl_create_render_pipeline,
    .destroy_render_pipeline = ogl_destroy_render_pipeline,
    .create_compute_pipeline = ogl_create_compute_pipeline,
    .destroy_compute_pipeline = ogl_destroy_compute_pipeline,
    .create_sampler = ogl_create_sampler,
    .destroy_sampler = ogl_destroy_sampler,
    .allocate_memory = ogl_allocate_memory,
    .free_memory = ogl_free_memory,
    .map_memory = ogl_map_memory,
    .unmap_memory = ogl_unmap_memory,
    .bind_buffer_memory = ogl_bind_buffer_memory,
    .bind_texture_memory = ogl_bind_texture_memory,
    .create_fence = ogl_create_fence,
    .destroy_fence = ogl_destroy_fence,
    .reset_fences = ogl_reset_fences,
    .get_fence_status = ogl_get_fence_status,
    .wait_for_fences = ogl_wait_for_fences,
    .create_semaphore = ogl_create_semaphore,
    .destroy_semaphore = ogl_destroy_semaphore,
    .signal_semaphore = ogl_signal_semaphore,
    .wait_semaphores = ogl_wait_semaphores,
    .create_event = ogl_create_event,
    .destroy_event = ogl_destroy_event,
    .get_event_status = ogl_get_event_status,
    .set_event = ogl_set_event,
    .reset_event = ogl_reset_event,
    .wait_events = ogl_wait_events,
    .create_swapchain = ogl_create_swapchain,
    .destroy_swapchain = ogl_destroy_swapchain,
    .acquire_next_image = ogl_acquire_next_image,
    .queue_present = ogl_queue_present,
    .get_device_proc_addr = ogl_get_device_proc_addr,
};

static const AlBackend g_opengl_backend = {
    .name = "opengl",
    .priority = 75,
    .create_backend_data = opengl_backend_create,
    .destroy_backend_data = opengl_backend_destroy,
    .vtbl = &g_opengl_vtbl,
    .get_caps = opengl_get_caps,
};

#if defined(__GNUC__)
__attribute__((constructor))
#endif
static void opengl_backend_auto_register(void)
{
    al_backend_register(&g_opengl_backend);
}

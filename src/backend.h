#ifndef ALUMINIUM_BACKEND_H
#define ALUMINIUM_BACKEND_H

#include "aluminium_platform.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================
 * Backend interface
 *
 * A backend is a pluggable implementation of the Aluminium API on top of a
 * specific graphics/compute technology (Vulkan, OpenGL, software rasterizer,
 * axiomeOS DRM driver, ...). The core library never calls GPU-specific
 * code directly; everything goes through this vtable.
 * ======================================================================== */

/* Per-backend capabilities, returned by probe(). */
typedef struct AlBackendCaps {
    const char *name;                 /* "axiome", "software", "vulkan", ... */
    uint32_t priority;                /* higher = preferred when enumerating */
    AlPipelineStageFlags pipelineStages;
    AlAccessFlags accessTypes;
    AlTextureUsageFlags textureUsage;
    AlBufferUsageFlags bufferUsage;
    AlQueueFlags queueFlags;
    uint32_t maxComputeWorkGroupSize[3];
    uint32_t maxComputeWorkGroupInvocations;
    uint32_t maxTextureDimension1D;
    uint32_t maxTextureDimension2D;
    uint32_t maxTextureDimension3D;
    uint32_t maxFramebufferWidth;
    uint32_t maxFramebufferHeight;
    uint64_t maxMemoryAllocationSize;
    uint64_t minMemoryMapAlignment;
    uint32_t extensionCount;
    const char *const *extensions;    /* array of extension name strings */
} AlBackendCaps;

/* Opaque backend-specific device/queue/etc. handles. The core never
 * dereferences these; it passes them back to the backend vtable. */
typedef struct AlBackendDevice  *AlBackendDevice;
typedef struct AlBackendQueue   *AlBackendQueue;
typedef struct AlBackendCommandBuffer *AlBackendCommandBuffer;
typedef struct AlBackendBuffer  *AlBackendBuffer;
typedef struct AlBackendTexture *AlBackendTexture;
typedef struct AlBackendRenderPipeline *AlBackendRenderPipeline;
typedef struct AlBackendComputePipeline *AlBackendComputePipeline;
typedef struct AlBackendSampler *AlBackendSampler;
typedef struct AlBackendFence *AlBackendFence;
typedef struct AlBackendSemaphore *AlBackendSemaphore;
typedef struct AlBackendEvent *AlBackendEvent;
typedef struct AlBackendSwapchain *AlBackendSwapchain;
typedef struct AlBackendSurface *AlBackendSurface;
typedef struct AlBackendDeviceMemory *AlBackendDeviceMemory;

/* Backend vtable. All pointers may be NULL for unsupported operations;
 * the core returns AL_ERROR_NOT_SUPPORTED in that case. */
typedef struct AlBackendVtbl {
    /* --- instance / physical device --- */
    AlResult (*enumerate_physical_devices)(void *backend_data,
                                           AlPhysicalDevice *devices,
                                           uint32_t *count);
    void (*get_physical_device_properties)(void *backend_data,
                                           AlPhysicalDevice physicalDevice,
                                           AlPhysicalDeviceProperties *props);
    void (*get_physical_device_queue_family_properties)(void *backend_data,
        AlPhysicalDevice physicalDevice,
        AlQueueFamilyProperties *props,
        uint32_t *count);
    void (*get_physical_device_memory_properties)(void *backend_data,
        AlPhysicalDevice physicalDevice,
        AlPhysicalDeviceMemoryProperties *props);

    /* --- device --- */
    AlResult (*create_device)(void *backend_data,
                              AlPhysicalDevice physicalDevice,
                              const AlDeviceCreateInfo *createInfo,
                              AlBackendDevice *outDevice);
    void (*destroy_device)(void *backend_data, AlBackendDevice device);
    AlResult (*device_wait_idle)(void *backend_data, AlBackendDevice device);

    /* --- queues --- */
    AlResult (*get_device_queue)(void *backend_data,
                                 AlBackendDevice device,
                                 uint32_t queueFamilyIndex,
                                 uint32_t queueIndex,
                                 AlBackendQueue *outQueue);
    AlResult (*submit_queue)(void *backend_data,
                             AlBackendQueue queue,
                             uint32_t submitCount,
                             const AlQueueSubmit *submits,
                             AlBackendFence fence);
    AlResult (*queue_wait_idle)(void *backend_data, AlBackendQueue queue);

    /* --- command buffers --- */
    AlResult (*create_command_buffer)(void *backend_data,
                                      AlBackendDevice device,
                                      const AlCommandBufferCreateInfo *createInfo,
                                      AlBackendCommandBuffer *outCb);
    void (*destroy_command_buffer)(void *backend_data,
                                   AlBackendDevice device,
                                   AlBackendCommandBuffer cb);
    AlResult (*begin_command_buffer)(void *backend_data,
                                     AlBackendCommandBuffer cb,
                                     const AlCommandBufferBeginInfo *beginInfo);
    AlResult (*end_command_buffer)(void *backend_data,
                                   AlBackendCommandBuffer cb);
    AlResult (*reset_command_buffer)(void *backend_data,
                                     AlBackendCommandBuffer cb,
                                     AlCommandBufferResetFlags flags);

    /* --- command recording --- */
    void (*cmd_begin_render_pass)(void *backend_data,
                                  AlBackendCommandBuffer cb,
                                  const AlRenderPassBeginInfo *beginInfo,
                                  AlSubpassContents contents);
    void (*cmd_end_render_pass)(void *backend_data,
                                AlBackendCommandBuffer cb);
    void (*cmd_next_subpass)(void *backend_data,
                             AlBackendCommandBuffer cb,
                             AlSubpassContents contents);
    void (*cmd_bind_render_pipeline)(void *backend_data,
                                     AlBackendCommandBuffer cb,
                                     AlBackendRenderPipeline pipeline);
    void (*cmd_bind_compute_pipeline)(void *backend_data,
                                      AlBackendCommandBuffer cb,
                                      AlBackendComputePipeline pipeline);
    void (*cmd_bind_vertex_buffers)(void *backend_data,
                                    AlBackendCommandBuffer cb,
                                    uint32_t firstBinding,
                                    uint32_t bindingCount,
                                    const AlBackendBuffer *buffers,
                                    const AlDeviceSize *offsets);
    void (*cmd_bind_index_buffer)(void *backend_data,
                                  AlBackendCommandBuffer cb,
                                  AlBackendBuffer buffer,
                                  AlDeviceSize offset,
                                  AlIndexType indexType);
    void (*cmd_draw)(void *backend_data,
                     AlBackendCommandBuffer cb,
                     uint32_t vertexCount, uint32_t instanceCount,
                     uint32_t firstVertex, uint32_t firstInstance);
    void (*cmd_draw_indexed)(void *backend_data,
                             AlBackendCommandBuffer cb,
                             uint32_t indexCount, uint32_t instanceCount,
                             uint32_t firstIndex, int32_t vertexOffset,
                             uint32_t firstInstance);
    void (*cmd_dispatch)(void *backend_data,
                         AlBackendCommandBuffer cb,
                         uint32_t groupCountX, uint32_t groupCountY,
                         uint32_t groupCountZ);
    void (*cmd_set_viewport)(void *backend_data,
                             AlBackendCommandBuffer cb,
                             uint32_t firstViewport,
                             uint32_t viewportCount,
                             const AlViewport *viewports);
    void (*cmd_set_scissor)(void *backend_data,
                            AlBackendCommandBuffer cb,
                            uint32_t firstScissor,
                            uint32_t scissorCount,
                            const AlRect2D *scissors);
    void (*cmd_copy_buffer)(void *backend_data,
                            AlBackendCommandBuffer cb,
                            AlBackendBuffer src, AlBackendBuffer dst,
                            uint32_t regionCount,
                            const AlBufferCopy *regions);
    void (*cmd_fill_buffer)(void *backend_data,
                            AlBackendCommandBuffer cb,
                            AlBackendBuffer dst,
                            AlDeviceSize dstOffset, AlDeviceSize size,
                            uint32_t data);
    void (*cmd_clear_color_texture)(void *backend_data,
                                    AlBackendCommandBuffer cb,
                                    AlBackendTexture texture,
                                    AlImageLayout layout,
                                    const AlClearColorValue *color,
                                    uint32_t rangeCount,
                                    const AlImageSubresourceRange *ranges);
    void (*cmd_pipeline_barrier)(void *backend_data,
                                 AlBackendCommandBuffer cb,
                                 AlPipelineStageFlags srcStage,
                                 AlPipelineStageFlags dstStage,
                                 AlDependencyFlags depFlags,
                                 uint32_t memBarrierCount,
                                 const AlMemoryBarrier *memBarriers,
                                 uint32_t bufMemBarrierCount,
                                 const AlBufferMemoryBarrier *bufBarriers,
                                 uint32_t texMemBarrierCount,
                                 const AlTextureMemoryBarrier *texBarriers);

    /* --- resources --- */
    AlResult (*create_buffer)(void *backend_data,
                              AlBackendDevice device,
                              const AlBufferCreateInfo *createInfo,
                              AlBackendBuffer *outBuffer);
    void (*destroy_buffer)(void *backend_data,
                           AlBackendDevice device,
                           AlBackendBuffer buffer);
    AlResult (*create_texture)(void *backend_data,
                               AlBackendDevice device,
                               const AlTextureCreateInfo *createInfo,
                               AlBackendTexture *outTexture);
    void (*destroy_texture)(void *backend_data,
                            AlBackendDevice device,
                            AlBackendTexture texture);
    AlResult (*create_render_pipeline)(void *backend_data,
                                       AlBackendDevice device,
                                       const AlRenderPipelineCreateInfo *createInfo,
                                       AlBackendRenderPipeline *outPipeline);
    void (*destroy_render_pipeline)(void *backend_data,
                                    AlBackendDevice device,
                                    AlBackendRenderPipeline pipeline);
    AlResult (*create_compute_pipeline)(void *backend_data,
                                        AlBackendDevice device,
                                        const AlComputePipelineCreateInfo *createInfo,
                                        AlBackendComputePipeline *outPipeline);
    void (*destroy_compute_pipeline)(void *backend_data,
                                     AlBackendDevice device,
                                     AlBackendComputePipeline pipeline);
    AlResult (*create_sampler)(void *backend_data,
                               AlBackendDevice device,
                               const AlSamplerCreateInfo *createInfo,
                               AlBackendSampler *outSampler);
    void (*destroy_sampler)(void *backend_data,
                            AlBackendDevice device,
                            AlBackendSampler sampler);

    /* --- memory --- */
    AlResult (*allocate_memory)(void *backend_data,
                                AlBackendDevice device,
                                const AlMemoryAllocateInfo *allocInfo,
                                AlBackendDeviceMemory *outMem);
    void (*free_memory)(void *backend_data,
                        AlBackendDevice device,
                        AlBackendDeviceMemory mem);
    AlResult (*map_memory)(void *backend_data,
                           AlBackendDevice device,
                           AlBackendDeviceMemory mem,
                           AlDeviceSize offset, AlDeviceSize size,
                           AlFlags flags, void **ppData);
    void (*unmap_memory)(void *backend_data,
                         AlBackendDevice device,
                         AlBackendDeviceMemory mem);
    AlResult (*bind_buffer_memory)(void *backend_data,
                                   AlBackendDevice device,
                                   AlBackendBuffer buffer,
                                   AlBackendDeviceMemory mem,
                                   AlDeviceSize memOffset);
    AlResult (*bind_texture_memory)(void *backend_data,
                                    AlBackendDevice device,
                                    AlBackendTexture texture,
                                    AlBackendDeviceMemory mem,
                                    AlDeviceSize memOffset);

    /* --- synchronization --- */
    AlResult (*create_fence)(void *backend_data,
                             AlBackendDevice device,
                             const AlFenceCreateInfo *createInfo,
                             AlBackendFence *outFence);
    void (*destroy_fence)(void *backend_data,
                          AlBackendDevice device,
                          AlBackendFence fence);
    AlResult (*reset_fences)(void *backend_data,
                             AlBackendDevice device,
                             uint32_t count,
                             const AlBackendFence *fences);
    AlResult (*get_fence_status)(void *backend_data,
                                 AlBackendDevice device,
                                 AlBackendFence fence);
    AlResult (*wait_for_fences)(void *backend_data,
                                AlBackendDevice device,
                                uint32_t count,
                                const AlBackendFence *fences,
                                AlBool waitAll,
                                uint64_t timeoutNanoseconds);
    AlResult (*create_semaphore)(void *backend_data,
                                 AlBackendDevice device,
                                 const AlSemaphoreCreateInfo *createInfo,
                                 AlBackendSemaphore *outSem);
    void (*destroy_semaphore)(void *backend_data,
                              AlBackendDevice device,
                              AlBackendSemaphore sem);
    AlResult (*signal_semaphore)(void *backend_data,
                                 AlBackendDevice device,
                                 AlBackendSemaphore sem,
                                 uint64_t value);
    AlResult (*wait_semaphores)(void *backend_data,
                                AlBackendDevice device,
                                uint32_t count,
                                const AlBackendSemaphore *sems,
                                const uint64_t *values,
                                AlBool waitAll,
                                uint64_t timeoutNanoseconds);
    AlResult (*create_event)(void *backend_data,
                             AlBackendDevice device,
                             const AlEventCreateInfo *createInfo,
                             AlBackendEvent *outEvent);
    void (*destroy_event)(void *backend_data,
                          AlBackendDevice device,
                          AlBackendEvent event);
    AlResult (*get_event_status)(void *backend_data,
                                 AlBackendDevice device,
                                 AlBackendEvent event);
    AlResult (*set_event)(void *backend_data,
                          AlBackendDevice device,
                          AlBackendEvent event);
    AlResult (*reset_event)(void *backend_data,
                            AlBackendDevice device,
                            AlBackendEvent event);
    AlResult (*wait_events)(void *backend_data,
                            AlBackendDevice device,
                            uint32_t count,
                            const AlBackendEvent *events,
                            AlBool waitAll,
                            uint64_t timeoutNanoseconds);

    /* --- swapchain --- */
    AlResult (*create_swapchain)(void *backend_data,
                                 AlBackendDevice device,
                                 const AlSwapchainCreateInfo *createInfo,
                                 AlBackendSwapchain *outSwapchain);
    void (*destroy_swapchain)(void *backend_data,
                              AlBackendDevice device,
                              AlBackendSwapchain swapchain);
    AlResult (*acquire_next_image)(void *backend_data,
                                   AlBackendDevice device,
                                   AlBackendSwapchain swapchain,
                                   uint64_t timeoutNanoseconds,
                                   AlBackendSemaphore sem,
                                   AlBackendFence fence,
                                   uint32_t *pImageIndex);
    AlResult (*queue_present)(void *backend_data,
                              AlBackendQueue queue,
                              uint32_t swapchainCount,
                              const AlBackendSwapchain *swapchains,
                              const uint32_t *imageIndices,
                              uint32_t waitSemaphoreCount,
                              const AlBackendSemaphore *waitSems);

    /* --- extensions --- */
    AlProc (*get_device_proc_addr)(void *backend_data,
                                   AlBackendDevice device,
                                   const char *name);
} AlBackendVtbl;

/* Backend registration structure. Filled in by the backend's init function. */
typedef struct AlBackend {
    const char *name;
    uint32_t priority;
    void *(*create_backend_data)(void);     /* allocates backend global state */
    void (*destroy_backend_data)(void *data);
    const AlBackendVtbl *vtbl;
    void (*get_caps)(AlBackendCaps *caps);
} AlBackend;

/* Register a backend with the core. Called by backend init functions. */
void al_backend_register(const AlBackend *backend);

/* Look up a registered backend by name. Returns NULL if not found. */
const AlBackend *al_backend_find(const char *name);

/* Get the number of registered backends. */
uint32_t al_backend_count(void);

/* Get the backend at index i (for enumeration). */
const AlBackend *al_backend_get(uint32_t i);

/* Select the best backend (highest priority among probed). */
const AlBackend *al_backend_select_best(void);

/* ========================================================================
 * Internal object types and handle-cast helpers.
 * These are shared between core.c, sync.c, and ext.c.
 * ======================================================================== */

typedef struct AlInstanceObject {
    void *backend_data;
    const AlBackend *backend;
} AlInstanceObject;

typedef struct AlPhysicalDeviceObject {
    const AlBackend *backend;
    void *backend_token;
    AlPhysicalDeviceProperties props;
} AlPhysicalDeviceObject;

typedef struct AlDeviceObject {
    void *backend_data;
    const AlBackend *backend;
    const AlBackendVtbl *vtbl;
    void *backend_global;
    AlPhysicalDeviceObject *physicalDevice;
} AlDeviceObject;

typedef struct AlQueueObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlQueueObject;

typedef struct AlCommandBufferObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlCommandBufferObject;

typedef struct AlBufferObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlBufferObject;

typedef struct AlTextureObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlTextureObject;

typedef struct AlRenderPipelineObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlRenderPipelineObject;

typedef struct AlComputePipelineObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlComputePipelineObject;

typedef struct AlSamplerObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlSamplerObject;

typedef struct AlFenceObject {
    AlDeviceObject *device;
    void *backend_handle;
    int signaled;
} AlFenceObject;

typedef struct AlSemaphoreObject {
    AlDeviceObject *device;
    void *backend_handle;
    uint64_t value;
} AlSemaphoreObject;

typedef struct AlEventObject {
    AlDeviceObject *device;
    void *backend_handle;
    int set;
} AlEventObject;

typedef struct AlSwapchainObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlSwapchainObject;

typedef struct AlSurfaceObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlSurfaceObject;

typedef struct AlDeviceMemoryObject {
    AlDeviceObject *device;
    void *backend_handle;
} AlDeviceMemoryObject;

static inline AlInstanceObject *instance_of(AlInstance i) { return (AlInstanceObject *)i; }
static inline AlDeviceObject *device_of(AlDevice d) { return (AlDeviceObject *)d; }
static inline AlPhysicalDeviceObject *physdev_of(AlPhysicalDevice pd) { return (AlPhysicalDeviceObject *)pd; }
static inline AlQueueObject *queue_of(AlQueue q) { return (AlQueueObject *)q; }
static inline AlCommandBufferObject *cb_of(AlCommandBuffer cb) { return (AlCommandBufferObject *)cb; }
static inline AlBufferObject *buf_of(AlBuffer b) { return (AlBufferObject *)b; }
static inline AlTextureObject *tex_of(AlTexture t) { return (AlTextureObject *)t; }
static inline AlRenderPipelineObject *rp_of(AlRenderPipeline p) { return (AlRenderPipelineObject *)p; }
static inline AlComputePipelineObject *cp_of(AlComputePipeline p) { return (AlComputePipelineObject *)p; }
static inline AlSamplerObject *sampler_of(AlSampler s) { return (AlSamplerObject *)s; }
static inline AlFenceObject *fence_of(AlFence f) { return (AlFenceObject *)f; }
static inline AlSemaphoreObject *sem_of(AlSemaphore s) { return (AlSemaphoreObject *)s; }
static inline AlEventObject *event_of(AlEvent e) { return (AlEventObject *)e; }
static inline AlSwapchainObject *swap_of(AlSwapchain s) { return (AlSwapchainObject *)s; }
static inline AlSurfaceObject *surf_of(AlSurface s) { return (AlSurfaceObject *)s; }
static inline AlDeviceMemoryObject *mem_of(AlDeviceMemory m) { return (AlDeviceMemoryObject *)m; }

#ifdef __cplusplus
}
#endif

#endif /* ALUMINIUM_BACKEND_H */

/* core.c — instance/device lifecycle, handle management, and vtable dispatch.
 *
 * Every public Aluminium API entry point lives here. Each validates its
 * handle(s), then forwards the call to the owning backend's vtable. The
 * core never touches GPU-specific code.
 */

#include "backend.h"
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Instance                                                           */
/* ------------------------------------------------------------------ */

AlResult alCreateInstance(
    const AlInstanceCreateInfo *pCreateInfo,
    AlInstance *pInstance)
{
    if (!pInstance)
        return AL_ERROR_INVALID_VALUE;
    *pInstance = NULL;

    (void)pCreateInfo;
    const AlBackend *backend = al_backend_select_best();
    if (!backend)
        return AL_ERROR_INIT_FAILED;

    AlInstanceObject *inst = calloc(1, sizeof(*inst));
    if (!inst)
        return AL_ERROR_OUT_OF_MEMORY;

    void *backend_data = NULL;
    if (backend->create_backend_data) {
        backend_data = backend->create_backend_data();
        if (!backend_data) {
            free(inst);
            return AL_ERROR_INIT_FAILED;
        }
    }

    inst->backend_data = backend_data;
    inst->backend = backend;

    *pInstance = (AlInstance)inst;
    return AL_SUCCESS;
}

void alDestroyInstance(
    AlInstance instance,
    const void *pAllocator)
{
    (void)pAllocator;
    if (!instance)
        return;
    AlInstanceObject *inst = instance_of(instance);
    if (inst->backend && inst->backend->destroy_backend_data &&
        inst->backend_data)
    {
        inst->backend->destroy_backend_data(inst->backend_data);
    }
    free(inst);
}

/* ------------------------------------------------------------------ */
/* Physical devices                                                   */
/* ------------------------------------------------------------------ */

AlResult alEnumeratePhysicalDevices(
    AlInstance instance,
    uint32_t *pPhysicalDeviceCount,
    AlPhysicalDevice *pPhysicalDevices)
{
    if (!instance || !pPhysicalDeviceCount)
        return AL_ERROR_INVALID_VALUE;

    AlInstanceObject *inst = instance_of(instance);
    if (!inst->backend || !inst->backend->vtbl ||
        !inst->backend->vtbl->enumerate_physical_devices)
    {
        return AL_ERROR_NOT_SUPPORTED;
    }

    uint32_t count = 0;
    AlResult res = inst->backend->vtbl->enumerate_physical_devices(
        inst->backend_data, NULL, &count);
    if (res != AL_SUCCESS)
        return res;

    if (!pPhysicalDevices) {
        *pPhysicalDeviceCount = count;
        return AL_SUCCESS;
    }

    if (*pPhysicalDeviceCount < count)
        count = *pPhysicalDeviceCount;

    for (uint32_t i = 0; i < count; i++) {
        AlPhysicalDeviceObject *pdo = calloc(1, sizeof(*pdo));
        if (!pdo)
            return AL_ERROR_OUT_OF_MEMORY;
        pdo->backend = inst->backend;
        pdo->backend_token = (void *)(uintptr_t)(i + 1);
        pPhysicalDevices[i] = (AlPhysicalDevice)pdo;
    }

    *pPhysicalDeviceCount = count;
    return AL_SUCCESS;
}

void alGetPhysicalDeviceProperties(
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceProperties *pProperties)
{
    if (!physicalDevice || !pProperties)
        return;
    AlPhysicalDeviceObject *pdo = physdev_of(physicalDevice);
    if (pdo->backend && pdo->backend->vtbl &&
        pdo->backend->vtbl->get_physical_device_properties)
    {
        pdo->backend->vtbl->get_physical_device_properties(
            pdo->backend->create_backend_data ? pdo->backend->create_backend_data() : NULL,
            physicalDevice, pProperties);
    } else {
        memset(pProperties, 0, sizeof(*pProperties));
        __builtin_strcpy(pProperties->deviceName, "aluminium-software");
    }
}

void alGetPhysicalDeviceQueueFamilyProperties(
    AlPhysicalDevice physicalDevice,
    uint32_t *pQueueFamilyPropertyCount,
    AlQueueFamilyProperties *pQueueFamilyProperties)
{
    if (!physicalDevice || !pQueueFamilyPropertyCount)
        return;
    AlPhysicalDeviceObject *pdo = physdev_of(physicalDevice);
    if (pdo->backend && pdo->backend->vtbl &&
        pdo->backend->vtbl->get_physical_device_queue_family_properties)
    {
        pdo->backend->vtbl->get_physical_device_queue_family_properties(
            pdo->backend->create_backend_data ? pdo->backend->create_backend_data() : NULL,
            physicalDevice, pQueueFamilyProperties, pQueueFamilyPropertyCount);
    } else {
        *pQueueFamilyPropertyCount = 1;
        if (pQueueFamilyProperties) {
            memset(pQueueFamilyProperties, 0, sizeof(*pQueueFamilyProperties));
            pQueueFamilyProperties->queueFlags =
                AL_QUEUE_GRAPHICS_BIT | AL_QUEUE_COMPUTE_BIT |
                AL_QUEUE_TRANSFER_BIT;
            pQueueFamilyProperties->queueCount = 1;
        }
    }
}

void alGetPhysicalDeviceMemoryProperties(
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceMemoryProperties *pMemoryProperties)
{
    if (!physicalDevice || !pMemoryProperties)
        return;
    memset(pMemoryProperties, 0, sizeof(*pMemoryProperties));
    pMemoryProperties->memoryTypeCount = 1;
    pMemoryProperties->memoryTypes[0].propertyFlags =
        AL_MEMORY_PROPERTY_DEVICE_LOCAL_BIT |
        AL_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
        AL_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    pMemoryProperties->memoryTypes[0].heapIndex = 0;
    pMemoryProperties->memoryHeapCount = 1;
    pMemoryProperties->memoryHeaps[0].size = 256ull * 1024 * 1024;
    pMemoryProperties->memoryHeaps[0].propertyFlags = 0;
}

/* ------------------------------------------------------------------ */
/* Device                                                             */
/* ------------------------------------------------------------------ */

AlResult alCreateDevice(
    AlPhysicalDevice physicalDevice,
    const AlDeviceCreateInfo *pCreateInfo,
    AlDevice *pDevice)
{
    if (!pDevice)
        return AL_ERROR_INVALID_VALUE;
    *pDevice = NULL;

    if (!physicalDevice)
        return AL_ERROR_INVALID_HANDLE;

    AlPhysicalDeviceObject *pdo = physdev_of(physicalDevice);
    const AlBackend *backend = pdo->backend;
    if (!backend || !backend->vtbl || !backend->vtbl->create_device)
        return AL_ERROR_NOT_SUPPORTED;

    AlDeviceObject *dev = calloc(1, sizeof(*dev));
    if (!dev)
        return AL_ERROR_OUT_OF_MEMORY;

    void *backend_global = backend->create_backend_data
        ? backend->create_backend_data() : NULL;

    AlBackendDevice bdev = NULL;
    AlResult res = backend->vtbl->create_device(
        backend_global, physicalDevice, pCreateInfo, &bdev);
    if (res != AL_SUCCESS) {
        if (backend->destroy_backend_data && backend_global)
            backend->destroy_backend_data(backend_global);
        free(dev);
        return res;
    }

    dev->backend_data = bdev;
    dev->backend = backend;
    dev->vtbl = backend->vtbl;
    dev->backend_global = backend_global;
    dev->physicalDevice = pdo;

    *pDevice = (AlDevice)dev;
    return AL_SUCCESS;
}

void alDestroyDevice(
    AlDevice device,
    const void *pAllocator)
{
    (void)pAllocator;
    if (!device)
        return;
    AlDeviceObject *dev = device_of(device);
    if (dev->vtbl && dev->vtbl->destroy_device && dev->backend_data)
        dev->vtbl->destroy_device(dev->backend_global, dev->backend_data);
    if (dev->backend && dev->backend->destroy_backend_data &&
        dev->backend_global)
    {
        dev->backend->destroy_backend_data(dev->backend_global);
    }
    free(dev);
}

AlResult alDeviceWaitIdle(AlDevice device)
{
    if (!device)
        return AL_ERROR_INVALID_HANDLE;
    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->device_wait_idle)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->device_wait_idle(dev->backend_global, dev->backend_data);
}

/* ------------------------------------------------------------------ */
/* Queues                                                             */
/* ------------------------------------------------------------------ */

void alGetDeviceQueue(
    AlDevice device,
    uint32_t queueFamilyIndex,
    uint32_t queueIndex,
    AlQueue *pQueue)
{
    if (!device || !pQueue)
        return;
    *pQueue = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->get_device_queue)
        return;

    AlQueueObject *q = calloc(1, sizeof(*q));
    if (!q)
        return;

    AlBackendQueue bq = NULL;
    AlResult res = dev->vtbl->get_device_queue(
        dev->backend_global, dev->backend_data, queueFamilyIndex, queueIndex, &bq);
    if (res != AL_SUCCESS) {
        free(q);
        return;
    }

    q->device = dev;
    q->backend_handle = bq;
    *pQueue = (AlQueue)q;
}

AlResult alSubmitQueue(
    AlQueue queue,
    uint32_t submitCount,
    const AlQueueSubmit *pSubmits,
    AlFence fence)
{
    if (!queue)
        return AL_ERROR_INVALID_HANDLE;
    AlQueueObject *q = queue_of(queue);
    AlDeviceObject *dev = q->device;
    if (!dev->vtbl || !dev->vtbl->submit_queue)
        return AL_ERROR_NOT_SUPPORTED;

    AlBackendFence bfence = NULL;
    if (fence) {
        AlFenceObject *fo = fence_of(fence);
        bfence = fo->backend_handle;
    }

    return dev->vtbl->submit_queue(
        dev->backend_global, q->backend_handle, submitCount, pSubmits, bfence);
}

AlResult alQueueWaitIdle(AlQueue queue)
{
    if (!queue)
        return AL_ERROR_INVALID_HANDLE;
    AlQueueObject *q = queue_of(queue);
    AlDeviceObject *dev = q->device;
    if (!dev->vtbl || !dev->vtbl->queue_wait_idle)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->queue_wait_idle(dev->backend_global, q->backend_handle);
}

/* ------------------------------------------------------------------ */
/* Command buffers                                                    */
/* ------------------------------------------------------------------ */

AlResult alCreateCommandBuffer(
    AlDevice device,
    const AlCommandBufferCreateInfo *pCreateInfo,
    AlCommandBuffer *pCommandBuffer)
{
    if (!device || !pCommandBuffer)
        return AL_ERROR_INVALID_VALUE;
    *pCommandBuffer = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_command_buffer)
        return AL_ERROR_NOT_SUPPORTED;

    AlCommandBufferObject *cbo = calloc(1, sizeof(*cbo));
    if (!cbo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendCommandBuffer bcb = NULL;
    AlResult res = dev->vtbl->create_command_buffer(
        dev->backend_global, dev->backend_data, pCreateInfo, &bcb);
    if (res != AL_SUCCESS) {
        free(cbo);
        return res;
    }

    cbo->device = dev;
    cbo->backend_handle = bcb;
    *pCommandBuffer = (AlCommandBuffer)cbo;
    return AL_SUCCESS;
}

void alDestroyCommandBuffer(
    AlDevice device,
    AlCommandBuffer commandBuffer,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!commandBuffer)
        return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (dev->vtbl && dev->vtbl->destroy_command_buffer && cbo->backend_handle)
        dev->vtbl->destroy_command_buffer(
            dev->backend_global, dev->backend_data, cbo->backend_handle);
    free(cbo);
}

AlResult alBeginCommandBuffer(
    AlCommandBuffer commandBuffer,
    const AlCommandBufferBeginInfo *pBeginInfo)
{
    if (!commandBuffer)
        return AL_ERROR_INVALID_HANDLE;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->begin_command_buffer)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->begin_command_buffer(
        dev->backend_global, cbo->backend_handle, pBeginInfo);
}

AlResult alEndCommandBuffer(AlCommandBuffer commandBuffer)
{
    if (!commandBuffer)
        return AL_ERROR_INVALID_HANDLE;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->end_command_buffer)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->end_command_buffer(dev->backend_global, cbo->backend_handle);
}

AlResult alResetCommandBuffer(
    AlCommandBuffer commandBuffer,
    AlCommandBufferResetFlags flags)
{
    if (!commandBuffer)
        return AL_ERROR_INVALID_HANDLE;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->reset_command_buffer)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->reset_command_buffer(
        dev->backend_global, cbo->backend_handle, flags);
}

/* ------------------------------------------------------------------ */
/* Command recording — passthrough to backend                         */
/* ------------------------------------------------------------------ */

void alCmdBeginRenderPass(
    AlCommandBuffer commandBuffer,
    const AlRenderPassBeginInfo *pRenderPassBegin,
    AlSubpassContents contents)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_begin_render_pass) return;
    dev->vtbl->cmd_begin_render_pass(
        dev->backend_global, cbo->backend_handle, pRenderPassBegin, contents);
}

void alCmdEndRenderPass(AlCommandBuffer commandBuffer)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_end_render_pass) return;
    dev->vtbl->cmd_end_render_pass(dev->backend_global, cbo->backend_handle);
}

void alCmdNextSubpass(
    AlCommandBuffer commandBuffer,
    AlSubpassContents contents)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_next_subpass) return;
    dev->vtbl->cmd_next_subpass(dev->backend_global, cbo->backend_handle, contents);
}

void alCmdBindRenderPipeline(
    AlCommandBuffer commandBuffer,
    AlRenderPipeline pipeline)
{
    if (!commandBuffer || !pipeline) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    AlRenderPipelineObject *rpo = rp_of(pipeline);
    if (!dev->vtbl || !dev->vtbl->cmd_bind_render_pipeline) return;
    dev->vtbl->cmd_bind_render_pipeline(
        dev->backend_global, cbo->backend_handle, rpo->backend_handle);
}

void alCmdBindComputePipeline(
    AlCommandBuffer commandBuffer,
    AlComputePipeline pipeline)
{
    if (!commandBuffer || !pipeline) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    AlComputePipelineObject *cpo = cp_of(pipeline);
    if (!dev->vtbl || !dev->vtbl->cmd_bind_compute_pipeline) return;
    dev->vtbl->cmd_bind_compute_pipeline(
        dev->backend_global, cbo->backend_handle, cpo->backend_handle);
}

void alCmdBindVertexBuffers(
    AlCommandBuffer commandBuffer,
    uint32_t firstBinding,
    uint32_t bindingCount,
    const AlBuffer *pBuffers,
    const AlDeviceSize *pOffsets)
{
    if (!commandBuffer || !pBuffers) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_bind_vertex_buffers) return;

    static AlBackendBuffer backend_bufs[16];
    if (bindingCount > 16) bindingCount = 16;
    for (uint32_t i = 0; i < bindingCount; i++) {
        AlBufferObject *bo = buf_of(pBuffers[i]);
        backend_bufs[i] = bo ? bo->backend_handle : NULL;
    }
    dev->vtbl->cmd_bind_vertex_buffers(
        dev->backend_global, cbo->backend_handle, firstBinding, bindingCount,
        backend_bufs, pOffsets);
}

void alCmdBindIndexBuffer(
    AlCommandBuffer commandBuffer,
    AlBuffer buffer,
    AlDeviceSize offset,
    AlIndexType indexType)
{
    if (!commandBuffer || !buffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    AlBufferObject *bo = buf_of(buffer);
    if (!dev->vtbl || !dev->vtbl->cmd_bind_index_buffer) return;
    dev->vtbl->cmd_bind_index_buffer(
        dev->backend_global, cbo->backend_handle, bo->backend_handle, offset, indexType);
}

void alCmdDraw(
    AlCommandBuffer commandBuffer,
    uint32_t vertexCount,
    uint32_t instanceCount,
    uint32_t firstVertex,
    uint32_t firstInstance)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_draw) return;
    dev->vtbl->cmd_draw(
        dev->backend_global, cbo->backend_handle, vertexCount, instanceCount,
        firstVertex, firstInstance);
}

void alCmdDrawIndexed(
    AlCommandBuffer commandBuffer,
    uint32_t indexCount,
    uint32_t instanceCount,
    uint32_t firstIndex,
    int32_t vertexOffset,
    uint32_t firstInstance)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_draw_indexed) return;
    dev->vtbl->cmd_draw_indexed(
        dev->backend_global, cbo->backend_handle, indexCount, instanceCount,
        firstIndex, vertexOffset, firstInstance);
}

void alCmdDispatch(
    AlCommandBuffer commandBuffer,
    uint32_t groupCountX,
    uint32_t groupCountY,
    uint32_t groupCountZ)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_dispatch) return;
    dev->vtbl->cmd_dispatch(
        dev->backend_global, cbo->backend_handle,
        groupCountX, groupCountY, groupCountZ);
}

void alCmdSetViewport(
    AlCommandBuffer commandBuffer,
    uint32_t firstViewport,
    uint32_t viewportCount,
    const AlViewport *pViewports)
{
    if (!commandBuffer || !pViewports) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_set_viewport) return;
    dev->vtbl->cmd_set_viewport(
        dev->backend_global, cbo->backend_handle, firstViewport,
        viewportCount, pViewports);
}

void alCmdSetScissor(
    AlCommandBuffer commandBuffer,
    uint32_t firstScissor,
    uint32_t scissorCount,
    const AlRect2D *pScissors)
{
    if (!commandBuffer || !pScissors) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_set_scissor) return;
    dev->vtbl->cmd_set_scissor(
        dev->backend_global, cbo->backend_handle, firstScissor,
        scissorCount, pScissors);
}

void alCmdCopyBuffer(
    AlCommandBuffer commandBuffer,
    AlBuffer srcBuffer,
    AlBuffer dstBuffer,
    uint32_t regionCount,
    const AlBufferCopy *pRegions)
{
    if (!commandBuffer || !srcBuffer || !dstBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    AlBufferObject *sbo = buf_of(srcBuffer);
    AlBufferObject *dbo = buf_of(dstBuffer);
    if (!dev->vtbl || !dev->vtbl->cmd_copy_buffer) return;
    dev->vtbl->cmd_copy_buffer(
        dev->backend_global, cbo->backend_handle,
        sbo->backend_handle, dbo->backend_handle, regionCount, pRegions);
}

void alCmdFillBuffer(
    AlCommandBuffer commandBuffer,
    AlBuffer dstBuffer,
    AlDeviceSize dstOffset,
    AlDeviceSize size,
    uint32_t data)
{
    if (!commandBuffer || !dstBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    AlBufferObject *dbo = buf_of(dstBuffer);
    if (!dev->vtbl || !dev->vtbl->cmd_fill_buffer) return;
    dev->vtbl->cmd_fill_buffer(
        dev->backend_global, cbo->backend_handle, dbo->backend_handle,
        dstOffset, size, data);
}

void alCmdClearColorTexture(
    AlCommandBuffer commandBuffer,
    AlTexture texture,
    AlImageLayout imageLayout,
    const AlClearColorValue *pColor,
    uint32_t rangeCount,
    const AlImageSubresourceRange *pRanges)
{
    if (!commandBuffer || !texture || !pColor) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    AlTextureObject *to = tex_of(texture);
    if (!dev->vtbl || !dev->vtbl->cmd_clear_color_texture) return;
    dev->vtbl->cmd_clear_color_texture(
        dev->backend_global, cbo->backend_handle, to->backend_handle,
        imageLayout, pColor, rangeCount, pRanges);
}

void alCmdPipelineBarrier(
    AlCommandBuffer commandBuffer,
    AlPipelineStageFlags srcStageMask,
    AlPipelineStageFlags dstStageMask,
    AlDependencyFlags dependencyFlags,
    uint32_t memoryBarrierCount,
    const AlMemoryBarrier *pMemoryBarriers,
    uint32_t bufferMemoryBarrierCount,
    const AlBufferMemoryBarrier *pBufferMemoryBarriers,
    uint32_t textureMemoryBarrierCount,
    const AlTextureMemoryBarrier *pTextureMemoryBarriers)
{
    if (!commandBuffer) return;
    AlCommandBufferObject *cbo = cb_of(commandBuffer);
    AlDeviceObject *dev = cbo->device;
    if (!dev->vtbl || !dev->vtbl->cmd_pipeline_barrier) return;
    dev->vtbl->cmd_pipeline_barrier(
        dev->backend_global, cbo->backend_handle, srcStageMask, dstStageMask,
        dependencyFlags, memoryBarrierCount, pMemoryBarriers,
        bufferMemoryBarrierCount, pBufferMemoryBarriers,
        textureMemoryBarrierCount, pTextureMemoryBarriers);
}

/* ------------------------------------------------------------------ */
/* Resources                                                          */
/* ------------------------------------------------------------------ */

AlResult alCreateBuffer(
    AlDevice device,
    const AlBufferCreateInfo *pCreateInfo,
    AlBuffer *pBuffer)
{
    if (!device || !pBuffer)
        return AL_ERROR_INVALID_VALUE;
    *pBuffer = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_buffer)
        return AL_ERROR_NOT_SUPPORTED;

    AlBufferObject *bo = calloc(1, sizeof(*bo));
    if (!bo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendBuffer bbuf = NULL;
    AlResult res = dev->vtbl->create_buffer(
        dev->backend_global, dev->backend_data, pCreateInfo, &bbuf);
    if (res != AL_SUCCESS) {
        free(bo);
        return res;
    }

    bo->device = dev;
    bo->backend_handle = bbuf;
    *pBuffer = (AlBuffer)bo;
    return AL_SUCCESS;
}

void alDestroyBuffer(
    AlDevice device,
    AlBuffer buffer,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!buffer)
        return;
    AlBufferObject *bo = buf_of(buffer);
    AlDeviceObject *dev = bo->device;
    if (dev->vtbl && dev->vtbl->destroy_buffer && bo->backend_handle)
        dev->vtbl->destroy_buffer(dev->backend_global, dev->backend_data, bo->backend_handle);
    free(bo);
}

AlResult alCreateTexture(
    AlDevice device,
    const AlTextureCreateInfo *pCreateInfo,
    AlTexture *pTexture)
{
    if (!device || !pTexture)
        return AL_ERROR_INVALID_VALUE;
    *pTexture = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_texture)
        return AL_ERROR_NOT_SUPPORTED;

    AlTextureObject *to = calloc(1, sizeof(*to));
    if (!to)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendTexture btex = NULL;
    AlResult res = dev->vtbl->create_texture(
        dev->backend_global, dev->backend_data, pCreateInfo, &btex);
    if (res != AL_SUCCESS) {
        free(to);
        return res;
    }

    to->device = dev;
    to->backend_handle = btex;
    *pTexture = (AlTexture)to;
    return AL_SUCCESS;
}

void alDestroyTexture(
    AlDevice device,
    AlTexture texture,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!texture)
        return;
    AlTextureObject *to = tex_of(texture);
    AlDeviceObject *dev = to->device;
    if (dev->vtbl && dev->vtbl->destroy_texture && to->backend_handle)
        dev->vtbl->destroy_texture(dev->backend_global, dev->backend_data, to->backend_handle);
    free(to);
}

AlResult alCreateRenderPipeline(
    AlDevice device,
    const AlRenderPipelineCreateInfo *pCreateInfo,
    AlRenderPipeline *pPipeline)
{
    if (!device || !pPipeline)
        return AL_ERROR_INVALID_VALUE;
    *pPipeline = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_render_pipeline)
        return AL_ERROR_NOT_SUPPORTED;

    AlRenderPipelineObject *rpo = calloc(1, sizeof(*rpo));
    if (!rpo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendRenderPipeline bp = NULL;
    AlResult res = dev->vtbl->create_render_pipeline(
        dev->backend_global, dev->backend_data, pCreateInfo, &bp);
    if (res != AL_SUCCESS) {
        free(rpo);
        return res;
    }

    rpo->device = dev;
    rpo->backend_handle = bp;
    *pPipeline = (AlRenderPipeline)rpo;
    return AL_SUCCESS;
}

void alDestroyRenderPipeline(
    AlDevice device,
    AlRenderPipeline pipeline,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!pipeline)
        return;
    AlRenderPipelineObject *rpo = rp_of(pipeline);
    AlDeviceObject *dev = rpo->device;
    if (dev->vtbl && dev->vtbl->destroy_render_pipeline && rpo->backend_handle)
        dev->vtbl->destroy_render_pipeline(dev->backend_global, dev->backend_data, rpo->backend_handle);
    free(rpo);
}

AlResult alCreateComputePipeline(
    AlDevice device,
    const AlComputePipelineCreateInfo *pCreateInfo,
    AlComputePipeline *pPipeline)
{
    if (!device || !pPipeline)
        return AL_ERROR_INVALID_VALUE;
    *pPipeline = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_compute_pipeline)
        return AL_ERROR_NOT_SUPPORTED;

    AlComputePipelineObject *cpo = calloc(1, sizeof(*cpo));
    if (!cpo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendComputePipeline bp = NULL;
    AlResult res = dev->vtbl->create_compute_pipeline(
        dev->backend_global, dev->backend_data, pCreateInfo, &bp);
    if (res != AL_SUCCESS) {
        free(cpo);
        return res;
    }

    cpo->device = dev;
    cpo->backend_handle = bp;
    *pPipeline = (AlComputePipeline)cpo;
    return AL_SUCCESS;
}

void alDestroyComputePipeline(
    AlDevice device,
    AlComputePipeline pipeline,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!pipeline)
        return;
    AlComputePipelineObject *cpo = cp_of(pipeline);
    AlDeviceObject *dev = cpo->device;
    if (dev->vtbl && dev->vtbl->destroy_compute_pipeline && cpo->backend_handle)
        dev->vtbl->destroy_compute_pipeline(dev->backend_global, dev->backend_data, cpo->backend_handle);
    free(cpo);
}

AlResult alCreateSampler(
    AlDevice device,
    const AlSamplerCreateInfo *pCreateInfo,
    AlSampler *pSampler)
{
    if (!device || !pSampler)
        return AL_ERROR_INVALID_VALUE;
    *pSampler = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_sampler)
        return AL_ERROR_NOT_SUPPORTED;

    AlSamplerObject *so = calloc(1, sizeof(*so));
    if (!so)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendSampler bs = NULL;
    AlResult res = dev->vtbl->create_sampler(
        dev->backend_global, dev->backend_data, pCreateInfo, &bs);
    if (res != AL_SUCCESS) {
        free(so);
        return res;
    }

    so->device = dev;
    so->backend_handle = bs;
    *pSampler = (AlSampler)so;
    return AL_SUCCESS;
}

void alDestroySampler(
    AlDevice device,
    AlSampler sampler,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!sampler)
        return;
    AlSamplerObject *so = sampler_of(sampler);
    AlDeviceObject *dev = so->device;
    if (dev->vtbl && dev->vtbl->destroy_sampler && so->backend_handle)
        dev->vtbl->destroy_sampler(dev->backend_global, dev->backend_data, so->backend_handle);
    free(so);
}

/* ------------------------------------------------------------------ */
/* Memory                                                             */
/* ------------------------------------------------------------------ */

AlResult alAllocateMemory(
    AlDevice device,
    const AlMemoryAllocateInfo *pAllocateInfo,
    AlDeviceMemory *pMemory)
{
    if (!device || !pMemory)
        return AL_ERROR_INVALID_VALUE;
    *pMemory = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->allocate_memory)
        return AL_ERROR_NOT_SUPPORTED;

    AlDeviceMemoryObject *mo = calloc(1, sizeof(*mo));
    if (!mo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendDeviceMemory bmem = NULL;
    AlResult res = dev->vtbl->allocate_memory(
        dev->backend_global, dev->backend_data, pAllocateInfo, &bmem);
    if (res != AL_SUCCESS) {
        free(mo);
        return res;
    }

    mo->device = dev;
    mo->backend_handle = bmem;
    *pMemory = (AlDeviceMemory)mo;
    return AL_SUCCESS;
}

void alFreeMemory(
    AlDevice device,
    AlDeviceMemory memory,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!memory)
        return;
    AlDeviceMemoryObject *mo = mem_of(memory);
    AlDeviceObject *dev = mo->device;
    if (dev->vtbl && dev->vtbl->free_memory && mo->backend_handle)
        dev->vtbl->free_memory(dev->backend_global, dev->backend_data, mo->backend_handle);
    free(mo);
}

AlResult alMapMemory(
    AlDevice device,
    AlDeviceMemory memory,
    AlDeviceSize offset,
    AlDeviceSize size,
    AlFlags flags,
    void **ppData)
{
    if (!device || !memory || !ppData)
        return AL_ERROR_INVALID_VALUE;
    *ppData = NULL;

    AlDeviceObject *dev = device_of(device);
    AlDeviceMemoryObject *mo = mem_of(memory);
    if (!dev->vtbl || !dev->vtbl->map_memory)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->map_memory(
        dev->backend_global, dev->backend_data, mo->backend_handle,
        offset, size, flags, ppData);
}

void alUnmapMemory(
    AlDevice device,
    AlDeviceMemory memory)
{
    if (!device || !memory)
        return;
    AlDeviceObject *dev = device_of(device);
    AlDeviceMemoryObject *mo = mem_of(memory);
    if (!dev->vtbl || !dev->vtbl->unmap_memory)
        return;
    dev->vtbl->unmap_memory(dev->backend_global, dev->backend_data, mo->backend_handle);
}

AlResult alBindBufferMemory(
    AlDevice device,
    AlBuffer buffer,
    AlDeviceMemory memory,
    AlDeviceSize memoryOffset)
{
    if (!device || !buffer || !memory)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlBufferObject *bo = buf_of(buffer);
    AlDeviceMemoryObject *mo = mem_of(memory);
    if (!dev->vtbl || !dev->vtbl->bind_buffer_memory)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->bind_buffer_memory(
        dev->backend_global, dev->backend_data, bo->backend_handle,
        mo->backend_handle, memoryOffset);
}

AlResult alBindTextureMemory(
    AlDevice device,
    AlTexture texture,
    AlDeviceMemory memory,
    AlDeviceSize memoryOffset)
{
    if (!device || !texture || !memory)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlTextureObject *to = tex_of(texture);
    AlDeviceMemoryObject *mo = mem_of(memory);
    if (!dev->vtbl || !dev->vtbl->bind_texture_memory)
        return AL_ERROR_NOT_SUPPORTED;
    return dev->vtbl->bind_texture_memory(
        dev->backend_global, dev->backend_data, to->backend_handle,
        mo->backend_handle, memoryOffset);
}

/* ------------------------------------------------------------------ */
/* Result string                                                      */
/* ------------------------------------------------------------------ */

const char *alResultToString(AlResult result)
{
    switch (result) {
        case AL_SUCCESS: return "AL_SUCCESS";
        case AL_ERROR_NOT_READY: return "AL_ERROR_NOT_READY";
        case AL_ERROR_TIMEOUT: return "AL_ERROR_TIMEOUT";
        case AL_ERROR_OUT_OF_MEMORY: return "AL_ERROR_OUT_OF_MEMORY";
        case AL_ERROR_NOT_SUPPORTED: return "AL_ERROR_NOT_SUPPORTED";
        case AL_ERROR_INVALID_HANDLE: return "AL_ERROR_INVALID_HANDLE";
        case AL_ERROR_INVALID_VALUE: return "AL_ERROR_INVALID_VALUE";
        case AL_ERROR_INIT_FAILED: return "AL_ERROR_INIT_FAILED";
        case AL_ERROR_DEVICE_LOST: return "AL_ERROR_DEVICE_LOST";
        case AL_ERROR_MAP_FAILED: return "AL_ERROR_MAP_FAILED";
        default: return "AL_UNKNOWN_ERROR";
    }
}

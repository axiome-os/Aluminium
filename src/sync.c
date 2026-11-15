/* sync.c — explicit synchronization primitives.
 *
 * Fences, semaphores, and events are owned entirely by the application.
 * The core tracks signaling state; the backend does the actual wait/signal
 * on the underlying graphics API or kernel object.
 */

#include "backend.h"
#include <stdlib.h>

AlResult alCreateFence(
    AlDevice device,
    const AlFenceCreateInfo *pCreateInfo,
    AlFence *pFence)
{
    if (!device || !pFence)
        return AL_ERROR_INVALID_VALUE;
    *pFence = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_fence)
        return AL_ERROR_NOT_SUPPORTED;

    AlFenceObject *fo = calloc(1, sizeof(*fo));
    if (!fo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendFence bf = NULL;
    AlResult res = dev->vtbl->create_fence(
        dev->backend_global, dev->backend_data, pCreateInfo, &bf);
    if (res != AL_SUCCESS) {
        free(fo);
        return res;
    }

    fo->device = dev;
    fo->backend_handle = bf;
    fo->signaled = (pCreateInfo && (pCreateInfo->flags & 0x1)) ? 1 : 0;
    *pFence = (AlFence)fo;
    return AL_SUCCESS;
}

void alDestroyFence(
    AlDevice device,
    AlFence fence,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!fence)
        return;
    AlFenceObject *fo = fence_of(fence);
    AlDeviceObject *dev = fo->device;
    if (dev->vtbl && dev->vtbl->destroy_fence && fo->backend_handle)
        dev->vtbl->destroy_fence(dev->backend_global, dev->backend_data, fo->backend_handle);
    free(fo);
}

AlResult alResetFences(
    AlDevice device,
    uint32_t fenceCount,
    const AlFence *pFences)
{
    if (!device || !pFences)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->reset_fences)
        return AL_ERROR_NOT_SUPPORTED;

    /* Collect backend handles. */
    static AlBackendFence backend_fences[64];
    if (fenceCount > 64) fenceCount = 64;
    for (uint32_t i = 0; i < fenceCount; i++) {
        AlFenceObject *fo = fence_of(pFences[i]);
        backend_fences[i] = fo ? fo->backend_handle : NULL;
        fo->signaled = 0;
    }
    return dev->vtbl->reset_fences(
        dev->backend_global, dev->backend_data, fenceCount, backend_fences);
}

AlResult alGetFenceStatus(AlDevice device, AlFence fence)
{
    if (!device || !fence)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlFenceObject *fo = fence_of(fence);
    if (!dev->vtbl || !dev->vtbl->get_fence_status)
        return fo->signaled ? AL_SUCCESS : AL_ERROR_NOT_READY;
    AlResult res = dev->vtbl->get_fence_status(
        dev->backend_global, dev->backend_data, fo->backend_handle);
    if (res == AL_SUCCESS)
        fo->signaled = 1;
    return res;
}

AlResult alWaitForFences(
    AlDevice device,
    uint32_t fenceCount,
    const AlFence *pFences,
    AlBool waitAll,
    uint64_t timeoutNanoseconds)
{
    if (!device || !pFences)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->wait_for_fences)
        return AL_ERROR_NOT_SUPPORTED;

    static AlBackendFence backend_fences[64];
    if (fenceCount > 64) fenceCount = 64;
    for (uint32_t i = 0; i < fenceCount; i++) {
        AlFenceObject *fo = fence_of(pFences[i]);
        backend_fences[i] = fo ? fo->backend_handle : NULL;
    }

    AlResult res = dev->vtbl->wait_for_fences(
        dev->backend_global, dev->backend_data, fenceCount, backend_fences,
        waitAll, timeoutNanoseconds);
    if (res == AL_SUCCESS) {
        for (uint32_t i = 0; i < fenceCount; i++) {
            AlFenceObject *fo = fence_of(pFences[i]);
            fo->signaled = 1;
        }
    }
    return res;
}

/* ------------------------------------------------------------------ */
/* Semaphores                                                         */
/* ------------------------------------------------------------------ */

AlResult alCreateSemaphore(
    AlDevice device,
    const AlSemaphoreCreateInfo *pCreateInfo,
    AlSemaphore *pSemaphore)
{
    if (!device || !pSemaphore)
        return AL_ERROR_INVALID_VALUE;
    *pSemaphore = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_semaphore)
        return AL_ERROR_NOT_SUPPORTED;

    AlSemaphoreObject *so = calloc(1, sizeof(*so));
    if (!so)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendSemaphore bs = NULL;
    AlResult res = dev->vtbl->create_semaphore(
        dev->backend_global, dev->backend_data, pCreateInfo, &bs);
    if (res != AL_SUCCESS) {
        free(so);
        return res;
    }

    so->device = dev;
    so->backend_handle = bs;
    so->value = (pCreateInfo && (pCreateInfo->flags & 0x1)) ? 1 : 0;
    *pSemaphore = (AlSemaphore)so;
    return AL_SUCCESS;
}

void alDestroySemaphore(
    AlDevice device,
    AlSemaphore semaphore,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!semaphore)
        return;
    AlSemaphoreObject *so = sem_of(semaphore);
    AlDeviceObject *dev = so->device;
    if (dev->vtbl && dev->vtbl->destroy_semaphore && so->backend_handle)
        dev->vtbl->destroy_semaphore(dev->backend_global, dev->backend_data, so->backend_handle);
    free(so);
}

AlResult alSignalSemaphore(
    AlDevice device,
    AlSemaphore semaphore,
    uint64_t value)
{
    if (!device || !semaphore)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlSemaphoreObject *so = sem_of(semaphore);
    if (!dev->vtbl || !dev->vtbl->signal_semaphore)
        return AL_ERROR_NOT_SUPPORTED;
    AlResult res = dev->vtbl->signal_semaphore(
        dev->backend_global, dev->backend_data, so->backend_handle, value);
    if (res == AL_SUCCESS)
        so->value = value;
    return res;
}

AlResult alWaitSemaphores(
    AlDevice device,
    uint32_t semaphoreCount,
    const AlSemaphore *pSemaphores,
    const uint64_t *pValues,
    AlBool waitAll,
    uint64_t timeoutNanoseconds)
{
    if (!device || !pSemaphores || !pValues)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->wait_semaphores)
        return AL_ERROR_NOT_SUPPORTED;

    static AlBackendSemaphore backend_sems[64];
    if (semaphoreCount > 64) semaphoreCount = 64;
    for (uint32_t i = 0; i < semaphoreCount; i++) {
        AlSemaphoreObject *so = sem_of(pSemaphores[i]);
        backend_sems[i] = so ? so->backend_handle : NULL;
    }

    return dev->vtbl->wait_semaphores(
        dev->backend_global, dev->backend_data, semaphoreCount, backend_sems,
        pValues, waitAll, timeoutNanoseconds);
}

/* ------------------------------------------------------------------ */
/* Events                                                             */
/* ------------------------------------------------------------------ */

AlResult alCreateEvent(
    AlDevice device,
    const AlEventCreateInfo *pCreateInfo,
    AlEvent *pEvent)
{
    if (!device || !pEvent)
        return AL_ERROR_INVALID_VALUE;
    *pEvent = NULL;

    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->create_event)
        return AL_ERROR_NOT_SUPPORTED;

    AlEventObject *eo = calloc(1, sizeof(*eo));
    if (!eo)
        return AL_ERROR_OUT_OF_MEMORY;

    AlBackendEvent be = NULL;
    AlResult res = dev->vtbl->create_event(
        dev->backend_global, dev->backend_data, pCreateInfo, &be);
    if (res != AL_SUCCESS) {
        free(eo);
        return res;
    }

    eo->device = dev;
    eo->backend_handle = be;
    eo->set = (pCreateInfo && (pCreateInfo->flags & 0x1)) ? 1 : 0;
    *pEvent = (AlEvent)eo;
    return AL_SUCCESS;
}

void alDestroyEvent(
    AlDevice device,
    AlEvent event,
    const void *pAllocator)
{
    (void)device; (void)pAllocator;
    if (!event)
        return;
    AlEventObject *eo = event_of(event);
    AlDeviceObject *dev = eo->device;
    if (dev->vtbl && dev->vtbl->destroy_event && eo->backend_handle)
        dev->vtbl->destroy_event(dev->backend_global, dev->backend_data, eo->backend_handle);
    free(eo);
}

AlResult alGetEventStatus(AlDevice device, AlEvent event)
{
    if (!device || !event)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlEventObject *eo = event_of(event);
    if (!dev->vtbl || !dev->vtbl->get_event_status)
        return eo->set ? AL_SUCCESS : AL_ERROR_NOT_READY;
    return dev->vtbl->get_event_status(
        dev->backend_global, dev->backend_data, eo->backend_handle);
}

AlResult alSetEvent(AlDevice device, AlEvent event)
{
    if (!device || !event)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlEventObject *eo = event_of(event);
    if (!dev->vtbl || !dev->vtbl->set_event)
        return AL_ERROR_NOT_SUPPORTED;
    AlResult res = dev->vtbl->set_event(
        dev->backend_global, dev->backend_data, eo->backend_handle);
    if (res == AL_SUCCESS)
        eo->set = 1;
    return res;
}

AlResult alResetEvent(AlDevice device, AlEvent event)
{
    if (!device || !event)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    AlEventObject *eo = event_of(event);
    if (!dev->vtbl || !dev->vtbl->reset_event)
        return AL_ERROR_NOT_SUPPORTED;
    AlResult res = dev->vtbl->reset_event(
        dev->backend_global, dev->backend_data, eo->backend_handle);
    if (res == AL_SUCCESS)
        eo->set = 0;
    return res;
}

AlResult alWaitEvents(
    AlDevice device,
    uint32_t eventCount,
    const AlEvent *pEvents,
    AlBool waitAll,
    uint64_t timeoutNanoseconds)
{
    if (!device || !pEvents)
        return AL_ERROR_INVALID_VALUE;
    AlDeviceObject *dev = device_of(device);
    if (!dev->vtbl || !dev->vtbl->wait_events)
        return AL_ERROR_NOT_SUPPORTED;

    static AlBackendEvent backend_events[64];
    if (eventCount > 64) eventCount = 64;
    for (uint32_t i = 0; i < eventCount; i++) {
        AlEventObject *eo = event_of(pEvents[i]);
        backend_events[i] = eo ? eo->backend_handle : NULL;
    }

    return dev->vtbl->wait_events(
        dev->backend_global, dev->backend_data, eventCount, backend_events,
        waitAll, timeoutNanoseconds);
}

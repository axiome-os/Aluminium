/* smoke_test.c — Aluminium smoke test.
 *
 * Verifies that the core library loads, enumerates backends, creates an
 * instance and device, allocates a command buffer, and submits it — all
 * without any GPU-specific code paths exercised.
 */

#include <aluminium/aluminium.h>
#include <aluminium/aluminium_platform.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    AlResult res;
    AlInstance instance = NULL;
    AlPhysicalDevice physdevs[8];
    AlPhysicalDevice physdev = NULL;
    AlDevice device = NULL;
    AlQueue queue = NULL;
    AlCommandBuffer cb = NULL;
    AlFence fence = NULL;

    /* 1. Create instance (auto-selects best backend). */
    res = alCreateInstance(NULL, &instance);
    if (res != AL_SUCCESS) {
        printf("FAIL: alCreateInstance -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alCreateInstance\n");

    /* 2. Enumerate physical devices. */
    uint32_t count = 0;
    res = alEnumeratePhysicalDevices(instance, &count, NULL);
    if (res != AL_SUCCESS) {
        printf("FAIL: alEnumeratePhysicalDevices (count) -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alEnumeratePhysicalDevices count=%u\n", count);

    res = alEnumeratePhysicalDevices(instance, &count, physdevs);
    if (res != AL_SUCCESS) {
        printf("FAIL: alEnumeratePhysicalDevices (list) -> %s\n", alResultToString(res));
        return 1;
    }
    if (count == 0) {
        printf("FAIL: no physical devices found\n");
        return 1;
    }
    physdev = physdevs[0];
    printf("PASS: alEnumeratePhysicalDevices found %u device(s)\n", count);

    /* 3. Query properties. */
    AlPhysicalDeviceProperties props;
    alGetPhysicalDeviceProperties(physdev, &props);
    printf("  device: %s (api %u.%u.%u)\n",
           props.deviceName,
           (props.apiVersion >> 22) & 0x3FF,
           (props.apiVersion >> 12) & 0x3FF,
           props.apiVersion & 0xFFF);

    /* 4. Create device. */
    res = alCreateDevice(physdev, NULL, &device);
    if (res != AL_SUCCESS) {
        printf("FAIL: alCreateDevice -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alCreateDevice\n");

    /* 5. Get queue. */
    alGetDeviceQueue(device, 0, 0, &queue);
    if (!queue) {
        printf("FAIL: alGetDeviceQueue returned NULL\n");
        return 1;
    }
    printf("PASS: alGetDeviceQueue\n");

    /* 6. Create command buffer. */
    res = alCreateCommandBuffer(device, NULL, &cb);
    if (res != AL_SUCCESS) {
        printf("FAIL: alCreateCommandBuffer -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alCreateCommandBuffer\n");

    /* 7. Record + end. */
    res = alBeginCommandBuffer(cb, NULL);
    if (res != AL_SUCCESS) {
        printf("FAIL: alBeginCommandBuffer -> %s\n", alResultToString(res));
        return 1;
    }
    alCmdSetViewport(cb, 0, 1, &(AlViewport){0, 0, 640, 480, 0.0f, 1.0f});
    alCmdSetScissor(cb, 0, 1, &(AlRect2D){{0, 0}, {640, 480}});
    alCmdDraw(cb, 3, 1, 0, 0);
    res = alEndCommandBuffer(cb);
    if (res != AL_SUCCESS) {
        printf("FAIL: alEndCommandBuffer -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: command buffer recorded and ended\n");

    /* 8. Create fence and submit. */
    res = alCreateFence(device, NULL, &fence);
    if (res != AL_SUCCESS) {
        printf("FAIL: alCreateFence -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alCreateFence\n");

    AlQueueSubmit submit = {
        .sType = AL_STRUCTURE_TYPE_QUEUE_SUBMIT_INFO,
        .pNext = NULL,
        .commandBufferCount = 1,
        .pCommandBuffers = &cb,
    };
    res = alSubmitQueue(queue, 1, &submit, fence);
    if (res != AL_SUCCESS) {
        printf("FAIL: alSubmitQueue -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alSubmitQueue\n");

    /* 9. Wait for fence. */
    res = alWaitForFences(device, 1, &fence, AL_TRUE, 0);
    if (res != AL_SUCCESS) {
        printf("FAIL: alWaitForFences -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alWaitForFences\n");

    /* 10. Query extensions. */
    uint32_t ext_count = 0;
    res = alEnumerateDeviceExtensionProperties(physdev, NULL, &ext_count, NULL);
    if (res != AL_SUCCESS) {
        printf("FAIL: alEnumerateDeviceExtensionProperties (count) -> %s\n", alResultToString(res));
        return 1;
    }
    printf("PASS: alEnumerateDeviceExtensionProperties count=%u\n", ext_count);

    /* 11. Cleanup. */
    alDestroyFence(device, fence, NULL);
    alDestroyCommandBuffer(device, cb, NULL);
    alDestroyDevice(device, NULL);
    alDestroyInstance(instance, NULL);

    printf("All smoke tests passed.\n");
    return 0;
}

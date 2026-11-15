/* ext.c — extension enumeration and proc address resolution.
 *
 * Extensions are the mechanism for adding features without version bumps.
 * Backends register their extension strings; the core exposes them via
 * alEnumerate*ExtensionProperties. Entry points are loaded with
 * alGetInstanceProcAddr / alGetDeviceProcAddr.
 */

#include "backend.h"
#include <string.h>

#define AL_MAX_INSTANCE_EXTENSIONS 32
#define AL_MAX_DEVICE_EXTENSIONS 64

static const char *g_instance_extensions[AL_MAX_INSTANCE_EXTENSIONS];
static uint32_t g_instance_extension_count = 0;

static const char *g_device_extensions[AL_MAX_DEVICE_EXTENSIONS];
static uint32_t g_device_extension_count = 0;

void al_ext_register_instance_extension(const char *name)
{
    if (!name || g_instance_extension_count >= AL_MAX_INSTANCE_EXTENSIONS)
        return;
    for (uint32_t i = 0; i < g_instance_extension_count; i++) {
        if (__builtin_strcmp(g_instance_extensions[i], name) == 0)
            return;
    }
    g_instance_extensions[g_instance_extension_count++] = name;
}

void al_ext_register_device_extension(const char *name)
{
    if (!name || g_device_extension_count >= AL_MAX_DEVICE_EXTENSIONS)
        return;
    for (uint32_t i = 0; i < g_device_extension_count; i++) {
        if (__builtin_strcmp(g_device_extensions[i], name) == 0)
            return;
    }
    g_device_extensions[g_device_extension_count++] = name;
}

AlResult alEnumerateInstanceExtensionProperties(
    const char *pLayerName,
    uint32_t *pExtensionCount,
    AlExtensionProperties *pExtensionProperties)
{
    (void)pLayerName;
    if (!pExtensionCount)
        return AL_ERROR_INVALID_VALUE;

    if (!pExtensionProperties) {
        *pExtensionCount = g_instance_extension_count;
        return AL_SUCCESS;
    }

    uint32_t count = g_instance_extension_count;
    if (*pExtensionCount < count)
        count = *pExtensionCount;

    for (uint32_t i = 0; i < count; i++) {
        __builtin_strcpy(pExtensionProperties[i].extensionName,
                         g_instance_extensions[i]);
        pExtensionProperties[i].specVersion = 1;
    }
    *pExtensionCount = count;
    return AL_SUCCESS;
}

AlResult alEnumerateDeviceExtensionProperties(
    AlPhysicalDevice physicalDevice,
    const char *pLayerName,
    uint32_t *pExtensionCount,
    AlExtensionProperties *pExtensionProperties)
{
    (void)physicalDevice; (void)pLayerName;
    if (!pExtensionCount)
        return AL_ERROR_INVALID_VALUE;

    if (!pExtensionProperties) {
        *pExtensionCount = g_device_extension_count;
        return AL_SUCCESS;
    }

    uint32_t count = g_device_extension_count;
    if (*pExtensionCount < count)
        count = *pExtensionCount;

    for (uint32_t i = 0; i < count; i++) {
        __builtin_strcpy(pExtensionProperties[i].extensionName,
                         g_device_extensions[i]);
        pExtensionProperties[i].specVersion = 1;
    }
    *pExtensionCount = count;
    return AL_SUCCESS;
}

AlProc alGetInstanceProcAddr(AlInstance instance, const char *pName)
{
    (void)instance;
    if (!pName)
        return NULL;

    /* Core entry points — return their actual function pointers. */
    if (__builtin_strcmp(pName, "alCreateInstance") == 0)
        return (AlProc)(uintptr_t)alCreateInstance;
    if (__builtin_strcmp(pName, "alDestroyInstance") == 0)
        return (AlProc)(uintptr_t)alDestroyInstance;
    if (__builtin_strcmp(pName, "alEnumeratePhysicalDevices") == 0)
        return (AlProc)(uintptr_t)alEnumeratePhysicalDevices;
    if (__builtin_strcmp(pName, "alGetPhysicalDeviceProperties") == 0)
        return (AlProc)(uintptr_t)alGetPhysicalDeviceProperties;
    if (__builtin_strcmp(pName, "alEnumerateInstanceExtensionProperties") == 0)
        return (AlProc)(uintptr_t)alEnumerateInstanceExtensionProperties;
    if (__builtin_strcmp(pName, "alGetInstanceProcAddr") == 0)
        return (AlProc)(uintptr_t)alGetInstanceProcAddr;

    return NULL;
}

AlProc alGetDeviceProcAddr(AlDevice device, const char *pName)
{
    if (!pName)
        return NULL;

    AlDeviceObject *dev = device_of(device);
    if (dev && dev->vtbl && dev->vtbl->get_device_proc_addr) {
        AlProc proc = dev->vtbl->get_device_proc_addr(
            dev->backend_global, dev->backend_data, pName);
        if (proc)
            return proc;
    }

    /* Fall back to core entry points. */
    if (__builtin_strcmp(pName, "alCreateDevice") == 0)
        return (AlProc)(uintptr_t)alCreateDevice;
    if (__builtin_strcmp(pName, "alDestroyDevice") == 0)
        return (AlProc)(uintptr_t)alDestroyDevice;
    if (__builtin_strcmp(pName, "alGetDeviceQueue") == 0)
        return (AlProc)(uintptr_t)alGetDeviceQueue;
    if (__builtin_strcmp(pName, "alSubmitQueue") == 0)
        return (AlProc)(uintptr_t)alSubmitQueue;
    if (__builtin_strcmp(pName, "alCreateCommandBuffer") == 0)
        return (AlProc)(uintptr_t)alCreateCommandBuffer;
    if (__builtin_strcmp(pName, "alBeginCommandBuffer") == 0)
        return (AlProc)(uintptr_t)alBeginCommandBuffer;
    if (__builtin_strcmp(pName, "alEndCommandBuffer") == 0)
        return (AlProc)(uintptr_t)alEndCommandBuffer;
    if (__builtin_strcmp(pName, "alCreateBuffer") == 0)
        return (AlProc)(uintptr_t)alCreateBuffer;
    if (__builtin_strcmp(pName, "alCreateTexture") == 0)
        return (AlProc)(uintptr_t)alCreateTexture;
    if (__builtin_strcmp(pName, "alCreateFence") == 0)
        return (AlProc)(uintptr_t)alCreateFence;
    if (__builtin_strcmp(pName, "alWaitForFences") == 0)
        return (AlProc)(uintptr_t)alWaitForFences;
    if (__builtin_strcmp(pName, "alCreateSemaphore") == 0)
        return (AlProc)(uintptr_t)alCreateSemaphore;
    if (__builtin_strcmp(pName, "alSignalSemaphore") == 0)
        return (AlProc)(uintptr_t)alSignalSemaphore;
    if (__builtin_strcmp(pName, "alWaitSemaphores") == 0)
        return (AlProc)(uintptr_t)alWaitSemaphores;
    if (__builtin_strcmp(pName, "alGetDeviceProcAddr") == 0)
        return (AlProc)(uintptr_t)alGetDeviceProcAddr;

    return NULL;
}

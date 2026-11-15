#ifndef ALUMINIUM_EXT_H
#define ALUMINIUM_EXT_H

#include "aluminium.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================
 * Extension mechanism
 *
 * Aluminium does not version the core API. New features ship as extensions
 * with names like "AL_EXT_<vendor>_<feature>". Applications query for
 * extensions with alEnumerateDeviceExtensionProperties() and load entry
 * points with alGetDeviceProcAddr().
 *
 * Example:
 *     const char *ext = "AL_EXT_axiome_display";
 *     if (al_has_extension(dev, ext)) {
 *         PFN_alCreateAxiomeDisplayFn fn =
 *             (PFN_alCreateAxiomeDisplayFn)alGetDeviceProcAddr(dev,
 *                                                              "alCreateAxiomeDisplay");
 *     }
 * ======================================================================== */

#define AL_EXT_AXIOME_DISPLAY_NAME "AL_EXT_axiome_display"
#define AL_EXT_AXIOME_DISPLAY_SPEC_VERSION 1

#define AL_EXT_SOFTWARE_RASTERIZER_NAME "AL_EXT_software_rasterizer"
#define AL_EXT_SOFTWARE_RASTERIZER_SPEC_VERSION 1

#define AL_EXT_EXPLICIT_SYNC_NAME "AL_EXT_explicit_sync"
#define AL_EXT_EXPLICIT_SYNC_SPEC_VERSION 1

/* Helper: check if an extension is present in a property list. */
static inline int al_has_extension(
    const AlExtensionProperties *props,
    uint32_t count,
    const char *name)
{
    for (uint32_t i = 0; i < count; i++) {
        if (__builtin_strcmp(props[i].extensionName, name) == 0)
            return 1;
    }
    return 0;
}

/* Extension function pointer typedefs (vendors/backends add their own). */
typedef AlResult (*PFN_alCreateAxiomeDisplay)(AlDevice device, void *native_display, AlDisplay *pDisplay);
typedef void     (*PFN_alDestroyAxiomeDisplay)(AlDevice device, AlDisplay display, const void *allocator);

/* ========================================================================
 * Opaque types declared late (used by extensions)
 * ======================================================================== */

typedef struct AlDisplay *AlDisplay;

#ifdef __cplusplus
}
#endif

#endif /* ALUMINIUM_EXT_H */

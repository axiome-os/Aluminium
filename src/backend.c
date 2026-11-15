/* backend.c — backend registry and selection.
 *
 * Backends self-register via al_backend_register(). The core never knows
 * about Vulkan, OpenGL, or axiomeOS DRM directly; it only knows the
 * AlBackendVtbl interface.
 */

#include "backend.h"
#include <string.h>

#define AL_MAX_BACKENDS 16

static struct {
    const AlBackend *list[AL_MAX_BACKENDS];
    uint32_t count;
} g_backends;

void al_backend_register(const AlBackend *backend)
{
    if (!backend || !backend->name || !backend->vtbl)
        return;
    if (g_backends.count >= AL_MAX_BACKENDS)
        return;
    /* Avoid duplicate registration. */
    for (uint32_t i = 0; i < g_backends.count; i++) {
        if (__builtin_strcmp(g_backends.list[i]->name, backend->name) == 0)
            return;
    }
    g_backends.list[g_backends.count++] = backend;
}

const AlBackend *al_backend_find(const char *name)
{
    if (!name)
        return NULL;
    for (uint32_t i = 0; i < g_backends.count; i++) {
        if (__builtin_strcmp(g_backends.list[i]->name, name) == 0)
            return g_backends.list[i];
    }
    return NULL;
}

uint32_t al_backend_count(void)
{
    return g_backends.count;
}

const AlBackend *al_backend_get(uint32_t i)
{
    if (i >= g_backends.count)
        return NULL;
    return g_backends.list[i];
}

const AlBackend *al_backend_select_best(void)
{
    const AlBackend *best = NULL;
    for (uint32_t i = 0; i < g_backends.count; i++) {
        const AlBackend *b = g_backends.list[i];
        if (!best || b->priority > best->priority)
            best = b;
    }
    return best;
}

#ifndef ALUMINIUM_AXIOME_H
#define ALUMINIUM_AXIOME_H

/* AxiomeOS-specific backend for Aluminium.
 *
 * Talks to /devices/aluminium0 via ioctl + mmap. Command buffers are GEM
 * buffer objects mapped into userspace; the CPU records commands into the
 * mapped BO and submits it to the kernel for execution.
 *
 * This backend is hardware-agnostic from the application's perspective —
 * the kernel driver decides how to execute each command (GOP blit,
 * software rasterizer, future GPU submission).
 */

#include "aluminium.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Entry point called by the core to register this backend. */
void aluminium_axiome_register_backend(void);

/* IOCTL numbers for /devices/aluminium0 (our own namespace). */
/* Must match kernel/aluminium.h (ALUMINIUM_IOCTL_*). */
#define AL_AXIOME_IOCTL_BASE          0xA0
#define AL_AXIOME_IOCTL_CREATE_DEVICE (AL_AXIOME_IOCTL_BASE + 0x00)
#define AL_AXIOME_IOCTL_CREATE_QUEUE  (AL_AXIOME_IOCTL_BASE + 0x01)
#define AL_AXIOME_IOCTL_GEM_CREATE    (AL_AXIOME_IOCTL_BASE + 0x02)
#define AL_AXIOME_IOCTL_GEM_MMAP      (AL_AXIOME_IOCTL_BASE + 0x03)
#define AL_AXIOME_IOCTL_GEM_FREE      (AL_AXIOME_IOCTL_BASE + 0x04)
#define AL_AXIOME_IOCTL_SUBMIT        (AL_AXIOME_IOCTL_BASE + 0x05)
#define AL_AXIOME_IOCTL_PRESENT       (AL_AXIOME_IOCTL_BASE + 0x06)
#define AL_AXIOME_IOCTL_GET_MODE      (AL_AXIOME_IOCTL_BASE + 0x07)
#define AL_AXIOME_IOCTL_GET_CAPS      (AL_AXIOME_IOCTL_BASE + 0x08)
#define AL_AXIOME_IOCTL_FENCE_WAIT    (AL_AXIOME_IOCTL_BASE + 0x09)
#define AL_AXIOME_IOCTL_FENCE_SIGNAL  (AL_AXIOME_IOCTL_BASE + 0x0A)

#define AL_AXIOME_PATH "/devices/aluminium0"

struct al_axiome_cmd {
    uint32_t op;
    uint32_t args[7];
};

enum al_axiome_cmd_op {
    AL_AXIOME_CMD_NOP          = 0,
    AL_AXIOME_CMD_FILL_RECT    = 1,
    AL_AXIOME_CMD_BLIT         = 2,
    AL_AXIOME_CMD_CLEAR        = 3,
    AL_AXIOME_CMD_PRESENT      = 4,
};

#ifdef __cplusplus
}
#endif

#endif /* ALUMINIUM_AXIOME_H */

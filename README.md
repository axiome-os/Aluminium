# Aluminium

A hardware-agnostic, backend-agnostic, portable graphics and compute API.

## Design principles

- **Hardware agnostic** — the API never exposes GPU-specific concepts (no
  vendor IDs, no PCI BARs, no register layouts). Resources, queues, and
  command buffers are opaque handles.
- **Backend agnostic** — the same application can run on top of Vulkan,
  OpenGL, a software rasterizer, or a custom kernel driver. Backends are
  pluggable modules discovered at runtime.
- **Portable** — designed with axiomeOS in mind, but the core library and
  ABI have no dependency on axiomeOS headers, syscalls, or libc. Builds as
  a standalone C library on any platform with a C11 compiler.
- **Explicit synchronization** — the library never inserts hidden barriers,
  fences, or flushes. The application owns all synchronization via
  `AlFence`, `AlSemaphore`, and `AlEvent`.
- **Extensible** — new features ship as extensions (`AL_EXT_*`), queried via
  `alEnumerateDeviceExtensionProperties` and loaded via
  `alGetDeviceProcAddr`. No "Aluminium 2.0" flag days.

## Language

C11, freestanding-friendly core. The public header uses only `<stdint.h>`
and `<stddef.h>`, so it can be included from kernel-side code or
freestanding userspace.

## Backends

| Backend | Status | Description |
|---------|--------|-------------|
| `axiome` | implemented | Custom kernel driver on top of axiomeOS DRM/GEM (`/devices/aluminium0`) |
| `software` | stub | CPU software rasterizer (fill, blit, clear) |
| `vulkan` | stub | Vulkan backend skeleton |
| `opengl` | stub | OpenGL backend skeleton |

## Building

```sh
meson setup build
ninja -C build
```

or with CMake:

```sh
cmake -S . -B build
cmake --build build
```

## axiomeOS integration

Aluminium is consumed by axiomeOS as a git submodule at `ports/aluminium/`.
The axiomeOS backend maps command-buffer operations onto the existing
kernel DRM/GEM/ioctl surface — no new kernel memory manager is required.

Userspace GUI apps link `libaluminium` alongside `libc.sl` via the
axiomeOS dynamic linker (`dynlink.c`).

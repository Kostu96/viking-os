# Building VikingOS

Requires Linux or WSL2. The commands below are for Ubuntu 24.04.

## Prerequisites

| Tool | Package |
|------|---------|
| CMake >= 3.21 | `cmake` |
| Clang + LLD | `clang`, `lld` |
| Ninja | `ninja-build` |
| make + host C compiler (builds the `limine` tool) | `build-essential` |
| xorriso | `xorriso` |
| QEMU + OVMF (running only) | `qemu-system-x86`, `ovmf` |

```sh
sudo apt install cmake clang lld ninja-build build-essential xorriso qemu-system-x86 ovmf
```

## Build, test and run

```sh
cmake --preset x86_64-dbg
cmake --build --preset x86_64-dbg
ctest --preset x86_64-dbg
cmake --build --preset x86_64-dbg --target run_qemu
```

On WSL the QEMU window needs WSLg. KVM is used when available; otherwise QEMU falls back to TCG.

The test kernel boots headless and reports its result to QEMU through the isa-debug-exit device.

### KVM

KVM needs read/write access to `/dev/kvm`, which is restricted to the `kvm` group. Without it, configure reports `QEMU: KVM unavailable` even when KVM is supported. Add your user to the group:

```sh
sudo usermod -aG kvm $USER
```

Then log out and back in (on WSL: `wsl --terminate <distro>` from Windows) and re-run `cmake --preset x86_64-dbg`, since KVM is detected at configure time. It should report `QEMU: KVM acceleration enabled`.

## Logging

Kernel log messages have four levels: `debug`, `info`, `warn` and `error`. The kernel prints messages at or above the level given by the `loglevel=` option on its command line, which Limine passes from `limine.conf`. Default option is `info`.

| Cache variable | Default | Effect |
|----------------|---------|--------|
| `VIKING_KERNEL_CMDLINE` | `loglevel=info` | Command line of the kernel ISO (`run_qemu`) |
| `VIKING_TESTS_CMDLINE` | `loglevel=warn` | Command line of the test ISO (`ctest`) |
| `VIKING_LOG_MIN_LEVEL` | `debug` | Lowest level compiled into the kernel. Calls below it are compiled out regardless of `loglevel=` |

```sh
cmake --preset x86_64-dbg -DVIKING_KERNEL_CMDLINE="loglevel=debug"
```

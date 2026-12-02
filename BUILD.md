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

## Build

```sh
cmake --preset x86_64-dbg
cmake --build --preset x86_64-dbg
```

The ISO is written to `build/x86_64-dbg/iso/viking_os.iso`.

## Run

```sh
cmake --build --preset x86_64-dbg --target run-uefi
```

On WSL the QEMU window needs WSLg. KVM is used when available; otherwise QEMU falls back to TCG.

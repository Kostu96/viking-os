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

### KVM

KVM needs read/write access to `/dev/kvm`, which is restricted to the `kvm` group. Without it, configure reports `QEMU: KVM unavailable` even when KVM is supported. Add your user to the group:

```sh
sudo usermod -aG kvm $USER
```

Then log out and back in (on WSL: `wsl --terminate <distro>` from Windows) and re-run `cmake --preset x86_64-dbg`, since KVM is detected at configure time. It should report `QEMU: KVM acceleration enabled`.

#pragma once

namespace arch::x86_64 {

__attribute__((noreturn)) inline void halt() {
    asm volatile ("cli");
    for (;;) {
        asm volatile ("hlt");
    }
}

} // namespace arch::x86_64

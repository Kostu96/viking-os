#include "kernel/debug.hpp"

#include "kernel/arch/x86_64/halt.hpp"
#include "kernel/arch/x86_64/io.hpp"

void debug_exit(uint8_t ret) {
    arch::x86_64::outb(VIKING_DEBUG_EXIT_PORT, ret);
    arch::x86_64::halt();
}

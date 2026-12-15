#include "debug.hpp"

#include "arch/x86_64/io.hpp"

void debug_exit(uint8_t ret) {
    arch::x86_64::outb(ISA_DEBUG_EXIT_PORT, ret);
    arch::x86_64::halt();
}

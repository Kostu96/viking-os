#include "arch/x86_64/halt.hpp"
#include "core.hpp"
#include "debug.hpp"

void on_panic() {
    arch::x86_64::halt();
}

extern "C" void kernel_main() {
    initialize_kernel();

    panic("End of kernel_main!");
}

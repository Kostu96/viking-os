#include "core.hpp"
#include "debug.hpp"

void on_panic() {
    debug_exit(VIKING_DEBUG_EXIT_FAILURE);
}

extern "C" void kernel_main() {
    initialize_kernel();

    debug_exit(VIKING_DEBUG_EXIT_SUCCESS);
}

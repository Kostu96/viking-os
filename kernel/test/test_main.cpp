#include "core.hpp"
#include "debug.hpp"

void on_panic() {
    debug_exit(DEBUG_EXIT_FAILURE);
}

extern "C" void kernel_main() {
    initialize_kernel();

    debug_exit(DEBUG_EXIT_SUCCESS);
}

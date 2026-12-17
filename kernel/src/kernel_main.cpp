#include "core.hpp"
#include "debug.hpp"

extern "C" void kernel_main() {
    initialize_kernel();

    panic("End of kernel_main!");
}

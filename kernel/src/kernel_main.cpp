#include "framebuffer.hpp"
#include "arch/x86_64/halt.hpp"
#include "limine_requests.hpp"
#include "drivers/uart16550.hpp"

#include "stdio.h"

#include <stddef.h>

using InitFunction = void (*)();

extern "C" {
    extern InitFunction __init_array_start[];
    extern InitFunction __init_array_end[];
}

namespace {

void run_global_constructors() noexcept {
    for (auto init = __init_array_start; init != __init_array_end; ++init) {
        (*init)();
    }
}

}

extern "C" void kernel_main() {
    run_global_constructors();

    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        arch::x86_64::halt();
    }

    if (framebuffer_request.response == nullptr || framebuffer_request.response->framebuffer_count < 1) {
        arch::x86_64::halt();
    }

    using UART = drivers::UART16550;
    auto com1 = UART::create(UART::Port::COM1);
    if (!com1.is_valid()) {
        arch::x86_64::halt();
    }
    com1.write("\x1b[2J\x1b[H"); // clear
    com1.write("Hello VikingOS!\n");

    framebuffer::init(*framebuffer_request.response->framebuffers[0]);
    framebuffer::test_pattern();

    putchar('H');
    putchar('i');
    putchar('!');

    arch::x86_64::halt();
}

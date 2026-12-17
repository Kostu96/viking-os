#pragma once
#include "kernel/console.hpp"

#include <stdint.h>

// Define this in the executable
[[noreturn]] void on_panic();

template <typename... Args>
[[noreturn]] void panic(const Args&... args) {
    console::println("PANIC: ", args...);
    on_panic();
}

[[noreturn]] void debug_exit(uint8_t ret);

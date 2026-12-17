#pragma once
#include "console.hpp"

// Define this in the executable
[[noreturn]] void on_panic();

template <typename... Args>
[[noreturn]] void panic(const Args&... args) {
    console::println("PANIC: ", args...);
    on_panic();
}

constexpr uint8_t DEBUG_EXIT_SUCCESS = 0x10;
constexpr uint8_t DEBUG_EXIT_FAILURE = 0x11;

[[noreturn]] void debug_exit(uint8_t ret);

#pragma once
#include "arch/x86_64/halt.hpp"
#include "console.hpp"

template <typename... Args>
[[noreturn]] void panic(const Args&... args) {
    console::println("PANIC: ", args...);
    arch::x86_64::halt();
}

constexpr uint8_t DEBUG_EXIT_SUCCESS = 0x10;
constexpr uint8_t DEBUG_EXIT_FAILURE = 0x11;

void debug_exit(uint8_t ret);

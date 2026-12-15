#pragma once
#include "arch/x86_64/halt.hpp"
#include "console.hpp"

template <typename... Args>
[[noreturn]] void panic(const Args&... args) {
    console::println("PANIC: ", args...);
    arch::x86_64::halt();
}

void debug_exit(uint8_t ret);

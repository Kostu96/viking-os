#pragma once
#include <stdint.h>

namespace test::x86_64 {

inline constexpr uint64_t KERNEL_BASE = 0xFFFFFFFF80000000;

struct [[gnu::packed]] DescriptorTableRegister {
    uint16_t limit;
    uint64_t base;
};

inline DescriptorTableRegister read_gdtr() {
    DescriptorTableRegister gdtr{};
    asm volatile("sgdt %0" : "=m"(gdtr));
    return gdtr;
}

inline DescriptorTableRegister read_idtr() {
    DescriptorTableRegister idtr{};
    asm volatile("sidt %0" : "=m"(idtr));
    return idtr;
}

} // namespace test::x86_64

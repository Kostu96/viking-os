#pragma once
#include <stdint.h>

namespace arch::x86_64 {

struct InterruptFrame {
    uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    uint64_t rbp, rdi, rsi, rdx, rcx, rbx, rax;
    uint64_t vector, error_code;
    uint64_t rip, cs, rflags, rsp, ss;
};
static_assert(sizeof(InterruptFrame) == 22 * sizeof(uint64_t));

void load_idt();

} // namespace arch::x86_64

extern "C" void interrupt_dispatch(const arch::x86_64::InterruptFrame* frame);

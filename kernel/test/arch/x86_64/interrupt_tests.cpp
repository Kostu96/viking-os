#include "test/common/ktest.hpp"

#include <stdint.h>

namespace {

constexpr uint64_t RFLAGS_DF = 1 << 10;

consteval uint64_t sentinel(uint64_t index) {
    return 0x0101010101010101 * index;
}

} // namespace

// NOLINTNEXTLINE(readability-function-cognitive-complexity): inflated by EXPECT macro expansions
KTEST(Interrupts, breakpoint_preserves_general_purpose_registers) {
    // NOLINTBEGIN(misc-const-correctness): written by the asm output operands
    register uint64_t rax asm("rax") = sentinel(1);
    register uint64_t rbx asm("rbx") = sentinel(2);
    register uint64_t rcx asm("rcx") = sentinel(3);
    register uint64_t rdx asm("rdx") = sentinel(4);
    register uint64_t rsi asm("rsi") = sentinel(5);
    register uint64_t rdi asm("rdi") = sentinel(6);
    register uint64_t r8 asm("r8") = sentinel(7);
    register uint64_t r9 asm("r9") = sentinel(8);
    register uint64_t r10 asm("r10") = sentinel(9);
    register uint64_t r11 asm("r11") = sentinel(10);
    register uint64_t r12 asm("r12") = sentinel(11);
    register uint64_t r13 asm("r13") = sentinel(12);
    register uint64_t r14 asm("r14") = sentinel(13);
    register uint64_t r15 asm("r15") = sentinel(14);
    // NOLINTEND(misc-const-correctness)

    asm volatile(
        "int3"
        : "+r"(rax), "+r"(rbx), "+r"(rcx), "+r"(rdx), "+r"(rsi), "+r"(rdi), "+r"(r8),
          "+r"(r9), "+r"(r10), "+r"(r11), "+r"(r12), "+r"(r13), "+r"(r14), "+r"(r15)
        :
        : "memory"
    );

    EXPECT(rax == sentinel(1));
    EXPECT(rbx == sentinel(2));
    EXPECT(rcx == sentinel(3));
    EXPECT(rdx == sentinel(4));
    EXPECT(rsi == sentinel(5));
    EXPECT(rdi == sentinel(6));
    EXPECT(r8 == sentinel(7));
    EXPECT(r9 == sentinel(8));
    EXPECT(r10 == sentinel(9));
    EXPECT(r11 == sentinel(10));
    EXPECT(r12 == sentinel(11));
    EXPECT(r13 == sentinel(12));
    EXPECT(r14 == sentinel(13));
    EXPECT(r15 == sentinel(14));
}

KTEST(Interrupts, breakpoint_restores_stack_pointer_and_flags) {
    uint64_t rsp_before; // NOLINT(misc-const-correctness): written by the asm output operand
    uint64_t rsp_after; // NOLINT(misc-const-correctness): written by the asm output operand
    uint64_t rflags_after; // NOLINT(misc-const-correctness): written by the asm output operand

    // The handler runs with DF cleared, so DF still being set afterwards proves RFLAGS was restored.
    asm volatile(
        R"(movq %%rsp, %[before]
           std
           int3
           pushfq
           popq %[flags]
           cld
           movq %%rsp, %[after])"
        : [before] "=&r"(rsp_before), [after] "=&r"(rsp_after), [flags] "=&r"(rflags_after)
        :
        : "memory", "cc"
    );

    EXPECT(rsp_after == rsp_before);
    EXPECT((rflags_after & RFLAGS_DF) != 0);
}

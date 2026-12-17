#include "kernel/arch/x86_64/gdt.hpp"

#include <stddef.h>

namespace arch::x86_64 {

namespace {

struct SegmentDescriptor {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_mid;
    uint8_t access;
    uint8_t limit_high_flags;
    uint8_t base_high;
};
static_assert(sizeof(SegmentDescriptor) == 8);

struct SystemSegmentDescriptor {
    SegmentDescriptor low;
    uint32_t base_upper;
    uint32_t reserved;
};
static_assert(sizeof(SystemSegmentDescriptor) == 16);

struct alignas(8) GDT {
    SegmentDescriptor null;
    SegmentDescriptor kernel_code;
    SegmentDescriptor kernel_data;
    SegmentDescriptor user_data;
    SegmentDescriptor user_code;
    SystemSegmentDescriptor task_state;
};

constinit GDT gdt = {
    .null        = {},
    .kernel_code = { .limit_low = 0xFFFF, .base_low = 0, .base_mid = 0,
                     .access = 0x9A, .limit_high_flags = 0xAF, .base_high = 0 },
    .kernel_data = { .limit_low = 0xFFFF, .base_low = 0, .base_mid = 0,
                     .access = 0x92, .limit_high_flags = 0xCF, .base_high = 0 },
    .user_data   = { .limit_low = 0xFFFF, .base_low = 0, .base_mid = 0,
                     .access = 0xF2, .limit_high_flags = 0xCF, .base_high = 0 },
    .user_code   = { .limit_low = 0xFFFF, .base_low = 0, .base_mid = 0,
                     .access = 0xFA, .limit_high_flags = 0xAF, .base_high = 0 },
    .task_state  = {
        .low = { .limit_low = 0, .base_low = 0, .base_mid = 0,
                 .access = 0x89, .limit_high_flags = 0, .base_high = 0 },
        .base_upper = 0,
        .reserved = 0
    }
};

struct [[gnu::packed]] TSS {
    uint32_t reserved0{};
    uint64_t rsp[3]{};
    uint64_t reserved1{};
    uint64_t ist[7]{};
    uint64_t reserved2{};
    uint16_t reserved3{};
    uint16_t iopb_offset = sizeof(TSS);
};
static_assert(sizeof(TSS) == 104);

constinit TSS tss;

} // namespace

static_assert(KERNEL_CODE_SELECTOR == offsetof(GDT, kernel_code));
static_assert(KERNEL_DATA_SELECTOR == offsetof(GDT, kernel_data));
static_assert(TASK_STATE_SELECTOR == offsetof(GDT, task_state));

void load_gdt() {
    const auto tss_ptr = reinterpret_cast<uintptr_t>(&tss);
    const uint32_t tss_size = (sizeof(TSS) - 1);

    gdt.task_state.low.base_low = tss_ptr & 0xFFFF;
    gdt.task_state.low.base_mid = (tss_ptr >> 16) & 0xFF;
    gdt.task_state.low.base_high = (tss_ptr >> 24) & 0xFF;
    gdt.task_state.base_upper = (tss_ptr >> 32) & 0xFFFFFFFF;

    gdt.task_state.low.limit_low = tss_size & 0xFFFF;
    gdt.task_state.low.limit_high_flags |= (tss_size >> 16) & 0xF;

    const struct [[gnu::packed]] GDTR {
        uint16_t limit;
        uint64_t base;
    } gdtr{
        .limit = sizeof(gdt) - 1,
        .base = reinterpret_cast<uint64_t>(&gdt)
    };

    asm volatile(
        "lgdt %0"
        :
        : "m"(gdtr)
        : "memory"
    );

    asm volatile(
        R"(   pushq %[code]
              leaq 1f(%%rip), %%rax
              pushq %%rax
              lretq
           1: movw %w[data], %%ds
              movw %w[data], %%es
              movw %w[data], %%ss
              movw %w[null], %%fs
              movw %w[null], %%gs)"
        :
        : [code] "i"(KERNEL_CODE_SELECTOR),
          [data] "r"(KERNEL_DATA_SELECTOR),
          [null] "r"(uint16_t{0})
        : "rax", "memory"
    );

    asm volatile(
        "ltr %w0"
        :
        : "r"(TASK_STATE_SELECTOR)
        : "memory");
}

void set_interrupt_stack(uint8_t ist_number, uint64_t stack_top) {
    tss.ist[ist_number - 1] = stack_top;
}

} // namespace arch::x86_64

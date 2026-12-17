#include "ktest.hpp"

#include <stdint.h>

namespace {

constexpr uint64_t KERNEL_BASE = 0xFFFFFFFF80000000;

constexpr uint16_t KERNEL_CODE_SELECTOR = 0x08;
constexpr uint16_t KERNEL_DATA_SELECTOR = 0x10;
constexpr uint16_t USER_DATA_SELECTOR = 0x18;
constexpr uint16_t USER_CODE_SELECTOR = 0x20;
constexpr uint16_t TASK_STATE_SELECTOR = 0x28;
constexpr uint16_t GDT_SIZE = 5 * 8 + 16;

constexpr uint64_t ACCESSED_BIT = uint64_t{1} << 40;
constexpr uint8_t TSS_BUSY_ACCESS = 0x8B;

struct [[gnu::packed]] DescriptorTableRegister {
    uint16_t limit;
    uint64_t base;
};

struct [[gnu::packed]] TaskStateSegment {
    uint32_t reserved0;
    uint64_t rsp[3];
    uint64_t reserved1;
    uint64_t ist[7];
    uint64_t reserved2;
    uint16_t reserved3;
    uint16_t iopb_offset;
};
static_assert(sizeof(TaskStateSegment) == 104);

struct SegmentRegisters {
    uint16_t cs, ds, es, ss, fs, gs, tr;
};

SegmentRegisters read_segment_registers() {
    SegmentRegisters regs{};
    asm volatile(
        R"(movw %%cs, %[cs]
           movw %%ds, %[ds]
           movw %%es, %[es]
           movw %%ss, %[ss]
           movw %%fs, %[fs]
           movw %%gs, %[gs]
           strw %[tr])"
        : [cs] "=m"(regs.cs), [ds] "=m"(regs.ds), [es] "=m"(regs.es), [ss] "=m"(regs.ss),
          [fs] "=m"(regs.fs), [gs] "=m"(regs.gs), [tr] "=m"(regs.tr)
    );
    return regs;
}

DescriptorTableRegister read_gdtr() {
    DescriptorTableRegister gdtr{};
    asm volatile("sgdt %0" : "=m"(gdtr));
    return gdtr;
}

const uint64_t* gdt_entries() {
    return reinterpret_cast<const uint64_t*>(read_gdtr().base);
}

// The CPU sets the accessed bit when a selector is loaded into a segment register.
uint64_t descriptor_ignoring_accessed(uint16_t selector) {
    return gdt_entries()[selector / 8] & ~ACCESSED_BIT;
}

struct SystemDescriptor {
    uint64_t base;
    uint32_t limit;
    uint8_t access;
    uint8_t flags;
    uint32_t reserved;
};

SystemDescriptor decode_system_descriptor(uint16_t selector) {
    const uint64_t low = gdt_entries()[selector / 8];
    const uint64_t high = gdt_entries()[(selector / 8) + 1];
    return {
        .base = ((low >> 16) & 0xFFFFFF) | (((low >> 56) & 0xFF) << 24) | ((high & 0xFFFFFFFF) << 32),
        .limit = static_cast<uint32_t>((low & 0xFFFF) | (((low >> 48) & 0xF) << 16)),
        .access = static_cast<uint8_t>((low >> 40) & 0xFF),
        .flags = static_cast<uint8_t>((low >> 52) & 0xF),
        .reserved = static_cast<uint32_t>(high >> 32),
    };
}

const TaskStateSegment& task_state_segment() {
    return *reinterpret_cast<const TaskStateSegment*>(decode_system_descriptor(TASK_STATE_SELECTOR).base);
}

} // namespace

KTEST(GDT, segment_registers_hold_kernel_selectors) {
    const SegmentRegisters regs = read_segment_registers();
    EXPECT(regs.cs == KERNEL_CODE_SELECTOR);
    EXPECT(regs.ds == KERNEL_DATA_SELECTOR);
    EXPECT(regs.es == KERNEL_DATA_SELECTOR);
    EXPECT(regs.ss == KERNEL_DATA_SELECTOR);
    EXPECT(regs.fs == 0);
    EXPECT(regs.gs == 0);
}

KTEST(GDT, task_register_holds_tss_selector) {
    EXPECT(read_segment_registers().tr == TASK_STATE_SELECTOR);
}

KTEST(GDT, gdtr_covers_whole_table) {
    const DescriptorTableRegister gdtr = read_gdtr();
    EXPECT(gdtr.limit == GDT_SIZE - 1);
    EXPECT(gdtr.base >= KERNEL_BASE);
    EXPECT(gdtr.base % 8 == 0);
}

KTEST(GDT, segment_descriptors_are_encoded) {
    EXPECT(descriptor_ignoring_accessed(0) == 0);
    EXPECT(descriptor_ignoring_accessed(KERNEL_CODE_SELECTOR) == 0x00AF9A000000FFFF);
    EXPECT(descriptor_ignoring_accessed(KERNEL_DATA_SELECTOR) == 0x00CF92000000FFFF);
    EXPECT(descriptor_ignoring_accessed(USER_DATA_SELECTOR) == 0x00CFF2000000FFFF);
    EXPECT(descriptor_ignoring_accessed(USER_CODE_SELECTOR) == 0x00AFFA000000FFFF);
}

KTEST(GDT, tss_descriptor_describes_loaded_tss) {
    const SystemDescriptor tss = decode_system_descriptor(TASK_STATE_SELECTOR);
    EXPECT(tss.access == TSS_BUSY_ACCESS);
    EXPECT(tss.limit == sizeof(TaskStateSegment) - 1);
    EXPECT(tss.flags == 0);
    EXPECT(tss.reserved == 0);
    EXPECT(tss.base >= KERNEL_BASE);
}

KTEST(GDT, tss_has_only_double_fault_stack) {
    const TaskStateSegment& tss = task_state_segment();
    const uint64_t ist1 = tss.ist[0];
    EXPECT(ist1 >= KERNEL_BASE);
    EXPECT(ist1 % 16 == 0);
    for (int i = 1; i < 7; ++i) {
        const uint64_t ist = tss.ist[i];
        EXPECT(ist == 0);
    }
}

KTEST(GDT, tss_has_no_io_permission_bitmap) {
    EXPECT(task_state_segment().iopb_offset == sizeof(TaskStateSegment));
}

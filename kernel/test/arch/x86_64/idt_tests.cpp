#include "ktest.hpp"

#include <stdint.h>

extern "C" const uint64_t ISR_STUB_TABLE[32];

namespace {

constexpr uint64_t KERNEL_BASE = 0xFFFFFFFF80000000;

constexpr uint16_t KERNEL_CODE_SELECTOR = 0x08;
constexpr uint8_t INTERRUPT_GATE = 0x8E;
constexpr int GATE_COUNT = 256;
constexpr int EXCEPTION_COUNT = 32;
constexpr int DOUBLE_FAULT_VECTOR = 8;
constexpr uint8_t DOUBLE_FAULT_IST = 1;

struct [[gnu::packed]] DescriptorTableRegister {
    uint16_t limit;
    uint64_t base;
};

struct GateDescriptor {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attributes;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t reserved;

    [[nodiscard]] uint64_t offset() const {
        return offset_low | (static_cast<uint64_t>(offset_mid) << 16)
             | (static_cast<uint64_t>(offset_high) << 32);
    }

    [[nodiscard]] bool is_empty() const {
        return offset() == 0 && selector == 0 && ist == 0 && type_attributes == 0 && reserved == 0;
    }
};
static_assert(sizeof(GateDescriptor) == 16);

DescriptorTableRegister read_idtr() {
    DescriptorTableRegister idtr{};
    asm volatile("sidt %0" : "=m"(idtr));
    return idtr;
}

const GateDescriptor* idt_gates() {
    return reinterpret_cast<const GateDescriptor*>(read_idtr().base);
}

} // namespace

KTEST(IDT, idtr_covers_all_gates) {
    const DescriptorTableRegister idtr = read_idtr();
    EXPECT(idtr.limit == GATE_COUNT * sizeof(GateDescriptor) - 1);
    EXPECT(idtr.base >= KERNEL_BASE);
}

KTEST(IDT, isr_stubs_are_distinct) {
    for (int i = 0; i < EXCEPTION_COUNT; ++i) {
        EXPECT(ISR_STUB_TABLE[i] >= KERNEL_BASE);
        for (int j = i + 1; j < EXCEPTION_COUNT; ++j) {
            EXPECT(ISR_STUB_TABLE[i] != ISR_STUB_TABLE[j]);
        }
    }
}

KTEST(IDT, exception_gates_point_to_isr_stubs) {
    const GateDescriptor* gates = idt_gates();
    for (int vector = 0; vector < EXCEPTION_COUNT; ++vector) {
        const GateDescriptor& gate = gates[vector];
        EXPECT(gate.offset() == ISR_STUB_TABLE[vector]);
        EXPECT(gate.selector == KERNEL_CODE_SELECTOR);
        EXPECT(gate.type_attributes == INTERRUPT_GATE);
        EXPECT(gate.reserved == 0);
    }
}

KTEST(IDT, only_double_fault_uses_ist) {
    const GateDescriptor* gates = idt_gates();
    for (int vector = 0; vector < EXCEPTION_COUNT; ++vector) {
        const uint8_t expected_ist = vector == DOUBLE_FAULT_VECTOR ? DOUBLE_FAULT_IST : 0;
        EXPECT(gates[vector].ist == expected_ist);
    }
}

KTEST(IDT, non_exception_gates_are_empty) {
    const GateDescriptor* gates = idt_gates();
    for (int vector = EXCEPTION_COUNT; vector < GATE_COUNT; ++vector) {
        EXPECT(gates[vector].is_empty());
    }
}

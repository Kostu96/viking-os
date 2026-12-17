#include "kernel/arch/x86_64/idt.hpp"

#include "kernel/arch/x86_64/gdt.hpp"
#include "kernel/console.hpp"
#include "kernel/debug.hpp"

extern "C" const uint64_t ISR_STUB_TABLE[32];

namespace arch::x86_64 {

namespace {

struct GateDescriptor {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attributes;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t reserved;
};
static_assert(sizeof(GateDescriptor) == 16);

constexpr uint8_t INTERRUPT_GATE = 0x8E;
constexpr uint8_t DOUBLE_FAULT_IST = 1;

constexpr uint8_t BREAKPOINT_VECTOR = 3;
constexpr uint8_t DOUBLE_FAULT_VECTOR = 8;
constexpr uint8_t PAGE_FAULT_VECTOR = 14;
constexpr uint8_t EXCEPTION_COUNT = 32;

constexpr const char* EXCEPTION_NAMES[EXCEPTION_COUNT] = {
    "Divide Error", "Debug", "NMI", "Breakpoint",
    "Overflow", "BOUND Range Exceeded", "Invalid Opcode", "Device Not Available",
    "Double Fault", "Coprocessor Segment Overrun", "Invalid TSS", "Segment Not Present",
    "Stack-Segment Fault", "General Protection", "Page Fault", "Reserved",
    "x87 Floating-Point", "Alignment Check", "Machine Check", "SIMD Floating-Point",
    "Virtualization", "Control Protection", "Reserved", "Reserved",
    "Reserved", "Reserved", "Reserved", "Reserved",
    "Hypervisor Injection", "VMM Communication", "Security", "Reserved",
};

constinit GateDescriptor idt[256]{};
alignas(16) constinit uint8_t double_fault_stack[16 * 1024]{};

void set_gate(uint8_t vector, uint64_t handler, uint8_t ist) {
    idt[vector] = {
        .offset_low = static_cast<uint16_t>(handler & 0xFFFF),
        .selector = KERNEL_CODE_SELECTOR,
        .ist = ist,
        .type_attributes = INTERRUPT_GATE,
        .offset_mid = static_cast<uint16_t>((handler >> 16) & 0xFFFF),
        .offset_high = static_cast<uint32_t>(handler >> 32),
        .reserved = 0,
    };
}

uint64_t read_cr2() {
    uint64_t value = 0; // NOLINT(misc-const-correctness): written by the asm output operand
    asm volatile("movq %%cr2, %0" : "=r"(value));
    return value;
}

} // namespace

void load_idt() {
    for (uint8_t vector = 0; vector < EXCEPTION_COUNT; ++vector) {
        set_gate(vector, ISR_STUB_TABLE[vector], 0);
    }

    set_interrupt_stack(DOUBLE_FAULT_IST,
        reinterpret_cast<uint64_t>(double_fault_stack) + sizeof(double_fault_stack));
    set_gate(DOUBLE_FAULT_VECTOR, ISR_STUB_TABLE[DOUBLE_FAULT_VECTOR], DOUBLE_FAULT_IST);

    const struct [[gnu::packed]] IDTR {
        uint16_t limit;
        uint64_t base;
    } idtr{
        .limit = sizeof(idt) - 1,
        .base = reinterpret_cast<uint64_t>(&idt)
    };

    asm volatile(
        "lidt %0"
        :
        : "m"(idtr)
        : "memory"
    );
}

} // namespace arch::x86_64

extern "C" void interrupt_dispatch(const arch::x86_64::InterruptFrame* frame) {
    using namespace arch::x86_64;
    using console::Hex;

    if (frame->vector == BREAKPOINT_VECTOR) {
        console::println("Breakpoint at RIP=", Hex{frame->rip});
        return;
    }

    const char* name = frame->vector < EXCEPTION_COUNT ? EXCEPTION_NAMES[frame->vector] : "Unknown";
    console::println("EXCEPTION: ", name, " (vector ", frame->vector,
                     ", error code ", Hex{frame->error_code}, ")");
    console::println("RIP=", Hex{frame->rip}, " CS=", Hex{frame->cs, 4},
                     " RFLAGS=", Hex{frame->rflags});
    console::println("RSP=", Hex{frame->rsp}, " SS=", Hex{frame->ss, 4});
    if (frame->vector == PAGE_FAULT_VECTOR) {
        console::println("CR2=", Hex{read_cr2()});
    }
    console::println("RAX=", Hex{frame->rax}, " RBX=", Hex{frame->rbx}, " RCX=", Hex{frame->rcx});
    console::println("RDX=", Hex{frame->rdx}, " RSI=", Hex{frame->rsi}, " RDI=", Hex{frame->rdi});
    console::println("RBP=", Hex{frame->rbp}, " R8 =", Hex{frame->r8}, " R9 =", Hex{frame->r9});
    console::println("R10=", Hex{frame->r10}, " R11=", Hex{frame->r11}, " R12=", Hex{frame->r12});
    console::println("R13=", Hex{frame->r13}, " R14=", Hex{frame->r14}, " R15=", Hex{frame->r15});

    panic("Unhandled exception");
}

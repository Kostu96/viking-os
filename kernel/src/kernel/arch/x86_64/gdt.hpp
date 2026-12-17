#pragma once
#include <stdint.h>

namespace arch::x86_64 {

inline constexpr uint16_t KERNEL_CODE_SELECTOR = 0x08;
inline constexpr uint16_t KERNEL_DATA_SELECTOR = 0x10;
inline constexpr uint16_t TASK_STATE_SELECTOR = 0x28;

void load_gdt();

void set_interrupt_stack(uint8_t ist_number, uint64_t stack_top);

} // namespace arch::x86_64

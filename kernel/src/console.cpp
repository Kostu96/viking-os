#include "console.hpp"

#include "arch/x86_64/halt.hpp"
#include "drivers/uart16550.hpp"

#include <stddef.h>

namespace {

using UART = drivers::UART16550;

constinit UART com1;

}

namespace console {

void initialize() {
    com1 = UART::create(UART::Port::COM1);
    if (!com1.is_valid()) {
        // TODO(Kostu96): when COM1 missing and other sinks (eg. framebuffer) are in place skip instead of halt
        arch::x86_64::halt();
    }

    write("\x1b[2J\x1b[H"); // clear
}

void put_u64(uint64_t value) {
    char buffer[20];
    size_t index = sizeof(buffer);
    do {
        buffer[--index] = '0' + (value % 10);
        value /= 10;
    } while (value > 0);

    while (index < sizeof(buffer)) {
        com1.write(static_cast<uint8_t>(buffer[index++]));
    }
}

void put_u64_hex(uint64_t value) {
    constexpr char digits[] = "0123456789ABCDEF";

    write("0x");
    for (int i = 15; i >= 0; --i) {
        const auto digit = (value >> (i * 4)) & 0xF;
        com1.write(static_cast<uint8_t>(digits[digit]));
    }
}

void write(const char* str) {
    if (!com1.is_valid()) return;

    for (size_t i = 0; str[i] != '\0'; ++i) {
        if (str[i] == '\n' && (i == 0 || str[i - 1] != '\r')) {
            com1.write(static_cast<uint8_t>('\r'));
        }
        com1.write(static_cast<uint8_t>(str[i]));
    }
}

}

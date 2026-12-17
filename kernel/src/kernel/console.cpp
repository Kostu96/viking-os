#include "kernel/console.hpp"

#include "kernel/arch/x86_64/halt.hpp"
#include "kernel/drivers/uart16550.hpp"

#include <stddef.h>

namespace console {

namespace {

using UART = drivers::UART16550;

constinit UART com1;

void putc(char c) {
    if (c == '\n') {
        com1.write(static_cast<uint8_t>('\r'));
    }
    com1.write(static_cast<uint8_t>(c));
}

} // namespace

void initialize() {
    com1 = UART::create(UART::Port::COM1);
    if (!com1.is_valid()) {
        // TODO(Kostu96): when COM1 missing and other sinks (eg. framebuffer) are in place skip instead of halt
        arch::x86_64::halt();
    }

    print("\x1b[2J\x1b[H"); // clear
}

namespace detail {

void put(char c) {
    putc(c);
}

void put(bool value) {
    put(value ? "true" : "false");
}

void put(const char* str) {
    if (str == nullptr) {
        str = "(null)";
    }
    for (; *str != '\0'; ++str) {
        putc(*str);
    }
}

void put(Hex hex) {
    constexpr char hex_digits[] = "0123456789ABCDEF";
    constexpr int max_digits = 16;

    int count = hex.digits < max_digits ? hex.digits : max_digits;
    if (count == 0) {
        count = 1;
        while (count < max_digits && (hex.value >> (count * 4)) != 0) {
            ++count;
        }
    }

    put("0x");
    for (int i = count - 1; i >= 0; --i) {
        putc(hex_digits[(hex.value >> (i * 4)) & 0xF]);
    }
}

void put(Dec dec) {
    char buffer[20];
    size_t index = sizeof(buffer);
    uint64_t value = dec.magnitude;
    do {
        buffer[--index] = static_cast<char>('0' + (value % 10));
        value /= 10;
    } while (value > 0);

    const size_t length = sizeof(buffer) - index + (dec.negative ? 1 : 0);
    for (size_t pad = length; pad < dec.width; ++pad) {
        putc(' ');
    }
    if (dec.negative) {
        putc('-');
    }
    while (index < sizeof(buffer)) {
        putc(buffer[index++]);
    }
}

} // namespace detail

} // namespace console

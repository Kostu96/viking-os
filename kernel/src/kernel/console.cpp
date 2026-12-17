#include "kernel/console.hpp"

#include "kernel/arch/x86_64/halt.hpp"
#include "kernel/drivers/uart16550.hpp"
#include "kernel/libk/string.h" // NOLINT(misc-include-cleaner): include-cleaner attributes mem*/str* to the standard <string.h>

#include <stddef.h>

namespace console {

namespace {

using UART = drivers::UART16550;

struct LevelName {
    Level level;
    const char* cmdline_name;
    const char* display_name;
};

constexpr LevelName LEVEL_NAMES[] = {
    {.level = Level::Debug, .cmdline_name = "debug", .display_name = "DEBUG"},
    {.level = Level::Info, .cmdline_name = "info", .display_name = "INFO"},
    {.level = Level::Warn, .cmdline_name = "warn", .display_name = "WARN"},
    {.level = Level::Error, .cmdline_name = "error", .display_name = "ERROR"},
};

constinit UART com1;
constinit Level current_level = Level::Info;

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

Level log_level() {
    return current_level;
}

void set_log_level(Level level) {
    current_level = level;
}

bool parse_level(kstd::Span<const char> name, Level& level) {
    for (const auto& entry : LEVEL_NAMES) {
        if (strlen(entry.cmdline_name) == name.size() && memcmp(entry.cmdline_name, name.data(), name.size()) == 0) {
            level = entry.level;
            return true;
        }
    }
    return false;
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

void put(Level level) {
    for (const auto& entry : LEVEL_NAMES) {
        if (entry.level == level) {
            put(entry.display_name);
            return;
        }
    }
    put("UNKNOWN");
}

} // namespace detail

} // namespace console

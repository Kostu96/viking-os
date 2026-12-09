#include "uart16550.hpp"

#include "arch/x86_64/io.hpp"

#include <stddef.h>

namespace drivers {

using namespace arch::x86_64;

UART16550 UART16550::create(Port port, BaudRate baud) noexcept {
    UART16550 uart(static_cast<uint16_t>(port));
    uart.init(static_cast<uint16_t>(baud));
    return uart;
}

void UART16550::putc(char c) const noexcept {
    if (!is_valid()) return;

    while ((read_reg(Reg::LineStatus) & LINE_STATUS_THRE) == 0) {
        asm volatile("pause");
    }
    write_reg(Reg::Data, static_cast<uint8_t>(c));
}

void UART16550::put_u64(uint64_t value) const noexcept {
    char buffer[20];
    size_t index = sizeof(buffer);
    do {
        buffer[--index] = '0' + (value % 10);
        value /= 10;
    } while (value > 0);

    while (index < sizeof(buffer)) {
        putc(buffer[index++]);
    }
}

void UART16550::put_u64_hex(uint64_t value) const noexcept {
    constexpr char digits[] = "0123456789ABCDEF";

    write("0x");
    for (int i = 15; i >= 0; --i) {
        const auto digit = (value >> (i * 4)) & 0xF;
        putc(digits[digit]);
    }
}

void UART16550::write(const char *str) const noexcept {
    if (!is_valid()) return;

    for (size_t i = 0; str[i] != '\0'; ++i) {
        if (str[i] == '\n' && (i == 0 || str[i - 1] != '\r')) {
            putc('\r'); // TODO(Kostu96): don't do this here, move this out when higher layer exist
        }
        putc(str[i]);
    }
}

bool UART16550::probe_scratch() const noexcept {
    constexpr uint8_t pattern_a = 0x55;
    constexpr uint8_t pattern_b = 0xAA;

    write_reg(Reg::Scratch, pattern_a);
    if (read_reg(Reg::Scratch) != pattern_a) {
        return false;
    }
    write_reg(Reg::Scratch, pattern_b);
    return read_reg(Reg::Scratch) == pattern_b;
}

bool UART16550::probe_loopback() const noexcept {
    constexpr uint8_t pattern = 0x5E;
    constexpr uint32_t poll_limit = 1'000'000;

    write_reg(Reg::ModemControl, MODEM_CONTROL_LOOP);
    write_reg(Reg::Data, pattern);

    bool received = false;
    for (uint32_t i = 0; i < poll_limit; ++i) {
        if ((read_reg(Reg::LineStatus) & LINE_STATUS_DR) == LINE_STATUS_DR) {
            received = true;
            break;
        }
    }

    const bool success = received && read_reg(Reg::Data) == pattern;
    write_reg(Reg::ModemControl,
        MODEM_CONTROL_DTR | MODEM_CONTROL_RTS | MODEM_CONTROL_OUT1 | MODEM_CONTROL_OUT2);
    return success;
}

void UART16550::init(uint16_t baud_divisor) noexcept {
    if (!probe_scratch()) {
        base_ = 0;
        return;
    }

    write_reg(Reg::InterruptEn, 0x00);
    write_reg(Reg::LineControl, LINE_CONTROL_DLAB);
    write_reg(Reg::DivisorLow, static_cast<uint8_t>(baud_divisor & 0xFF));
    write_reg(Reg::DivisorHigh, static_cast<uint8_t>((baud_divisor >> 8) & 0xFF));
    write_reg(Reg::LineControl, LINE_CONTROL_DATA_BITS8);
    write_reg(Reg::FifoControl, FIFO_CTRL_TRIGGER_14_BYTES | FIFO_CTRL_CLEAR_TRANSMIT |
                                FIFO_CTRL_CLEAR_RECEIVE | FIFO_CTRL_ENABLE);

    if (!probe_loopback()) {
        base_ = 0;
        return;
    }
}

void UART16550::write_reg(Reg reg, uint8_t value) const noexcept {
    const auto port = static_cast<uint16_t>(base_ + static_cast<uint16_t>(reg));
    outb(port, value);
}

uint8_t UART16550::read_reg(Reg reg) const noexcept {
    const auto port = static_cast<uint16_t>(base_ + static_cast<uint16_t>(reg));
    return inb(port);
}

}

#pragma once
#include <stdint.h>

namespace drivers {

class UART16550 {
public:
    enum class Port : uint16_t {
        COM1 = 0x3F8,
        COM2 = 0x2F8,
        COM3 = 0x3E8,
        COM4 = 0x2E8,
        COM5 = 0x5F8,
        COM6 = 0x4F8,
        COM7 = 0x5E8,
        COM8 = 0x4E8
    };

    enum class BaudRate : uint16_t {
        Baud115200 = 1,
        Baud57600  = 2,
        Baud38400  = 3,
        Baud28800  = 4,
        Baud23040  = 5,
        Baud19200  = 6,
        Baud14400  = 8,
        Baud11520  = 10,
        Baud9600   = 12
    };

    constexpr UART16550() = default;

    static UART16550 create(Port port, BaudRate baud = BaudRate::Baud115200) noexcept;

    [[nodiscard]] constexpr bool is_valid() const noexcept { return base_ != 0; }

    void putc(char c) const noexcept;

    void put_u64(uint64_t value) const noexcept;

    void put_u64_hex(uint64_t value) const noexcept;

    void write(const char* str) const noexcept;
private:
    enum class Reg : uint16_t {
        Data         = 0,
        InterruptEn  = 1,
        DivisorLow   = 0,
        DivisorHigh  = 1,
        FifoControl  = 2,
        LineControl  = 3,
        ModemControl = 4,
        LineStatus   = 5,
        ModemStatus  = 6,
        Scratch      = 7,
    };

    enum LineStatusBits : uint8_t {
        LINE_STATUS_DR   = 1 << 0,
        LINE_STATUS_THRE = 1 << 5
    };

    enum LineControlBits : uint8_t {
        LINE_CONTROL_DATA_BITS7 = 2,
        LINE_CONTROL_DATA_BITS8 = 3,

        LINE_CONTROL_DLAB = 1 << 7
    };

    enum ModemControlBits : uint8_t {
        MODEM_CONTROL_DTR  = 1 << 0,
        MODEM_CONTROL_RTS  = 1 << 1,
        MODEM_CONTROL_OUT1 = 1 << 2,
        MODEM_CONTROL_OUT2 = 1 << 3,
        MODEM_CONTROL_LOOP = 1 << 4,
    };

    enum FifoControlBits : uint8_t {
        FIFO_CTRL_ENABLE           = 1 << 0,
        FIFO_CTRL_CLEAR_RECEIVE    = 1 << 1,
        FIFO_CTRL_CLEAR_TRANSMIT   = 1 << 2,

        FIFO_CTRL_TRIGGER_14_BYTES = 0xC0
    };

    explicit constexpr UART16550(uint16_t base) noexcept : base_(base) {}

    [[nodiscard]] bool probe_scratch() const noexcept;

    [[nodiscard]] bool probe_loopback() const noexcept;

    void init(uint16_t baud_divisor) noexcept;

    void write_reg(Reg reg, uint8_t val) const noexcept;

    [[nodiscard]] uint8_t read_reg(Reg reg) const noexcept;

    uint16_t base_ = 0;
};

}

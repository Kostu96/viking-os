#pragma once
#include <stdint.h>

namespace console {

void initialize();

namespace detail {

template <typename T>
concept Integer = __is_integral(T) && !__is_same(T, bool) && !__is_same(T, char);

} // namespace detail

struct Dec {
    template <detail::Integer T>
    explicit constexpr Dec(T value, uint8_t width = 0) noexcept :
        negative(value < 0),
        magnitude(negative ? 0 - static_cast<uint64_t>(value) : static_cast<uint64_t>(value)),
        width(width) {}

    bool negative = false;
    uint64_t magnitude = 0;
    uint8_t width = 0;
};

struct Hex {
    explicit constexpr Hex(uint64_t value, uint8_t digits = 16) noexcept :
        value(value), digits(digits) {}
    
    uint64_t value = 0;
    uint8_t digits = 16; // 0 = no leading zeros
};

namespace detail {

void put(char c);
void put(bool value);
void put(const char* str);
void put(decltype(nullptr)) = delete;
void put(Dec dec);
void put(Hex hex);

template <Integer T>
void put(T value) {
    put(Dec{value});
}

template <typename T>
void put(const T* ptr) {
    put(Hex{reinterpret_cast<uintptr_t>(ptr)});
}

} // namespace detail

template <typename... Args>
void print(const Args&... args) { (detail::put(args), ...); }

template <typename... Args>
void println(const Args&... args) { print(args..., '\n'); }

} // namespace console

#pragma once
#include "kernel/kstd/span.hpp"

#include <stdint.h>

namespace console {

enum class Level : uint8_t { Debug, Info, Warn, Error };

inline constexpr Level MIN_COMPILED_LEVEL = static_cast<Level>(VIKING_LOG_MIN_LEVEL);
static_assert(MIN_COMPILED_LEVEL <= Level::Error);

void initialize();

Level log_level();
void set_log_level(Level level);

[[nodiscard]] bool parse_level(kstd::Span<const char> name, Level& level);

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
void put(Level level);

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

template <Level L, typename... Args>
void log(const Args&... args) {
    if constexpr (L >= MIN_COMPILED_LEVEL) {
        if (L >= log_level()) {
            println('[', L, "] ", args...);
        }
    }
}

template <typename... Args>
void debug(const Args&... args) { log<Level::Debug>(args...); }

template <typename... Args>
void info(const Args&... args) { log<Level::Info>(args...); }

template <typename... Args>
void warn(const Args&... args) { log<Level::Warn>(args...); }

template <typename... Args>
void error(const Args&... args) { log<Level::Error>(args...); }

} // namespace console

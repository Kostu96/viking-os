#include "test/common/ktest.hpp"

#include "kernel/console.hpp"
#include "kernel/kstd/span.hpp"

#include <stddef.h>
#include <stdint.h>

namespace {

template <size_t N>
kstd::Span<const char> span(const char (&str)[N]) {
    return {str, N - 1};
}

template <size_t N>
bool parses_to(const char (&name)[N], console::Level expected) {
    console::Level level{};
    return console::parse_level(span(name), level) && level == expected;
}

} // namespace

static_assert(console::Level::Debug < console::Level::Info);
static_assert(console::Level::Info < console::Level::Warn);
static_assert(console::Level::Warn < console::Level::Error);

static_assert(console::detail::Integer<int>);
static_assert(console::detail::Integer<signed char>);
static_assert(console::detail::Integer<unsigned char>);
static_assert(console::detail::Integer<int64_t>);
static_assert(console::detail::Integer<uint64_t>);
static_assert(!console::detail::Integer<bool>);
static_assert(!console::detail::Integer<char>);
static_assert(!console::detail::Integer<const char*>);

static_assert(!__is_constructible(console::Dec, bool));
static_assert(!__is_constructible(console::Dec, char));
static_assert(!__is_convertible(int, console::Dec));
static_assert(!__is_convertible(uint64_t, console::Hex));

KTEST(ConsoleDec, zero) {
    const console::Dec dec{0};
    EXPECT(!dec.negative);
    EXPECT(dec.magnitude == 0);
    EXPECT(dec.width == 0);
}

KTEST(ConsoleDec, positive_signed) {
    const console::Dec dec{42};
    EXPECT(!dec.negative);
    EXPECT(dec.magnitude == 42);
}

KTEST(ConsoleDec, negative_signed) {
    const console::Dec dec{-42};
    EXPECT(dec.negative);
    EXPECT(dec.magnitude == 42);
}

KTEST(ConsoleDec, signed_minimums) {
    const console::Dec min8{int8_t{INT8_MIN}};
    EXPECT(min8.negative);
    EXPECT(min8.magnitude == 128);

    const console::Dec min16{int16_t{INT16_MIN}};
    EXPECT(min16.negative);
    EXPECT(min16.magnitude == 32768);

    const console::Dec min32{int32_t{INT32_MIN}};
    EXPECT(min32.negative);
    EXPECT(min32.magnitude == 2147483648);

    const console::Dec min64{int64_t{INT64_MIN}};
    EXPECT(min64.negative);
    EXPECT(min64.magnitude == uint64_t{1} << 63);
}

KTEST(ConsoleDec, signed_maximum) {
    const console::Dec dec{int64_t{INT64_MAX}};
    EXPECT(!dec.negative);
    EXPECT(dec.magnitude == INT64_MAX);
}

KTEST(ConsoleDec, unsigned_maximums) {
    const console::Dec max8{uint8_t{UINT8_MAX}};
    EXPECT(!max8.negative);
    EXPECT(max8.magnitude == 255);

    const console::Dec max64{uint64_t{UINT64_MAX}};
    EXPECT(!max64.negative);
    EXPECT(max64.magnitude == UINT64_MAX);
}

KTEST(ConsoleDec, width) {
    EXPECT(console::Dec{7}.width == 0);
    EXPECT(console::Dec(7, 4).width == 4);
    EXPECT(console::Dec(-7, 20).width == 20);
}

KTEST(ConsoleHex, defaults_to_sixteen_digits) {
    const console::Hex hex{0x1234};
    EXPECT(hex.value == 0x1234);
    EXPECT(hex.digits == 16);
}

KTEST(ConsoleHex, keeps_explicit_digits) {
    EXPECT(console::Hex(0xBEEF, 4).digits == 4);
    EXPECT(console::Hex(0xBEEF, 0).digits == 0);
    EXPECT(console::Hex(UINT64_MAX, 2).value == UINT64_MAX);
}

KTEST(ConsoleLevel, parses_level_names) {
    EXPECT(parses_to("debug", console::Level::Debug));
    EXPECT(parses_to("info", console::Level::Info));
    EXPECT(parses_to("warn", console::Level::Warn));
    EXPECT(parses_to("error", console::Level::Error));
}

KTEST(ConsoleLevel, rejects_invalid_names) {
    console::Level level = console::Level::Warn;
    EXPECT(!console::parse_level(span(""), level));
    EXPECT(!console::parse_level(span("deb"), level));
    EXPECT(!console::parse_level(span("debugx"), level));
    EXPECT(!console::parse_level(span("DEBUG"), level));
    EXPECT(level == console::Level::Warn);
}

#include "test/common/ktest.hpp"

#include "kernel/libk/string.h" // NOLINT(misc-include-cleaner): include-cleaner attributes mem*/str* to the standard <string.h>

#include <stddef.h>
#include <stdint.h>

namespace {

template <typename T, size_t N>
bool equals(const T (&actual)[N], const T (&expected)[N]) {
    for (size_t i = 0; i < N; ++i) {
        if (actual[i] != expected[i]) {
            return false;
        }
    }
    return true;
}

} // namespace

KTEST(Memcmp, equal_buffers_compare_equal) {
    const uint8_t a[] = {1, 2, 3, 4};
    const uint8_t b[] = {1, 2, 3, 4};
    EXPECT(memcmp(a, b, sizeof(a)) == 0);
}

KTEST(Memcmp, zero_length_compares_equal) {
    const uint8_t a[] = {1};
    const uint8_t b[] = {2};
    EXPECT(memcmp(a, b, 0) == 0);
}

KTEST(Memcmp, first_difference_decides) {
    const uint8_t a[] = {1, 2, 9};
    const uint8_t b[] = {1, 3, 0};
    EXPECT(memcmp(a, b, sizeof(a)) < 0);
    EXPECT(memcmp(b, a, sizeof(a)) > 0);
}

KTEST(Memcmp, compares_bytes_as_unsigned) {
    const uint8_t high[] = {0x80};
    const uint8_t low[] = {0x01};
    EXPECT(memcmp(high, low, 1) > 0);
    EXPECT(memcmp(low, high, 1) < 0);
}

KTEST(Memcmp, ignores_bytes_past_length) {
    const uint8_t a[] = {1, 2, 3};
    const uint8_t b[] = {1, 2, 4};
    EXPECT(memcmp(a, b, 2) == 0);
}

KTEST(Memcpy, copies_exactly_n_bytes) {
    const uint8_t src[] = {1, 2, 3, 4};
    uint8_t dst[] = {0xEE, 0xEE, 0xEE, 0xEE, 0xEE, 0xEE};
    const uint8_t expected[] = {1, 2, 3, 4, 0xEE, 0xEE};
    EXPECT(memcpy(dst, src, sizeof(src)) == dst);
    EXPECT(equals(dst, expected));
}

KTEST(Memcpy, zero_length_copies_nothing) {
    const uint8_t src[] = {1, 2};
    uint8_t dst[] = {0xEE, 0xEE};
    const uint8_t expected[] = {0xEE, 0xEE};
    EXPECT(memcpy(dst, src, 0) == dst);
    EXPECT(equals(dst, expected));
}

KTEST(Memmove, copies_non_overlapping_buffers) {
    const char src[] = "viking";
    char dst[] = "------";
    EXPECT(memmove(dst, src, 6) == dst);
    EXPECT(equals(dst, "viking"));
}

KTEST(Memmove, overlap_with_destination_after_source) {
    char buffer[] = "abcdefgh";
    EXPECT(memmove(buffer + 2, buffer, 5) == buffer + 2);
    EXPECT(equals(buffer, "ababcdeh"));
}

KTEST(Memmove, overlap_with_destination_before_source) {
    char buffer[] = "abcdefgh";
    EXPECT(memmove(buffer, buffer + 2, 5) == buffer);
    EXPECT(equals(buffer, "cdefgfgh"));
}

KTEST(Memmove, same_source_and_destination) {
    char buffer[] = "abcdefgh";
    EXPECT(memmove(buffer, buffer, 8) == buffer);
    EXPECT(equals(buffer, "abcdefgh"));
}

KTEST(Memset, fills_exactly_n_bytes) {
    uint8_t buffer[] = {0xEE, 0xEE, 0xEE, 0xEE, 0xEE};
    const uint8_t expected[] = {0xEE, 0x5A, 0x5A, 0x5A, 0xEE};
    EXPECT(memset(buffer + 1, 0x5A, 3) == buffer + 1);
    EXPECT(equals(buffer, expected));
}

KTEST(Memset, converts_value_to_unsigned_char) {
    uint8_t buffer[] = {0, 0};
    memset(buffer, 0x1AB, 1); // NOLINT(bugprone-suspicious-memset-usage): truncation is under test
    memset(buffer + 1, -1, 1);
    const uint8_t expected[] = {0xAB, 0xFF};
    EXPECT(equals(buffer, expected));
}

KTEST(Memset, zero_length_writes_nothing) {
    uint8_t buffer[] = {0xEE};
    const uint8_t expected[] = {0xEE};
    EXPECT(memset(buffer, 0, 0) == buffer);
    EXPECT(equals(buffer, expected));
}

KTEST(Strlen, empty_string) {
    EXPECT(strlen("") == 0);
}

KTEST(Strlen, counts_up_to_terminator) {
    EXPECT(strlen("viking") == 6);
}

KTEST(Strlen, stops_at_first_terminator) {
    const char text[] = {'a', 'b', '\0', 'c', 'd', '\0'};
    EXPECT(strlen(text) == 2);
}

KTEST(Strlen, long_string) {
    char text[300];
    for (size_t i = 0; i < sizeof(text) - 1; ++i) {
        text[i] = 'x';
    }
    text[sizeof(text) - 1] = '\0';
    EXPECT(strlen(text) == 299);
}

#pragma once
#include <stddef.h>

namespace kstd {

template <typename T, size_t N>
struct Array {
    static_assert(N > 0, "kstd::Array does not support zero size");

    constexpr T& operator[](size_t index) noexcept { return elements[index]; }
    constexpr const T& operator[](size_t index) const noexcept { return elements[index]; }

    [[nodiscard]] constexpr size_t size() const noexcept { return N; }
    [[nodiscard]] constexpr T* data() noexcept { return elements; }
    [[nodiscard]] constexpr const T* data() const noexcept { return elements; }

    [[nodiscard]] constexpr T* begin() noexcept { return elements; }
    [[nodiscard]] constexpr T* end() noexcept { return elements + N; }
    [[nodiscard]] constexpr const T* begin() const noexcept { return elements; }
    [[nodiscard]] constexpr const T* end() const noexcept { return elements + N; }

    T elements[N];
};

} // namespace kstd

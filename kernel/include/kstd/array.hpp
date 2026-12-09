#pragma once
#include <stddef.h>

namespace kstd {

template <typename T, size_t N>
class Array {
public:
    constexpr T& operator[](size_t index) noexcept;
    constexpr const T& operator[](size_t index) const noexcept;

    constexpr size_t size() const noexcept;
    constexpr T* data() noexcept;
    constexpr const T* data() const noexcept;
private:
    T array_[N];
};

}

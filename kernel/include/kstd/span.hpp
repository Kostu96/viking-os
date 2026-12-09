#pragma once
#include <stddef.h>

namespace kstd {

template <typename T>
class Span {
public:
    constexpr Span() = default;

    constexpr Span(T* ptr, size_t size) noexcept :
        ptr_(ptr), size_(size) {}

    template <typename U>
    constexpr Span(Span<U> other) noexcept :
        ptr_(other.data()), size_(other.size()) {}

    constexpr size_t size() const noexcept { return size_; }
    constexpr T* data() const noexcept { return ptr_; }

    constexpr T& operator[](size_t idx) const noexcept { return *(data() + idx); }

    constexpr T* begin() const noexcept { return ptr_; }
    constexpr T* end() const noexcept { return ptr_ == nullptr ? nullptr : ptr_ + size_; }
private:
    T* ptr_ = nullptr;
    size_t size_ = 0;
};

}

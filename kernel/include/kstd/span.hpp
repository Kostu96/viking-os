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
        requires requires(U (*from)[], void (*to)(T (*)[])) { to(from); }
    constexpr Span(Span<U> other) noexcept : // NOLINT(google-explicit-constructor)
        ptr_(other.data()), size_(other.size()) {}

    [[nodiscard]] constexpr size_t size() const noexcept { return size_; }
    [[nodiscard]] constexpr T* data() const noexcept { return ptr_; }

    constexpr T& operator[](size_t idx) const noexcept { return *(data() + idx); }

    [[nodiscard]] constexpr T* begin() const noexcept { return ptr_; }
    [[nodiscard]] constexpr T* end() const noexcept { return ptr_ == nullptr ? nullptr : ptr_ + size_; }
private:
    T* ptr_ = nullptr;
    size_t size_ = 0;
};

} // namespace kstd

#pragma once
#include "alloy/core/core.hpp"

#include <type_traits>
#include <utility>
#include <cstring>

namespace alloy {
template<class T, class... Args>
    requires(!std::is_array_v<T> && std::is_constructible_v<T, Args...>)
constexpr auto construct_at(T* ptr, Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args...>) -> T* {
    return ::new (static_cast<void*>(ptr)) T(std::forward<Args>(args)...);
}

template<class T>
    requires(!std::is_array_v<T> && std::is_destructible_v<T>)
constexpr void destroy_at(T* ptr) noexcept(std::is_nothrow_destructible_v<T>) {
    ptr->~T();
}

template<alloy::trivially_relocatable T>
    requires(!std::is_const_v<T>)
void relocate_n(T* dst, T* src, size_t count) noexcept {
    if (count != 0) {
        std::memcpy(static_cast<void*>(dst), static_cast<const void*>(src), count * sizeof(T));
    }
}

template<alloy::trivially_relocatable T>
    requires(!std::is_const_v<T>)
void relocate_overlapping_n(T* dst, T* src, size_t count) noexcept {
    if (count != 0 && dst != src) {
        std::memmove(static_cast<void*>(dst), static_cast<const void*>(src), count * sizeof(T));
    }
}

template<class T>
[[nodiscard]] constexpr auto addressof(T& value) noexcept -> T* {
    return __builtin_addressof(value);
}
} // namespace alloy
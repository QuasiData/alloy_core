#pragma once
#include <type_traits>
#include <utility>

namespace alloy {
template<class T, class... Args>
    requires (!std::is_array_v<T> &&
              std::is_constructible_v<T, Args...>)
constexpr auto construct_at(T* ptr, Args&&... args)
    noexcept(std::is_nothrow_constructible_v<T, Args...>) -> T*
{
    return ::new (static_cast<void*>(ptr))
        T(std::forward<Args>(args)...);
}

template<class T>
    requires (!std::is_array_v<T> &&
              std::is_destructible_v<T>)
constexpr void destroy_at(T* ptr)
    noexcept(std::is_nothrow_destructible_v<T>)
{
    ptr->~T();
}

template<class T>
[[nodiscard]] constexpr auto addressof(T& value) noexcept -> T* {
    return __builtin_addressof(value);
}
} // namespace alloy
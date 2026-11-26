#pragma once
#include <concepts>
#include <type_traits>
#include <utility>

#if defined(_MSC_VER) && __has_cpp_attribute(msvc::no_unique_address)
#    define ALLOY_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
#    define ALLOY_NO_UNIQUE_ADDRESS [[no_unique_address]]
#else
#    define ALLOY_NO_UNIQUE_ADDRESS
#endif

namespace alloy {
template<class T>
inline constexpr bool is_trivially_relocatable =
    !std::is_volatile_v<T> && std::is_object_v<T> && (std::is_trivially_copyable_v<T> || requires {
        requires std::same_as<typename std::remove_cv_t<T>::is_trivially_relocatable, void>;
    });

template<class T, class U>
inline constexpr bool is_trivially_relocatable<std::pair<T, U>> =
    is_trivially_relocatable<T> && is_trivially_relocatable<U>;

template<class T>
concept trivially_relocatable = is_trivially_relocatable<T>;

template<class T>
concept relocatable =
    std::is_nothrow_destructible_v<T> && (trivially_relocatable<T> || std::is_move_constructible_v<T>);
} // namespace alloy

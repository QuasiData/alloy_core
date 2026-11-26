#pragma once

#include <utility>

namespace alloy {
template<class T = void>
struct equal_to {
    [[nodiscard]] constexpr auto operator()(const T& lhs, const T& rhs) const
        noexcept(noexcept(static_cast<bool>(lhs == rhs))) -> bool
        requires requires { static_cast<bool>(lhs == rhs); }
    {
        return static_cast<bool>(lhs == rhs);
    }
};

template<>
struct equal_to<void> {
    using is_transparent = void;

    template<class L, class R>
        requires requires(L&& lhs, R&& rhs) { std::forward<L>(lhs) == std::forward<R>(rhs); }
    [[nodiscard]] constexpr auto operator()(L&& lhs, R&& rhs) const
        noexcept(noexcept(std::forward<L>(lhs) == std::forward<R>(rhs))) -> decltype(auto) {
        return std::forward<L>(lhs) == std::forward<R>(rhs);
    }
};
} // namespace alloy
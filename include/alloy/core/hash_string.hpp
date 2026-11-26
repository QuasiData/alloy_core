#pragma once

#include "alloy/core/hash.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>

namespace alloy {
namespace hashing {
    template<typename Char>
    [[nodiscard]] constexpr auto hash_string(std::basic_string_view<Char> str) noexcept -> size_t {
        constexpr uint64_t offset = 14695981039346656037ULL;
        constexpr uint64_t prime = 1099511628211ULL;

        uint64_t h = offset;

        for (const auto ch : str) {
            using unsigned_char = std::make_unsigned_t<Char>;

            h ^= static_cast<uint64_t>(static_cast<unsigned_char>(ch));

            h *= prime;
        }

        return static_cast<size_t>(mix64(h));
    }

} // namespace hashing

template<typename Char>
struct hash<std::basic_string_view<Char>> {
    using is_avalanching = void;
    using is_transparent = void;

    [[nodiscard]] constexpr auto operator()(std::basic_string_view<Char> str) const noexcept -> size_t {
        return hashing::hash_string(str);
    }
};

template<typename Char, typename Alloc>
struct hash<std::basic_string<Char, std::char_traits<Char>, Alloc>> : hash<std::basic_string_view<Char>> {};
} // namespace alloy
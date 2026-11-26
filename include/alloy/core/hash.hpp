#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <bit>
#include <limits>

namespace alloy::hashing {
template<typename H>
concept avalanching_hash = requires { typename H::is_avalanching; };

template<typename H>
concept transparent = requires { typename H::is_transparent; };

[[nodiscard]] constexpr auto mix64(uint64_t x) noexcept -> uint64_t {
    x ^= x >> 30ULL;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27ULL;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31ULL;

    return x;
}

[[nodiscard]] constexpr auto mix32(uint32_t x) noexcept -> uint32_t {
    x ^= x >> 16U;
    x *= 0x7feb352dU;
    x ^= x >> 15U;
    x *= 0x846ca68bU;
    x ^= x >> 16U;

    return x;
}

[[nodiscard]] constexpr auto mix_hash(size_t x) noexcept -> size_t {
    static_assert(sizeof(size_t) == 8 || sizeof(size_t) == 4);

    if constexpr (sizeof(size_t) == 8) {
        return mix64(x);
    } else {
        return mix32(static_cast<uint32_t>(x));
    }
}

template<typename H, typename K>
    requires requires(const H& hash, const K& key) { static_cast<size_t>(hash(key)); }
[[nodiscard]] constexpr auto hash_key(const H& hash, const K& key) noexcept(noexcept(static_cast<size_t>(hash(key))))
    -> size_t {
    const auto h = static_cast<size_t>(hash(key));

    if constexpr (avalanching_hash<H>) {
        return h;
    } else {
        return mix_hash(h);
    }
}

template<class H, class K>
concept hashable_with = requires(const H& hash, const K& key) {
    { hash(key) } -> std::convertible_to<size_t>;
};
} // namespace alloy::hashing

namespace alloy {
template<typename T>
struct hash {};

template<typename T>
    requires std::is_integral_v<T> && (sizeof(T) <= sizeof(uint64_t))
struct hash<T> {
    using is_avalanching = void;

    [[nodiscard]] constexpr auto operator()(T value) const noexcept -> size_t {
        if constexpr (sizeof(T) <= sizeof(size_t)) {
            return hashing::mix_hash(static_cast<size_t>(value));
        } else {
            return static_cast<size_t>(hashing::mix64(static_cast<uint64_t>(value)));
        }
    }
};

template<typename T>
    requires std::is_enum_v<T>
struct hash<T> {
    using is_avalanching = void;

    [[nodiscard]] constexpr auto operator()(T value) const noexcept -> size_t {
        using underlying_type = std::underlying_type_t<T>;

        return hash<underlying_type>{}(static_cast<underlying_type>(value));
    }
};

template<typename T>
    requires std::is_object_v<T> || std::is_void_v<T>
struct hash<T*> {
    using is_avalanching = void;

    [[nodiscard]] auto operator()(T* ptr) const noexcept -> size_t {
        return hash<uintptr_t>{}(reinterpret_cast<uintptr_t>(ptr));
    }
};

template<typename T>
    requires std::is_floating_point_v<T> && std::numeric_limits<T>::is_iec559 &&
             ((sizeof(T) == sizeof(uint32_t) && std::numeric_limits<T>::digits == 24) ||
              (sizeof(T) == sizeof(uint64_t) && std::numeric_limits<T>::digits == 53))
struct hash<T> {
    using is_avalanching = void;

    [[nodiscard]] constexpr auto operator()(T value) const noexcept -> size_t {
        if (value == T{0}) {
            return 0;
        }

        if constexpr (sizeof(T) == sizeof(uint32_t)) {
            return hash<uint32_t>{}(std::bit_cast<uint32_t>(value));
        } else {
            return hash<uint64_t>{}(std::bit_cast<uint64_t>(value));
        }
    }
};
} // namespace alloy
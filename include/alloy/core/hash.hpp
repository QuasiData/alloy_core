#pragma once

#include <cstddef>
#include <cstdint>

namespace alloy::hash {

template<typename H>
concept avalanching_hash = requires { typename H::is_avalanching; };

template<typename H>
concept transparent = requires { typename H::is_transparent; };

[[nodiscard]] constexpr auto mix64(uint64_t x) noexcept -> uint64_t {
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;

    return x;
}

[[nodiscard]] constexpr auto mix32(uint32_t x) noexcept -> uint32_t {
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;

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
[[nodiscard]] constexpr auto hash_key(const H& hash, const K& key) noexcept(noexcept(static_cast<size_t>(hash(key))))
    -> size_t {
    const auto h = static_cast<size_t>(hash(key));

    if constexpr (avalanching_hash<H>) {
        return h;
    } else {
        return mix_hash(h);
    }
}

} // namespace alloy::hash
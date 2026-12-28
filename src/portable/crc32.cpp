// CRC-32 (implementation). Contract and provenance: include/d3priv/crc32.hpp.

#include "d3priv/crc32.hpp"

#include <array>

namespace d3priv {
namespace {

// Reflected table of polynomial 0xEDB88320, generated at compile time.
// It is the same one the executable carries at 0x141184a10, but built here, without
// copying bytes from the game.
constexpr std::array<std::uint32_t, 256> make_table() {
    std::array<std::uint32_t, 256> t{};
    for (std::uint32_t n = 0; n < 256; ++n) {
        std::uint32_t c = n;
        for (int k = 0; k < 8; ++k) c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
        t[n] = c;
    }
    return t;
}

constexpr auto kTable = make_table();

}  // namespace

std::uint32_t crc32_update(std::uint32_t seed, const void* data, std::size_t len) noexcept {
    // zlib form, identical to the original routine (0x140c24b70): inverts the seed on
    // input (f7 d1 = not ecx), processes byte by byte with the reflected table and
    // inverts again on output. Confirmed in the disassembly (REA).
    // Size 0 returns the seed (~~seed): covers data == nullptr && len == 0.
    const auto* p = static_cast<const unsigned char*>(data);
    std::uint32_t crc = ~seed;
    for (std::size_t i = 0; i < len; ++i) crc = kTable[(crc ^ p[i]) & 0xFFu] ^ (crc >> 8);
    return ~crc;
}

std::uint32_t crc32(const void* data, std::size_t len) noexcept {
    // zlib convention: start with crc = 0 (the inversion happens inside crc32_update).
    return crc32_update(0u, data, len);
}

}  // namespace d3priv

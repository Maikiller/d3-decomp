// Name hashes (implementation). Contract and provenance: d3priv/hash_nome.hpp.

#include "d3priv/hash_nome.hpp"

namespace d3priv {

std::uint32_t hash_nome(const char* s) noexcept {
    // 0x14017da10: h = h*33 + (int8_t)c, signed byte, no conversion.
    std::uint32_t h = 0;
    for (; *s; ++s)
        h = h * 33u + static_cast<std::uint32_t>(static_cast<std::int8_t>(*s));
    return h;
}

std::uint32_t hash_nome_minusculo(const char* s) noexcept {
    // 0x140189aa0: same, but lowercases ONLY A–Z (SUB 0x41; CMP 0x19; CMOVA),
    // then sign-extends the already converted byte.
    std::uint32_t h = 0;
    for (; *s; ++s) {
        const auto c = static_cast<std::uint8_t>(*s);
        const auto lc = static_cast<std::uint8_t>((static_cast<std::uint8_t>(c - 'A') <= 25u)
                                                      ? c + 0x20
                                                      : c);
        h = h * 33u + static_cast<std::uint32_t>(static_cast<std::int8_t>(lc));
    }
    return h;
}

}  // namespace d3priv

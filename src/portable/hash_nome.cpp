// Hashes de nome (implementação). Contrato e proveniência: d3priv/hash_nome.hpp.

#include "d3priv/hash_nome.hpp"

namespace d3priv {

std::uint32_t hash_nome(const char* s) noexcept {
    // 0x14017da10: h = h*33 + (int8_t)c, byte com sinal, sem conversão.
    std::uint32_t h = 0;
    for (; *s; ++s)
        h = h * 33u + static_cast<std::uint32_t>(static_cast<std::int8_t>(*s));
    return h;
}

std::uint32_t hash_nome_minusculo(const char* s) noexcept {
    // 0x140189aa0: igual, mas minúscula SÓ de A–Z (SUB 0x41; CMP 0x19; CMOVA),
    // depois estende o sinal do byte já convertido.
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

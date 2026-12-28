// CRC-32 (implementação). Contrato e proveniência: include/d3priv/crc32.hpp.

#include "d3priv/crc32.hpp"

#include <array>

namespace d3priv {
namespace {

// Tabela refletida do polinômio 0xEDB88320, gerada em tempo de compilação.
// É a mesma que o executável carrega em 0x141184a10, mas construída aqui, sem
// copiar bytes do jogo.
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
    // Forma zlib, idêntica à rotina original (0x140c24b70): inverte a semente na
    // entrada (f7 d1 = not ecx), processa byte a byte com a tabela refletida e
    // inverte de novo na saída. Confirmado na desmontagem (REA).
    // Tamanho 0 devolve a semente (~~seed): cobre data == nullptr && len == 0.
    const auto* p = static_cast<const unsigned char*>(data);
    std::uint32_t crc = ~seed;
    for (std::size_t i = 0; i < len; ++i) crc = kTable[(crc ^ p[i]) & 0xFFu] ^ (crc >> 8);
    return ~crc;
}

std::uint32_t crc32(const void* data, std::size_t len) noexcept {
    // Convenção zlib: começa com crc = 0 (a inversão fica dentro de crc32_update).
    return crc32_update(0u, data, len);
}

}  // namespace d3priv

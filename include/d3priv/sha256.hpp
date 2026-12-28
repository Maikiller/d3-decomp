#pragma once

// SHA-256 portável, para a conferência de identidade do executável antes de
// qualquer troca de função (regra do PLANO: se o SHA não bater, não troca).
// Implementação própria, sem depender de CryptoAPI/OpenSSL.

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace d3priv {

using Sha256Digest = std::array<std::uint8_t, 32>;

class Sha256 {
public:
    Sha256() noexcept { reset(); }
    void reset() noexcept;
    void update(const void* data, std::size_t len) noexcept;
    [[nodiscard]] Sha256Digest finish() noexcept;  // consome o estado; chame reset() para reusar

private:
    void block(const std::uint8_t* p) noexcept;
    std::uint32_t h_[8];
    std::uint64_t total_ = 0;
    std::uint8_t buf_[64];
    std::size_t have_ = 0;
};

// Digest de um buffer inteiro.
[[nodiscard]] Sha256Digest sha256(const void* data, std::size_t len) noexcept;
// Digest de um arquivo no disco, em pedaços; vazio em caso de erro de leitura.
[[nodiscard]] bool sha256_file(const char* path, Sha256Digest& out) noexcept;
// 64 hex minúsculos.
[[nodiscard]] std::string to_hex(const Sha256Digest& d);
// Compara com uma string hex (ignora caixa); false se o tamanho não for 64.
[[nodiscard]] bool equals_hex(const Sha256Digest& d, std::string_view hex) noexcept;

}  // namespace d3priv

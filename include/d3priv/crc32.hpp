#pragma once

// CRC-32 do Diablo III 2.8.0 (x64).
//
// OFFSET: 0x140c24b70  (confirmado estaticamente: única rotina que referencia a
//                       tabela padrão de 256 entradas em 0x141184a10, gerada com o
//                       polinômio refletido 0xEDB88320).
// Nome: HIPÓTESE "crc32" até o REA confirmar protótipo, quem chama e a variante
//        exata (inversão de entrada/saída e o que faz com tamanho 0 / ponteiro nulo).
//
// Protótipo observado no prólogo (push rdi; lea rdi,[tabela]; mov r11,r8; mov r10,rdx):
//   rcx = crc corrente (semente), rdx = ponteiro de dados, r8 = tamanho em bytes.
//   Retorno (eax) = crc atualizado. A rotina parece ser um "update" encadeável.
//
// A tabela é gerada em tempo de compilação pelo próprio código (conhecimento
// público do algoritmo); nenhum byte do executável é copiado para o repositório.

#include <cstddef>
#include <cstdint>

namespace d3priv {

// Forma zlib, idêntica à rotina original: inverte a semente na entrada, processa
// com a tabela refletida e inverte na saída. Encadeável como a zlib: o retorno de
// um pedaço entra como semente do próximo (começando em 0).
[[nodiscard]] std::uint32_t crc32_update(std::uint32_t seed, const void* data, std::size_t len) noexcept;

// CRC-32 de um buffer (convenção zlib: semente inicial 0). Conveniência.
[[nodiscard]] std::uint32_t crc32(const void* data, std::size_t len) noexcept;

}  // namespace d3priv

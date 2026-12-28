#pragma once

// Dois hashes de nome do Diablo III 2.8.0 (funções do jogo, não biblioteca).
// Mesma conta h = h*33 + c; diferem só na conversão para minúscula.
//
// hash_nome          0x14017da10 (36 bytes, 28 chamadores): SEM conversão.
// hash_nome_minusculo 0x140189aa0 (61 bytes, 7 chamadores): minúscula só de A–Z.
//
// Confirmados no REA (desmontagem + chamadores). A conta de hash_nome_minusculo
// é a mesma do GBID, mas o uso em GBID é HIPÓTESE (não vimos um chamador de GBID;
// os que vimos são pontos de encaixe tipo "HP_leftWeapon").
//
// Regras fiéis à original: acumulam em uint32_t (dá a volta em 32 bits) e
// estendem o sinal do byte com int8_t explícito. NÃO tratam ponteiro nulo (a
// original não trata; quem filtra é o chamador).

#include <cstdint>

namespace d3priv {

[[nodiscard]] std::uint32_t hash_nome(const char* s) noexcept;
[[nodiscard]] std::uint32_t hash_nome_minusculo(const char* s) noexcept;

}  // namespace d3priv

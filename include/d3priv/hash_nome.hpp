#pragma once

// Two name hashes of Diablo III 2.8.0 (game functions, not a library).
// Same math h = h*33 + c; they differ only in the lowercase conversion.
//
// hash_nome          0x14017da10 (36 bytes, 28 callers): NO conversion.
// hash_nome_minusculo 0x140189aa0 (61 bytes, 7 callers): lowercases A–Z only.
//
// Confirmed in REA (disassembly + callers). The math of hash_nome_minusculo
// is the same as GBID's, but its use in GBID is a HYPOTHESIS (we saw no GBID caller;
// the ones we saw are attachment points like "HP_leftWeapon").
//
// Rules faithful to the original: accumulate in uint32_t (wraps at 32 bits) and
// sign-extend the byte with an explicit int8_t. They do NOT handle a null pointer (the
// original doesn't; the caller is the one that filters).

#include <cstdint>

namespace d3priv {

[[nodiscard]] std::uint32_t hash_nome(const char* s) noexcept;
[[nodiscard]] std::uint32_t hash_nome_minusculo(const char* s) noexcept;

}  // namespace d3priv

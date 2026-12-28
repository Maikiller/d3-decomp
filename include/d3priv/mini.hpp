#pragma once
// mini front: pure functions of range 0x360000-0x36ffff  minimap.
// Byte-for-byte vs original, validated offline (tools/mini_runner.cpp).
// Addresses without the 0x140 prefix. Names and semantics are [ASSUMPTION].
#include <cstdint>

namespace d3priv {

// ---- minimap cell grid ----
// g: +0x10 min[2], +0x18 max[2], +0x28 u8* cells, +0x30 i32 stride (width), +0x34 i32 rows.
// 0x140361110. Fraction of cells equal to 0xff.
float grade_fracao_ff(const void* g) noexcept;
// 0x1403617e0. null g -> 0; no cells -> 1; outside the grid -> 0; otherwise cell != 0.
std::int32_t grade_celula_marcada(const float* pos, const void* g) noexcept;

// ---- minimap fields ----
void mapa_zera_c90(void* m) noexcept;       // 0x140361ad0. zeroes +0xc90..+0xc9f
void mapa_reinicia_cac(void* m) noexcept;   // 0x140361af0. +0xcac = 1.0f
// 0x140361b70. obj: +0x1b8 i32 type, +0x1d8 u8 flags; def: +0x244 u8 flags.
// 0 if (!(def&4) and !(obj&2)) or if the type is in {2,0xb,0x21,0x42,0x45,0x46,0x4b}; otherwise 1.
std::int32_t mapa_objeto_aceito(const void* obj, const void* def) noexcept;

// ---- containers ----
// 0x140363860. Constructor (0x164 bytes, 3 blocks with self-pointers). Returns o.
void* mapa_estado_constroi(void* o) noexcept;
// 0x1403646e0. List at c+0x10; node: +0x08 id, +0x48 next. Returns the node or null.
void* lista_busca_por_id(const void* c, std::uint32_t id) noexcept;
void marcador_modo1(void* o, std::uint32_t a, std::uint32_t b) noexcept;  // 0x140364bf0
void marcador_modo2(void* o, std::uint32_t a) noexcept;                   // 0x140364c00
// 0x140364c10. Nested lists: 1 if any item has +0x30 != -1.
std::int32_t lista_tem_item_valido(const void* c) noexcept;

}  // namespace d3priv

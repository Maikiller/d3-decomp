// PURE-CORE batch 2: pure leaves for ribbon/tables of 0x1405dxxxx and direct helpers, from
// D3 2.8.0 x64. Ported from the assembly; validated by tools/fita_a_runner. Names and semantics
// are [ASSUMPTION]; signature, layout and read/write order come from the assembly [PROOF].
#ifndef D3PRIV_FITA_A_HPP
#define D3PRIV_FITA_A_HPP

#include <cstdint>

namespace d3priv {

// ---- ribbon (0x54-byte vertices: pos, +0xc normal, +0x24 velocity, +0x40 attached u32) ----
// f: +0x48 first, +0x4c last; xf: quat, pos +0x10, scale +0x1c.
void fita_move_vertices(const void* f, void* verts, const float* xf, float peso) noexcept;  // 0x1405d0fb0
void fita_move_vertices_zera(const void* f, void* verts, const float* xf, float peso,
                             std::int32_t anexo) noexcept;                       // 0x1405d10f0
void fita_move_vertices_anexo(const void* f, void* verts, const float* xf, float peso,
                              std::int32_t anexo) noexcept;                      // 0x1405d1260
// f: +0 n, +4 nfaces, +8 faces (0x1c: normal, +0x10 a, b, c), +0x40 first free; m: +0 verts.
void fita_recalcula_normais(const void* f, void* const* m) noexcept;             // 0x1405d1ac0
// f: +0x38 weight, +0x3c force, +0x268 attachments (0x58: previous xf, current xf +0x20), +0x270 n.
std::int32_t fita_segue_anexos(void* f, void* const* m) noexcept;                // 0x1405d2b80

// ---- color maps / tables ----
void* imagem_dupla_inicia(void* p) noexcept;                                     // 0x1405d3390
void tabela_grade_inicia(void* t) noexcept;                                      // 0x1405d3830 (156 u32 at +0x80)
std::uint32_t tabela_grade_le(const void* t, std::int32_t k) noexcept;           // 0x1405d3810
std::int32_t tabela_grade_posicao(const void* t, std::int32_t k, std::uint32_t* cl) noexcept;  // 0x1405d3c20
void tabela_tecla_inicia(void* t) noexcept;                                      // 0x1405d5c50 (156 u32 at +0x30)
std::int32_t tabela_tecla_le(const void* t, std::int32_t k, std::uint32_t* v) noexcept;  // 0x1405d5c20
// 0.5 window around t: sums color (+0xc rgb) over the columns inside it.
void imagem_onda_horizontal(std::uint8_t* img, float t, const void* cor) noexcept;  // 0x1405d4f30
// s: +0x10 head of std::map<i32, float> (value at +0x1c).
void imagem_onda_mapa(const void* s, std::uint8_t* img, float t, const void* cor) noexcept;  // 0x1405d63e0
// Index into table 0x14106c8c0 (stride 0x18); the original returns the row pointer and does not
// terminate if the code doesn't exist. Here: -1.
std::int32_t evento_indice(std::int32_t codigo) noexcept;                        // 0x1405dad10
void pano_descreve_buffers(void* out, const void* p, const void* def) noexcept;  // 0x1405d66a0

// ---- default values of *GroupDef (the 1st argument of the original is not used) ----
void padrao_ambient_sound_group(void* d) noexcept;                               // 0x1405d0d10
void padrao_explosion_group(void* d) noexcept;                                   // 0x1405d0e10
void padrao_cloth_group(void* d) noexcept;                                       // 0x1405d32d0
void padrao_animation2d_group(void* d) noexcept;                                 // 0x1405d9660

// ---- keys / hash table ----
bool id96_igual(const void* a, const void* b) noexcept;                          // 0x1406e81e0
bool id128_igual(const void* a, const void* b) noexcept;                         // 0x1406e81b0
// s: +0 rep* (+8 size), +8 text.
bool texto_rep_igual(const void* a, const void* b) noexcept;                     // 0x14017dc50
// k: +8 type (1: id128 +0x18 or text +0x28; 2: id96 +0xc).
bool chave_variante_igual(const void* a, const void* b) noexcept;                // 0x140525e20
// it: {node, bucket, end}; advances to the key (node+0x20 or node+8) or to end; copies into out.
void* hash_procura_de_20(void* out, void* it, const void* fim, const void* chave) noexcept;  // 0x1405df3f0
void* hash_procura_de_08(void* out, void* it, const void* fim, const void* chave) noexcept;  // 0x1405df4b0
bool mapa_u64_contem(const void* m, std::uint64_t chave) noexcept;               // 0x1405dcaa0
bool evento_rolagem_aceito(std::int32_t ev) noexcept;                            // 0x1405d89a0

}  // namespace d3priv

#endif

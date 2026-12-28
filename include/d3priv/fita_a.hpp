// PURAS-CORE lote 2: folhas puras de fita/tabelas de 0x1405dxxxx e auxiliares diretas, do
// D3 2.8.0 x64. Portadas do assembly; validadas por tools/fita_a_runner. Nomes e semantica
// sao [SUPOSICAO]; assinatura, layout e ordem de leitura/escrita vem do assembly [PROVA].
#ifndef D3PRIV_FITA_A_HPP
#define D3PRIV_FITA_A_HPP

#include <cstdint>

namespace d3priv {

// ---- fita (vertices de 0x54 bytes: pos, +0xc normal, +0x24 velocidade, +0x40 u32 anexo) ----
// f: +0x48 primeiro, +0x4c ultimo; xf: quat, pos +0x10, escala +0x1c.
void fita_move_vertices(const void* f, void* verts, const float* xf, float peso) noexcept;  // 0x1405d0fb0
void fita_move_vertices_zera(const void* f, void* verts, const float* xf, float peso,
                             std::int32_t anexo) noexcept;                       // 0x1405d10f0
void fita_move_vertices_anexo(const void* f, void* verts, const float* xf, float peso,
                              std::int32_t anexo) noexcept;                      // 0x1405d1260
// f: +0 n, +4 nfaces, +8 faces (0x1c: normal, +0x10 a, b, c), +0x40 primeiro livre; m: +0 verts.
void fita_recalcula_normais(const void* f, void* const* m) noexcept;             // 0x1405d1ac0
// f: +0x38 peso, +0x3c forca, +0x268 anexos (0x58: xf anterior, xf atual +0x20), +0x270 n.
std::int32_t fita_segue_anexos(void* f, void* const* m) noexcept;                // 0x1405d2b80

// ---- mapas de cor / tabelas ----
void* imagem_dupla_inicia(void* p) noexcept;                                     // 0x1405d3390
void tabela_grade_inicia(void* t) noexcept;                                      // 0x1405d3830 (156 u32 em +0x80)
std::uint32_t tabela_grade_le(const void* t, std::int32_t k) noexcept;           // 0x1405d3810
std::int32_t tabela_grade_posicao(const void* t, std::int32_t k, std::uint32_t* cl) noexcept;  // 0x1405d3c20
void tabela_tecla_inicia(void* t) noexcept;                                      // 0x1405d5c50 (156 u32 em +0x30)
std::int32_t tabela_tecla_le(const void* t, std::int32_t k, std::uint32_t* v) noexcept;  // 0x1405d5c20
// Janela de 0.5 em torno de t: soma cor (+0xc rgb) nas colunas dentro dela.
void imagem_onda_horizontal(std::uint8_t* img, float t, const void* cor) noexcept;  // 0x1405d4f30
// s: +0x10 cabeca de std::map<i32, float> (valor em +0x1c).
void imagem_onda_mapa(const void* s, std::uint8_t* img, float t, const void* cor) noexcept;  // 0x1405d63e0
// Indice na tabela 0x14106c8c0 (passo 0x18); a original devolve o ponteiro da linha e nao
// termina se o codigo nao existir. Aqui: -1.
std::int32_t evento_indice(std::int32_t codigo) noexcept;                        // 0x1405dad10
void pano_descreve_buffers(void* out, const void* p, const void* def) noexcept;  // 0x1405d66a0

// ---- valores padrao de *GroupDef (o 1o argumento da original nao e usado) ----
void padrao_ambient_sound_group(void* d) noexcept;                               // 0x1405d0d10
void padrao_explosion_group(void* d) noexcept;                                   // 0x1405d0e10
void padrao_cloth_group(void* d) noexcept;                                       // 0x1405d32d0
void padrao_animation2d_group(void* d) noexcept;                                 // 0x1405d9660

// ---- chaves / tabela hash ----
bool id96_igual(const void* a, const void* b) noexcept;                          // 0x1406e81e0
bool id128_igual(const void* a, const void* b) noexcept;                         // 0x1406e81b0
// s: +0 rep* (+8 tamanho), +8 texto.
bool texto_rep_igual(const void* a, const void* b) noexcept;                     // 0x14017dc50
// k: +8 tipo (1: id128 +0x18 ou texto +0x28; 2: id96 +0xc).
bool chave_variante_igual(const void* a, const void* b) noexcept;                // 0x140525e20
// it: {no, balde, fim}; avanca ate a chave (no+0x20 ou no+8) ou ate fim; copia em out.
void* hash_procura_de_20(void* out, void* it, const void* fim, const void* chave) noexcept;  // 0x1405df3f0
void* hash_procura_de_08(void* out, void* it, const void* fim, const void* chave) noexcept;  // 0x1405df4b0
bool mapa_u64_contem(const void* m, std::uint64_t chave) noexcept;               // 0x1405dcaa0
bool evento_rolagem_aceito(std::int32_t ev) noexcept;                            // 0x1405d89a0

}  // namespace d3priv

#endif

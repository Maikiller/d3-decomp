// Fase 3 RND-2: folhas puras de render/util do D3 2.8.0 x64 (exe SHA 753d5f79...).
// Portadas do assembly; validadas por tools/rndb_runner. Nomes e semântica são
// sugestões; assinatura, layout e ordem de leitura/escrita vêm do assembly.
// Structs são passadas como ponteiro cru + deslocamento (layout não confirmado).

#ifndef D3PRIV_RND_B_HPP
#define D3PRIV_RND_B_HPP

#include <xmmintrin.h>

#include <cstdint>

#include "d3priv/rnd_a.hpp"  // TanfFn

namespace d3priv {

// ---- 2D: círculo, retângulo, raio ----
// 0x1408f4340. circ = x,y,r. Escreve perto[2] e *d2; devolve 0 (fora) ou a borda 1..4.
std::int32_t circulo_contra_ret2d(const float* circ, const float* mn, const float* mx, float* d2,
                                  float* perto) noexcept;
// 0x1408f4260. Move p para a borda mais próxima; devolve 1..4 (x-, x+, y-, y+).
std::int32_t ret2d_borda_mais_proxima(float* p, const float* mn, const float* mx) noexcept;
// 0x1408e5b80. Retângulo centrado na origem, meia = meias-extensões.
std::int32_t circulo_toca_ret_centrado(const float* circ, const float* meia) noexcept;
// 0x1408f4530.
std::int32_t raio_circulo_2d_t(const float* orig, const float* dir, const float* circ,
                               float* t) noexcept;
// 0x1408f5100. face só é escrita quando *tmin sobe.
std::int32_t slab_1d(float o, float d, float mn, float mx, float* tmin, float* tmax,
                     std::int32_t* face, std::int32_t base_face) noexcept;
// 0x1408f43b0. Os quatro vec2 vão POR VALOR (8 bytes em registrador na original).
std::int32_t raio_ret2d(const float* o, const float* d, const float* mn, const float* mx,
                        float* t, float* out) noexcept;

// ---- distância / escalares ----
float dist3(const float* a, const float* b) noexcept;           // 0x140834d20
float dist3_quadrada(const float* a, const float* b) noexcept;  // 0x140834d60
float dist2d(const float* a, const float* b) noexcept;          // 0x140834e90
// 0x1403cad80. r: +0x34 início, +0x38 duração, +0x3c a, +0x40 b.
float rampa_lerp(float t, const float* r) noexcept;
// 0x14059cc20.
void raio_envolvente_acumula(float* maximo, const float* c, float r, float escala,
                             const float* ref) noexcept;
// 0x140586b40. m: +0 valor, +4 máximo, +8 saída, +0xc i32 modo, +0x10 i32 trava.
void medidor_uv(void* m, const void* faixa, float a, float b) noexcept;
std::int32_t medidor_visivel(const void* m, const void* faixa) noexcept;  // 0x140586bf0
float escala_ui(std::uint32_t v, float k) noexcept;                       // 0x140376b40
std::int32_t acumula_satura(float* s) noexcept;                           // 0x1403b64b0
float razao_com_tempo(float a, std::int32_t n) noexcept;                  // 0x1407ddf70
// 0x140d0d8e0. out nulo -> 0x1f; senão 0.
std::int32_t curva_de_queda(std::int32_t modo, float d, float mn, float mx, float* out,
                            float k) noexcept;
// 0x140d1f830. o: +0x10..0x20 atual[5], +0x30 i32 passos, +0x34..0x44 alvo[5],
// +0x48..0x58 delta[5], +0x00..0x0c derivados.
void interpolacao_prepara(void* o, std::int32_t passos) noexcept;
__m128 floor_ps4(__m128 x) noexcept;  // 0x140f43ec0 (vetor em xmm0)

// ---- grade / retângulo / UI ----
// 0x140362a30 / 0x140362ac0. g: +0x10 min[2], +0x18 max[2], +0x30 i32 ny, +0x34 i32 nx.
// Saída trocada: x em out[1].
void mundo_para_celula(const void* g, const float* p, void* out_i32x2) noexcept;
void mundo_para_celula_f(const void* g, float x, float y, float* out) noexcept;
void ret_de_pos_tamanho(float* out, float x, float y, float w, float h,
                        const float* off) noexcept;  // 0x1401e2c70
// 0x1401f06b0. O 1º argumento da original (rcx) não é usado.
void ret_soma_offset(const float* a, const float* c, const float* b, float* out) noexcept;
// 0x14037d050. Monta 4 vértices de 0x2c bytes. O 5º argumento não é usado.
// ret: floats [0]=x0 [1]=y0 [2]=x1 [3] e [5] dão a altura. uv1/uv2: 4 pares.
void ui_monta_quad(void* verts, const float* ret, const void* uv1, const void* uv2,
                   const std::uint8_t* cor1, const std::uint8_t* cor2, float desloc, float z,
                   std::int32_t inverte_x, std::int32_t inverte_y) noexcept;

// ---- vértices / matriz / câmera ----
// 0x140584560. src e dst: passo 12 bytes; idx: passo 0x18 (1º campo i32);
// pal: matrizes de 64 bytes, vetor-linha.
void skin_transforma_pontos(const float* src, std::int32_t n, const void* idx, const float* pal,
                            float* dst) noexcept;
float* mat4_copia(float* out, const float* m) noexcept;  // 0x14018ca00
// 0x1404f93f0 / 0x1404f9570. cam (ponteiro em bytes/4): +0x80..0x8c plano próximo/
// distante, +0x190 projeção, +0x1d0 projeção base, +0x22c/+0x230 i32 subpixel.
void camera_monta_ortho(float* cam, float h, float aspecto, float zn, float zf,
                        const float* escala, const float* desloc) noexcept;
void camera_monta_perspectiva(float* cam, float fovy, float aspecto, float zn, float zf,
                              const float* escala, const float* desloc, TanfFn tanf_fn) noexcept;

// ---- serialização / RNG / hash / texto ----
// 0x140188d20. v: +0 valor, +0x20 i32 tag (1 i32, 2 u32, 3 i64, 4 u64, outro f32).
float variante_para_f32(const void* v) noexcept;
std::uint32_t rng_mwc(std::uint32_t* s) noexcept;  // 0x140189c10
// 0x140188b00. faixa: +0x20 lo, +0x28 hi, +0x30 bit 0x10.
void rng_faixa_f32(float* out, const void* faixa, std::uint32_t* s) noexcept;
std::uint32_t fnv1a_u32(std::uint32_t v) noexcept;            // 0x140175420
std::uint32_t hash_mistura_u32(std::uint32_t* s) noexcept;    // 0x140ac0140
// 0x140af8980. LEB128; devolve o fim.
std::uint8_t* varint_grava(std::uint64_t v, std::uint8_t* out) noexcept;
std::uint64_t u64_be_le(const std::uint8_t* p) noexcept;      // 0x140bfd5f0
// 0x140c1b830. Devolve 0 (1 unidade), 2 (par: chamar de novo) ou 3 (inválido).
std::int32_t utf32_para_utf16(std::uint32_t cp, std::uint16_t* out, std::uint32_t* est) noexcept;

}  // namespace d3priv

#endif

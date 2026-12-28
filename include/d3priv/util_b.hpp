// Phase 3 SWEEP-2: 33 pure leaves of batch 2 of the sweep (text/bits, cloth,
// transform, geometry, timer/RNG, image, ribbon, animation curves)
// of D3 2.8.0 x64 (exe SHA 753d5f79...). Ported from the assembly; validated by
// tools/utilb_runner. Names and semantics are [ASSUMPTION]; signature, layout and
// read/write order come from the assembly [PROOF]. Structs: raw pointer + offset.

#ifndef D3PRIV_UTIL_B_HPP
#define D3PRIV_UTIL_B_HPP

#include <cstdint>

namespace d3priv {

// ---- text / bits ----
// 0x140c1daa0. Returns the length; only writes (without NUL) if cap >= length.
std::int64_t i32_para_texto(char* out, std::uint64_t cap, std::int32_t v) noexcept;
// 0x14015ec80. b: +0 u8* data, +8 u32 limit in bits. false if bitpos+nbits (u32) > limit.
bool bits_copia_para_buffer(void* b, std::uint32_t bitpos, std::uint32_t nbits,
                            const std::uint8_t* src) noexcept;

// ---- cloth ----
// 0x1404d1660. p: +0x14 n; +0xc7c + 32*i: a[3], b[3]; +0x5c50 previous normal.
std::int32_t pano_normal_de_vertice(void* p, std::int32_t i, float* out) noexcept;
void pano_area_normal(void* p, std::int32_t i, float* out) noexcept;  // 0x1404d19e0
// 0x1404d5600. p: +0x30 pairs (stride 0x18: a*, b*, float rest), +0x38 n.
float pano_resolve_restricoes(void* p) noexcept;

// ---- transform ----
// Transform: quat[4], pos[3] (and scale at +0x1c in 0x1403aacb0).
float* transform_inverte(const float* t, float* out) noexcept;         // 0x140837390
float* transform_inverte_escala(const float* t, float* out) noexcept;  // 0x1403aacb0
// 0x1403d66c0. obj: +4 pos, +0x1c8 4 dwords; s: +0x64 4 dwords.
void transform_desloca(const void* s, void* obj, const float* de, const float* para) noexcept;
// 0x1403d6730. same, rotating by q; also rotates obj+0x1a8.
void transform_aplica(const void* s, void* obj, const float* de, const float* para,
                      const float* q) noexcept;

// ---- geometry ----
// 0x1408e6f00. p: A +0x10, B +0x1c, C +0x5c; outputs +0x2c, +0x30, +0x34.
void segmento_prepara(void* p) noexcept;
// 0x1407cfd30. desc: u16 axis, +4 plane, +8 min, +0xc max. The 1st argument is not used.
std::int32_t raio_cruza_plano_eixo(const float* o, const float* d, const void* desc,
                                   float* alvo) noexcept;
// 0x1407e5600. obj: +0x2e0/+0x2e4 center, +0x2f0 radius. The 1st argument is not used.
std::int32_t alcance_predicado(const float* p, const float* q, float r,
                               const void* obj) noexcept;
// 0x1407d03c0. a: +0 ptr (reads +0x2c), +0x28, +0x2c, +0x30, +0x34, +0x38; b: +0,+4,+8,+0xc.
std::int32_t no_vizinho_no_raio(const void* a, const void* b) noexcept;
// 0x1408a3bb0. Segment p0-p1 against triangle abc.
std::int32_t triangulo_interseccao(const float* p0, const float* p1, const float* a,
                                   const float* b, const float* c, float* t,
                                   float* ponto) noexcept;

// ---- number / time / rng ----
// 0x140166060. s: double +0x10, +0x28, +0x30, +0x38, +0x40.
double fracao_de_pontuacao(double x0, double x1, const void* s) noexcept;
void media_incremental_u64(void* s, std::uint64_t v) noexcept;  // 0x140abfea0
void oscilacao_cos(void* s, std::uint32_t i) noexcept;          // 0x14027cd60 (cosf)
void rect_reduz_40pct(void* out, const float* r) noexcept;      // 0x1404c1f70
// 0x14089fa80. s: +0x18/+0x1c offset; dir 0..3.
void rect_desloca_por_direcao(const void* s, const float* r, std::uint32_t dir, float* o1,
                              float* o2) noexcept;
// 0x140923720 / 0x1409237a0.
void temporizador_avanca(const void* p, std::int64_t us, void* st, const void* cfg) noexcept;
void temporizador_avanca_razao(const void* p, std::int64_t us, const void* cfg,
                               void* st) noexcept;
// 0x140744930. obj may be null; +0x20 flags.
float rng_faixa_flags(float base, float faixa, std::uint32_t* r, const void* obj) noexcept;
// 0x140588d80. Random point in the triangle (9 floats) + unit normal.
void rng_par_normalizado(std::uint32_t* r, const float* tri, float* ponto,
                         float* normal) noexcept;

// ---- image ----
// 0x1405d5290. img: 6x22 RGBA + 6x22 u32 (marks). cor: +0xc rgb.
void imagem_soma_saturada_a(std::uint8_t* img, float t, const void* cor) noexcept;
// 0x1405d6540. s: +0x10 head of std::map<i32,float>; img: RGBA at +4, marks at +0x270.
void imagem_soma_saturada_b(const void* s, std::uint8_t* img, float t, const void* cor) noexcept;

// ---- ribbon (0x54-byte vertices) ----
// 0x1405d0e50. f: +0x48 first, +0x4c last; xf: quat, pos +0x10, scale +0x1c.
void fita_emite_vertices(const void* f, void* verts, const void* xf, float t) noexcept;
// 0x1405d1690. f: +0 n; m: +0 verts, +0xc center, +0x18 radius.
void fita_caixa_envolvente(const void* f, void* m) noexcept;
// 0x1405d2f50. f: +4 nfaces, +8 faces (0x1c), +0x10 k, +0x14 wind; m: +0 verts.
void fita_integra(const void* f, const void* m, float dt) noexcept;
// 0x1405d1de0. segs (0x1c): a[3], b[3], radius; at most 16.
void fita_tangentes(std::int32_t nseg, const float* segs, std::int32_t primeiro,
                    std::int32_t fim, void* verts) noexcept;
void fita_gera_malha(const void* f, const void* m, float dt) noexcept;  // 0x1405d2490

// ---- audio / animation ----
// 0x1406c71d0. m: +8 bands (0x5c). Returns 0x35 if n != *idx.
std::uint32_t envelope_por_amplitude(void* m, const float* in, float* out,
                                     std::uint32_t namostras, std::uint32_t n,
                                     const std::int32_t* idx) noexcept;
// 0x140586c70 (recursive; helper 0x140587220).
void curva_anim_avalia(std::int32_t no, const void* p, const float* valores, void* ctx,
                       float val, std::uint32_t anterior, float peso) noexcept;
// 0x140587500. out: quat[4], pos[3], scale; cache: 0x7c bytes; tr: +0xa0/+0xb0/+0xc0.
void curva_anim_interpola(float* out, void* cache, const void* tr, std::uint32_t j, float tempo,
                          std::int32_t frame) noexcept;

}  // namespace d3priv

#endif

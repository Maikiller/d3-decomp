// Phase 3 SWEEP-1: 30 pure leaves (hash/RNG/codec, color/curve, geometry, statistics)
// of D3 2.8.0 x64 (exe SHA 753d5f79...). Ported from the assembly; validated by
// tools/utila_runner. Names and semantics are [ASSUMPTION]; signature, layout and
// read/write order come from the assembly [PROOF]. Structs: raw pointer + offset.

#ifndef D3PRIV_UTIL_A_HPP
#define D3PRIV_UTIL_A_HPP

#include <cstddef>
#include <cstdint>

namespace d3priv {

// ---- hash / RNG / codec ----
std::uint32_t hash_fnv1a_8(const std::uint8_t* p) noexcept;  // 0x140590fc0
std::uint32_t hash_jenkins_lookup2(const std::uint8_t* k, std::uint32_t len,
                                   std::uint32_t init) noexcept;  // 0x140115180
void hash_lookup3_2(const void* k, std::size_t len, std::uint32_t* pc,
                    std::uint32_t* pb) noexcept;  // 0x1401189e0
std::uint32_t hash_lookup3_le(const void* k, std::size_t len,
                              std::uint32_t init) noexcept;  // 0x140c06e10
// 0x1401c0120. s: +0 u32 idx; +4 u32 mt[1248] (current, next); +0x1384 u32 mask.
std::uint32_t mt19937_next(std::uint32_t* s) noexcept;
// 0x1406bb140. k: +0x18, +0x1c u32; +0x20 u64; +0x28 u32. rcx of the original is not read.
std::uint64_t hash_combina_chave(const void* k) noexcept;
std::uint64_t hash_par_u64_u8(const void* p) noexcept;  // 0x140c0ead0 (same rcx)
// 0x140a044b0. false without writing if *outlen < 4*ceil(n/3). Does not put NUL.
bool base64_codifica(char* out, std::uint64_t* outlen, const std::uint8_t* in,
                     std::uint64_t n) noexcept;

// ---- color / curve / number ----
std::uint32_t cor_premultiplica_rgba(const std::uint8_t* rgba) noexcept;  // 0x1405d3c60
// 0x14051ce40. h in radians; uses the CRT fmod.
std::uint8_t* cor_hsv_para_rgb(std::uint8_t* out, double h, double s, double v) noexcept;
// 0x14057dad0. c: +0xc i32 type 0..8. r: u32[2] (rng_mwc).
float curva_amostra_aleatoria(const void* c, std::uint32_t* r) noexcept;
float rng_base_mais_faixa(std::uint32_t* r, float base, float faixa) noexcept;  // 0x140394e30
// 0x1407321e0. f: +0x20, +0x28 float; +0x30 u8 (bit 0x10). The 1st argument of the original is not used.
void rng_faixa_por_flag(float* out, const void* f, std::uint32_t* r) noexcept;
float rng_raio_anel(std::uint32_t* r, float a, float b) noexcept;  // 0x140888ce0
float fmod_positivo_float(float x, float m) noexcept;              // 0x1403d0d70
// 0x140251e50. t: h, m, s, hundredths.
std::uint64_t tempo_hmsc_para_unidades(float escala, const float* t) noexcept;
// 0x14059b8b0 (helper 0x14059b870, uses powf). c: u32 type; float k, ini, fim.
float curva_atenuacao(float x, const void* c) noexcept;
// 0x1405d6eb0. s: +4 i32 n; +0x28 output (stride 32); +0x30 points (stride 24).
void spline_catmull_rom(const void* s, std::int32_t out_i, std::int32_t seg, float t) noexcept;

// ---- geometry ----
void quat_de_vetor(float* q, const float* v) noexcept;  // 0x14059d320
// 0x140839af0. c: +0x5c radius, +0x80 used.
std::int32_t limita_alcance_2d(void* c, const std::uint64_t* de, const float* centro,
                               std::uint64_t* para, float* p) noexcept;
// 0x1408f4d50. segments ab x cd; t is only written when they cross.
std::int32_t segmento_cruza_triangulo_2d(const float* a, const float* b, const float* c,
                                         const float* d, float* t) noexcept;
float dist2_ponto_projetado(const float* a, const float* b, const float* c, const float* p,
                            const float* n) noexcept;  // 0x1401d24a0
void rect_normaliza(float* out, const float* r, const float* ref) noexcept;  // 0x140361070
// 0x1403616f0. m: +0xc80 ret2d; +0x12108 u32 mode (!=0: circle).
std::int32_t rect_ou_circulo_contem(const void* m, const float* p) noexcept;
// 0x1403628f0. m: +0xc70 ret2d; +0x120b8.. 2x3 matrix.
void mapa_transforma_ponto(const void* m, const float* in, float* out) noexcept;
// 0x1404d58d0. l: +8 node; node: +0 item, +0x10 next; item: +4 float[3]. out: center[3], radius.
void aabb_centro_de_lista(float* out, const void* l) noexcept;

// ---- statistics ----
// 0x140165a80. m: +0 i32 cap (>0), +4 i32 n, +8 double* buf, +0x10 double mean.
void media_movel_insere(void* m, const double* v) noexcept;
// 0x140a8ddf0. a: +0 double mean, +8 u64 n.
void media_incremental(void* a, const std::int64_t* v) noexcept;
// 0x140abff70. s: +0x7c/80/84 u32; +0xe0 u64 n; +0xe8 mean; +0xf0 min, +0xf8 max (double).
void estatistica_acumula(void* s, std::int64_t v, std::uint32_t peso) noexcept;
// 0x140c076c0. c: +0x38, +0x40, +0x44 u32; d: +8, +0x10, +0x18 double.
double media_ponderada_taxa(const void* c, const void* d) noexcept;

}  // namespace d3priv

#endif

// Phase 3 ANIM-1: 22 pure curve/color/time leaves of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/anima_runner.
//
// The names (functions and fields) are suggestions; the layout comes from the assembly.
// Keys (stride in bytes), in the array pointed to by Curva::chaves:
//    8: {f32 v | u8 rgba[4], f32 t}
//   12: {f32 a, f32 b, f32 t} | {i32 min, i32 max, f32 t} | {rgba min, rgba max, f32 t}
//   28: {f32 min[3], f32 max[3], f32 t}
// Note: with t before the 1st key (or n = 0) the search returns -1 and the
// evaluators read key -1, like the original.

#ifndef D3PRIV_ANIM_A_HPP
#define D3PRIV_ANIM_A_HPP

#include <cstddef>
#include <cstdint>

namespace d3priv {

struct Curva {
    std::int32_t n;       // +0x00
    float inicio_laco;    // +0x04
    float fim_laco;       // +0x08
    std::int32_t tipo;    // +0x10 (not used by these leaves)
    std::uint8_t res[12];
    const void* chaves;   // +0x20
};
static_assert(offsetof(Curva, chaves) == 0x20);

struct CacheCurva {
    std::int32_t idx;
    float t;
};

// Integer time (curva_tempo_ciclo).
struct TempoCurva {
    std::int32_t modo, t, periodo;
    float mistura, fase;
};

// Same layout, with t and periodo as float (curva_tempo_ciclo_suave).
struct TempoCurvaF {
    std::int32_t modo;
    float t, periodo, mistura, fase;
};
static_assert(offsetof(TempoCurva, fase) == 0x10 && offsetof(TempoCurvaF, fase) == 0x10);

std::int32_t round_f32_i32(float x) noexcept;                                   // 0x1401c4820
void i32_escala(float k, std::int32_t* v) noexcept;                             // 0x14057d6c0
void cor_escala(float k, std::uint8_t* rgba) noexcept;                          // 0x14057d700

std::int32_t curva_acha_chave_12(const Curva* c, float t) noexcept;             // 0x14057d9e0
std::int32_t curva_acha_chave_28(const Curva* c, float t) noexcept;             // 0x14057da10
std::int32_t curva_acha_chave_8(const Curva* c, float t) noexcept;              // 0x14057da40
// 0x14057da70. Only reads the cache.
std::int32_t curva_acha_chave_8_cache(const Curva* c, float t, const CacheCurva* h) noexcept;

void curva_avalia_par(const Curva* c, float t, float* o1, float* o2) noexcept;  // 0x14057dda0
void curva_avalia_faixa_i32(const Curva* c, float frac, float t, std::int32_t* out) noexcept;  // 0x14057de60
void curva_avalia_faixa_f32(const Curva* c, float frac, float t, float* out) noexcept;         // 0x14057df60
void curva_avalia_faixa_cor(const Curva* c, float frac, float t, std::uint8_t* rgba) noexcept; // 0x14057e020
void curva_avalia_f32(const Curva* c, float t, float* out) noexcept;            // 0x14057e260
void curva_avalia_f32_cache(const Curva* c, float t, float* out, CacheCurva* h) noexcept;      // 0x14057e2f0
void curva_avalia_cor(const Curva* c, float t, std::uint8_t* rgba) noexcept;    // 0x14057e380
void curva_avalia_cor_cache(const Curva* c, float t, std::uint8_t* rgba, CacheCurva* h) noexcept;  // 0x14057e470
void curva_avalia_faixa_vec3(const Curva* c, const float* frac3, float t, float* out) noexcept;    // 0x14057e570
void curva_vec3_limites(const Curva* c, float* min3, float* max3) noexcept;     // 0x14057f450
// 0x14057f8d0. out = a + (b - a) * t3, one axis at a time.
void vec3_lerp_por_eixo(const float* a, const float* b, const float* t3, float* out) noexcept;

// 0x14057f650. Integer division: INT_MIN % -1 crashes, like the original.
float curva_tempo_ciclo(const Curva* c, const TempoCurva* tp) noexcept;
float curva_fase_mistura(const Curva* c, const TempoCurva* tp) noexcept;        // 0x14057f750
float curva_tempo_ciclo_suave(const Curva* c, const TempoCurvaF* tp) noexcept;  // 0x14057f770

// 0x1401e2a10. marcos = 3 times; returns phase 0..3 and writes the weight to *out.
std::int32_t envelope_fase(const std::uint32_t* marcos, std::uint32_t t, float* out) noexcept;

}  // namespace d3priv

#endif

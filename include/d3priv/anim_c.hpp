// Phase 3 ANIM-3: trig, conversion, vertex and spline of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/animc_runner.
//
// The names are suggestions; offsets and operations come from the assembly. Read/write
// order follows the original (it matters when there is overlap).

#ifndef D3PRIV_ANIM_C_HPP
#define D3PRIV_ANIM_C_HPP

#include <cstddef>
#include <cstdint>

namespace d3priv {

// ---- trig / scalars ----
// acos polynomial. x is clamped to [0, 1]; negative or NaN becomes 0.
float acos_aprox_0_1(float x) noexcept;                       // 0x14017d990
float acos_aprox(float x) noexcept;                           // 0x14017d510
// asin(x) mapped to [0, 2pi].
float asin_aprox_0_2pi(float x) noexcept;                     // 0x14017d550
// |b - a| along the shortest arc (b - a is clamped to +-16pi first).
float angulo_distancia(float a, float b) noexcept;            // 0x14018c450
std::int32_t lerp_i32(const std::int32_t* a, const std::int32_t* b, float t) noexcept;  // 0x1401e7250
// e < 1e-6 (or NaN): (b/a - c) / d. Otherwise, larger root; 0 if discriminant <= 0.
float resolve_quadratica(float a, float b, float c, float d, float e) noexcept;  // 0x1404d2b60

// ---- float -> integer fields of an object (NaN and overflow become INT32_MIN) ----
void tempo_para_i32_x100(void* obj, float v) noexcept;        // 0x14039bd50: +0x18
// +0x1c = v[0], +0x20 = v[1], +0x24 = v[2], +0x28 = v[3]
void vec4_para_i32_x1000(void* obj, const float* v4) noexcept;  // 0x14039bd80
// Clears bit 0x2000 of the u16 at +0x08; +0x1c/+0x24 = v[0], +0x20/+0x28 = v[1].
void vec2_para_i32_x1000(void* obj, const float* v2) noexcept;  // 0x14039be20

// ---- color and vertex attributes ----
void cor_f32_para_rgba8(std::uint8_t* out, const float* c4) noexcept;  // 0x1403a3410
float* decod_normal_u8x3(float* dst, const std::uint8_t* src) noexcept;   // 0x1401a9020
float* decod_uv_u16x2_64(float* dst, const std::uint8_t* src) noexcept;   // 0x1401a9090
float* decod_uv_u16x2_4(float* dst, const std::uint8_t* src) noexcept;    // 0x1401a9100
std::uint32_t* codif_uv_u16x2(std::uint32_t* dst, const float* src) noexcept;     // 0x1401a9170
std::uint32_t* codif_normal_u8x3(std::uint32_t* dst, const float* src) noexcept;  // 0x1401a91e0

// ---- geometry ----
void catmull_rom_vec3(const float* p0, const float* p1, const float* p2, const float* p3,
                      float t, float* out) noexcept;          // 0x140eb52c0
// seg = {origin[3], direction[3], length}. Returns the distance.
float ponto_mais_proximo_segmento(const float* seg, const float* p, float* out) noexcept;  // 0x140eb5130
// ray = {origin[3], direction[3], distance}; the direction is normalized if > 1e-6.
float* raio_ponto(const float* raio, float* out) noexcept;    // 0x140eb5220

// 0x140eade80. plane = {n[3], d}: out = in - 2*(dot(n, in) + d)*n, with the sum order of the
// original. Returns out. The signature comes from the pseudocode (assumption); ABI checked.
float* vec3_reflete_plano(const float* plano, float* out, const float* in) noexcept;

// ---- UI animation curve (doubly linked list of keys) ----
struct UiChave {
    float t;
    std::int32_t ease;  // 0/1 smoothstep, 2 linear, other step (uses the value of the arrival key)
    float v[2];
};
struct UiNo {
    const UiChave* chave;  // +0x00
    const UiNo* ant;       // +0x08
    const UiNo* prox;      // +0x10
};
struct UiCurva {
    std::uint64_t res0;    // +0x00
    const UiNo* inicio;    // +0x08
    const UiNo* fim;       // +0x10
    std::int32_t n;        // +0x18
};
static_assert(sizeof(UiChave) == 16 && offsetof(UiNo, prox) == 0x10 && offsetof(UiCurva, n) == 0x18);

// Returns 0 (without writing) if n == 0; otherwise 1.
std::int32_t uianim_curva_avalia_vec2(const UiCurva* c, float t, float* out) noexcept;  // 0x1401e88e0

}  // namespace d3priv

#endif  // D3PRIV_ANIM_C_HPP

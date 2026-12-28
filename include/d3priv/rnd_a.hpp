// Phase 3 RND-1: 20 pure render-math/matrix/color/util leaves of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/rnda_runner.
//
// mat4 = float[16] row-major, row-vector (translation in m[12..14]); mat3 =
// float[9]; vec3 = float[3]. Function and parameter names are suggestions;
// the layout and read/write order come from the assembly.

#ifndef D3PRIV_RND_A_HPP
#define D3PRIV_RND_A_HPP

#include <cstdint>

namespace d3priv {

// Dependencies the original resolves outside the function. Injected (not ported):
// the imported tanf (UCRT) and the exe's static sincos (0x140c71c40).
using TanfFn = float (*)(float);
using SinCosFn = void (*)(float x, float sc[2]);  // sc[0] = sine, sc[1] = cosine

// ---- numeric util ----
float remap_3_trechos(float x) noexcept;                                   // 0x14034aed0
// 0x14083a550. |b-a| < 1e-6 (or NaN): returns 0 without writing *t; otherwise t>=0.
std::uint8_t lerp_inverso(float a, float b, float x, float* t) noexcept;
float div_segura(float a, float b) noexcept;                               // 0x140276320
float atan2_aprox(float y, float x) noexcept;                              // 0x140e708d0
// 0x1401d1950. out = origin[3], direction[3], length.
void raio_de_dois_pontos(float* out, const float* a, const float* b) noexcept;

// ---- pack / color / uv / attenuation ----
std::uint8_t* vec4_snorm_para_u8x4(std::uint8_t* out, const float* v) noexcept;  // 0x1405a1ad0
std::int32_t pesos_u8_indice_max(const std::uint8_t* w) noexcept;                // 0x1404fd8b0
// 0x140396900. ret = x0,y0,x1,y1; out = sx,ox,sy,oy.
void uv_escala_offset_de_retangulo(float* out, std::uint32_t larg, std::uint32_t alt,
                                   const std::int32_t* ret) noexcept;
float atenuacao_radial(const float* p, const float* centro) noexcept;            // 0x1405a0130
// 0x14059fd00. obj+4 = i32 type (7 and 8 apply the attenuation).
std::uint8_t fator_para_u8(const void* obj, float f, const float* p,
                           const float* centro) noexcept;
std::int32_t intensidade_direcional_u8(const float* p, const float* dir,
                                       const float* q) noexcept;                 // 0x1404d0a50

// ---- matrices / projection ----
// 0x14018acb0. 3x3 determinant (9 scalars, row-major).
float det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7,
           float m8) noexcept;
float mat4_det(const float* m) noexcept;                                    // 0x14018a990
void mat4_adjunta(const float* m, float* out) noexcept;                     // 0x14018a420
float* mat3_mul(const float* a, float* out, const float* b) noexcept;       // 0x14018ad60
// 0x140e43340. Inverse of rotation+translation. The original requires out aligned to 16.
float* mat4_inversa_rigida(float* out, const float* m) noexcept;
void mat4_ortho(float* out, float h, float aspecto, float zn, float zf,
                std::int32_t lh) noexcept;                                  // 0x14018d160
void mat4_perspectiva(float* out, float fovy, float aspecto, float zn, float zf, std::int32_t lh,
                      TanfFn tanf_fn) noexcept;                             // 0x14018d1f0
void mat4_look_at(float* out, const float* olho, const float* dir, const float* cima,
                  std::int32_t lh) noexcept;                                // 0x14018d2b0
// 0x14018c940. Rotates v (in place) around the unit axis.
void vec3_gira_eixo_angulo(const float* eixo, float ang, float* v, SinCosFn sincos) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_RND_A_HPP

// Phase 3 MOV-A: pure angle, quaternion and vector leaves of Diablo III 2.8.0 x64.
//
// Provenance: exe assembly (sha256 753d5f79...), bounds from .pdata.
// Proof: byte-for-byte differential in tools/mova_runner.cpp.
//
// Fidelity: everything in float, no FMA; operation order equal to the original;
// COMISS comparisons (NaN falls on the "less/not greater" side as in the assembly);
// no guard that the original doesn't have.

#ifndef D3PRIV_MOV_A_HPP
#define D3PRIV_MOV_A_HPP

#include <cstdint>

namespace d3priv {

// 0x14017d5e0. Angle of (x, y) in [0, 2pi] by polynomial atan.
// |x| <= 1e-6 (or x NaN) returns pi/2 if y > 0, otherwise 3pi/2.
float atan2_0_2pi(float y, float x) noexcept;

// 0x14018c760. Clips to +-16pi and adds/subtracts 2pi until [0, 2pi].
// NaN enters as -16pi.
float angulo_normaliza_0_2pi(float a) noexcept;

// 0x1404e3f60. (to - from) mapped to (-pi, pi].
float angulo_diferenca(float de, float para) noexcept;

// 0x1405ac9e0. Steps `passo` from `atual` towards `alvo` without overshooting. The 1st argument
// is not read.
float aproxima_valor(std::int64_t ignorado, float atual, float alvo, float passo) noexcept;

// 0x1407e5ad0. (-b - sqrt(max(2ac + b^2, 0))) / a.
float raiz_quadratica_tempo(float a, float b, float c) noexcept;

// 0x1405aefd0. Normalizes in place, without zero guard.
void quat_normaliza(float* q) noexcept;

// 0x1407e7c90. Normalizes in place and returns the length; if not > 1e-6,
// returns 0 without writing.
float vec2_normaliza(float* v) noexcept;

// 0x1407ebb60. If norm^2 > 2500, rescales to length 50.
void vec3_limita_50(float* v) noexcept;

// 0x1407e8530. out = v - 2(n.v)n; returns out. The 1st argument is not read.
float* vec3_reflete(std::int64_t ignorado, float* out, const float* v, const float* n) noexcept;

// 0x1403aa220. Quaternion product (x,y,z,w); the output is the 2nd argument.
void quat_mul(const float* a, float* out, const float* b) noexcept;

// 0x14018c7b0. Rotates v by q; stores 3 floats and returns out.
float* quat_rotaciona_vec3(const float* q, float* out, const float* v) noexcept;

// 0x1405ad180. Vector of 2k(q2 - q1) * conj(q1), with q2 in q1's hemisphere;
// stores 3 floats and returns out.
float* quat_velocidade_angular(float* out, const float* q1, const float* q2, float k) noexcept;

// 0x14018b8f0. nlerp along the short path (quat_dot_sinal + quat_nlerp).
void quat_interpola_curto(const float* a, const float* b, float t, float* out) noexcept;

// 0x140834da0. Elements {float v[3]; int32 id}. 1 if id and v are equal; the original
// uses UCOMISS/JNE, so NaN counts as EQUAL.
int vec3_id_igual(const void* a, const void* b) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_MOV_A_HPP

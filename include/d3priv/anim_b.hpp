// Phase 3 ANIM-2: pose lerp and transform application of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/animb_runner.
//
// The names are suggestions. Read/write order follows the original (it matters
// when there is overlap).
// Transform without scale = float[7]: quat xyzw (0..3), position (4..6).
// Transform = float[8]: same + uniform scale (7).

#ifndef D3PRIV_ANIM_B_HPP
#define D3PRIV_ANIM_B_HPP

namespace d3priv {

// out = (b - a) * t + a, field by field.
constexpr int kPoseA = 17;  // floats
constexpr int kPoseB = 97;  // 8 floats + 5 x pose A + 4 floats
constexpr int kPoseC = 20;  // index 2 is NOT written

void pose_lerp_a(const float* a, const float* b, float t, float* out) noexcept;  // 0x1403a1c40
void pose_lerp_b(const float* a, const float* b, float t, float* out) noexcept;  // 0x1403a1e30
void pose_lerp_c(const float* a, const float* b, float t, float* out) noexcept;  // 0x1404d2140

// tf composed over in; writes out[0..6] (out[7] untouched). Returns out.
// _a: tf without scale (float[7]). _b: tf with scale (float[8], multiplies in.pos).
float* transform_aplica_a(const float* tf, float* out, const float* in) noexcept;  // 0x1404a6e20
float* transform_aplica_b(const float* tf, float* out, const float* in) noexcept;  // 0x1404ad7a0

// Point: out[3] = rot(tf.q, in[3]) + tf.pos (no scale). Returns out.
float* transform_aplica_ponto(const float* tf, float* out, const float* in) noexcept;  // 0x1404bf380

// Like transform_interpola (eac880), without writing out[7].
void transform_interpola_sem_escala(const float* a, const float* b, float t,
                                    float* out) noexcept;  // 0x140eac920

}  // namespace d3priv

#endif  // D3PRIV_ANIM_B_HPP

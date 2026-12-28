// Fase 3 ANIM-2: lerp de pose e aplicação de transform do D3 2.8.0 x64
// (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/animb_runner.
//
// Os nomes são sugestões. A ordem de leitura/escrita segue a original (importa
// quando há sobreposição).
// Transform sem escala = float[7]: quat xyzw (0..3), posição (4..6).
// Transform = float[8]: idem + escala uniforme (7).

#ifndef D3PRIV_ANIM_B_HPP
#define D3PRIV_ANIM_B_HPP

namespace d3priv {

// out = (b - a) * t + a, campo a campo.
constexpr int kPoseA = 17;  // floats
constexpr int kPoseB = 97;  // 8 floats + 5 x pose A + 4 floats
constexpr int kPoseC = 20;  // o índice 2 NÃO é escrito

void pose_lerp_a(const float* a, const float* b, float t, float* out) noexcept;  // 0x1403a1c40
void pose_lerp_b(const float* a, const float* b, float t, float* out) noexcept;  // 0x1403a1e30
void pose_lerp_c(const float* a, const float* b, float t, float* out) noexcept;  // 0x1404d2140

// tf composto sobre in; escreve out[0..6] (out[7] intocado). Devolve out.
// _a: tf sem escala (float[7]). _b: tf com escala (float[8], multiplica in.pos).
float* transform_aplica_a(const float* tf, float* out, const float* in) noexcept;  // 0x1404a6e20
float* transform_aplica_b(const float* tf, float* out, const float* in) noexcept;  // 0x1404ad7a0

// Ponto: out[3] = rot(tf.q, in[3]) + tf.pos (sem escala). Devolve out.
float* transform_aplica_ponto(const float* tf, float* out, const float* in) noexcept;  // 0x1404bf380

// Como transform_interpola (eac880), sem escrever out[7].
void transform_interpola_sem_escala(const float* a, const float* b, float t,
                                    float* out) noexcept;  // 0x140eac920

}  // namespace d3priv

#endif  // D3PRIV_ANIM_B_HPP

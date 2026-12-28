// Fase 3 MOV-A: folhas puras de ângulo, quaternion e vetor do Diablo III 2.8.0 x64.
//
// Proveniência: assembly do exe (sha256 753d5f79...), limites pelo .pdata.
// Prova: diferencial byte a byte em tools/mova_runner.cpp.
//
// Fidelidade: tudo em float, sem FMA; ordem das operações igual à original;
// comparações COMISS (NaN cai no lado "menor/não maior" como no assembly);
// nenhuma guarda que a original não tenha.

#ifndef D3PRIV_MOV_A_HPP
#define D3PRIV_MOV_A_HPP

#include <cstdint>

namespace d3priv {

// 0x14017d5e0. Ângulo de (x, y) em [0, 2pi] por atan polinomial.
// |x| <= 1e-6 (ou x NaN) devolve pi/2 se y > 0, senão 3pi/2.
float atan2_0_2pi(float y, float x) noexcept;

// 0x14018c760. Corta em +-16pi e soma/subtrai 2pi até [0, 2pi].
// NaN entra como -16pi.
float angulo_normaliza_0_2pi(float a) noexcept;

// 0x1404e3f60. (para - de) levado a (-pi, pi].
float angulo_diferenca(float de, float para) noexcept;

// 0x1405ac9e0. Anda `passo` de `atual` para `alvo` sem passar. O 1º argumento
// não é lido.
float aproxima_valor(std::int64_t ignorado, float atual, float alvo, float passo) noexcept;

// 0x1407e5ad0. (-b - sqrt(max(2ac + b^2, 0))) / a.
float raiz_quadratica_tempo(float a, float b, float c) noexcept;

// 0x1405aefd0. Normaliza no lugar, sem guarda de zero.
void quat_normaliza(float* q) noexcept;

// 0x1407e7c90. Normaliza no lugar e devolve o comprimento; se não for > 1e-6,
// devolve 0 sem escrever.
float vec2_normaliza(float* v) noexcept;

// 0x1407ebb60. Se norma^2 > 2500, reescala para comprimento 50.
void vec3_limita_50(float* v) noexcept;

// 0x1407e8530. out = v - 2(n.v)n; devolve out. O 1º argumento não é lido.
float* vec3_reflete(std::int64_t ignorado, float* out, const float* v, const float* n) noexcept;

// 0x1403aa220. Produto de quaternions (x,y,z,w); a saída é o 2º argumento.
void quat_mul(const float* a, float* out, const float* b) noexcept;

// 0x14018c7b0. Rotaciona v por q; grava 3 floats e devolve out.
float* quat_rotaciona_vec3(const float* q, float* out, const float* v) noexcept;

// 0x1405ad180. Vetor de 2k(q2 - q1) * conj(q1), com q2 no hemisfério de q1;
// grava 3 floats e devolve out.
float* quat_velocidade_angular(float* out, const float* q1, const float* q2, float k) noexcept;

// 0x14018b8f0. nlerp pelo caminho curto (quat_dot_sinal + quat_nlerp).
void quat_interpola_curto(const float* a, const float* b, float t, float* out) noexcept;

// 0x140834da0. Elementos {float v[3]; int32 id}. 1 se id e v iguais; a original
// usa UCOMISS/JNE, então NaN conta como IGUAL.
int vec3_id_igual(const void* a, const void* b) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_MOV_A_HPP

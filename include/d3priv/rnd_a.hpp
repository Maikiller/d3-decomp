// Fase 3 RND-1: 20 folhas puras de render-math/matriz/cor/util do D3 2.8.0 x64
// (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/rnda_runner.
//
// mat4 = float[16] linha-major, vetor-linha (translação em m[12..14]); mat3 =
// float[9]; vec3 = float[3]. Os nomes de funções e parâmetros são sugestões;
// o layout e a ordem de leitura/escrita vêm do assembly.

#ifndef D3PRIV_RND_A_HPP
#define D3PRIV_RND_A_HPP

#include <cstdint>

namespace d3priv {

// Dependências que a original resolve fora da função. Injetadas (não portadas):
// a tanf importada (UCRT) e o sincos estático do exe (0x140c71c40).
using TanfFn = float (*)(float);
using SinCosFn = void (*)(float x, float sc[2]);  // sc[0] = seno, sc[1] = cosseno

// ---- util numérica ----
float remap_3_trechos(float x) noexcept;                                   // 0x14034aed0
// 0x14083a550. |b-a| < 1e-6 (ou NaN): devolve 0 sem escrever *t; senão t>=0.
std::uint8_t lerp_inverso(float a, float b, float x, float* t) noexcept;
float div_segura(float a, float b) noexcept;                               // 0x140276320
float atan2_aprox(float y, float x) noexcept;                              // 0x140e708d0
// 0x1401d1950. out = origem[3], direção[3], comprimento.
void raio_de_dois_pontos(float* out, const float* a, const float* b) noexcept;

// ---- pack / cor / uv / atenuação ----
std::uint8_t* vec4_snorm_para_u8x4(std::uint8_t* out, const float* v) noexcept;  // 0x1405a1ad0
std::int32_t pesos_u8_indice_max(const std::uint8_t* w) noexcept;                // 0x1404fd8b0
// 0x140396900. ret = x0,y0,x1,y1; out = sx,ox,sy,oy.
void uv_escala_offset_de_retangulo(float* out, std::uint32_t larg, std::uint32_t alt,
                                   const std::int32_t* ret) noexcept;
float atenuacao_radial(const float* p, const float* centro) noexcept;            // 0x1405a0130
// 0x14059fd00. obj+4 = i32 tipo (7 e 8 aplicam a atenuação).
std::uint8_t fator_para_u8(const void* obj, float f, const float* p,
                           const float* centro) noexcept;
std::int32_t intensidade_direcional_u8(const float* p, const float* dir,
                                       const float* q) noexcept;                 // 0x1404d0a50

// ---- matrizes / projeção ----
// 0x14018acb0. Determinante 3x3 (9 escalares, linha-major).
float det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7,
           float m8) noexcept;
float mat4_det(const float* m) noexcept;                                    // 0x14018a990
void mat4_adjunta(const float* m, float* out) noexcept;                     // 0x14018a420
float* mat3_mul(const float* a, float* out, const float* b) noexcept;       // 0x14018ad60
// 0x140e43340. Inversa de rotação+translação. A original exige out alinhado em 16.
float* mat4_inversa_rigida(float* out, const float* m) noexcept;
void mat4_ortho(float* out, float h, float aspecto, float zn, float zf,
                std::int32_t lh) noexcept;                                  // 0x14018d160
void mat4_perspectiva(float* out, float fovy, float aspecto, float zn, float zf, std::int32_t lh,
                      TanfFn tanf_fn) noexcept;                             // 0x14018d1f0
void mat4_look_at(float* out, const float* olho, const float* dir, const float* cima,
                  std::int32_t lh) noexcept;                                // 0x14018d2b0
// 0x14018c940. Gira v (no lugar) em torno do eixo unitário.
void vec3_gira_eixo_angulo(const float* eixo, float ang, float* v, SinCosFn sincos) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_RND_A_HPP

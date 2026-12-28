// Fase 3 ANIM-3: trig, conversão, vértice e spline do D3 2.8.0 x64
// (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/animc_runner.
//
// Os nomes são sugestões; offsets e operações vêm do assembly. A ordem de
// leitura/escrita segue a original (importa quando há sobreposição).

#ifndef D3PRIV_ANIM_C_HPP
#define D3PRIV_ANIM_C_HPP

#include <cstddef>
#include <cstdint>

namespace d3priv {

// ---- trig / escalares ----
// Polinômio de acos. x é preso em [0, 1]; negativo ou NaN vira 0.
float acos_aprox_0_1(float x) noexcept;                       // 0x14017d990
float acos_aprox(float x) noexcept;                           // 0x14017d510
// asin(x) levado para [0, 2pi].
float asin_aprox_0_2pi(float x) noexcept;                     // 0x14017d550
// |b - a| pelo menor arco (b - a é preso em +-16pi antes).
float angulo_distancia(float a, float b) noexcept;            // 0x14018c450
std::int32_t lerp_i32(const std::int32_t* a, const std::int32_t* b, float t) noexcept;  // 0x1401e7250
// e < 1e-6 (ou NaN): (b/a - c) / d. Senão, maior raiz; 0 se discriminante <= 0.
float resolve_quadratica(float a, float b, float c, float d, float e) noexcept;  // 0x1404d2b60

// ---- float -> campos inteiros de um objeto (NaN e estouro viram INT32_MIN) ----
void tempo_para_i32_x100(void* obj, float v) noexcept;        // 0x14039bd50: +0x18
// +0x1c = v[0], +0x20 = v[1], +0x24 = v[2], +0x28 = v[3]
void vec4_para_i32_x1000(void* obj, const float* v4) noexcept;  // 0x14039bd80
// Limpa o bit 0x2000 do u16 em +0x08; +0x1c/+0x24 = v[0], +0x20/+0x28 = v[1].
void vec2_para_i32_x1000(void* obj, const float* v2) noexcept;  // 0x14039be20

// ---- cor e atributos de vértice ----
void cor_f32_para_rgba8(std::uint8_t* out, const float* c4) noexcept;  // 0x1403a3410
float* decod_normal_u8x3(float* dst, const std::uint8_t* src) noexcept;   // 0x1401a9020
float* decod_uv_u16x2_64(float* dst, const std::uint8_t* src) noexcept;   // 0x1401a9090
float* decod_uv_u16x2_4(float* dst, const std::uint8_t* src) noexcept;    // 0x1401a9100
std::uint32_t* codif_uv_u16x2(std::uint32_t* dst, const float* src) noexcept;     // 0x1401a9170
std::uint32_t* codif_normal_u8x3(std::uint32_t* dst, const float* src) noexcept;  // 0x1401a91e0

// ---- geometria ----
void catmull_rom_vec3(const float* p0, const float* p1, const float* p2, const float* p3,
                      float t, float* out) noexcept;          // 0x140eb52c0
// seg = {origem[3], direcao[3], comprimento}. Devolve a distância.
float ponto_mais_proximo_segmento(const float* seg, const float* p, float* out) noexcept;  // 0x140eb5130
// raio = {origem[3], direcao[3], distancia}; a direção é normalizada se > 1e-6.
float* raio_ponto(const float* raio, float* out) noexcept;    // 0x140eb5220

// 0x140eade80. plano = {n[3], d}: out = in - 2*(dot(n, in) + d)*n, na ordem de somas da
// original. Devolve out. A assinatura vem do pseudo-código (suposição); ABI conferida.
float* vec3_reflete_plano(const float* plano, float* out, const float* in) noexcept;

// ---- curva de animação de UI (lista duplamente ligada de chaves) ----
struct UiChave {
    float t;
    std::int32_t ease;  // 0/1 smoothstep, 2 linear, outro degrau (vale a da chave de chegada)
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

// Devolve 0 (sem escrever) se n == 0; senão 1.
std::int32_t uianim_curva_avalia_vec2(const UiCurva* c, float t, float* out) noexcept;  // 0x1401e88e0

}  // namespace d3priv

#endif  // D3PRIV_ANIM_C_HPP

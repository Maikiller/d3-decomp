#pragma once
// Frente geom: puras da faixa 0x8e0000-0x8fffff  geometria.
// Byte-a-byte vs original, validado offline por tools/geom_runner.cpp.
// Enderecos = RVA (sem 0x140000000). Nomes e semantica sao suposicao.
// Construtores gravam ponteiros de vtable com o VA da imagem original (0x14xxxxxxx).
#include <cstdint>

namespace d3priv {

// ---- geometria ----
// 0x8e4a80. Circulo varrido x caixa orientada 2D. a: +8 peso; obj: +0xd8 centro,
// +0x2e0 quat, +0x2f0 translacao, +0x2fc meias-extensoes; b: +4 escala, +0x2c normal,
// +0x34. pos[3], w[2], v[2], out[2] (lido e escrito). Devolve 0, 1 ou 3.
std::int32_t circulo_contra_caixa_orientada(const void* a, const void* obj, const void* b,
                                            const float* pos, float raio, const float* w,
                                            std::int32_t cone, const float* v,
                                            std::int32_t cone_estreito, float escala, float dur,
                                            float* out) noexcept;
// 0x8e5890. Deslizamento contra plano 2D. a: +8 peso; b: +4 escala, +0x20 ponto,
// +0x2c normal, +0x34. Devolve 0 ou 1; out[2] lido e escrito.
std::int32_t desliza_contra_plano_2d(const void* a, const void* b, const float* pos, float raio,
                                     std::int32_t cone_estreito, std::uint32_t n,
                                     std::int32_t cone, float dur, const float* v,
                                     float* out) noexcept;
// 0x8e72f0. obj: +4 rng[2], +0xc angulo base, +0x28 flags, +0x34 saida em [0, 2pi].
void angulo_oscila(void* obj) noexcept;
// 0x8f47c0. Varredura de circulo (x,y,r) por delta contra retangulo mn..mx; mask bits
// 12..15 = lados abertos. Devolve 0, 1..4 (lado), 5..8 (lado aberto) ou 9 (quina).
std::int32_t circulo_varre_ret2d(const float* circ, const float* delta, float comp,
                                 const float* dir, const float* mn, const float* mx,
                                 std::uint16_t mask, float* t, float* out) noexcept;
// 0x8f4e80. raio x retangulo limitado a t <= 1.
std::int32_t segmento_ret2d(const float* o, const float* d, const float* mn, const float* mx,
                            float* t, float* out) noexcept;
// 0x8f4ed0. Idem, e testa o lado aberto (mask bits 12..15): devolve 5..8.
std::int32_t segmento_ret2d_lados(const float* o, const float* d, const float* mn,
                                  const float* mx, std::uint16_t mask, float* t,
                                  float* out) noexcept;
// 0x8f6ef0. AABB (centro[3], meia[3]) dos 8 cantos da OBB.
void obb_aabb(float* out, const float* obb) noexcept;

// ---- conteineres ----
// 0x8e2ad0 / 0x8e2b30. Iterador de slots de 0x28 bytes; pula os com id -1.
std::uint8_t* slots_proximo(const void* c, std::uint16_t* idx, std::uint8_t** cur) noexcept;
std::uint8_t* slots_proximo_it(const void* c, void* it) noexcept;
// 0x8e30e0. Procura chave nas listas encadeadas dos filhos.
std::int32_t arvore_tem_chave(std::int32_t chave, const void* obj) noexcept;

// ---- zeradores / campos ----
void zera_8e1120(void* p) noexcept;
void zera_8e1130(void* p) noexcept;
void marca_bit1_8e7ad0(void* p) noexcept;  // +0x28 |= 2
void zera_8ed860(void* p) noexcept;
void zera_8ed880(void* p) noexcept;
void zera_8ed8a0(void* p) noexcept;
void zera_8ed8c0(void* p) noexcept;
void zera_8f2f50(void* p) noexcept;
void zera_8f2f70(void* p) noexcept;
void* texto_fixo_inicia(void* p) noexcept;                  // 0x8f39f0
void grava_u32_indireto(void* p, std::uint32_t v) noexcept;  // 0x8f3cd0
std::uint64_t le_u64_60(const void* p) noexcept;             // 0x8f3ce0
std::uint32_t constante_250() noexcept;                      // 0x8f3cf0
std::uint64_t le_u64_30(const void* p) noexcept;             // 0x8f3d00
void inicia_8f51a0(void* p) noexcept;
std::uint8_t tem_bits_23(const void* p) noexcept;  // 0x8f5800
void inicia_8f6670(void* p) noexcept;
void* inicia_8f6bf0(void* p, std::uint32_t a, std::uint32_t b, std::uint64_t c) noexcept;
void* inicia_8f6c10(void* p) noexcept;
void copia_vec3_raio30(const void* src, void* dst) noexcept;  // 0x8f6e30

// ---- construtores (vtable + zeros) ----
void* constroi_8e8cd0(void* p) noexcept;
void* constroi_8e8da0(void* p) noexcept;
void* constroi_8e8e00(void* p) noexcept;
void* constroi_8e8e50(void* p) noexcept;
void* constroi_8e8eb0(void* p) noexcept;
void* constroi_8e8f10(void* p) noexcept;
void* constroi_8ee440(void* p) noexcept;
void* constroi_8ee490(void* p) noexcept;
void* constroi_8ef7a0(void* p) noexcept;
void* constroi_8ef7f0(void* p) noexcept;
void* constroi_8ef840(void* p) noexcept;
void* constroi_8ef890(void* p) noexcept;
void* constroi_8f52c0(void* p) noexcept;
void* constroi_8f5320(void* p) noexcept;
void* constroi_8fd4a0(void* p, std::int32_t tipo) noexcept;

// ---- variante (+0x10 flags, +0x18, +0x20) ----
void variante_grava(std::int32_t tipo, std::uint64_t val, std::uint64_t extra, void* dst) noexcept;  // 8fd280
std::uint8_t variante_para_tipo1(const void* src, void* dst) noexcept;  // 0x8fd2b0
std::uint8_t variante_le_tipo1(const void* src, void* dst) noexcept;    // 0x8fd2d0
std::uint8_t variante_para_tipo2(const void* src, void* dst) noexcept;  // 0x8fd500
std::uint8_t variante_le_tipo2(const void* src, void* dst) noexcept;    // 0x8fd540
std::uint8_t variante_le_tipo2_64(const void* src, void* dst) noexcept;  // 0x8fd5b0
std::uint32_t variante_tipo(const void* v) noexcept;                     // 0x8fd620
std::uint8_t variante_vazia(const void* v) noexcept;                     // 0x8fd630 / 0x8fd670
std::uint8_t ref32_valida(const void* v) noexcept;                       // 0x8fd6d0 / 0x8fd730
std::uint8_t ref64_valida(const void* v) noexcept;                       // 0x8fd6f0
std::uint8_t campo18_se_bit1(const void* v, std::uint64_t* out) noexcept;   // 0x8fe3e0
std::uint8_t campo18_se_tipo2(const void* v, std::uint64_t* out) noexcept;  // 0x8fe400
std::uint8_t campo48_se_bit7(const void* v, std::uint64_t* out) noexcept;   // 0x8fe680
std::uint8_t campo18_se_tipo6(const void* v, std::uint64_t* out) noexcept;  // 0x8fe6a0

}  // namespace d3priv

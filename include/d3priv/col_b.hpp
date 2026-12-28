// Fase 3 COL-2: 26 folhas puras de colisao/geometria do D3 2.8.0 x64
// (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/colb_runner.
//
// Layouts: AABB[6] = centro[3], semi[3]; esfera[4] = centro[3], raio;
// raio[6] = orig[3], dir[3]; raio[7] = + tmax; tri[9] = v0,v1,v2;
// capsula[7] = p0[3], p1[3], raio; cilindro[5] = base[3], altura, raio (eixo Z);
// obb[10] = quat xyzw[4], centro[3], semi[3]; ret2d[4] = minx,miny,maxx,maxy;
// reti = i32[4] na mesma ordem; raio2d[5] = orig[2], dir[2], tmax;
// tr[7] = quat[4], pos[3].
// Os nomes sao [SUPOSICAO] (deduzidos das contas); as contas sao [PROVA].
// A ordem de leitura/escrita segue a original (importa quando ha sobreposicao).

#ifndef D3PRIV_COL_B_HPP
#define D3PRIV_COL_B_HPP

#include <cstdint>

namespace d3priv {

// Um slab: e = centro - origem, d = direcao, h = semi. 0x140eafeb0
int slab_eixo(float e, float d, float h, float* tmin, float* tmax) noexcept;
// raio[4] = orig[2], dir[2]. 0x140eaeec0
int raio_ret2d(const float* raio, const float* ret, float* t, float tmax) noexcept;
// t pode ser escrito mesmo com retorno 0. 0x140eaf0a0
int raio_cilindro(const float* raio, const float* cil, float* t) noexcept;
int raio_cilindro_limitado(const float* raio, const float* cil, float* t) noexcept;  // 0x140eaeba0
int capsula_toca_esfera(const float* cap, const float* esf) noexcept;              // 0x140eae370
int capsula_toca_cilindro(const float* cap, const float* cil, float* t) noexcept;  // 0x140eae200
void obb_eixos(const float* obb, float* ex, float* ey, float* ez) noexcept;        // 0x140eabe70
void obb_cantos(const float* obb, float* v) noexcept;                              // 0x140eab670 (v[24])
void ponto_mais_proximo_obb(const float* p, const float* obb, float* r) noexcept;  // 0x140eafc80
int esfera_toca_obb(const float* esf, const float* obb, float* r) noexcept;  // 0x140eafbe0 (r opc.)
// p[2] opcional. 0x140eae770
int raio_obb_2d(const float* raio, const float* obb, float* t, float* p) noexcept;
void capsula_de_transform(float* cap, const float* tr, float raio, float meia_alt) noexcept;  // eb4f30
void ponto_baricentricas_triangulo(const float* tri, const float* p, float* u, float* v,
                                   float* w) noexcept;                             // 0x140eb60b0
float area_triangulo(const float* tri) noexcept;                                   // 0x140eb5ff0
void aabb_para_esfera(const float* aabb, float* esf) noexcept;                     // 0x140eabf50
void ret2d_empurra_para_dentro(float* r, const float* lim, float margem) noexcept;  // 0x140eabba0
void ret2d_de_fracao(const float* frac, const float* base, float* r) noexcept;      // 0x140eabc50
void ret2d_de_fracao_int(const float* frac, const float* base, std::int32_t* r) noexcept;  // eabce0
void reti_de_fracao(const float* frac, const std::int32_t* base, std::int32_t* r) noexcept;  // eabdc0
void reti_para_fracao(const std::int32_t* r, const float* base, float* frac) noexcept;  // eac110
void ret2d_para_fracao(const float* r, const float* base, float* frac) noexcept;    // 0x140eac200
float ret2d_largura(const float* r) noexcept;                                      // 0x140eac2e0
float ret2d_altura(const float* r) noexcept;                                       // 0x140eabfa0
// g[2] = largura, altura. -1 se fora. 0x140837a60
int grade_indice_celula(const std::int32_t* g, const float* xy) noexcept;
// g[6] = divx, divy, maxx, maxy, offx, offy. Como a original, NAO guarda divisor 0
// (IDIV derruba o processo). 0x1408cd940
void grade_celula_bloco(const std::int32_t* g, const float* xy, std::int32_t* ox,
                        std::int32_t* oy) noexcept;
// s: floats em +0x50..+0x70; +0x98 -> {no*}; no = {obj* (+0), prox (+0x10)}; obj+0x50 float.
// 0x140eab0f0
void acumula_layout(void* s, float escala) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_COL_B_HPP

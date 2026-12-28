// Phase 3 COL-1: 21 pure collision/geometry leaves of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/cola_runner.
//
// Layouts (float): AABB[6] = center[3], half[3]; sphere[4] = center[3], radius;
// ray[6] = orig[3], dir[3]; ray[7] = + tmax; tri[9] = v0,v1,v2;
// plane[4] = n[3], d (n.p + d > 0 = outside); frustum[24] = 6 planes;
// capsule[7] = p0[3], p1[3], radius; cylinder[5] = base[3], height, radius (Z axis);
// ret2d[4] = minx, miny, maxx, maxy.
// The names are [ASSUMPTION] (deduced from the math); the math is [PROOF].
// Read/write order follows the original (it matters when there is overlap).

#ifndef D3PRIV_COL_A_HPP
#define D3PRIV_COL_A_HPP

namespace d3priv {

int ponto_em_aabb(const float* aabb, const float* p) noexcept;                  // 0x140eae470
int esfera_toca_aabb(const float* aabb, const float* esf) noexcept;             // 0x140eae020
int esfera_contem_esfera(const float* fora, const float* dentro) noexcept;      // 0x140eacc90
int ponto_em_frustum(const float* fr, const float* p) noexcept;                 // 0x140ead850
int esfera_em_frustum(const float* fr, const float* esf) noexcept;              // 0x140eae620
int aabb_em_frustum(const float* fr, const float* aabb) noexcept;               // 0x140eae4f0
void aabb_para_min_max(const float* aabb, float* mn, float* mx) noexcept;       // 0x140eab4f0
void aabb_cantos(const float* aabb, float* v) noexcept;                         // 0x140eab5a0 (v[24])
// r may be null. 0x140eabfb0
int ret2d_intersecta(const float* a, const float* b, float* r) noexcept;
void plano_de_3_pontos(float* pl, const float* p0, const float* p1,
                       const float* p2) noexcept;                               // 0x140eada30
// t always written; p only if it hits. 0x140eaf300
int raio_plano(const float* raio, const float* pl, float* p, float* t) noexcept;
int raio_esfera(const float* raio, const float* esf, float* t) noexcept;        // 0x140eaf3a0
// ray[7]; p may be null. 0x140eaebe0
int raio_esfera_limitado(const float* raio, const float* esf, float* t, float* p) noexcept;
// Culls back faces. t may be written and the return still be 0. 0x140eaf980
int raio_triangulo_uma_face(const float* raio, const float* tri, float* t) noexcept;
// ray[7]; point may be null. 0x140eaed80
int raio_triangulo_uma_face_ponto(const float* raio, const float* tri, float* t,
                                  float* ponto) noexcept;
// Two-sided; u and v are written even on some of the misses. 0x140eaf460
int segmento_triangulo_uv(const float* seg, const float* tri, float* u, float* v) noexcept;
int raio_aabb(const float* raio, const float* aabb, float* t, float tmax) noexcept;  // 0x140eaefc0
// ray[7]; endpoint inside returns 1 WITHOUT writing t. 0x140eae9e0
int segmento_aabb(const float* raio, const float* aabb, float* t) noexcept;
// Returns r. Point outside the capsule: r = p; inside: projects onto the surface. 0x140eb4a90
float* ponto_mais_proximo_capsula(const float* cap, float* r, const float* p) noexcept;
int cilindro_toca_esfera(const float* cil, const float* esf) noexcept;          // 0x140eae100
// ray[5] = orig[2], dir[2], tmax; circ = c[2], r; p[2] may be null. 0x140eae6a0
int raio_circulo_2d_limitado(const float* raio, const float* circ, float* t, float* p) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_COL_A_HPP

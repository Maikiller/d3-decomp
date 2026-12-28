#pragma once
// Frente domino_c: Domino classe C (matemática SIMD). Endereços no comentário.
// Ponteiros crus: os layouts vêm de work/domino/reconhecimento.md (nomes são suposição).
#include <cstdint>
#include <immintrin.h>

namespace d3priv::domino_c {

void* mat22_inversa(void* out, const void* m);                  // 140e433c0
void* mat33_inversa(void* out, const void* m);                  // 140e43460
__m128 mat33_resolve_a(const void* m, const void* b);           // 140e43590
__m128 mat22_resolve(const void* m, const void* b);             // 140e436f0
__m128 mat33_resolve_b(const void* m, const void* b);           // 140e437b0

void* dmTriangle_Centroide(const void* t, void* out);           // 140e45420
void dmCapsule_Scale(void* c, const void* s);                   // 140e57730
void dmSphere_Scale(void* e, const void* s);                    // 140e57780
void* dmCapsule_Centro(const void* c, void* out);               // 140e577c0
void* dmCapsule_AreaProjetada(const void* c, void* out, const void* dir);  // 140e57dc0
void* dmSphere_AreaProjetada(const void* e, void* out);         // 140e57e30
void dmSphere_Empuxo(const void* e, void* out_volume, void* out_centro, const void* xf,
                     const void* normal, const void* desloc);   // 140e58050
void* dmCapsule_Area(const void* c, void* out);                 // 140e58190
void* dmSphere_Area(const void* e, void* out);                  // 140e581f0
void* dmCapsule_Volume(const void* c, void* out);               // 140e58220
void* dmSphere_Volume(const void* e, void* out);                // 140e58290

std::uint8_t dmBody_teste_repouso(const void* b, const void* lim);         // 140e405d0
void dmBody_SetTransform(void* b, const void* qp);              // 140e40e40
void dmSweep_Advance(void* s, const void* alpha);               // 140e55330
void* contato_transform_fixture(const void* ct, void* out, const void* mundo);  // 140e4bff0

void hull_solda_vertices(void* conj, const void* tol);          // 140e4ed10
void hull_face_plano_newell(void* face);                        // 140e4f130
void hull_face_normal_tri(void* face);                          // 140e51bf0

void* aabb_transforma_quat(void* out, const void* qp, const void* in);     // 140e534d0

void* dmPolytope_ComputeAABB(const void* poly, void* out, const void* xf);   // 140e62bf0
void* dmPolytope_ComputeSweptAABB(const void* poly, void* out, const void* a, const void* b);  // 140e63010
__m128 polytope_integra_tetra(void* acc, const void* d, const void* a, const void* b, const void* c);  // 140e63930
void* dmTreeMesh_ctor(void* m);                                             // 140e68250
void dmTreeMesh_SetDados(void* m, const void* def, const void* s);          // 140e68340
void* dmTreeMesh_ComputeAABB(const void* m, void* out, const void* xf);     // 140e683f0
__m128 closest_esfera_esfera(void* pa, void* pb, const void* a, const void* b);  // 140e5a380
std::uint8_t dmCapsule_SobrepoeEsfera(const void* cap, const void* esf);    // 140e593e0
std::uint8_t triangulo_RayCast_local(const void* tri, void* out, const void* p1, const void* p2,
                                     const void* maxf);                     // 140e59010
std::uint8_t dmTriangle_RayCast(const void* tri, void* out, const void* ray, const void* xf);  // 140e592a0
std::uint8_t dmSphere_RayCast_local(const void* esf, void* out, const void* ray);  // 140e58c90
std::uint8_t dmSphere_RayCast(const void* esf, void* out, const void* ray, const void* xf);    // 140e58ec0
void* manifold_normal_tri(const void* dados, void* out, int i);             // 140e7a380
void joint_ctor_70980(void* j, const void* def);                            // 140e70980
void joint_t2_resolve_velocidade(void* j, const void* data, const void* step);  // 140e6a630
void dmPolytope_Scale(void* poly, const void* s);                           // 140e60be0
__m128 closest_capsula_esfera(void* pa, void* pb, const void* cap, const void* esf);  // 140e5a280
std::uint8_t dmCapsule_RayCast(const void* cap, void* out, const void* ray, const void* xf);  // 140e585d0
std::uint8_t dmSimplex_Solve2(void* dir, void* simplex);                    // 140e5b650
void* dmHeightField_ComputeAABB(const void* hf, void* out, const void* xf);  // 140e66340
__m128 polytope_integra_face(void* acc, const void* d, const void* p0, const void* p1, const void* p2,
                             const void* h0, const void* h1, const void* h2);  // 140e63730
void* manifold_consulta_aresta(const void* ctx, void* out, void* query, const void* par);  // 140e7c2f0
void polytope_monta_tri(void* poly, const void* def);                       // 140e62370
__m128 closest_capsula_capsula(void* pa, void* pb, const void* a, const void* b);  // 140e59e90
void joint_t6_resolve_velocidade(void* j, const void* data, const void* step);  // 140e75080
void joint_t5_resolve_velocidade(void* j, const void* data, const void* step);  // 140e73790

}  // namespace d3priv::domino_c

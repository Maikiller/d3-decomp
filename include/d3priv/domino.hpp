#pragma once
// domino front: pure functions of range 0xe40000-0xe80000 (Domino physics, Blizzard middleware).
// Batches 1 and 2 of work/domino/reconhecimento.md. Byte-for-byte vs original (tools/domino_runner.cpp).
// Names and semantics are [ASSUMPTION]; signatures and offsets were read from the assembly.
// The objects are opaque (raw pointers + offsets); x86-64 with SSE.
#include <cstdint>
#include <xmmintrin.h>

namespace d3priv::domino {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

// ---- batch 1 ----
void dmBody_SetAwake(void* body, u8 acordado);                               // e40bf0
void obj_ctor_vt_shape(void* o);                                             // e44c30
bool u16_igual(u16 a, u16 b);                                                // e44c40
bool u16_diferente(u16 a, u16 b);                                            // e44c50
void* dmShape_vec_zero(const void* s, void* out);                            // e45410
void dmShape_massa_zero(const void* s, void* out);                           // e45440
void* dmShape_par_zero(const void* s, void* a, void* b);                     // e45460
void* dmTriangle_ComputeAABB(const void* tri, void* out, const void* xf);    // e46ca0
void* dmTriangle_ComputeSweptAABB(const void* tri, void* out, const void* a, const void* b);  // e46ec0
bool filtro_bits(const void* f, const void* mask);                           // e4a790
void* dmShape_centro(const void* s, void* out);                              // e4afd0
bool dmContactFilter_ShouldCollide(const void* a, const void* b);            // e4c560
void dmHullFace_ctor(void* face);                                            // e50360
void* zera32(void* o);                                                       // e50f00
void obj_init_51d20(void* o, const void* v);                                 // e51d20
bool contem_ptr3(const void* t, const void* p);                              // e51ef0
void set_f32(void* o, float v);                                              // e52fc0
float get_f32(const void* o);                                                // e52fd0
u32 get_u32(const void* o);                                                  // e53010
void set_u32(void* o, u32 v);                                                // e53020
u32 dmDynamicTree_GetHeight(const void* tree);                               // e54400
void dmCapsule_set(void* cap, const void* c1, const void* c2, float r);      // e582c0
void dmSphere_set(void* s, const void* c, float r);                          // e582e0
void* dmCapsule_ComputeAABB(const void* cap, void* out, const void* xf);     // e582f0
void* dmSphere_ComputeAABB(const void* s, void* out, const void* xf);        // e58390
void* dmCapsule_ComputeSweptAABB(const void* cap, void* out, const void* a, const void* b);  // e583e0
void* dmSphere_ComputeSweptAABB(const void* s, void* out, const void* a, const void* b);     // e58540
bool dmSphere_SobrepoeEsfera(const void* a, const void* b);                  // e594e0
void obj_zera_5e470(void* o);                                                // e5e470
void* polytope_splat_50(const void* poly, void* out);                        // e62350
void* polytope_splat_4c(const void* poly, void* out);                        // e62360
void dmMesh_dtor_base(void* mesh);                                           // e66260
void joint_cache_init_69480(void* cache, const void* def);                   // e69480
void flag_ou_menos1_785d0(void* o, i32 a, i32 b);                            // e785d0
void obj_ctor_78c60(void* o);                                                // e78c60

// ---- batch 2 ----
bool dmBody_ShouldCollide(const void* world, const void* a, const void* b);  // e41070
void dmBody_estatisticas(void* world, void* stats);                          // e46d70
void dmWorld_limpa_indices_ilha(void* world);                                // e47d90
__m128 dmJoint_distancia_ancora_A(const void* joint, const void* world);     // e4d8f0
__m128 dmJoint_distancia_ancora_B(const void* joint, const void* world);     // e4da20
void* dmHullBuilder_ctor(void* h);                                           // e4e990
float dmDynamicTree_GetAreaRatio(const void* tree);                          // e54230
void dmBroadPhase_UnBufferMove(void* bp, i32 id);                            // e55300
void* dmPolytope_ctor(void* p);                                              // e60a80
bool normal_valida_60dd0(const void* dados, const void* n);                  // e60dd0
float dmPolytope_raio_externo(const void* p);                                // e61640
float dmPolytope_raio_interno(const void* p);                                // e617b0
i32 dmPolytope_AchaAresta(const void* p, i32 v1, i32 v2);                    // e62ba0
i32 suporte_eixos_62ca0(const void* eixos, void* out, const void* dir);      // e62ca0
void* dmHeightField_ctor(void* h);                                           // e66200
void dmHeightField_SetDados(void* h, const void* def);                       // e66300
void dmTreeMesh_Scale(void* mesh, const void* s);                            // e68310
void joint_ctor_6a170(void* j, const void* def);                             // e6a170
void joint_ctor_6a7d0(void* j, const void* def);                             // e6a7d0
void joint_ctor_6d740(void* j, const void* def);                             // e6d740
void jointdef_init_t_73cd0(void* j, const void* def);                        // e73cd0
void joint_ctor_75520(void* j, const void* def);                             // e75520

}  // namespace d3priv::domino

#pragma once
// domino_d front: CLASS D pure functions of the Domino physics (range 0xe40000-0xe80000), that is, the ones
// that go through the assert path (e3de20, flag 14185e970). In release the assert is a no-op: the enabled
// flag only skips the call and the function continues. Byte-for-byte vs original (tools/domino_d_runner.cpp).
// Names and semantics are [ASSUMPTION]; signatures and offsets were read from the assembly.
// The objects are opaque (raw pointers + offsets); x86-64 with SSE.
#include <cstdint>
#include <xmmintrin.h>

namespace d3priv::domino {

// ---- math / shapes ----
// out: only 0x00..0x2f (3 columns). inertia: 3 vec4; center: vec4; mass scalar.
void* inercia_diagonal_43160(void* out, const void* inercia, const void* centro, float massa);  // e43160
void* dmShape_ComputeSweptAABB_default(const void* s, void* out);                               // e46e70
void dmProxy_Set(void* proxy, const void* shape);                                               // e59df0
void* dmProxy_GetVertex(const void* proxy, void* out, std::int32_t i);                          // e56ce0
// MassData of 0x54 bytes. NOTE: out+0x30..0x3f in the original is stack garbage; here it is zero.
void dmSphere_ComputeMass(const void* s, void* out, float densidade);                           // e57d10
void dmCapsule_ComputeMass(const void* c, void* out, float densidade);                          // e577e0
void dmPolytope_ComputeMass(const void* p, void* out, float densidade);                         // e60fe0
void* dmPolytope_AreaProjetada(const void* p, void* out, const void* dir);                      // e61980

// ---- polytope ----
std::int32_t polytope_suporte(const void* p, void* out, const void* dir);                       // e62da0
std::int32_t polytope_face_incidente(const void* p, const void* dir, std::int32_t vertice);     // e62ee0
bool dmPolytope_RayCast(const void* p, void* out, const void* input, const void* xf);           // e63160
void polytope_calc_planos(void* p, void* verts, void* planos, void* arestas, void* face_aresta);  // e634c0
void* manifold_aresta_ref(const void* p, void* out, std::int32_t aresta);                       // e7c030
void manifold_consulta_face_assert(const void* ctx, void* out, std::int32_t face);              // e7caf0

// ---- height field / tree mesh ----
std::uint16_t dmHeightField_66700(const void* hf, std::int32_t tri);                            // e66700
std::uint8_t dmHeightField_slot12(const void* hf, std::int32_t tri);                            // e67290
void dmHeightField_GetTriangle(const void* hf, void* out, std::int32_t tri);                    // e667c0
void dmTreeMesh_GetTriangle(const void* m, void* out, std::int32_t tri);                        // e684f0
void dmTreeMesh_slot15(const void* m, void* out, std::int32_t tri);                             // e685b0
void dmTreeMesh_slot14(const void* m, void* out, std::int32_t tri, const void* xf);             // e68750

// ---- hull builder ----
void hull_limpa_faces(void* hull);                                                              // e4fe40
void hull_cria_faces_iniciais(const void* hull, void* out_centroide);                           // e4ef20
void hull_descarta_face(void* hull, void* face);                                                // e50170
void* hull_proximo_conflito(const void* hull);                                                  // e50250
void hull_funde_arestas(void* hull, void* face_a, std::int32_t na, void* face_b, std::int32_t nb);  // e50380
void hull_liga_arestas(void* a, void* b);                                                       // e504b0
void hull_nova_face(void* hull);                                                                // e50980
void hull_valida_face(const void* face);                                                        // e50d10

}  // namespace d3priv::domino

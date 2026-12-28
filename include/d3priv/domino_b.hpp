#pragma once
// Frente domino_b: puras da faixa 0xe40000-0xe80000 (física Domino), lotes 3 e 4 de
// work/domino/reconhecimento.md. Byte-a-byte vs original (tools/domino_b_runner.cpp).
// Nomes e semântica são [SUPOSIÇÃO]; assinaturas e offsets foram lidos no assembly.
// Os objetos são opacos (ponteiros crus + offsets); x86-64 com SSE.
#include "d3priv/domino.hpp"

namespace d3priv::domino_b {

using domino::i32;
using domino::u32;
using domino::u64;
using domino::u8;

// ---- lote 4: pools ({itens@0, n@0xc, cap@0x10, primeiro livre@0x14, marca@0x18}) ----
// stride e offset do campo "id" variam por irma (ver domino_b.cpp).
void pool_compacta_1a0(void* p);   // e48ca0
void pool_compacta_58(void* p);    // e48e10
void pool_compacta_48f60(void* p); // e48f60  stride 0x10
void pool_compacta_d0(void* p);    // e490b0
void pool_compacta_49220(void* p); // e49220  stride 0x80, id@0x68
void pool_compacta_49390(void* p); // e49390  stride 0xd0, id@0x9c
void pool_compacta_49520(void* p); // e49520  stride 0x40
void pool_compacta_49670(void* p); // e49670  stride 0x120
void pool_compacta_497e0(void* p); // e497e0  stride 0x50, id@0x20
void pool_compacta_1c0(void* p);   // e49950
void pool_compacta_2c0(void* p);   // e49ac0
void pool_compacta_2e0(void* p);   // e49c30
void pool_compacta_49da0(void* p); // e49da0  stride 0x180
void pool_compacta_1e0(void* p);   // e49f10

// ---- lote 3 ----
void dmBody_propaga_massa(void* body, void* world, float a, float b, void* pai);       // e415d0
void hull_conflito_insere(void* hull, void* v, void* f);                               // e4e9e0
void* hull_distancia_face(const void* ctx, void* out, const void* c);                  // e50320
void hull_conflito_remove(void* hull, void* v);                                        // e508f0
void hull_horizonte_DFS(void* hull, const void* olho, void* e, void* f);               // e50af0
void hull_conflitos_redistribui(void* hull, void* antiga, void* nova);                 // e50bd0
i32 dmDynamicTree_Balance(void* t, i32 id);                                            // e53cb0
void dmDynamicTree_DestroyProxy(void* t, i32 id);                                      // e54170
void dmDynamicTree_FreeNode(void* t, i32 id);                                          // e541d0
void dmDynamicTree_Rebalance(void* t, i32 iter);                                       // e549e0
void dmDynamicTree_RemoveLeaf(void* t, i32 folha);                                     // e54a70
void dmDynamicTree_OtimizaNo(void* t, i32 id);                                         // e54bb0
void dmBroadPhase_DestroyProxy(void* bp, i32 id);                                      // e551d0
i32 dmClipSegmentoPlano(void* out, const void* in, const void* n, const void* off, u8 aresta);  // e78c90
bool manifold_arestas_Minkowski(const void* ctx, const i32* par);                      // e7c0f0
void* manifold_consulta_face(const void* ctx, void* out, void* q, i32 idx);            // e7cc40
i32 dmClipPoligonoPlano(void* out, const void* in, i32 n, const void* plano, const void* off,
                        u8 aresta);                                                    // e7cde0

// ---- lote 4: solvers ----
void joint_t1_resolve_velocidade(void* j, const void* data, const void* step);  // e69ff0
void joint_t3_resolve_velocidade(void* j, const void* data, const void* step);  // e6d010
void joint_t4_resolve_velocidade(void* j, const void* data, const void* step);  // e70370
void joint_t7_resolve_velocidade(void* j, const void* data, const void* step);  // e776a0
void dmContactSolver_StoreImpulses(void* solver);                               // e7fe20

}  // namespace d3priv::domino_b

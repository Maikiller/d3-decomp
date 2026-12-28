// F4B — frente TIER B (motor): funcoes que recebem ARG-PONTEIRO (struct/vec/matrix)
// e leem/escrevem campos em offset FIXO (sem deref de ponteiro carregado =
// "plano"; o subconjunto ponteiro-encadeado e deferido por funcao). Verificadas
// pelo harness arena (tools/f4b_runner.cpp): buffer de bytes unico, regioes p/
// cada arg, chama a ORIGINAL (ms_abi) x reimpl, compara o buffer INTEIRO + retorno.
// Reimpl portavel (intrinsics SSE 1:1 p/ a parte FP); difs=0 = prova.
// Nomes sao heuristicos (semantica inferida do disassembly).
#ifndef D3PRIV_F4B_HPP
#define D3PRIV_F4B_HPP

namespace d3priv {

// 0x140362a30 : void(rect* a, ponto* b, saida_int* c)
//   c->y = (int)((b[0]-a.minx)/(a.maxx-a.minx) * (int)a.n0)   [minx@0x10 maxx@0x18 n0@0x34]
//   c->x = (int)((b[1]-a.miny)/(a.maxy-a.miny) * (int)a.n1)   [miny@0x14 maxy@0x1c n1@0x30]
void f4b_grid_map(void* a, void* b, void* c);

// 0x1405aefd0 : void(vec4* p) — normaliza (x,y,z,w) in-place: *= 1/sqrt((w²+z²)+(x²+y²))
void f4b_norm4(void* p);

// 0x1404c1f70 : void(saida* c, entrada* d) — setup: 2 ints (=(in·0.4f)), 2 subs float, 6 copias dword
//   c[0]=(int)(d[0xc]*.4); c[4]=(int)(d[0x10]*.4); c[0xc]=d[4]-d[0x10]; c[8]=d[0]-d[0xc];
//   c[0x18..0x2c] = d[0..0x14] (6 dwords)
void f4b_quad_setup(void* c, void* d);

// 0x14012d3d0 : void*(obj* p) — "construtor": zera [0,0x20), seta u64@0x20=0xf
//   (capacidade de string curta), retorna p.
void* f4b_str_ctor(void* p);

// 0x14057cef0 : int(vec* p) — (int)trunc(p[1])
int f4b_trunc_y(void* p);

// 0x140837a60 : int(grade* g, ponto* b) — indice linear ou -1
//   x<0|y<0 -> -1 ; col=(int)(x*0.4) row=(int)(y*0.4) ; col>=g.w|row>=g.h -> -1 ; ret w*row+col
int f4b_grid_index(void* g, void* b);

// 0x140111800 : void*(obj* p) — construtor 2 vtables: [p]=0x140fc70a8, [p+8]=0x140fc70b8,
//   [p+0x10..0x17]=0 ; retorna p.
void* f4b_vtbl_ctor(void* p);

// 0x140e43340 : void(saida* c, entrada* d) — inversa de transform rigida: transpoe o 3x3 de
//   d[0..0x2f] p/ c[0..0x2f] (shufps) e c[0x30]=-(Rᵀ · d[0x30]).
void f4b_mat_inverse(void* c, void* d);

// 0x140e582f0 : void*(a*, out*, m*) — AABB de OBB: transforma 2 vetores a[0x10],a[0x20] pela
//   matriz m (3 linhas + translacao), min/max por lane, expande por raio a[0xc]; devolve out.
//   out[0..0xf]=min-r ; out[0x10..0x1f]=max+r.
void* f4b_obb_xform(void* a, void* out, void* m);

// 0x140e58540 : void*(a*, out*, m1*, m2*) — mesma AABB mas 1 vetor a[0x10] por 2 matrizes
//   (m1 em r8, m2 em r9); min/max dos 2 transforms, expande por a[0xc]; devolve out.
void* f4b_aabb_xform2(void* a, void* out, void* m1, void* m2);

// 0x140eab4f0 : void(in*, omin*, omax*) — centro/extensao -> caixa: por eixo i∈{0,1,2}
//   (c=in[i*4], e=in[0xc+i*4]) omin[i]=min(c+e,c-e), omax[i]=max(c+e,c-e).
void f4b_aabb_minmax(void* in, void* omin, void* omax);

// 0x140eb5ff0 : float(obj* c) — area = 0.5*|(P1-P0)x(P2-P0)|; P0@0,P1@0xc,P2@0x18 (3 floats).
float f4b_tri_area(void* c);

// 0x1407e8530 : void*(_, out*, v*, q*) — reflexao de v sobre q: out[i]=2*(q[i]*s-nv[i])+nv[i],
//   nv=-v, s=dot(q,nv). rcx (arg0) ignorado; devolve out.
void* f4b_reflect(void* unused, void* out, void* v, void* q);

// 0x14018c1b0 : float(a*, b*, out*) — dot4(a,b); dot>=0: out=a, ret=dot; senao out=-a, ret=-dot.
float f4b_dot_orient(void* a, void* b, void* out);

// 0x140eabdc0 : void(scale*, box*, out*) — box de ints -> coords escaladas (trunc + offset).
void f4b_box_scale(void* scale, void* box, void* out);

// 0x14092b500 : void*(out*, cfg*, u32 count) — inicializa out e aplica fade (ver .cpp). Devolve out.
void* f4b_init_fade(void* out, void* cfg, unsigned count);

// 0x140be9ef0 : void*(dst*, src*) — move de struct (~0xc0): copia campos + zera src[0x10]. Devolve dst.
void* f4b_struct_move(void* dst, void* src);

// 0x1405a1ad0 : void*(out*, in*) — 4 floats normalizados -> 4 bytes [0,255]. Devolve out.
void* f4b_float_to_bytes(void* out, void* in);

// 0x14012d070 : void*(obj* p) — construtor (~0x118): vtable + 6 sub-strings + cauda. Devolve p.
void* f4b_obj_ctor(void* p);

// 0x140e46ca0 : void*(a*, out*, m*) — AABB de 3 vetores transformados por m. Devolve out.
void* f4b_aabb3(void* a, void* out, void* m);

// 0x14018c0d0 : void(a*, b*, float t, out*) — out = normalize(lerp(a,b,t)). t em xmm2, out em r9.
void f4b_lerp_norm(void* a, void* b, float t, void* out);

// 0x1408f4260 : int(a*, b*, c*) — classificador de borda 1..4; grava 1 float em a[0] ou a[4].
int f4b_classify(void* a, void* b, void* c);

// 0x140d6bee0 : void(p*) — transform borboleta in-place em 8 floats p[0..0x1c].
void f4b_butterfly(void* p);

// 0x1401e7250 : int(a*, b*, float scale) — round((b[0]-a[0])*scale) + a[0]. scale em xmm2.
int f4b_round_scale(void* a, void* b, float scale);

// 0x140eae020 : int(box*, sph*) — esfera intersecta AABB? dist²(centro,caixa)<=raio². 0/1.
int f4b_sphere_box(void* box, void* sph);

// 0x140e62ca0 : int(mat*, out*, v*) — argmax de 3 linhas por v·linha; escreve linha, ret idx 0/1/2.
int f4b_argmax_row(void* mat, void* out, void* v);

// 0x14057f650 : float(a*, b*) — wrap/frac com divisao inteira (ver .cpp). Devolve float.
float f4b_wrap_frac(void* a, void* b);

// 0x140eb5130 : float(a*, b*, out*) — ponto mais proximo de b no segmento; escreve out, ret dist.
float f4b_closest_seg(void* a, void* b, void* out);

// 0x140eade80 : void*(q*, out*, v*) — rotacao tipo quaternion de v por q; escreve out. Devolve out.
void* f4b_quat_rotate(void* q, void* out, void* v);

// 0x1404fd8b0 : int(a*) — argmax de 5 probabilidades sobre 4 bytes a[0..3]. Ret 0..4.
int f4b_prob_argmax(void* a);

// 0x140eada30 : void(out*, P*, B*, A*) — plano (normal+d) por 3 pontos. Escreve out[0..0xc].
void f4b_plane_from_pts(void* out, void* P, void* B, void* A);

// 0x14057f770 : float(rc*, rd*) — wrap/modulo em floats (ver .cpp). Devolve float.
float f4b_wrap_frac2(void* rc, void* rd);

// 0x1403aa220 : void*(q1*, out*, q2*) — produto de quaternions q1*q2; escreve out. Devolve out.
void* f4b_quat_mul(void* q1, void* out, void* q2);

// 0x140eae100 : int(cap*, sph*) — overlap capsula(eixo z) x esfera. Ret 0/1.
int f4b_capsule_sphere(void* cap, void* sph);

// 0x14018ad60 : void*(A*, out*, B*) — multiplicacao de matriz 3x3 C=A*B; escreve out. Devolve out.
void* f4b_mat3_mul(void* A, void* out, void* B);

// 0x140837390 : void*(q*, out*) — conjugado de dual-quaternion; escreve out[0..0x18]. Devolve out.
void* f4b_dquat_conj(void* q, void* out);

// 0x14018ab00 : void(out*, mat*) — matriz 3x3 -> quaternion normalizado em out[0..0xc].
void f4b_mat_to_quat(void* out, void* mat);

// 0x14059d320 : void(out*, vec*) — quaternion de arco minimo de +X ate vec. Escreve out[0..0xc].
void f4b_dir_to_quat(void* out, void* vec);

// 0x1404d2140 : void(A*, B*, float t, out*) — lerp de struct grande (19 campos; pula 0x8).
void f4b_bigstruct_lerp(void* A, void* B, float t, void* out);

// 0x1403a1c40 : void(A*, B*, float t, out*) — lerp de struct contiguo 17 floats (0x0..0x40).
void f4b_struct_lerp17(void* A, void* B, float t, void* out);

// 0x140eb3c10 : int(ctx*, out*, A*, B*) — blend de 2 pontos + ctx[0x60]; ret check de limites 0/1.
int f4b_blend_points(void* ctx, void* out, void* A, void* B);

// 0x14018d2b0 : void(out*, pos*, dir*, up*, int flag) — monta matriz view/look-at 4x4 em out.
void f4b_build_lookat(void* out, void* pos, void* dir, void* up, int flag);

// 0x140e60dd0 : int(planes*, vec*) — teste SIMD de posicao/convexo (cmpps/movmskps). Ret 0/1.
int f4b_convex_test(void* planes, void* vec);

// 0x140eaf0a0 : int(ray*, cyl*, out*) — intersecao ray x cilindro tampado; escreve t em out. Ret 0/1.
int f4b_ray_cylinder(void* ray, void* cyl, void* out);

// 0x140d18620 : void(this, f1, f2, f3, f5, f6) — baker de tabela geometrica no struct this (span ate 0x478).
void f4b_geo_bake(void* self, float f1, float f2, float f3, float f5, float f6);

}  // namespace d3priv

#endif

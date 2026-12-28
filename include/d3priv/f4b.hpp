// F4B — TIER B front (engine): functions that take a POINTER ARG (struct/vec/matrix)
// and read/write fields at FIXED offsets (no deref of a loaded pointer =
// "flat"; the pointer-chained subset is deferred per function). Verified
// by the arena harness (tools/f4b_runner.cpp): single byte buffer, regions for
// each arg, calls the ORIGINAL (ms_abi) x reimpl, compares the WHOLE buffer + return.
// Portable reimpl (1:1 SSE intrinsics for the FP part); difs=0 = proof.
// Names are heuristic (semantics inferred from the disassembly).
#ifndef D3PRIV_F4B_HPP
#define D3PRIV_F4B_HPP

namespace d3priv {

// 0x140362a30 : void(rect* a, point* b, int_out* c)
//   c->y = (int)((b[0]-a.minx)/(a.maxx-a.minx) * (int)a.n0)   [minx@0x10 maxx@0x18 n0@0x34]
//   c->x = (int)((b[1]-a.miny)/(a.maxy-a.miny) * (int)a.n1)   [miny@0x14 maxy@0x1c n1@0x30]
void f4b_grid_map(void* a, void* b, void* c);

// 0x1405aefd0 : void(vec4* p) — normalizes (x,y,z,w) in place: *= 1/sqrt((w²+z²)+(x²+y²))
void f4b_norm4(void* p);

// 0x1404c1f70 : void(out* c, in* d) — setup: 2 ints (=(in·0.4f)), 2 float subs, 6 dword copies
//   c[0]=(int)(d[0xc]*.4); c[4]=(int)(d[0x10]*.4); c[0xc]=d[4]-d[0x10]; c[8]=d[0]-d[0xc];
//   c[0x18..0x2c] = d[0..0x14] (6 dwords)
void f4b_quad_setup(void* c, void* d);

// 0x14012d3d0 : void*(obj* p) — "constructor": zeroes [0,0x20), sets u64@0x20=0xf
//   (short string capacity), returns p.
void* f4b_str_ctor(void* p);

// 0x14057cef0 : int(vec* p) — (int)trunc(p[1])
int f4b_trunc_y(void* p);

// 0x140837a60 : int(grid* g, point* b) — linear index or -1
//   x<0|y<0 -> -1 ; col=(int)(x*0.4) row=(int)(y*0.4) ; col>=g.w|row>=g.h -> -1 ; ret w*row+col
int f4b_grid_index(void* g, void* b);

// 0x140111800 : void*(obj* p) — constructor with 2 vtables: [p]=0x140fc70a8, [p+8]=0x140fc70b8,
//   [p+0x10..0x17]=0 ; returns p.
void* f4b_vtbl_ctor(void* p);

// 0x140e43340 : void(out* c, in* d) — inverse of rigid transform: transposes the 3x3 of
//   d[0..0x2f] into c[0..0x2f] (shufps) and c[0x30]=-(Rᵀ · d[0x30]).
void f4b_mat_inverse(void* c, void* d);

// 0x140e582f0 : void*(a*, out*, m*) — AABB of OBB: transforms 2 vectors a[0x10],a[0x20] by
//   matrix m (3 rows + translation), per-lane min/max, expands by radius a[0xc]; returns out.
//   out[0..0xf]=min-r ; out[0x10..0x1f]=max+r.
void* f4b_obb_xform(void* a, void* out, void* m);

// 0x140e58540 : void*(a*, out*, m1*, m2*) — same AABB but 1 vector a[0x10] by 2 matrices
//   (m1 in r8, m2 in r9); min/max of the 2 transforms, expands by a[0xc]; returns out.
void* f4b_aabb_xform2(void* a, void* out, void* m1, void* m2);

// 0x140eab4f0 : void(in*, omin*, omax*) — center/extent -> box: per axis i∈{0,1,2}
//   (c=in[i*4], e=in[0xc+i*4]) omin[i]=min(c+e,c-e), omax[i]=max(c+e,c-e).
void f4b_aabb_minmax(void* in, void* omin, void* omax);

// 0x140eb5ff0 : float(obj* c) — area = 0.5*|(P1-P0)x(P2-P0)|; P0@0,P1@0xc,P2@0x18 (3 floats).
float f4b_tri_area(void* c);

// 0x1407e8530 : void*(_, out*, v*, q*) — reflection of v about q: out[i]=2*(q[i]*s-nv[i])+nv[i],
//   nv=-v, s=dot(q,nv). rcx (arg0) ignored; returns out.
void* f4b_reflect(void* unused, void* out, void* v, void* q);

// 0x14018c1b0 : float(a*, b*, out*) — dot4(a,b); dot>=0: out=a, ret=dot; otherwise out=-a, ret=-dot.
float f4b_dot_orient(void* a, void* b, void* out);

// 0x140eabdc0 : void(scale*, box*, out*) — int box -> scaled coords (trunc + offset).
void f4b_box_scale(void* scale, void* box, void* out);

// 0x14092b500 : void*(out*, cfg*, u32 count) — initializes out and applies fade (see .cpp). Returns out.
void* f4b_init_fade(void* out, void* cfg, unsigned count);

// 0x140be9ef0 : void*(dst*, src*) — struct move (~0xc0): copies fields + zeroes src[0x10]. Returns dst.
void* f4b_struct_move(void* dst, void* src);

// 0x1405a1ad0 : void*(out*, in*) — 4 normalized floats -> 4 bytes [0,255]. Returns out.
void* f4b_float_to_bytes(void* out, void* in);

// 0x14012d070 : void*(obj* p) — constructor (~0x118): vtable + 6 sub-strings + tail. Returns p.
void* f4b_obj_ctor(void* p);

// 0x140e46ca0 : void*(a*, out*, m*) — AABB of 3 vectors transformed by m. Returns out.
void* f4b_aabb3(void* a, void* out, void* m);

// 0x14018c0d0 : void(a*, b*, float t, out*) — out = normalize(lerp(a,b,t)). t in xmm2, out in r9.
void f4b_lerp_norm(void* a, void* b, float t, void* out);

// 0x1408f4260 : int(a*, b*, c*) — edge classifier 1..4; stores 1 float in a[0] or a[4].
int f4b_classify(void* a, void* b, void* c);

// 0x140d6bee0 : void(p*) — in-place butterfly transform on 8 floats p[0..0x1c].
void f4b_butterfly(void* p);

// 0x1401e7250 : int(a*, b*, float scale) — round((b[0]-a[0])*scale) + a[0]. scale in xmm2.
int f4b_round_scale(void* a, void* b, float scale);

// 0x140eae020 : int(box*, sph*) — sphere intersects AABB? dist²(center,box)<=radius². 0/1.
int f4b_sphere_box(void* box, void* sph);

// 0x140e62ca0 : int(mat*, out*, v*) — argmax of 3 rows by v·row; writes the row, ret idx 0/1/2.
int f4b_argmax_row(void* mat, void* out, void* v);

// 0x14057f650 : float(a*, b*) — wrap/frac with integer division (see .cpp). Returns float.
float f4b_wrap_frac(void* a, void* b);

// 0x140eb5130 : float(a*, b*, out*) — closest point to b on the segment; writes out, ret dist.
float f4b_closest_seg(void* a, void* b, void* out);

// 0x140eade80 : void*(q*, out*, v*) — quaternion-style rotation of v by q; writes out. Returns out.
void* f4b_quat_rotate(void* q, void* out, void* v);

// 0x1404fd8b0 : int(a*) — argmax of 5 probabilities over 4 bytes a[0..3]. Ret 0..4.
int f4b_prob_argmax(void* a);

// 0x140eada30 : void(out*, P*, B*, A*) — plane (normal+d) from 3 points. Writes out[0..0xc].
void f4b_plane_from_pts(void* out, void* P, void* B, void* A);

// 0x14057f770 : float(rc*, rd*) — wrap/modulo on floats (see .cpp). Returns float.
float f4b_wrap_frac2(void* rc, void* rd);

// 0x1403aa220 : void*(q1*, out*, q2*) — quaternion product q1*q2; writes out. Returns out.
void* f4b_quat_mul(void* q1, void* out, void* q2);

// 0x140eae100 : int(cap*, sph*) — capsule(z axis) x sphere overlap. Ret 0/1.
int f4b_capsule_sphere(void* cap, void* sph);

// 0x14018ad60 : void*(A*, out*, B*) — 3x3 matrix multiplication C=A*B; writes out. Returns out.
void* f4b_mat3_mul(void* A, void* out, void* B);

// 0x140837390 : void*(q*, out*) — dual-quaternion conjugate; writes out[0..0x18]. Returns out.
void* f4b_dquat_conj(void* q, void* out);

// 0x14018ab00 : void(out*, mat*) — 3x3 matrix -> normalized quaternion in out[0..0xc].
void f4b_mat_to_quat(void* out, void* mat);

// 0x14059d320 : void(out*, vec*) — minimal arc quaternion from +X to vec. Writes out[0..0xc].
void f4b_dir_to_quat(void* out, void* vec);

// 0x1404d2140 : void(A*, B*, float t, out*) — lerp of large struct (19 fields; skips 0x8).
void f4b_bigstruct_lerp(void* A, void* B, float t, void* out);

// 0x1403a1c40 : void(A*, B*, float t, out*) — lerp of contiguous struct of 17 floats (0x0..0x40).
void f4b_struct_lerp17(void* A, void* B, float t, void* out);

// 0x140eb3c10 : int(ctx*, out*, A*, B*) — blend of 2 points + ctx[0x60]; ret bounds check 0/1.
int f4b_blend_points(void* ctx, void* out, void* A, void* B);

// 0x14018d2b0 : void(out*, pos*, dir*, up*, int flag) — builds a 4x4 view/look-at matrix in out.
void f4b_build_lookat(void* out, void* pos, void* dir, void* up, int flag);

// 0x140e60dd0 : int(planes*, vec*) — SIMD position/convex test (cmpps/movmskps). Ret 0/1.
int f4b_convex_test(void* planes, void* vec);

// 0x140eaf0a0 : int(ray*, cyl*, out*) — ray x capped cylinder intersection; writes t in out. Ret 0/1.
int f4b_ray_cylinder(void* ray, void* cyl, void* out);

// 0x140d18620 : void(this, f1, f2, f3, f5, f6) — geometric table baker in struct this (span up to 0x478).
void f4b_geo_bake(void* self, float f1, float f2, float f3, float f5, float f6);

}  // namespace d3priv

#endif

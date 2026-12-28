// F4B — TIER B reimplementations (see include/d3priv/f4b.hpp). SSE intrinsics for
// the FP part (1:1 with divss/mulss/cvttss2si/cvtdq2ps): byte-exact. They operate on
// char* with fixed offsets, mirroring the original's loads/stores. Not asm,
// does not call the original.
#include "d3priv/f4b.hpp"

#include <immintrin.h>

#include <cstdint>
#include <cstring>

namespace d3priv {
namespace {

inline float ldf(const void* p, int off) {
    float v;
    std::memcpy(&v, static_cast<const char*>(p) + off, 4);
    return v;
}
inline std::int32_t ldi(const void* p, int off) {
    std::int32_t v;
    std::memcpy(&v, static_cast<const char*>(p) + off, 4);
    return v;
}
inline void sti(void* p, int off, std::int32_t v) {
    std::memcpy(static_cast<char*>(p) + off, &v, 4);
}
inline void stf(void* p, int off, __m128 v) {
    float f = _mm_cvtss_f32(v);
    std::memcpy(static_cast<char*>(p) + off, &f, 4);
}
inline void cpy4(void* dst, int od, const void* src, int os) {
    std::memcpy(static_cast<char*>(dst) + od, static_cast<const char*>(src) + os, 4);
}
inline std::uint64_t ld8(const void* p, int off) {
    std::uint64_t v;
    std::memcpy(&v, static_cast<const char*>(p) + off, 8);
    return v;
}
inline __m128 ldps(const void* p, int off) {
    return _mm_loadu_ps(reinterpret_cast<const float*>(static_cast<const char*>(p) + off));
}
inline void stps(void* p, int off, __m128 v) {
    _mm_storeu_ps(reinterpret_cast<float*>(static_cast<char*>(p) + off), v);
}
inline float fbitsf(std::uint32_t u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}
inline void st8(void* p, int off, std::uint64_t v) {
    std::memcpy(static_cast<char*>(p) + off, &v, 8);
}

// one axis: (val - lo)/(hi - lo) * (float)(int)n  -> trunc to int
inline std::int32_t eixo(float val, float lo, float hi, std::int32_t n) {
    __m128 t = _mm_sub_ss(_mm_set_ss(val), _mm_set_ss(lo));   // val - lo
    __m128 d = _mm_sub_ss(_mm_set_ss(hi), _mm_set_ss(lo));    // hi - lo
    t = _mm_div_ss(t, d);
    t = _mm_mul_ss(t, _mm_cvt_si2ss(_mm_setzero_ps(), n));    // cvtdq2ps(n)
    return _mm_cvtt_ss2si(t);
}

}  // namespace

void f4b_grid_map(void* a, void* b, void* c) {
    // X (written first at c+0x4): minx@0x10, maxx@0x18, n0@0x34, point@b+0
    sti(c, 0x4, eixo(ldf(b, 0), ldf(a, 0x10), ldf(a, 0x18), ldi(a, 0x34)));
    // Y (c+0x0): miny@0x14, maxy@0x1c, n1@0x30, point@b+4
    sti(c, 0x0, eixo(ldf(b, 4), ldf(a, 0x14), ldf(a, 0x1c), ldi(a, 0x30)));
}

void f4b_norm4(void* p) {
    __m128 X = _mm_set_ss(ldf(p, 0)), Y = _mm_set_ss(ldf(p, 4)), Z = _mm_set_ss(ldf(p, 8)),
           W = _mm_set_ss(ldf(p, 0xc));
    __m128 zz = _mm_mul_ss(Z, Z);
    __m128 ww = _mm_mul_ss(W, W);
    __m128 xx = _mm_mul_ss(X, X);
    __m128 s2 = _mm_add_ss(ww, zz);           // w² + z²
    __m128 yy = _mm_mul_ss(Y, Y);
    __m128 s1 = _mm_add_ss(xx, yy);           // x² + y²
    __m128 sum = _mm_add_ss(s2, s1);          // (w²+z²) + (x²+y²)
    __m128 sc = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(sum));  // 1 / sqrt(sum)
    stf(p, 8, _mm_mul_ss(Z, sc));
    stf(p, 0xc, _mm_mul_ss(W, sc));
    stf(p, 0, _mm_mul_ss(X, sc));
    stf(p, 4, _mm_mul_ss(Y, sc));
}

void f4b_quad_setup(void* c, void* d) {
    const __m128 k = _mm_set_ss(0.4f);  // 0x3ecccccd
    sti(c, 0x0, _mm_cvtt_ss2si(_mm_mul_ss(_mm_set_ss(ldf(d, 0xc)), k)));
    sti(c, 0x4, _mm_cvtt_ss2si(_mm_mul_ss(_mm_set_ss(ldf(d, 0x10)), k)));
    stf(c, 0xc, _mm_sub_ss(_mm_set_ss(ldf(d, 0x4)), _mm_set_ss(ldf(d, 0x10))));
    stf(c, 0x8, _mm_sub_ss(_mm_set_ss(ldf(d, 0x0)), _mm_set_ss(ldf(d, 0xc))));
    for (int k2 = 0; k2 < 6; k2++) cpy4(c, 0x18 + k2 * 4, d, k2 * 4);
}

void* f4b_str_ctor(void* p) {
    for (int o = 0; o < 0x20; o += 8) st8(p, o, 0);  // zeroes [0,0x20)
    st8(p, 0x20, 0xf);                               // capacity = 15
    return p;
}

int f4b_trunc_y(void* p) { return _mm_cvtt_ss2si(_mm_set_ss(ldf(p, 4))); }

int f4b_grid_index(void* g, void* b) {
    float x = ldf(b, 0), y = ldf(b, 4);
    if (!(x >= 0.0f)) return -1;    // comiss x,0 ; jb (x<0 or NaN) -> -1
    if (!(y >= 0.0f)) return -1;
    const __m128 k = _mm_set_ss(0.4f);
    int col = _mm_cvtt_ss2si(_mm_mul_ss(_mm_set_ss(x), k));
    int row = _mm_cvtt_ss2si(_mm_mul_ss(_mm_set_ss(y), k));
    int w = ldi(g, 0), h = ldi(g, 4);
    if (col >= w) return -1;        // cmp col,w ; jge
    if (row >= h) return -1;
    return w * row + col;          // imul w,row ; add col
}

void* f4b_vtbl_ctor(void* p) {
    st8(p, 0x0, 0x140fc70a8ull);   // [p]   = final vtable (3 writes, last one wins)
    st8(p, 0x8, 0x140fc70b8ull);   // [p+8] = 2nd vtable
    st8(p, 0x10, 0);               // [p+0x10..0x17] = 0 (from the movups zero)
    return p;
}

void f4b_mat_inverse(void* c, void* d) {
    const char* dd = static_cast<const char*>(d);
    char* cc = static_cast<char*>(c);
    __m128 r0 = _mm_loadu_ps(reinterpret_cast<const float*>(dd + 0x00));
    __m128 r1 = _mm_loadu_ps(reinterpret_cast<const float*>(dd + 0x10));
    __m128 r2 = _mm_loadu_ps(reinterpret_cast<const float*>(dd + 0x20));
    __m128 x3 = _mm_shuffle_ps(_mm_shuffle_ps(r0, r1, 0x00), r2, 0xc8);
    __m128 x1 = _mm_shuffle_ps(_mm_shuffle_ps(r0, r1, 0x55), r2, 0xd8);
    __m128 x4 = _mm_shuffle_ps(_mm_shuffle_ps(r0, r1, 0xaa), r2, 0xe8);
    _mm_storeu_ps(reinterpret_cast<float*>(cc + 0x00), x3);
    _mm_storeu_ps(reinterpret_cast<float*>(cc + 0x10), x1);
    _mm_storeu_ps(reinterpret_cast<float*>(cc + 0x20), x4);
    __m128 r3 = _mm_loadu_ps(reinterpret_cast<const float*>(dd + 0x30));
    __m128 t = _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0x55), x1);
    __m128 u = _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0x00), x3);
    __m128 v = _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0xaa), x4);
    t = _mm_add_ps(t, u);
    t = _mm_add_ps(t, v);
    _mm_storeu_ps(reinterpret_cast<float*>(cc + 0x30), _mm_sub_ps(_mm_setzero_ps(), t));
}

// transforms a vector (xb,xb,xb,xb)/(yb)/(zb) of a[off] by the 3 rows of m + m[0x30].
// FP order = disasm: row1*c1 + row0*c0 + row2*c2 + row3.
static inline __m128 xform_vec(const void* a, int off, const void* m) {
    __m128 v = ldps(a, off);
    __m128 t = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), ldps(m, 0x10));          // a1 * r1
    t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), ldps(m, 0x00)));  // + a0 * r0
    t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), ldps(m, 0x20)));  // + a2 * r2
    t = _mm_add_ps(t, ldps(m, 0x30));                                         // + r3
    return t;
}

// 0x140e46ca0 : void*(a*, out*, m*) — AABB of 3 vectors a[0x10],a[0x20],a[0x30] transformed
//   by m; out[0..0xf]=min(t0,t1,t2), out[0x10..0x1f]=max(...). Returns out.
void* f4b_aabb3(void* a, void* out, void* m) {
    __m128 t0 = xform_vec(a, 0x10, m);
    __m128 t1 = xform_vec(a, 0x20, m);
    __m128 t2 = xform_vec(a, 0x30, m);
    stps(out, 0x10, _mm_max_ps(_mm_max_ps(t0, t1), t2));
    stps(out, 0x00, _mm_min_ps(_mm_min_ps(t0, t1), t2));
    return out;
}

void* f4b_obb_xform(void* a, void* out, void* m) {
    __m128 tA = xform_vec(a, 0x10, m);
    __m128 tB = xform_vec(a, 0x20, m);
    __m128 r = _mm_set1_ps(ldf(a, 0xc));
    stps(out, 0x10, _mm_add_ps(_mm_max_ps(tA, tB), r));  // max+r
    stps(out, 0x00, _mm_sub_ps(_mm_min_ps(tA, tB), r));  // min-r
    return out;
}

void* f4b_aabb_xform2(void* a, void* out, void* m1, void* m2) {
    __m128 t1 = xform_vec(a, 0x10, m1);
    __m128 t2 = xform_vec(a, 0x10, m2);
    __m128 r = _mm_set1_ps(ldf(a, 0xc));
    stps(out, 0x00, _mm_sub_ps(_mm_min_ps(t1, t2), r));  // min-r
    stps(out, 0x10, _mm_add_ps(_mm_max_ps(t1, t2), r));  // max+r
    return out;
}

// 0x140eb5ff0 : float(obj* c) — area = 0.5 * |(P1-P0) x (P2-P0)|. Points P0@0, P1@0xc, P2@0x18
//   (3 floats each). FP order = disasm: sum = (cx² + cy²) + cz².
float f4b_tri_area(void* c) {
    __m128 ux = _mm_sub_ss(_mm_set_ss(ldf(c, 0xc)), _mm_set_ss(ldf(c, 0x0)));
    __m128 uy = _mm_sub_ss(_mm_set_ss(ldf(c, 0x10)), _mm_set_ss(ldf(c, 0x4)));
    __m128 uz = _mm_sub_ss(_mm_set_ss(ldf(c, 0x14)), _mm_set_ss(ldf(c, 0x8)));
    __m128 vx = _mm_sub_ss(_mm_set_ss(ldf(c, 0x18)), _mm_set_ss(ldf(c, 0x0)));
    __m128 vy = _mm_sub_ss(_mm_set_ss(ldf(c, 0x1c)), _mm_set_ss(ldf(c, 0x4)));
    __m128 vz = _mm_sub_ss(_mm_set_ss(ldf(c, 0x20)), _mm_set_ss(ldf(c, 0x8)));
    __m128 cx = _mm_sub_ss(_mm_mul_ss(vx, uz), _mm_mul_ss(vz, ux));  // vx*uz - vz*ux
    __m128 cy = _mm_sub_ss(_mm_mul_ss(vz, uy), _mm_mul_ss(vy, uz));  // vz*uy - vy*uz
    __m128 cz = _mm_sub_ss(_mm_mul_ss(vy, ux), _mm_mul_ss(vx, uy));  // vy*ux - vx*uy
    __m128 s = _mm_mul_ss(cx, cx);
    s = _mm_add_ss(s, _mm_mul_ss(cy, cy));
    s = _mm_add_ss(s, _mm_mul_ss(cz, cz));
    return _mm_cvtss_f32(_mm_mul_ss(_mm_sqrt_ss(s), _mm_set_ss(0.5f)));
}

// 0x1407e8530 : void*(_, out*, v*, q*) — reflection: nv=-v; s=(qy*nvy+qx*nvx)+qz*nvz;
//   out[i] = 2*(q[i]*s - nv[i]) + nv[i]. rcx not used. Returns out.
void* f4b_reflect(void* /*unused*/, void* out, void* v, void* q) {
    const __m128 sgn = _mm_set_ss(-0.0f);  // 0x80000000
    __m128 nvx = _mm_xor_ps(_mm_set_ss(ldf(v, 0x0)), sgn);
    __m128 nvy = _mm_xor_ps(_mm_set_ss(ldf(v, 0x4)), sgn);
    __m128 nvz = _mm_xor_ps(_mm_set_ss(ldf(v, 0x8)), sgn);
    __m128 qx = _mm_set_ss(ldf(q, 0x0)), qy = _mm_set_ss(ldf(q, 0x4)), qz = _mm_set_ss(ldf(q, 0x8));
    __m128 s = _mm_mul_ss(qy, nvy);
    s = _mm_add_ss(s, _mm_mul_ss(qx, nvx));
    s = _mm_add_ss(s, _mm_mul_ss(qz, nvz));
    __m128 ox = _mm_sub_ss(_mm_mul_ss(qx, s), nvx);
    ox = _mm_add_ss(_mm_add_ss(ox, ox), nvx);
    __m128 oy = _mm_sub_ss(_mm_mul_ss(qy, s), nvy);
    oy = _mm_add_ss(_mm_add_ss(oy, oy), nvy);
    __m128 oz = _mm_sub_ss(_mm_mul_ss(qz, s), nvz);
    oz = _mm_add_ss(_mm_add_ss(oz, oz), nvz);
    stf(out, 0x0, ox);
    stf(out, 0x4, oy);
    stf(out, 0x8, oz);
    return out;
}

// 0x14018c1b0 : float(a*, b*, out*) — dot4 with orientation. dot=(b3*a3+a2*b2)+(a1*b1+a0*b0)
//   (i*4). If dot>=0: out=a (raw copy), ret=dot. Otherwise: out=-a, ret=-dot (sign xor).
float f4b_dot_orient(void* a, void* b, void* out) {
    __m128 t3 = _mm_mul_ss(_mm_set_ss(ldf(b, 0xc)), _mm_set_ss(ldf(a, 0xc)));
    t3 = _mm_add_ss(t3, _mm_mul_ss(_mm_set_ss(ldf(a, 0x8)), _mm_set_ss(ldf(b, 0x8))));
    __m128 t1 = _mm_mul_ss(_mm_set_ss(ldf(a, 0x4)), _mm_set_ss(ldf(b, 0x4)));
    t1 = _mm_add_ss(t1, _mm_mul_ss(_mm_set_ss(ldf(a, 0x0)), _mm_set_ss(ldf(b, 0x0))));
    t3 = _mm_add_ss(t3, t1);
    float dot = _mm_cvtss_f32(t3);
    if (dot >= 0.0f) {  // comiss/jae: NaN falls into the else
        cpy4(out, 0x0, a, 0x0);
        cpy4(out, 0x4, a, 0x4);
        cpy4(out, 0x8, a, 0x8);
        cpy4(out, 0xc, a, 0xc);
        return dot;
    }
    const __m128 sgn = _mm_set_ss(-0.0f);
    stf(out, 0x0, _mm_xor_ps(_mm_set_ss(ldf(a, 0x0)), sgn));
    stf(out, 0x4, _mm_xor_ps(_mm_set_ss(ldf(a, 0x4)), sgn));
    stf(out, 0x8, _mm_xor_ps(_mm_set_ss(ldf(a, 0x8)), sgn));
    stf(out, 0xc, _mm_xor_ps(_mm_set_ss(ldf(a, 0xc)), sgn));
    return _mm_cvtss_f32(_mm_xor_ps(t3, sgn));
}

// 0x140eabdc0 : void(scale*, box*, out*) — int box -> scaled coords.
//   dx=(float)(u32)(box[8]-box[0]); dy=(float)(u32)(box[0xc]-box[4]) (32b sub, zero-ext for i64 cvt).
//   out[8]=trunc(dx*s[8])+box[0]; out[0xc]=trunc(dy*s[0xc])+box[4];
//   out[0]=trunc(dx*s[0])+box[0]; out[4]=trunc(dy*s[4])+box[4].
// 0x14092b500 : void*(out*, cfg*, u32 count) — initializes out and applies fade.
//   out[0]=8(q), out[8]=0(q), out[0x10]=0(q), out[0x18]=1.0f, out[0x20]=0.
//   bit2 of cfg[0x10] cleared -> returns out. Otherwise v=(float)(u32)cfg[0x34]; out[0x20]=v.
//   If bit4 & cfg[0x3c]<=0 (ordered) & bit3: v=min(v,(float)(u32)cfg[0x38]).
//   Always: e=min(count,100)u; out[0x20]=v - ((float)e*0.01f*v).
void* f4b_init_fade(void* out, void* cfg, std::uint32_t count) {
    st8(out, 0x0, 8);
    st8(out, 0x8, 0);
    st8(out, 0x10, 0);
    sti(out, 0x18, 0x3f800000);  // 1.0f
    sti(out, 0x20, 0);
    std::uint32_t c10 = static_cast<std::uint32_t>(ldi(cfg, 0x10));
    if (!((c10 >> 2) & 1)) return out;
    __m128 v = _mm_set_ss(static_cast<float>(static_cast<std::uint32_t>(ldi(cfg, 0x34))));
    stf(out, 0x20, v);
    if (((c10 >> 4) & 1) && ldf(cfg, 0x3c) <= 0.0f && ((c10 >> 3) & 1)) {
        __m128 o = _mm_set_ss(static_cast<float>(static_cast<std::uint32_t>(ldi(cfg, 0x38))));
        v = _mm_min_ss(v, o);
        stf(out, 0x20, v);
    }
    std::uint32_t e = count < 100u ? count : 100u;
    __m128 f = _mm_mul_ss(_mm_set_ss(static_cast<float>(e)), _mm_set_ss(0.01f));
    f = _mm_mul_ss(f, v);
    stf(out, 0x20, _mm_sub_ss(v, f));
    return out;
}

// 0x140be9ef0 : void*(dst*, src*) — struct "move" (~0xc0): copies fields from src to dst and
//   ZEROES src[0x10] (8 bytes) after copying it. Gaps [0x5a,0x60) and [0x74,0x78) are NOT touched.
void* f4b_struct_move(void* dst, void* src) {
    char* d = static_cast<char*>(dst);
    char* s = static_cast<char*>(src);
    std::memcpy(d + 0x00, s + 0x00, 8);
    std::memcpy(d + 0x08, s + 0x08, 8);
    std::memcpy(d + 0x10, s + 0x10, 8);
    std::uint64_t z = 0;
    std::memcpy(s + 0x10, &z, 8);  // zeroes the source after copying
    std::memcpy(d + 0x18, s + 0x18, 8);
    std::memcpy(d + 0x20, s + 0x20, 8);
    std::memcpy(d + 0x28, s + 0x28, 8);
    std::memcpy(d + 0x30, s + 0x30, 16);
    std::memcpy(d + 0x40, s + 0x40, 16);
    std::memcpy(d + 0x50, s + 0x50, 8);
    std::memcpy(d + 0x58, s + 0x58, 1);
    std::memcpy(d + 0x59, s + 0x59, 1);
    std::memcpy(d + 0x60, s + 0x60, 8);
    std::memcpy(d + 0x68, s + 0x68, 8);
    std::memcpy(d + 0x70, s + 0x70, 4);
    std::memcpy(d + 0x78, s + 0x78, 16);
    std::memcpy(d + 0x88, s + 0x88, 16);
    std::memcpy(d + 0x98, s + 0x98, 8);
    std::memcpy(d + 0xa0, s + 0xa0, 16);
    std::memcpy(d + 0xb0, s + 0xb0, 16);
    return dst;
}

// 0x14012d070 : void*(obj* p) — constructor (~0x118): final vtable 0x140fc9120 at [0] (the 1st
//   write 0x140fc9098 is overwritten); 6 sub-"strings" (16 zeros @off+8, 0 @off+0x18, cap=0xf
//   @off+0x20) at off=0x08,0x28,0x48,0x68,0x88,0xa8; zeroed tail with [0xe4]=-1. Returns p.
//   Gap [0xdd,0xe0) not touched. Absolute addresses (image @0x140000000).
void* f4b_obj_ctor(void* p) {
    char* b = static_cast<char*>(p);
    st8(p, 0x00, 0x140fc9120ull);
    static const int offs[] = {0x08, 0x28, 0x48, 0x68, 0x88, 0xa8};
    for (int off : offs) {
        st8(p, off + 0x00, 0);  // [off..off+0x10) = 0 (movups)
        st8(p, off + 0x08, 0);
        st8(p, off + 0x10, 0);
        st8(p, off + 0x18, 0xf);  // short capacity
    }
    st8(p, 0xc8, 0);
    st8(p, 0xd0, 0);
    sti(p, 0xd8, 0);
    b[0xdc] = 0;
    sti(p, 0xe0, 0);
    sti(p, 0xe4, -1);  // 0xffffffff
    st8(p, 0xe8, 0);
    st8(p, 0xf0, 0);
    st8(p, 0xf8, 0);
    st8(p, 0x100, 0);
    st8(p, 0x108, 0);
    st8(p, 0x110, 0);
    return p;
}

// 0x1405a1ad0 : void*(out*, in*) — 4 floats -> 4 bytes. v=(in[i]+1.0f)*c7; if v>=0: min(v,255);
//   otherwise 0; out[i]=(byte)trunc(v). c7=0x42fffd71. Returns out.
void* f4b_float_to_bytes(void* out, void* in) {
    const __m128 c5 = _mm_set_ss(255.0f), c6 = _mm_set_ss(1.0f), c7 = _mm_set_ss(fbitsf(0x42fffd71u));
    char* o = static_cast<char*>(out);
    for (int i = 0; i < 4; i++) {
        __m128 v = _mm_mul_ss(_mm_add_ss(_mm_set_ss(ldf(in, i * 4)), c6), c7);
        v = (_mm_cvtss_f32(v) >= 0.0f) ? _mm_min_ss(v, c5) : _mm_setzero_ps();
        o[i] = static_cast<char>(_mm_cvtt_ss2si(v));
    }
    return out;
}

// 0x14018c0d0 : void(a*, b*, float t, out*) — out = normalize( lerp(a,b,t) ) on 4 floats.
//   arg2 (t) arrives in xmm2; out in r9. lerp_i=(b[i]-a[i])*t+a[i]; len²=(w²+z²)+(x²+y²).
void f4b_lerp_norm(void* a, void* b, float t, void* out) {
    __m128 vt = _mm_set_ss(t);
    auto lp = [&](int o) {
        return _mm_add_ss(
            _mm_mul_ss(_mm_sub_ss(_mm_set_ss(ldf(b, o)), _mm_set_ss(ldf(a, o))), vt),
            _mm_set_ss(ldf(a, o)));
    };
    __m128 x = lp(0x0), y = lp(0x4), z = lp(0x8), w = lp(0xc);
    __m128 s = _mm_add_ss(_mm_mul_ss(w, w), _mm_mul_ss(z, z));
    s = _mm_add_ss(s, _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y)));
    __m128 inv = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(s));
    stf(out, 0x0, _mm_mul_ss(x, inv));
    stf(out, 0x4, _mm_mul_ss(y, inv));
    stf(out, 0x8, _mm_mul_ss(z, inv));
    stf(out, 0xc, _mm_mul_ss(w, inv));
}

// 0x1408f4260 : int(a*, b*, c*) — classifies edge and returns 1..4; stores 1 float in a[0] or a[4].
//   minss(x,y)=(x<y)?x:y (NaN->y). Branches via comiss (ordered; NaN falls into the "<" branch).
int f4b_classify(void* a, void* b, void* c) {
    float a0 = ldf(a, 0), a1 = ldf(a, 4);
    float b0 = ldf(b, 0), b1 = ldf(b, 4);
    float c0 = ldf(c, 0), c1 = ldf(c, 4);
    float dca0 = c0 - a0, dab0 = a0 - b0;
    float dab1 = a1 - b1, dca1 = c1 - a1;
    float min_x = (dca0 < dab0) ? dca0 : dab0;  // minss(dca0, dab0)
    float min_y = (dca1 < dab1) ? dca1 : dab1;  // minss(dca1, dab1)
    if (min_x >= min_y) {                        // jae .elseA
        if (dab1 >= dca1) {                      // jae .elseB -> eax=4
            stf(a, 4, _mm_set_ss(c1));
            return 4;
        }
        stf(a, 4, _mm_set_ss(b1));
        return 3;
    }
    float v = (dab0 >= dca0) ? c0 : b0;  // jb not taken (dab0>=dca0 ordered) -> c0
    stf(a, 0, _mm_set_ss(v));
    return (dca0 > dab0) ? 1 : 2;  // setbe=!(dca0>dab0); inc -> 2 if setbe, otherwise 1
}

// 0x140d6bee0 : void(p*) — in-place "butterfly" transform on 8 floats p[0..0x1c].
//   Reads all 8 before writing. Pairs (0,4)(2,6)(1,5)(3,7); sums/diffs combined.
void f4b_butterfly(void* p) {
    __m128 i0 = _mm_set_ss(ldf(p, 0x0)), i1 = _mm_set_ss(ldf(p, 0x4));
    __m128 i2 = _mm_set_ss(ldf(p, 0x8)), i3 = _mm_set_ss(ldf(p, 0xc));
    __m128 i4 = _mm_set_ss(ldf(p, 0x10)), i5 = _mm_set_ss(ldf(p, 0x14));
    __m128 i6 = _mm_set_ss(ldf(p, 0x18)), i7 = _mm_set_ss(ldf(p, 0x1c));
    __m128 s04 = _mm_add_ss(i0, i4), d40 = _mm_sub_ss(i4, i0);
    __m128 s26 = _mm_add_ss(i2, i6), d62 = _mm_sub_ss(i6, i2);
    __m128 s15 = _mm_add_ss(i1, i5), d51 = _mm_sub_ss(i5, i1);
    __m128 s37 = _mm_add_ss(i3, i7), d73 = _mm_sub_ss(i7, i3);
    stf(p, 0x18, _mm_add_ss(s04, s26));
    stf(p, 0x10, _mm_sub_ss(s26, s04));
    stf(p, 0x00, _mm_add_ss(d62, d51));
    stf(p, 0x08, _mm_sub_ss(d62, d51));
    stf(p, 0x0c, _mm_add_ss(d40, d73));
    stf(p, 0x04, _mm_sub_ss(d73, d40));
    stf(p, 0x1c, _mm_add_ss(s37, s15));
    stf(p, 0x14, _mm_sub_ss(s37, s15));
}

// 0x1401e7250 : int(a*, b*, float scale) — n=b[0]-a[0] (int); f=(float)n*scale; rounds f
//   (magic-number idiom for |f|<=2^23-0.5; double+banker's for larger |f|); ret round(f)+a[0].
//   scale arrives in xmm2. Mirrors the binary op by op (includes NaN/overflow like the original).
int f4b_round_scale(void* a, void* b, float scale) {
    std::int32_t base = ldi(a, 0);
    std::int32_t n = ldi(b, 0) - base;
    __m128 vf = _mm_mul_ss(_mm_set_ss(static_cast<float>(n)), _mm_set_ss(scale));
    float f = _mm_cvtss_f32(vf);
    std::uint32_t fb;
    std::memcpy(&fb, &f, 4);
    float absf = fbitsf(fb & 0x7fffffffu);
    const __m128 magic = _mm_set_ss(fbitsf(0x4b000000u));  // 2^23
    std::int32_t eax;
    if (!(absf > fbitsf(0x4affffffu))) {  // jbe (<=, NaN too) -> magic-number path
        if (f > 0.0f) {
            std::uint32_t g;
            float gf = _mm_cvtss_f32(_mm_add_ss(vf, magic));
            std::memcpy(&g, &gf, 4);
            eax = static_cast<std::int32_t>(g & 0x7fffffu);
        } else if (f < 0.0f || f != f) {  // jae not taken (f<0 or NaN)
            std::uint32_t g;
            float gf = _mm_cvtss_f32(_mm_sub_ss(vf, magic));
            std::memcpy(&g, &gf, 4);
            eax = -static_cast<std::int32_t>(g & 0x7fffffu);
        } else {  // f == 0
            eax = 0;
        }
    } else if (f >= 0.0f) {  // large path, f>=0: +0.5, trunc, dec if negative
        __m128 g = _mm_add_ss(vf, _mm_set_ss(0.5f));
        std::int32_t t = _mm_cvtt_ss2si(g);
        eax = (_mm_cvtss_f32(g) >= 0.0f) ? t : (t - 1);
    } else {  // large path, f<0: -0.5, double, banker's correction
        __m128d gd = _mm_cvtss_sd(_mm_setzero_pd(), _mm_sub_ss(vf, _mm_set_ss(0.5f)));
        double d = _mm_cvtsd_f64(gd);
        std::int64_t k = _mm_cvttsd_si64(gd);
        double finald;
        if (k == static_cast<std::int64_t>(0x8000000000000000ull)) {
            finald = d;
        } else {
            double dk = static_cast<double>(k);
            if (dk == d) {
                finald = d;
            } else {
                std::uint64_t db;
                std::memcpy(&db, &d, 8);
                k += static_cast<std::int64_t>(((db >> 63) & 1) ^ 1);  // d>=0 ? +1 : +0
                finald = static_cast<double>(k);
            }
        }
        eax = _mm_cvttsd_si32(_mm_set_sd(finald));
    }
    return eax + base;
}

// 0x140eae020 : int(box*, sph*) — sphere (center sph[0..8], radius sph[0xc]) intersects AABB
//   (center box[0..8], half-ext box[0xc..0x14])? dist²(sphere_center, box) <= radius².
//   Per axis: mn=c-ext, mx=c+ext; d = p<mn? p-mn : p>mx? p-mx : 0 (inside). NaN->outside.
int f4b_sphere_box(void* box, void* sph) {
    auto axd = [](float p, float mn, float mx) -> __m128 {
        __m128 d;
        if (!(p >= mn))
            d = _mm_sub_ss(_mm_set_ss(p), _mm_set_ss(mn));
        else if (p > mx)
            d = _mm_sub_ss(_mm_set_ss(p), _mm_set_ss(mx));
        else
            return _mm_setzero_ps();
        return _mm_mul_ss(d, d);
    };
    auto mn = [&](int o, int e) {
        return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(ldf(box, o)), _mm_set_ss(ldf(box, e))));
    };
    auto mx = [&](int o, int e) {
        return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(ldf(box, o)), _mm_set_ss(ldf(box, e))));
    };
    __m128 acc = axd(ldf(sph, 0x0), mn(0x0, 0xc), mx(0x0, 0xc));
    acc = _mm_add_ss(acc, axd(ldf(sph, 0x4), mn(0x4, 0x10), mx(0x4, 0x10)));
    acc = _mm_add_ss(acc, axd(ldf(sph, 0x8), mn(0x8, 0x14), mx(0x8, 0x14)));
    __m128 r = _mm_set_ss(ldf(sph, 0xc));
    __m128 r2 = _mm_mul_ss(r, r);
    return (_mm_cvtss_f32(acc) > _mm_cvtss_f32(r2)) ? 0 : 1;  // setbe = !(acc > r²)
}

// 0x140e62ca0 : int(mat*, out*, v*) — argmax of 3 rows: s_i=(v1*m_i1+v0*m_i0)+v2*m_i2.
//   Selects the row with the largest sum (cmpltps -> uniform blends), writes 16 bytes into out,
//   returns index 0/1/2. mat requires alignment (mulps-mem). NaN in s -> no swap (s<x false).
int f4b_argmax_row(void* mat, void* out, void* v) {
    __m128 v0 = _mm_set_ss(ldf(v, 0)), v1 = _mm_set_ss(ldf(v, 4)), v2 = _mm_set_ss(ldf(v, 8));
    auto dot3 = [&](int row) {
        __m128 s = _mm_add_ss(_mm_mul_ss(v1, _mm_set_ss(ldf(mat, row + 4))),
                              _mm_mul_ss(v0, _mm_set_ss(ldf(mat, row + 0))));
        s = _mm_add_ss(s, _mm_mul_ss(v2, _mm_set_ss(ldf(mat, row + 8))));
        return _mm_cvtss_f32(s);
    };
    float s0 = dot3(0x0), s1 = dot3(0x10), s2 = dot3(0x20);
    int idx, row;
    float best;
    if (s0 < s1) {
        best = s1;
        row = 0x10;
        idx = 1;
    } else {
        best = s0;
        row = 0x0;
        idx = 0;
    }
    if (best < s2) {
        row = 0x20;
        idx = 2;
    }
    std::memcpy(out, static_cast<char*>(mat) + row, 16);
    return idx;
}

// 0x14057f650 : float(a*, b*) — wrap/frac. b: ints d0@0,d1@4,d2@8; a: floats f@4, r@8.
//   d2==0 -> 0. d0==0 -> (float)d1/(float)d2. If f<~1e-6 & ~0.99999<r -> frac((float)d1/(float)d2).
//   Otherwise: m=trunc((float)d2*r); d1<=m -> d1/d2; otherwise c=trunc((float)d2*f); m2=m-c;
//   m2==0 -> c/d2; otherwise ((d1-c)%m2 + c)/d2.  (idiv = truncated signed remainder)
float f4b_wrap_frac(void* a, void* b) {
    std::int32_t d0 = ldi(b, 0), d1 = ldi(b, 4), d2 = ldi(b, 8);
    if (d2 == 0) return 0.0f;
    __m128 fd2 = _mm_set_ss(static_cast<float>(d2));
    if (d0 == 0) return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(static_cast<float>(d1)), fd2));
    float f = ldf(a, 4), r = ldf(a, 8);
    if (!(f >= fbitsf(0x358637bdu)) && !(fbitsf(0x3f7fffefu) >= r)) {
        __m128 q = _mm_div_ss(_mm_set_ss(static_cast<float>(d1)), fd2);
        std::int32_t k = _mm_cvtt_ss2si(q);
        return _mm_cvtss_f32(_mm_sub_ss(q, _mm_set_ss(static_cast<float>(k))));
    }
    std::int32_t m = _mm_cvtt_ss2si(_mm_mul_ss(fd2, _mm_set_ss(r)));
    std::int32_t edx;
    if (d1 <= m) {
        edx = d1;
    } else {
        std::int32_t c = _mm_cvtt_ss2si(_mm_mul_ss(fd2, _mm_set_ss(f)));
        std::int32_t m2 = static_cast<std::int32_t>(static_cast<std::uint32_t>(m) -
                                                    static_cast<std::uint32_t>(c));
        if (m2 == 0) return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(static_cast<float>(c)), fd2));
        std::int32_t dc = static_cast<std::int32_t>(static_cast<std::uint32_t>(d1) -
                                                    static_cast<std::uint32_t>(c));
        edx = static_cast<std::int32_t>(static_cast<std::uint32_t>(dc % m2) +
                                        static_cast<std::uint32_t>(c));
    }
    return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(static_cast<float>(edx)), fd2));
}

// 0x140eb5130 : float(a*, b*, out*) — closest point to b on segment [o, o+s*dir] and dist.
//   o=a[0..8], dir=a[0xc..0x14], s=a[0x18]; sd=s*dir; t=dot(b-o,sd)/|sd|²; clamp [0,1] (t<0|NaN->0);
//   out=o+sd*clamp; returns |b-out|. Sum orders per disasm.
float f4b_closest_seg(void* a, void* b, void* out) {
    __m128 s = _mm_set_ss(ldf(a, 0x18));
    __m128 sd0 = _mm_mul_ss(s, _mm_set_ss(ldf(a, 0xc)));
    __m128 sd1 = _mm_mul_ss(s, _mm_set_ss(ldf(a, 0x10)));
    __m128 sd2 = _mm_mul_ss(s, _mm_set_ss(ldf(a, 0x14)));
    __m128 e0 = _mm_sub_ss(_mm_set_ss(ldf(b, 0)), _mm_set_ss(ldf(a, 0)));
    __m128 e1 = _mm_sub_ss(_mm_set_ss(ldf(b, 4)), _mm_set_ss(ldf(a, 4)));
    __m128 e2 = _mm_sub_ss(_mm_set_ss(ldf(b, 8)), _mm_set_ss(ldf(a, 8)));
    __m128 num = _mm_add_ss(_mm_mul_ss(e0, sd0), _mm_mul_ss(e1, sd1));
    num = _mm_add_ss(num, _mm_mul_ss(e2, sd2));
    __m128 den = _mm_add_ss(_mm_mul_ss(sd1, sd1), _mm_mul_ss(sd0, sd0));
    den = _mm_add_ss(den, _mm_mul_ss(sd2, sd2));
    __m128 t = _mm_div_ss(num, den);
    __m128 cl = (_mm_cvtss_f32(t) >= 0.0f) ? _mm_min_ss(t, _mm_set_ss(1.0f)) : _mm_setzero_ps();
    __m128 cp0 = _mm_add_ss(_mm_mul_ss(sd0, cl), _mm_set_ss(ldf(a, 0)));
    __m128 cp1 = _mm_add_ss(_mm_mul_ss(sd1, cl), _mm_set_ss(ldf(a, 4)));
    __m128 cp2 = _mm_add_ss(_mm_mul_ss(sd2, cl), _mm_set_ss(ldf(a, 8)));
    stf(out, 0x0, cp0);
    stf(out, 0x4, cp1);
    stf(out, 0x8, cp2);
    __m128 g2 = _mm_sub_ss(_mm_set_ss(ldf(b, 8)), cp2);
    __m128 g0 = _mm_sub_ss(_mm_set_ss(ldf(b, 0)), cp0);
    __m128 g1 = _mm_sub_ss(_mm_set_ss(ldf(b, 4)), cp1);
    __m128 dd = _mm_add_ss(_mm_mul_ss(g1, g1), _mm_mul_ss(g0, g0));
    dd = _mm_add_ss(dd, _mm_mul_ss(g2, g2));
    return _mm_cvtss_f32(_mm_sqrt_ss(dd));
}

// 0x140eade80 : void*(q*, out*, v*) — quaternion-style rotation of v. q: D@0,B@4,C@8,A@0xc; v@r8.
//   prefix=(2C*vz)+2A; w=D*vx+B*vy; P=prefix+(w+w); last=((2D*vx)+B*vy)+B*vy; inner8=prefix+last.
//   out[0]=vx-P*D; out[4]=vy-P*B; out[8]=vz-inner8*C. (distinct sum trees: do not merge)
void* f4b_quat_rotate(void* q, void* out, void* v) {
    __m128 A = _mm_set_ss(ldf(q, 0xc)), B = _mm_set_ss(ldf(q, 0x4));
    __m128 C = _mm_set_ss(ldf(q, 0x8)), D = _mm_set_ss(ldf(q, 0x0));
    __m128 vx = _mm_set_ss(ldf(v, 0x0)), vy = _mm_set_ss(ldf(v, 0x4)), vz = _mm_set_ss(ldf(v, 0x8));
    __m128 twoA = _mm_add_ss(A, A);
    __m128 Bvy = _mm_mul_ss(B, vy);
    __m128 w = _mm_add_ss(_mm_mul_ss(D, vx), Bvy);
    __m128 prefix = _mm_add_ss(_mm_mul_ss(_mm_add_ss(C, C), vz), twoA);  // 2C*vz + 2A
    __m128 P = _mm_add_ss(prefix, _mm_add_ss(w, w));
    __m128 twoDvx = _mm_mul_ss(_mm_add_ss(D, D), vx);
    __m128 inner8 = _mm_add_ss(prefix, _mm_add_ss(_mm_add_ss(twoDvx, Bvy), Bvy));
    stf(out, 0x0, _mm_sub_ss(vx, _mm_mul_ss(P, D)));
    stf(out, 0x4, _mm_sub_ss(vy, _mm_mul_ss(P, B)));
    stf(out, 0x8, _mm_sub_ss(vz, _mm_mul_ss(inner8, C)));
    return out;
}

// 0x1404fd8b0 : int(a*) — argmax of 5 "probabilities" over 4 bytes a[0..3]. S=1/255.
//   fi=byte_i*S; gi=1-fi; c1=(g0*g1)*(g3*g2); c2=(g3*g2)*(g1*f0); c3=(f1*g2)*g3; c4=g3*f2; c5=f3.
//   strict argmax (comiss/seta/cmova: NaN never wins, tie keeps the lower index). Ret 0..4.
int f4b_prob_argmax(void* a) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(a);
    __m128 S = _mm_set_ss(fbitsf(0x3b808081u));
    __m128 one = _mm_set_ss(1.0f);
    __m128 f0 = _mm_mul_ss(_mm_set_ss(static_cast<float>(p[0])), S);
    __m128 f1 = _mm_mul_ss(_mm_set_ss(static_cast<float>(p[1])), S);
    __m128 f2 = _mm_mul_ss(_mm_set_ss(static_cast<float>(p[2])), S);
    __m128 f3 = _mm_mul_ss(_mm_set_ss(static_cast<float>(p[3])), S);
    __m128 g0 = _mm_sub_ss(one, f0), g1 = _mm_sub_ss(one, f1);
    __m128 g2 = _mm_sub_ss(one, f2), g3 = _mm_sub_ss(one, f3);
    __m128 c1 = _mm_mul_ss(_mm_mul_ss(g0, g1), _mm_mul_ss(g3, g2));
    __m128 c2 = _mm_mul_ss(_mm_mul_ss(g3, g2), _mm_mul_ss(g1, f0));
    __m128 c3 = _mm_mul_ss(_mm_mul_ss(f1, g2), g3);
    __m128 c4 = _mm_mul_ss(g3, f2);
    __m128 c5 = f3;
    int idx = (_mm_cvtss_f32(c2) > _mm_cvtss_f32(c1)) ? 1 : 0;
    __m128 m = _mm_max_ss(c2, c1);
    if (_mm_cvtss_f32(c3) > _mm_cvtss_f32(m)) idx = 2;
    m = _mm_max_ss(m, c3);
    if (_mm_cvtss_f32(c4) > _mm_cvtss_f32(m)) idx = 3;
    m = _mm_max_ss(c4, m);
    if (_mm_cvtss_f32(c5) > _mm_cvtss_f32(m)) idx = 4;
    return idx;
}

// 0x140eada30 : void(out*, P*, B*, A*) — plane from 3 points. a=A-P, b=B-P (r9=A,r8=B,rdx=P).
//   n=cross: nx=a2*b1-a1*b2; ny=a0*b2-a2*b0; nz=a1*b0-a0*b1. len=sqrt((ny²+nx²)+nz²).
//   if len>1e-6: n/=len. out[0..8]=n; out[0xc]=-((nx*Px+ny*Py)+nz*Pz).
void f4b_plane_from_pts(void* out, void* P, void* B, void* A) {
    __m128 a0 = _mm_sub_ss(_mm_set_ss(ldf(A, 0x0)), _mm_set_ss(ldf(P, 0x0)));
    __m128 a1 = _mm_sub_ss(_mm_set_ss(ldf(A, 0x4)), _mm_set_ss(ldf(P, 0x4)));
    __m128 a2 = _mm_sub_ss(_mm_set_ss(ldf(A, 0x8)), _mm_set_ss(ldf(P, 0x8)));
    __m128 b0 = _mm_sub_ss(_mm_set_ss(ldf(B, 0x0)), _mm_set_ss(ldf(P, 0x0)));
    __m128 b1 = _mm_sub_ss(_mm_set_ss(ldf(B, 0x4)), _mm_set_ss(ldf(P, 0x4)));
    __m128 b2 = _mm_sub_ss(_mm_set_ss(ldf(B, 0x8)), _mm_set_ss(ldf(P, 0x8)));
    __m128 nx = _mm_sub_ss(_mm_mul_ss(a2, b1), _mm_mul_ss(a1, b2));
    __m128 ny = _mm_sub_ss(_mm_mul_ss(a0, b2), _mm_mul_ss(a2, b0));
    __m128 nz = _mm_sub_ss(_mm_mul_ss(a1, b0), _mm_mul_ss(a0, b1));
    __m128 len = _mm_sqrt_ss(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(ny, ny), _mm_mul_ss(nx, nx)), _mm_mul_ss(nz, nz)));
    if (_mm_cvtss_f32(len) > fbitsf(0x358637bdu)) {
        __m128 inv = _mm_div_ss(_mm_set_ss(1.0f), len);
        nx = _mm_mul_ss(nx, inv);
        ny = _mm_mul_ss(ny, inv);
        nz = _mm_mul_ss(nz, inv);
    }
    stf(out, 0x0, nx);
    stf(out, 0x4, ny);
    stf(out, 0x8, nz);
    __m128 dot = _mm_add_ss(_mm_add_ss(_mm_mul_ss(nx, _mm_set_ss(ldf(P, 0x0))),
                                       _mm_mul_ss(ny, _mm_set_ss(ldf(P, 0x4)))),
                            _mm_mul_ss(nz, _mm_set_ss(ldf(P, 0x8))));
    stf(out, 0xc, _mm_xor_ps(dot, _mm_set1_ps(-0.0f)));
}

// 0x14057f770 : float(rc*, rd*) — wrap/modulo on floats. rd: n@0(int), f4@4, f8@8. rc: g@4, h@8.
//   f8==0|NaN|1/60 -> 0. n==0 -> f4/f8. g<1e-6 & h>0.99999 -> frac(f4/f8). otherwise wrap-mod (see asm).
float f4b_wrap_frac2(void* rc, void* rd) {
    float f8 = ldf(rd, 0x8);
    if ((f8 == 0.0f) || (f8 != f8)) return 0.0f;
    if (f8 == fbitsf(0x3c888889u)) return 0.0f;
    std::int32_t n = ldi(rd, 0x0);
    __m128 ff8 = _mm_set_ss(f8);
    __m128 vf4 = _mm_set_ss(ldf(rd, 0x4));
    if (n == 0) return _mm_cvtss_f32(_mm_div_ss(vf4, ff8));
    float g = ldf(rc, 0x4), h = ldf(rc, 0x8);
    if (!(g >= fbitsf(0x358637bdu)) && !(fbitsf(0x3f7fffefu) >= h)) {
        __m128 q = _mm_div_ss(vf4, ff8);
        int k = _mm_cvtt_ss2si(q);
        return _mm_cvtss_f32(_mm_sub_ss(q, _mm_set_ss(static_cast<float>(k))));
    }
    __m128 m = _mm_mul_ss(ff8, _mm_set_ss(h));
    if (!(ldf(rd, 0x4) > _mm_cvtss_f32(m))) return _mm_cvtss_f32(_mm_div_ss(vf4, ff8));
    __m128 c = _mm_mul_ss(_mm_set_ss(g), ff8);
    __m128 m2 = _mm_sub_ss(m, c);
    float m2f = _mm_cvtss_f32(m2);
    if (m2f == 0.0f || m2f != m2f) return _mm_cvtss_f32(_mm_div_ss(c, ff8));
    __m128 r = _mm_sub_ss(vf4, c);
    int t = _mm_cvtt_ss2si(_mm_div_ss(r, m2));
    r = _mm_sub_ss(r, _mm_mul_ss(_mm_set_ss(static_cast<float>(t)), m2));
    r = _mm_max_ss(r, _mm_setzero_ps());
    r = _mm_add_ss(r, c);
    return _mm_cvtss_f32(_mm_div_ss(r, ff8));
}

// 0x1403aa220 : void*(q1*, out*, q2*) — quaternion product q1*q2. q=(x@0,y@4,z@8,w@0xc).
//   out0=((b*g-c*f)+a*h)+e*d; out4=((e*c-a*g)+h*b)+d*f; out8=((a*f-e*b)+h*c)+d*g;
//   outC=((d*h-e*a)-f*b)-c*g.  q1=(a,b,c,d) q2=(e,f,g,h). Sum trees per disasm.
void* f4b_quat_mul(void* q1, void* out, void* q2) {
    __m128 a = _mm_set_ss(ldf(q1, 0x0)), b = _mm_set_ss(ldf(q1, 0x4));
    __m128 c = _mm_set_ss(ldf(q1, 0x8)), d = _mm_set_ss(ldf(q1, 0xc));
    __m128 e = _mm_set_ss(ldf(q2, 0x0)), f = _mm_set_ss(ldf(q2, 0x4));
    __m128 g = _mm_set_ss(ldf(q2, 0x8)), h = _mm_set_ss(ldf(q2, 0xc));
    stf(out, 0x0, _mm_add_ss(_mm_add_ss(_mm_sub_ss(_mm_mul_ss(b, g), _mm_mul_ss(c, f)),
                                        _mm_mul_ss(a, h)), _mm_mul_ss(e, d)));
    stf(out, 0x4, _mm_add_ss(_mm_add_ss(_mm_sub_ss(_mm_mul_ss(e, c), _mm_mul_ss(a, g)),
                                        _mm_mul_ss(h, b)), _mm_mul_ss(d, f)));
    stf(out, 0x8, _mm_add_ss(_mm_add_ss(_mm_sub_ss(_mm_mul_ss(a, f), _mm_mul_ss(e, b)),
                                        _mm_mul_ss(h, c)), _mm_mul_ss(d, g)));
    stf(out, 0xc, _mm_sub_ss(_mm_sub_ss(_mm_sub_ss(_mm_mul_ss(d, h), _mm_mul_ss(e, a)),
                                        _mm_mul_ss(f, b)), _mm_mul_ss(c, g)));
    return out;
}

// 0x140eae100 : int(cap*, sph*) — capsule(z axis) x sphere overlap. cap: A@0,4,8 h@0xc r@0x10;
//   sph: center@0,4,8 radius@0xc. xy2=d0²+d1². if xy2>(pr+cr)² ->0. if az<=pz<=az+h ->1.
//   otherwise: closest on the segment (clamp r), dist² <= pr² ? 1 : 0.  Ret 0/1.
int f4b_capsule_sphere(void* cap, void* sph) {
    __m128 ax = _mm_set_ss(ldf(cap, 0x0)), ay = _mm_set_ss(ldf(cap, 0x4));
    __m128 az = _mm_set_ss(ldf(cap, 0x8)), ch = _mm_set_ss(ldf(cap, 0xc));
    __m128 cr = _mm_set_ss(ldf(cap, 0x10));
    __m128 px = _mm_set_ss(ldf(sph, 0x0)), py = _mm_set_ss(ldf(sph, 0x4));
    __m128 pz = _mm_set_ss(ldf(sph, 0x8)), pr = _mm_set_ss(ldf(sph, 0xc));
    __m128 d0 = _mm_sub_ss(px, ax), d1 = _mm_sub_ss(py, ay);
    __m128 xy2 = _mm_add_ss(_mm_mul_ss(d0, d0), _mm_mul_ss(d1, d1));
    __m128 azc = _mm_add_ss(az, ch);
    __m128 rsum = _mm_add_ss(pr, cr);
    if (_mm_cvtss_f32(xy2) > _mm_cvtss_f32(_mm_mul_ss(rsum, rsum))) return 0;
    float pzf = _mm_cvtss_f32(pz), azf = _mm_cvtss_f32(az), azcf = _mm_cvtss_f32(azc);
    if ((pzf >= azf) && !(pzf > azcf)) return 1;
    __m128 len = _mm_sqrt_ss(xy2);
    if (_mm_cvtss_f32(len) > fbitsf(0x358637bdu)) {
        __m128 inv = _mm_div_ss(_mm_set_ss(1.0f), len);
        d0 = _mm_mul_ss(d0, inv);
        d1 = _mm_mul_ss(d1, inv);
    } else {
        len = _mm_setzero_ps();
    }
    bool pz_gt_azc = pzf > azcf;
    __m128 clamped = _mm_min_ss(len, cr);
    __m128 cx = _mm_add_ss(_mm_mul_ss(clamped, d0), ax);
    __m128 cy = _mm_add_ss(_mm_mul_ss(clamped, d1), ay);
    __m128 zref = pz_gt_azc ? azc : az;
    __m128 dy = _mm_sub_ss(cy, py), dx = _mm_sub_ss(cx, px), dz = _mm_sub_ss(zref, pz);
    __m128 dist2 = _mm_add_ss(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(dx, dx)), _mm_mul_ss(dz, dz));
    return (_mm_cvtss_f32(_mm_mul_ss(pr, pr)) >= _mm_cvtss_f32(dist2)) ? 1 : 0;
}

// 0x14018ad60 : void*(A*, out*, B*) — row-major 3x3 matrix multiplication: C=A*B. Returns out.
//   out[3i+j] = ((A[3i]*B[j] + A[3i+1]*B[3+j]) + A[3i+2]*B[6+j]).  Grouping (k0+k1)+k2.
void* f4b_mat3_mul(void* A, void* out, void* B) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            __m128 t0 = _mm_mul_ss(_mm_set_ss(ldf(A, (3 * i + 0) * 4)), _mm_set_ss(ldf(B, (0 + j) * 4)));
            __m128 t1 = _mm_mul_ss(_mm_set_ss(ldf(A, (3 * i + 1) * 4)), _mm_set_ss(ldf(B, (3 + j) * 4)));
            __m128 t2 = _mm_mul_ss(_mm_set_ss(ldf(A, (3 * i + 2) * 4)), _mm_set_ss(ldf(B, (6 + j) * 4)));
            stf(out, (3 * i + j) * 4, _mm_add_ss(_mm_add_ss(t0, t1), t2));
        }
    }
    return out;
}

// 0x140837390 : void*(q*, out*) — dual-quaternion conjugate. out[0..8]=-q[0..8], out[0xc]=q[0xc].
//   dual part (out[0x10..0x18]) from cross products S4..S7 of the negated components. Returns out.
void* f4b_dquat_conj(void* q, void* out) {
    __m128 sgn = _mm_set1_ps(-0.0f);
    __m128 A = _mm_xor_ps(_mm_set_ss(ldf(q, 0x0)), sgn);
    __m128 B = _mm_xor_ps(_mm_set_ss(ldf(q, 0x4)), sgn);
    __m128 C = _mm_xor_ps(_mm_set_ss(ldf(q, 0x8)), sgn);
    __m128 D = _mm_set_ss(ldf(q, 0xc));
    stf(out, 0x0, A);
    stf(out, 0x8, C);
    stf(out, 0x4, B);
    stf(out, 0xc, D);
    __m128 Q = _mm_xor_ps(_mm_set_ss(ldf(q, 0x10)), sgn);
    __m128 R = _mm_xor_ps(_mm_set_ss(ldf(q, 0x14)), sgn);
    __m128 P = _mm_xor_ps(_mm_set_ss(ldf(q, 0x18)), sgn);
    __m128 S5 = _mm_add_ss(_mm_sub_ss(_mm_mul_ss(P, B), _mm_mul_ss(R, C)), _mm_mul_ss(Q, D));
    __m128 S6 = _mm_add_ss(_mm_sub_ss(_mm_mul_ss(Q, C), _mm_mul_ss(P, A)), _mm_mul_ss(R, D));
    __m128 S4 = _mm_add_ss(_mm_sub_ss(_mm_mul_ss(R, A), _mm_mul_ss(Q, B)), _mm_mul_ss(P, D));
    __m128 S7 = _mm_add_ss(_mm_add_ss(_mm_mul_ss(R, B), _mm_mul_ss(Q, A)), _mm_mul_ss(P, C));
    stf(out, 0x10, _mm_add_ss(_mm_add_ss(_mm_sub_ss(_mm_mul_ss(S4, B), _mm_mul_ss(S6, C)),
                                         _mm_mul_ss(A, S7)), _mm_mul_ss(S5, D)));
    stf(out, 0x14, _mm_add_ss(_mm_add_ss(_mm_sub_ss(_mm_mul_ss(S5, C), _mm_mul_ss(S4, A)),
                                         _mm_mul_ss(B, S7)), _mm_mul_ss(S6, D)));
    stf(out, 0x18, _mm_add_ss(_mm_add_ss(_mm_sub_ss(_mm_mul_ss(S6, A), _mm_mul_ss(S5, B)),
                                         _mm_mul_ss(C, S7)), _mm_mul_ss(S4, D)));
    return out;
}

// 0x14018ab00 : void(out*, mat*) — 3x3 matrix (row-major) -> normalized quaternion in out[0..0xc].
//   picks trace or largest diagonal; sumsq=(w²+z²)+(x²+y²); out=(x,y,z,w)/sqrt(sumsq).
void f4b_mat_to_quat(void* out, void* mat) {
    float m0 = ldf(mat, 0x0), m1 = ldf(mat, 0x4), m2 = ldf(mat, 0x8);
    float m3 = ldf(mat, 0xc), m4 = ldf(mat, 0x10), m5 = ldf(mat, 0x14);
    float m6 = ldf(mat, 0x18), m7 = ldf(mat, 0x1c), m8 = ldf(mat, 0x20);
    __m128 one = _mm_set_ss(1.0f);
    __m128 vm0 = _mm_set_ss(m0), vm1 = _mm_set_ss(m1), vm2 = _mm_set_ss(m2);
    __m128 vm3 = _mm_set_ss(m3), vm4 = _mm_set_ss(m4), vm5 = _mm_set_ss(m5);
    __m128 vm6 = _mm_set_ss(m6), vm7 = _mm_set_ss(m7), vm8 = _mm_set_ss(m8);
    __m128 trace1 = _mm_add_ss(_mm_add_ss(vm0, vm4), _mm_add_ss(vm8, one));
    __m128 x, y, z, w;
    if (_mm_cvtss_f32(trace1) >= 1.0f) {
        w = trace1;
        x = _mm_sub_ss(vm5, vm7);
        y = _mm_sub_ss(vm6, vm2);
        z = _mm_sub_ss(vm1, vm3);
    } else if ((m0 >= m4) && (m0 >= m8)) {
        x = _mm_add_ss(_mm_sub_ss(_mm_sub_ss(vm0, vm4), vm8), one);
        y = _mm_add_ss(vm3, vm1);
        z = _mm_add_ss(vm6, vm2);
        w = _mm_sub_ss(vm5, vm7);
    } else if ((m4 >= m0) && (m4 >= m8)) {
        y = _mm_add_ss(_mm_sub_ss(_mm_sub_ss(vm4, vm8), vm0), one);
        z = _mm_add_ss(vm7, vm5);
        x = _mm_add_ss(vm3, vm1);
        w = _mm_sub_ss(vm6, vm2);
    } else {
        z = _mm_add_ss(_mm_sub_ss(_mm_sub_ss(vm8, vm0), vm4), one);
        x = _mm_add_ss(vm6, vm2);
        y = _mm_add_ss(vm7, vm5);
        w = _mm_sub_ss(vm1, vm3);
    }
    __m128 sumsq = _mm_add_ss(_mm_add_ss(_mm_mul_ss(w, w), _mm_mul_ss(z, z)),
                              _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y)));
    __m128 inv = _mm_div_ss(one, _mm_sqrt_ss(sumsq));
    stf(out, 0x0, _mm_mul_ss(x, inv));
    stf(out, 0x4, _mm_mul_ss(y, inv));
    stf(out, 0x8, _mm_mul_ss(z, inv));
    stf(out, 0xc, _mm_mul_ss(w, inv));
}

// 0x14059d320 : void(out*, vec*) — minimal arc quaternion from +X to vec (normalized).
//   len<=1e-6 or nx>0.99899 -> (0,0,0,1); nx<-0.99899 -> (1,0,0,0);
//   otherwise s=sqrt(2*nx+2); out=(0, -nz/s, ny/s, s/2). Fallback if s2<1e-6: (0,-nz,ny)/|..| w=0.
void f4b_dir_to_quat(void* out, void* vec) {
    __m128 vx = _mm_set_ss(ldf(vec, 0x0)), vy = _mm_set_ss(ldf(vec, 0x4)), vz = _mm_set_ss(ldf(vec, 0x8));
    __m128 len = _mm_sqrt_ss(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(vy, vy), _mm_mul_ss(vx, vx)), _mm_mul_ss(vz, vz)));
    __m128 zero = _mm_setzero_ps(), one = _mm_set_ss(1.0f);
    const float eps = fbitsf(0x358637bdu);
    if (!(_mm_cvtss_f32(len) > eps)) {
        stf(out, 0x0, zero); stf(out, 0x4, zero); stf(out, 0x8, zero); stf(out, 0xc, one);
        return;
    }
    __m128 inv = _mm_div_ss(one, len);
    __m128 nx = _mm_mul_ss(inv, vx), nz = _mm_mul_ss(inv, vz), ny = _mm_mul_ss(inv, vy);
    float nxf = _mm_cvtss_f32(nx);
    if (nxf > fbitsf(0x3f7fbe77u)) {
        stf(out, 0x0, zero); stf(out, 0x4, zero); stf(out, 0x8, zero); stf(out, 0xc, one);
        return;
    }
    if (!(nxf >= fbitsf(0xbf7fbe77u))) {
        stf(out, 0x0, one); stf(out, 0x4, zero); stf(out, 0x8, zero); stf(out, 0xc, zero);
        return;
    }
    __m128 nnz = _mm_xor_ps(nz, _mm_set1_ps(-0.0f));
    __m128 s2 = _mm_add_ss(_mm_add_ss(nx, nx), _mm_set_ss(fbitsf(0x40000000u)));
    stf(out, 0x0, zero);
    if (!(_mm_cvtss_f32(s2) < eps)) {
        __m128 s = _mm_sqrt_ss(s2);
        __m128 inv_s = _mm_div_ss(one, s);
        stf(out, 0x4, _mm_mul_ss(nnz, inv_s));
        stf(out, 0x8, _mm_mul_ss(ny, inv_s));
        stf(out, 0xc, _mm_mul_ss(s, _mm_set_ss(fbitsf(0x3f000000u))));
    } else {
        __m128 l2 = _mm_sqrt_ss(_mm_add_ss(_mm_mul_ss(nnz, nnz), _mm_mul_ss(ny, ny)));
        __m128 r4 = nnz, r8 = ny;
        if (_mm_cvtss_f32(l2) > eps) {
            __m128 inv2 = _mm_div_ss(one, l2);
            r4 = _mm_mul_ss(nnz, inv2);
            r8 = _mm_mul_ss(ny, inv2);
        }
        stf(out, 0x4, r4); stf(out, 0x8, r8); stf(out, 0xc, zero);
    }
}

// 0x1404d2140 : void(A*, B*, float t, out*) — lerp of large struct: out[off]=(B-A)*t+A.
//   19 fields (0,4,0xc..0x4c); offset 0x8 is NOT written. (shufps/mulps in asm = just vectorization.)
void f4b_bigstruct_lerp(void* A, void* B, float t, void* out) {
    __m128 vt = _mm_set_ss(t);
    static const int offs[] = {0x0,  0x4,  0xc,  0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28,
                               0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c};
    for (int off : offs) {
        __m128 a = _mm_set_ss(ldf(A, off));
        __m128 b = _mm_set_ss(ldf(B, off));
        stf(out, off, _mm_add_ss(_mm_mul_ss(_mm_sub_ss(b, a), vt), a));
    }
}

// 0x1403a1c40 : void(A*, B*, float t, out*) — lerp of contiguous struct of 17 floats (0x0..0x40).
void f4b_struct_lerp17(void* A, void* B, float t, void* out) {
    __m128 vt = _mm_set_ss(t);
    for (int off = 0x0; off <= 0x40; off += 4) {
        __m128 a = _mm_set_ss(ldf(A, off));
        __m128 b = _mm_set_ss(ldf(B, off));
        stf(out, off, _mm_add_ss(_mm_mul_ss(_mm_sub_ss(b, a), vt), a));
    }
}

// 0x140eb3c10 : int(ctx*, out*, A*, B*) — blend of 2 points (A/B/middle) + ctx[0x60] in w; bounds check.
//   d=B-A, len=|d|, nd=d/len (len>1e-6 otherwise len=0, nd=d). Aw>Bw+len->A; Bw>Aw+len->B; otherwise middle.
//   out[0xc]=wq+ctx[0x60]. Ret (|out0|<1e5)&&(|out0xc|<1e5 or NaN) ? 1 : 0.
int f4b_blend_points(void* ctx, void* out, void* A, void* B) {
    __m128 Ax = _mm_set_ss(ldf(A, 0x0)), Ay = _mm_set_ss(ldf(A, 0x4));
    __m128 Az = _mm_set_ss(ldf(A, 0x8)), Aw = _mm_set_ss(ldf(A, 0xc));
    __m128 Bx = _mm_set_ss(ldf(B, 0x0)), By = _mm_set_ss(ldf(B, 0x4));
    __m128 Bz = _mm_set_ss(ldf(B, 0x8)), Bw = _mm_set_ss(ldf(B, 0xc));
    __m128 d0 = _mm_sub_ss(Bx, Ax), d1 = _mm_sub_ss(By, Ay), d2 = _mm_sub_ss(Bz, Az);
    __m128 len = _mm_sqrt_ss(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(d1, d1), _mm_mul_ss(d0, d0)), _mm_mul_ss(d2, d2)));
    __m128 nd0 = d0, nd1 = d1, nd2 = d2;
    if (_mm_cvtss_f32(len) > fbitsf(0x358637bdu)) {
        __m128 inv = _mm_div_ss(_mm_set_ss(1.0f), len);
        nd0 = _mm_mul_ss(d0, inv);
        nd1 = _mm_mul_ss(d1, inv);
        nd2 = _mm_mul_ss(d2, inv);
    } else {
        len = _mm_setzero_ps();
    }
    __m128 ox, oy, oz, wq;
    if (_mm_cvtss_f32(Aw) > _mm_cvtss_f32(_mm_add_ss(Bw, len))) {
        ox = Ax; oy = Ay; oz = Az; wq = Aw;
    } else if (_mm_cvtss_f32(Bw) > _mm_cvtss_f32(_mm_add_ss(Aw, len))) {
        ox = Bx; oy = By; oz = Bz; wq = Bw;
    } else {
        __m128 half = _mm_set_ss(fbitsf(0x3f000000u));
        __m128 dw = _mm_sub_ss(Bw, Aw);
        ox = _mm_add_ss(_mm_mul_ss(_mm_mul_ss(dw, nd0), half), _mm_mul_ss(_mm_add_ss(Ax, Bx), half));
        oy = _mm_add_ss(_mm_mul_ss(_mm_mul_ss(dw, nd1), half), _mm_mul_ss(_mm_add_ss(Ay, By), half));
        oz = _mm_add_ss(_mm_mul_ss(_mm_mul_ss(dw, nd2), half), _mm_mul_ss(_mm_add_ss(Az, Bz), half));
        wq = _mm_mul_ss(_mm_add_ss(_mm_add_ss(Aw, Bw), len), half);
    }
    stf(out, 0x0, ox);
    stf(out, 0x4, oy);
    stf(out, 0x8, oz);
    __m128 w = _mm_add_ss(wq, _mm_set_ss(ldf(ctx, 0x60)));
    stf(out, 0xc, w);
    __m128 absmask = _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff));
    float thr = fbitsf(0x47c35000u);
    int r = 0;
    if (!(_mm_cvtss_f32(_mm_and_ps(ox, absmask)) >= thr)) {
        float v = _mm_cvtss_f32(_mm_and_ps(w, absmask));
        r = (v < thr || v != v) ? 1 : 0;
    }
    return r;
}

// 0x14018d2b0 : void(out*, pos*, dir*, up*, int flag) — builds a 4x4 view/look-at matrix in out.
//   flag==0 negates dir. dir normalized; c=cross(up,dir) norm; a2=cross(c,dir); 3rd axis=-dir.
//   row3 = (-c.pos, -a2.pos, dir.pos, 1). flag is the 5th arg (on the stack).
void f4b_build_lookat(void* out, void* pos, void* dir, void* up, int flag) {
    __m128 sgn = _mm_set1_ps(-0.0f);
    __m128 dx = _mm_set_ss(ldf(dir, 0x0)), dy = _mm_set_ss(ldf(dir, 0x4)), dz = _mm_set_ss(ldf(dir, 0x8));
    if (flag == 0) {
        dx = _mm_xor_ps(dx, sgn); dy = _mm_xor_ps(dy, sgn); dz = _mm_xor_ps(dz, sgn);
    }
    const float eps = fbitsf(0x358637bdu);
    __m128 one = _mm_set_ss(1.0f);
    __m128 l1 = _mm_sqrt_ss(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(dx, dx), _mm_mul_ss(dy, dy)), _mm_mul_ss(dz, dz)));
    if (_mm_cvtss_f32(l1) > eps) {
        __m128 inv = _mm_div_ss(one, l1);
        dx = _mm_mul_ss(dx, inv); dy = _mm_mul_ss(dy, inv); dz = _mm_mul_ss(dz, inv);
    }
    __m128 ux = _mm_set_ss(ldf(up, 0x0)), uy = _mm_set_ss(ldf(up, 0x4)), uz = _mm_set_ss(ldf(up, 0x8));
    __m128 c0 = _mm_sub_ss(_mm_mul_ss(uz, dy), _mm_mul_ss(uy, dz));
    __m128 c1 = _mm_sub_ss(_mm_mul_ss(ux, dz), _mm_mul_ss(uz, dx));
    __m128 c2 = _mm_sub_ss(_mm_mul_ss(uy, dx), _mm_mul_ss(ux, dy));
    __m128 l2 = _mm_sqrt_ss(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(c1, c1), _mm_mul_ss(c0, c0)), _mm_mul_ss(c2, c2)));
    if (_mm_cvtss_f32(l2) > eps) {
        __m128 inv = _mm_div_ss(one, l2);
        c0 = _mm_mul_ss(c0, inv); c1 = _mm_mul_ss(c1, inv); c2 = _mm_mul_ss(c2, inv);
    }
    __m128 a20 = _mm_sub_ss(_mm_mul_ss(c1, dz), _mm_mul_ss(c2, dy));
    __m128 a21 = _mm_sub_ss(_mm_mul_ss(c2, dx), _mm_mul_ss(c0, dz));
    __m128 a22 = _mm_sub_ss(_mm_mul_ss(c0, dy), _mm_mul_ss(c1, dx));
    stf(out, 0x0, c0); stf(out, 0x10, c1); stf(out, 0x20, c2);
    stf(out, 0xc, _mm_setzero_ps()); stf(out, 0x1c, _mm_setzero_ps()); stf(out, 0x2c, _mm_setzero_ps());
    stf(out, 0x4, a20); stf(out, 0x14, a21); stf(out, 0x24, a22);
    stf(out, 0x8, _mm_xor_ps(dx, sgn)); stf(out, 0x18, _mm_xor_ps(dy, sgn)); stf(out, 0x28, _mm_xor_ps(dz, sgn));
    __m128 p0 = _mm_set_ss(ldf(pos, 0x0)), p1 = _mm_set_ss(ldf(pos, 0x4)), p2 = _mm_set_ss(ldf(pos, 0x8));
    stf(out, 0x30, _mm_xor_ps(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(c0, p0), _mm_mul_ss(c1, p1)), _mm_mul_ss(c2, p2)), sgn));
    stf(out, 0x34, _mm_xor_ps(
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(a21, p1), _mm_mul_ss(a20, p0)), _mm_mul_ss(a22, p2)), sgn));
    stf(out, 0x38,
        _mm_add_ss(_mm_add_ss(_mm_mul_ss(dx, p0), _mm_mul_ss(dy, p1)), _mm_mul_ss(dz, p2)));
    stf(out, 0x3c, one);
}

// 0x140e60dd0 : int(planes*, vec*) — SIMD position/convex test. 1:1 transcription of SSE.
//   shortcut: if 0.99619 < sum3(vec*m[0x30]) -> 1. otherwise cross3(edge,vec)*m[0x30] -> signs S0/S1/S2
//   pick plane (0x40/0x50/0x60) and edge; ret (0<=sum3(cross2(plane)*edge)) ? 1 : 0.
int f4b_convex_test(void* planes, void* vec) {
    auto ld = [](void* p, int off) {
        return _mm_loadu_ps(reinterpret_cast<const float*>(static_cast<const char*>(p) + off));
    };
    __m128 v = ld(vec, 0);
    __m128 m30 = ld(planes, 0x30);
    __m128 zero = _mm_setzero_ps();
    auto sum3 = [](__m128 x) {
        return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x, x, 0x55), _mm_shuffle_ps(x, x, 0x00)),
                          _mm_shuffle_ps(x, x, 0xaa));
    };
    if (_mm_movemask_ps(_mm_cmplt_ps(_mm_set1_ps(fbitsf(0x3f7f064fu)), sum3(_mm_mul_ps(v, m30)))) == 0xf)
        return 1;
    __m128 V1 = _mm_shuffle_ps(v, v, 0xc9);
    __m128 V2 = _mm_shuffle_ps(v, v, 0xd2);
    auto crs = [&](__m128 e) {
        return _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(e, e, 0xc9), V2),
                          _mm_mul_ps(_mm_shuffle_ps(e, e, 0xd2), V1));
    };
    auto crs2 = [&](__m128 p) {
        return _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(p, p, 0xd2), V1),
                          _mm_mul_ps(_mm_shuffle_ps(p, p, 0xc9), V2));
    };
    __m128 p0 = ld(planes, 0x0), p10 = ld(planes, 0x10), p20 = ld(planes, 0x20), p70 = ld(planes, 0x70);
    __m128 S0 = sum3(_mm_mul_ps(crs(_mm_sub_ps(p0, p70)), m30));
    __m128 S1 = sum3(_mm_mul_ps(crs(_mm_sub_ps(p10, p70)), m30));
    __m128 S2 = sum3(_mm_mul_ps(crs(_mm_sub_ps(p20, p70)), m30));
    auto all_le0 = [&](__m128 s) { return _mm_movemask_ps(_mm_cmple_ps(zero, s)) == 0xf; };
    auto all_lt0 = [&](__m128 s) { return _mm_movemask_ps(_mm_cmplt_ps(s, zero)) == 0xf; };
    __m128 sel, edge;
    if (all_le0(S0) && all_lt0(S1)) {
        sel = ld(planes, 0x40); edge = _mm_sub_ps(p10, p0);
    } else if (all_le0(S1) && all_lt0(S2)) {
        sel = ld(planes, 0x50); edge = _mm_sub_ps(p20, p10);
    } else {
        sel = ld(planes, 0x60); edge = _mm_sub_ps(p0, p20);
    }
    __m128 S3 = sum3(_mm_mul_ps(crs2(sel), edge));
    return (_mm_movemask_ps(_mm_cmple_ps(zero, S3)) == 0xf) ? 1 : 0;
}

// 0x140eaf0a0 : int(ray*, cyl*, out*) — ray x capped cylinder intersection (z axis). Writes t in out.
//   ray={o@0,4,8; dir@0xc,0x10,0x14}. cyl={cx@0,cy@4,baseZ@8,height@0xc,radius@0x10}.
//   inside the cylinder -> t=0,ret 1. otherwise quadratic of the body + 2 caps; min t; ret hit 0/1.
int f4b_ray_cylinder(void* ray, void* cyl, void* out) {
    const float eps = fbitsf(0x358637bdu);
    __m128 sgn = _mm_set1_ps(-0.0f);
    __m128 zero = _mm_setzero_ps(), one = _mm_set_ss(1.0f);
    __m128 ox = _mm_set_ss(ldf(cyl, 0x0)), oy = _mm_set_ss(ldf(cyl, 0x4));
    __m128 dx = _mm_sub_ss(_mm_set_ss(ldf(ray, 0x0)), ox);
    __m128 dy = _mm_sub_ss(_mm_set_ss(ldf(ray, 0x4)), oy);
    __m128 r = _mm_set_ss(ldf(cyl, 0x10));
    __m128 r2 = _mm_mul_ss(r, r);
    __m128 C = _mm_sub_ss(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(dx, dx)), r2);
    float rz = ldf(ray, 0x8), cz = ldf(cyl, 0x8), hgt = ldf(cyl, 0xc);
    if (!(_mm_cvtss_f32(C) > 0.0f)) {
        if (rz >= cz) {
            float top = _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(cz), _mm_set_ss(hgt)));
            if (!(rz > top)) { stf(out, 0, zero); return 1; }
        }
    }
    stf(out, 0, one);
    int eax = 0;
    __m128 dirx = _mm_set_ss(ldf(ray, 0xc)), diry = _mm_set_ss(ldf(ray, 0x10)), dirz = _mm_set_ss(ldf(ray, 0x14));
    __m128 A = _mm_add_ss(_mm_mul_ss(diry, diry), _mm_mul_ss(dirx, dirx));
    __m128 best = one;
    if (_mm_cvtss_f32(A) > eps) {
        __m128 B = _mm_add_ss(_mm_mul_ss(dirx, dx), _mm_mul_ss(diry, dy));
        __m128 disc = _mm_sub_ss(_mm_mul_ss(B, B), _mm_mul_ss(A, C));
        if (!(_mm_cvtss_f32(disc) >= 0.0f)) return eax;
        __m128 sd = _mm_sqrt_ss(disc);
        if (_mm_cvtss_f32(B) > _mm_cvtss_f32(sd)) return eax;
        __m128 tn = _mm_div_ss(_mm_sub_ss(_mm_xor_ps(B, sgn), sd), A);
        stf(out, 0, tn);
        best = tn;
        bool hit = false;
        if (_mm_cvtss_f32(tn) >= 0.0f) {
            __m128 hz = _mm_add_ss(_mm_sub_ss(_mm_set_ss(rz), _mm_set_ss(cz)), _mm_mul_ss(tn, dirz));
            if (_mm_cvtss_f32(hz) >= 0.0f && !(_mm_cvtss_f32(hz) > hgt)) { eax = 1; hit = true; }
        }
        if (!hit) {
            __m128 tf = _mm_div_ss(_mm_sub_ss(sd, B), A);
            stf(out, 0, tf);
            best = tf;
            if (_mm_cvtss_f32(tf) >= 0.0f) {
                __m128 hz2 = _mm_add_ss(_mm_sub_ss(_mm_set_ss(rz), _mm_set_ss(cz)), _mm_mul_ss(tf, dirz));
                if (_mm_cvtss_f32(hz2) >= 0.0f && !(_mm_cvtss_f32(hz2) > hgt)) eax = 1;
            }
        }
    }
    __m128 absmask = _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff));
    if (_mm_cvtss_f32(_mm_and_ps(dirz, absmask)) > eps) {
        __m128 rx = _mm_set_ss(ldf(ray, 0x0)), ry = _mm_set_ss(ldf(ray, 0x4));
        __m128 t0 = _mm_div_ss(_mm_sub_ss(_mm_set_ss(cz), _mm_set_ss(rz)), dirz);
        __m128 hx = _mm_sub_ss(_mm_add_ss(_mm_mul_ss(t0, dirx), rx), ox);
        __m128 hy = _mm_sub_ss(_mm_add_ss(_mm_mul_ss(t0, diry), ry), oy);
        __m128 d2 = _mm_add_ss(_mm_mul_ss(hx, hx), _mm_mul_ss(hy, hy));
        if (!(_mm_cvtss_f32(d2) >= _mm_cvtss_f32(r2))) {
            best = _mm_min_ss(best, t0);
            eax = 1;
            stf(out, 0, best);
        }
        __m128 t1 = _mm_div_ss(_mm_sub_ss(_mm_add_ss(_mm_set_ss(hgt), _mm_set_ss(cz)), _mm_set_ss(rz)), dirz);
        __m128 hx2 = _mm_sub_ss(_mm_add_ss(_mm_mul_ss(t1, dirx), rx), ox);
        __m128 hy2 = _mm_sub_ss(_mm_add_ss(_mm_mul_ss(t1, diry), ry), oy);
        __m128 d2b = _mm_add_ss(_mm_mul_ss(hx2, hx2), _mm_mul_ss(hy2, hy2));
        if (!(_mm_cvtss_f32(d2b) >= _mm_cvtss_f32(r2))) {
            best = _mm_min_ss(best, t1);
            stf(out, 0, best);
            eax = 1;
        }
    }
    return eax;
}

// 0x140d18620 : void(this, f1, f2, f3, f5, f6) — geometric table "baker" in struct this.
//   p_k=f1*f2^k; u_k=p_k*f6; v_k=f3*f6*f5^k. U_k=cvt(u_k+0.5); V_k=cvt(v_k+0.5) (cvttss2si).
//   add_k=this[0x3f8+4k]; mask_k=this[0x3d8+4k]. W_k=((X_k-1)+add_k)&mask_k.
//   writes p_k@0x330, U_k@0x350, V_k@0x390, W1_k@0x418, W2_k@0x458 (k=0..7). f5=arg4,f6=arg5 (stack).
void f4b_geo_bake(void* self, float f1, float f2, float f3, float f5, float f6) {
    char* m = static_cast<char*>(self);
    float p = f1;
    float v = f3 * f6;
    for (int k = 0; k < 8; ++k) {
        int off = 4 * k;
        stf(m, 0x330 + off, _mm_set_ss(p));
        int U = _mm_cvttss_si32(_mm_set_ss(p * f6 + 0.5f));
        int V = _mm_cvttss_si32(_mm_set_ss(v + 0.5f));
        std::uint32_t add = static_cast<std::uint32_t>(ldi(m, 0x3f8 + off));
        std::uint32_t mask = static_cast<std::uint32_t>(ldi(m, 0x3d8 + off));
        sti(m, 0x350 + off, U);
        sti(m, 0x390 + off, V);
        sti(m, 0x418 + off, static_cast<std::int32_t>((static_cast<std::uint32_t>(U) - 1u + add) & mask));
        sti(m, 0x458 + off, static_cast<std::int32_t>((static_cast<std::uint32_t>(V) - 1u + add) & mask));
        p = p * f2;
        v = v * f5;
    }
}

void f4b_box_scale(void* scale, void* box, void* out) {
    std::int32_t b0 = ldi(box, 0x0), b4 = ldi(box, 0x4);
    __m128 X = _mm_set_ss(static_cast<float>(static_cast<std::uint32_t>(ldi(box, 0x8) - b0)));
    __m128 Y = _mm_set_ss(static_cast<float>(static_cast<std::uint32_t>(ldi(box, 0xc) - b4)));
    sti(out, 0x8, _mm_cvtt_ss2si(_mm_mul_ss(X, _mm_set_ss(ldf(scale, 0x8)))) + b0);
    sti(out, 0xc, _mm_cvtt_ss2si(_mm_mul_ss(Y, _mm_set_ss(ldf(scale, 0xc)))) + b4);
    sti(out, 0x0, _mm_cvtt_ss2si(_mm_mul_ss(X, _mm_set_ss(ldf(scale, 0x0)))) + b0);
    sti(out, 0x4, _mm_cvtt_ss2si(_mm_mul_ss(Y, _mm_set_ss(ldf(scale, 0x4)))) + b4);
}

void f4b_aabb_minmax(void* in, void* omin, void* omax) {
    // axis i: c=in[i*4], e=in[0xc+i*4]; pair = (c+e, c-e)
    __m128 c0 = _mm_set_ss(ldf(in, 0x0)), e0 = _mm_set_ss(ldf(in, 0xc));
    __m128 c1 = _mm_set_ss(ldf(in, 0x4)), e1 = _mm_set_ss(ldf(in, 0x10));
    __m128 c2 = _mm_set_ss(ldf(in, 0x8)), e2 = _mm_set_ss(ldf(in, 0x14));
    __m128 p0 = _mm_add_ss(c0, e0), m0 = _mm_sub_ss(c0, e0);
    __m128 p1 = _mm_add_ss(c1, e1), m1 = _mm_sub_ss(c1, e1);
    __m128 p2 = _mm_add_ss(c2, e2), m2 = _mm_sub_ss(c2, e2);
    stf(omin, 0x4, _mm_min_ss(p1, m1));
    stf(omin, 0x0, _mm_min_ss(p0, m0));
    stf(omin, 0x8, _mm_min_ss(p2, m2));
    stf(omax, 0x0, _mm_max_ss(p0, m0));
    stf(omax, 0x4, _mm_max_ss(p1, m1));
    stf(omax, 0x8, _mm_max_ss(p2, m2));
}

}  // namespace d3priv

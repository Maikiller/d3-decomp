// Domino class D (go through assert). Literal port of the x64: the order of the SSE operands follows the
// original. The asserts have no effect in release, so they do not appear here; where the original
// keeps reading with an invalid index, the port reads the same way.
#include "d3priv/domino_d.hpp"

#include <immintrin.h>

#include <cstring>

namespace d3priv::domino {
namespace {

using V = __m128;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

template <class T = char>
T* at(const void* p, i64 off) {
    return reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(p)) + off);
}
template <class T>
T rd(const void* p, i64 off) {
    T v;
    std::memcpy(&v, at(p, off), sizeof v);
    return v;
}
template <class T>
void wr(void* p, i64 off, T v) {
    std::memcpy(at(p, off), &v, sizeof v);
}
V ld(const void* p, i64 off = 0) { return _mm_loadu_ps(at<float>(p, off)); }
void st(void* p, i64 off, V v) { _mm_storeu_ps(at<float>(p, off), v); }
char* ptr(const void* p, i64 off) { return rd<char*>(p, off); }

#define SH(a, b, i) _mm_shuffle_ps((a), (b), (i))
V X(V v) { return SH(v, v, 0x00); }
V Y(V v) { return SH(v, v, 0x55); }
V Z(V v) { return SH(v, v, 0xaa); }
V W(V v) { return SH(v, v, 0xff); }
V YZX(V v) { return SH(v, v, 0xc9); }
V ZXY(V v) { return SH(v, v, 0xd2); }
V add(V a, V b) { return _mm_add_ps(a, b); }
V sub(V a, V b) { return _mm_sub_ps(a, b); }
V mul(V a, V b) { return _mm_mul_ps(a, b); }
V k4(float f) { return _mm_set1_ps(f); }
V kb(u32 b) { return _mm_castsi128_ps(_mm_set1_epi32(static_cast<int>(b))); }
V dot3(V m) { return add(add(Y(m), X(m)), Z(m)); }
bool todos(V m) { return _mm_movemask_ps(m) == 0xf; }
bool menor(V a, V b) { return todos(_mm_cmplt_ps(a, b)); }
// cross(a, b) in the original's form: ZXY(b)*YZX(a) - YZX(b)*ZXY(a)
V cruz(V a, V b) {
    const V t = mul(YZX(b), ZXY(a));
    return sub(mul(ZXY(b), YZX(a)), t);
}
V rcp_nr(V v) {
    const V r = _mm_rcp_ps(v);
    return sub(add(r, r), mul(mul(r, r), v));
}
V rsqrt_nr(V v, V meio) {
    const V h = mul(meio, v);
    const V r = _mm_rsqrt_ps(v);
    const V t = mul(mul(r, r), h);
    return add(mul(sub(meio, t), r), r);
}
float f0(V v) { return _mm_cvtss_f32(v); }
V ss(float f) { return _mm_set_ss(f); }
float muls(float a, float b) { return f0(_mm_mul_ss(ss(a), ss(b))); }
float adds(float a, float b) { return f0(_mm_add_ss(ss(a), ss(b))); }
float subs(float a, float b) { return f0(_mm_sub_ss(ss(a), ss(b))); }

// constants (SIMD globals of the exe, filled by initializers 140109fd0..)
const float kEps = f0(kb(0x057a0000));   // 14185ea30
const float kEpsF = f0(kb(0x34000000));  // 14103cc44
const V kEixoX = _mm_setr_ps(1, 0, 0, 0);
const V kEixoY = _mm_setr_ps(0, 1, 0, 0);
const V kEixoZ = _mm_setr_ps(0, 0, 1, 0);

// q = (xyz, w): rotates v (original form: 2*cross(q, cross(q,v)+w*v) + v)
V gira(V q, V v) {
    const V q1 = YZX(q), q2 = ZXY(q);
    V t = sub(mul(ZXY(v), q1), mul(YZX(v), q2));
    t = add(t, mul(W(q), v));
    V u = sub(mul(ZXY(t), q1), mul(YZX(t), q2));
    return add(add(u, u), v);
}

// e4e9e0 (batch 3): inserts the conflict vertex into the face's list
void conflito_insere(void* hull, char* v, char* face) {
    wr(v, 0x28, face);
    char* h = ptr(face, 8);
    if (!h) {
        wr<char*>(v, 0x18, nullptr);
        wr(v, 0x20, ptr(hull, 0xc38));
        if (char* c = ptr(hull, 0xc38)) wr(c, 0x18, v);
        wr(hull, 0xc38, v);
        wr(face, 8, v);
        return;
    }
    wr(v, 0x18, ptr(h, 0x18));
    if (char* p = ptr(h, 0x18))
        wr(p, 0x20, v);
    else
        wr(hull, 0xc38, v);
    wr(v, 0x20, h);
    wr(h, 0x18, v);
    wr(face, 8, v);
}

}  // namespace

// ---------------------------------------------------------------- math / shapes

void* inercia_diagonal_43160(void* out, const void* inercia, const void* centro, float massa) {
    const V i0 = ld(inercia), i1 = ld(inercia, 0x10), i2 = ld(inercia, 0x20), c = ld(centro);
    const float x = f0(c), y = f0(Y(c)), z = f0(Z(c)), m = massa;
    const float xx = muls(x, x), yy = muls(y, y), zz = muls(z, z);
    const float ixx = adds(f0(i0), muls(adds(yy, zz), m));
    const float iyy = adds(f0(Y(i1)), muls(adds(xx, zz), m));
    const float izz = adds(f0(Z(i2)), muls(adds(xx, yy), m));
    const float xm = muls(x, m);
    const float ixz = subs(f0(Z(i0)), muls(xm, z));
    const float ixy = subs(f0(Y(i0)), muls(xm, y));
    const float iyz = subs(f0(Z(i1)), muls(muls(y, m), z));
    st(out, 0x00, _mm_setr_ps(ixx, ixy, ixz, 0));
    st(out, 0x10, _mm_setr_ps(ixy, iyy, iyz, 0));
    st(out, 0x20, _mm_setr_ps(ixz, iyz, izz, 0));
    return out;
}

void* dmShape_ComputeSweptAABB_default(const void*, void* out) {
    st(out, 0, _mm_setzero_ps());
    st(out, 0x10, _mm_setzero_ps());
    return out;
}

void dmProxy_Set(void* proxy, const void* shape) {
    switch (rd<u32>(shape, 8)) {
        case 0: wr<u32>(proxy, 8, 1); wr(proxy, 0, at(shape, 0x10)); break;
        case 1: wr<u32>(proxy, 8, 2); wr(proxy, 0, at(shape, 0x10)); break;
        case 2: wr<u32>(proxy, 8, 3); wr(proxy, 0, at(shape, 0x10)); break;
        case 3:
            wr(proxy, 0, ptr(shape, 0x20));
            wr(proxy, 8, rd<u32>(shape, 0x40));
            break;
        default: break;
    }
    st(proxy, 0x10, X(_mm_load_ss(at<float>(shape, 0xc))));
}

void* dmProxy_GetVertex(const void* proxy, void* out, i32 i) {
    st(out, 0, ld(ptr(proxy, 0), static_cast<i64>(i) * 16));
    return out;
}

void dmSphere_ComputeMass(const void* s, void* out, float densidade) {
    const float r = rd<float>(s, 0xc);
    const float kv = muls(densidade, f0(kb(0x40860a92)));  // 4/3 pi
    const float massa = muls(muls(muls(r, r), r), kv);
    wr(out, 0x50, massa);
    st(out, 0x40, ld(s, 0x10));
    const float r2 = rd<float>(s, 0xc);
    const V i = k4(muls(muls(massa, 0.4f), muls(r2, r2)));
    st(out, 0x00, mul(i, kEixoX));
    st(out, 0x10, mul(kEixoY, i));
    st(out, 0x20, mul(kEixoZ, i));
    st(out, 0x30, _mm_setzero_ps());
    float tmp[16] = {};
    inercia_diagonal_43160(tmp, out, at(out, 0x40), massa);
    std::memcpy(out, tmp, 0x40);
}

void dmCapsule_ComputeMass(const void* cap, void* out, float densidade) {
    const V d = sub(ld(cap, 0x20), ld(cap, 0x10));
    const V len2 = dot3(mul(d, d));
    const V lenv = _mm_sqrt_ps(len2);
    float len = f0(lenv);
    const float r = rd<float>(cap, 0xc);
    const float meio = muls(len, 0.5f);
    const float r2 = muls(r, r);
    float r3 = muls(r, r2);
    float a = muls(r2, f0(kb(0x40490fdb)));       // pi
    r3 = muls(r3, f0(kb(0x3f2aaaab)));            // 2/3
    a = muls(a, len);
    len = muls(len, len);
    a = muls(a, densidade);
    len = muls(len, f0(kb(0x3daaaaab)));          // 1/12
    r3 = muls(r3, densidade);
    const float hemi = r3;
    float t3 = muls(hemi, f0(kb(0x3e84cccd)));    // 0.259375
    const float duas = adds(hemi, hemi);
    t3 = muls(t3, r2);
    const float massa = adds(duas, a);
    t3 = adds(t3, t3);
    wr(out, 0x50, massa);
    const float g = adds(muls(rd<float>(cap, 0xc), 0.375f), meio);
    st(out, 0x40, mul(add(ld(cap, 0x20), ld(cap, 0x10)), k4(0.5f)));
    float x1 = muls(g, hemi);
    float x7 = muls(hemi, 0.4f);
    float x0 = muls(r2, 0.25f);
    x1 = muls(x1, g);
    float transv = adds(len, x0);
    x7 = muls(x7, r2);
    transv = muls(transv, a);
    a = muls(a, 0.5f);
    x7 = adds(x7, x7);
    transv = adds(transv, x1);
    a = muls(a, r2);
    transv = adds(transv, x1);
    const float axial = adds(a, x7);
    transv = adds(transv, t3);

    const V h = k4(0.5f);
    V e = mul(rsqrt_nr(len2, h), d);
    e = mul(add(e, kEixoY), h);
    V q = cruz(kEixoY, e);
    const V dt = dot3(mul(e, kEixoY));
    q = SH(q, q, 0x27);
    q = _mm_move_ss(q, dt);
    q = SH(q, q, 0x27);
    auto norma = [](V v) {
        const V m = mul(v, v);
        return add(add(add(Y(m), X(m)), Z(m)), W(m));
    };
    V n2 = norma(q);
    if (menor(k4(kEps), n2)) {
        q = mul(rsqrt_nr(n2, h), q);
    } else {
        const V ax = X(kEixoY);
        const V neg = sub(_mm_setzero_ps(), ax);
        const V m = _mm_max_ps(neg, ax);
        V alt;
        if (menor(h, m)) {
            alt = add(mul(Y(kEixoY), kEixoX), mul(neg, kEixoY));
        } else {
            const V ay = Y(kEixoY);
            const V t0 = mul(Z(kEixoY), kEixoY);
            alt = add(mul(sub(_mm_setzero_ps(), ay), kEixoZ), t0);
        }
        n2 = norma(alt);
        q = mul(rsqrt_nr(n2, h), alt);
    }
    // quaternion -> matrix R
    const V um = _mm_setr_ps(1, 1, 1, 0);
    const V mask3 = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));
    const V q2 = add(q, q);
    V x1v = SH(q, q, 0xd0);
    V x2 = mul(q2, q);
    V x5 = W(q);
    V x4 = sub(um, _mm_and_ps(SH(x2, x2, 0xc1), mask3));
    x2 = _mm_and_ps(SH(x2, x2, 0xda), mask3);
    x1v = mul(x1v, SH(q2, q2, 0xe6));
    x4 = sub(x4, x2);
    x5 = mul(x5, SH(q2, q2, 0xc9));
    V x6 = x4, x7v = x4;
    V x8 = add(x5, x1v);
    x1v = sub(x1v, x5);
    V t = SH(x8, x1v, 0x49);
    t = SH(t, t, 0x78);
    x6 = SH(x6, t, 0xed);
    x7v = SH(x7v, t, 0x4c);
    x8 = SH(x8, x1v, 0xa0);
    x6 = SH(x6, x6, 0x72);
    x7v = SH(x7v, x7v, 0x78);
    x8 = SH(x8, x8, 0x88);
    x8 = SH(x8, x4, 0xe4);
    // diagonal inertia (transv, axial, transv): columns
    const V d0 = _mm_setr_ps(transv, 0, 0, 0);
    const V d1 = _mm_setr_ps(0, axial, 0, 0);
    const V d2 = _mm_setr_ps(0, 0, transv, 0);
    // M = R * D * R^T, in the original's sum order
    auto linha = [&](V (*s)(V)) {
        return add(add(mul(s(x6), d1), mul(s(x8), d2)), mul(s(x7v), d0));
    };
    const V a0 = linha(X), a1 = linha(Y), a2 = linha(Z);
    const V o0 = add(add(mul(Z(a0), x8), mul(Y(a0), x6)), mul(X(a0), x7v));
    const V o1 = add(add(mul(Z(a1), x8), mul(Y(a1), x6)), mul(X(a1), x7v));
    const V o2 = add(add(mul(Z(a2), x8), mul(Y(a2), x6)), mul(X(a2), x7v));
    st(out, 0x00, o0);
    st(out, 0x10, o1);
    st(out, 0x20, o2);
    st(out, 0x30, _mm_setzero_ps());
    float tmp[16] = {};
    inercia_diagonal_43160(tmp, out, at(out, 0x40), massa);
    std::memcpy(out, tmp, 0x40);
}

void dmPolytope_ComputeMass(const void* p, void* out, float densidade) {
    V sa = _mm_setzero_ps(), sb = _mm_setzero_ps(), sc = _mm_setzero_ps(), sd = _mm_setzero_ps();
    const char* face = ptr(p, 0x30);
    const u8* e = reinterpret_cast<const u8*>(ptr(p, 0x38));
    const char* vs = ptr(p, 0x20);
    auto vert = [&](u32 i) { return ld(vs, static_cast<i64>(i) * 16); };
    const i32 nf = rd<i32>(p, 0x44);
    for (i32 f = 0; f < nf; f++) {
        const u32 e0 = static_cast<u8>(face[f]);
        const V v0 = vert(e[e0 * 4 + 1]);
        const u32 e1 = e[e0 * 4 + 3];
        V v1 = vert(e[e1 * 4 + 1]);
        u32 ei = e[e1 * 4 + 3];
        const V q0 = mul(v0, v0);
        const V cubo0 = mul(q0, v0);
        const V yzx0 = _mm_movelh_ps(_mm_unpacklo_ps(Y(v0), Z(v0)),
                                     _mm_unpacklo_ps(v0, _mm_setzero_ps()));
        auto yzx = [](V v) {
            return _mm_movelh_ps(_mm_unpacklo_ps(Y(v), Z(v)), _mm_unpacklo_ps(v, _mm_setzero_ps()));
        };
        do {
            const V v2 = vert(e[ei * 4 + 1]);
            const V n = cruz(sub(v1, v0), sub(v2, v0));
            V s10 = add(v1, v0);
            V soma = add(s10, v2);
            s10 = mul(s10, v1);
            s10 = add(s10, q0);
            sa = add(sa, mul(X(soma), X(n)));
            const V f2 = add(mul(soma, v2), s10);
            V f3 = add(mul(s10, v1), cubo0);
            sb = add(sb, mul(f2, n));
            f3 = add(f3, mul(f2, v2));
            V g0 = add(soma, v0);
            V g1 = add(soma, v1);
            V g2 = add(soma, v2);
            const V x2 = mul(f3, n);
            g0 = mul(g0, v0);
            g1 = mul(g1, v1);
            sc = add(sc, x2);
            g2 = mul(g2, v2);
            g0 = add(g0, f2);
            g1 = add(g1, f2);
            g2 = add(g2, f2);
            g0 = mul(g0, yzx0);
            V x4 = mul(yzx(v1), g1);
            x4 = add(x4, g0);
            x4 = add(x4, mul(yzx(v2), g2));
            x4 = mul(x4, n);
            sd = add(sd, x4);
            v1 = v2;
            ei = e[ei * 4 + 3];
        } while (ei != e0);
    }
    const V sexto = mul(kb(0x3e2aaaab), sa);  // 1/6
    sc = mul(sc, kb(0x3c888889));             // 1/60
    sd = mul(sd, kb(0x3c088889));             // 1/120
    V centro = _mm_setzero_ps();
    if (menor(_mm_setzero_ps(), sexto)) centro = mul(rcp_nr(sexto), mul(kb(0x3d2aaaab), sb));
    const float massa = muls(f0(sexto), densidade);
    const V rho = k4(densidade);
    const V sinal = ss(-0.0f);
    const V d0 = _mm_xor_ps(sd, sinal);
    const V dz = _mm_xor_ps(Z(sd), sinal);
    const V dy = _mm_xor_ps(Y(sd), sinal);
    st(out, 0x40, centro);
    wr(out, 0x50, massa);
    const float cx = f0(sc), cy = f0(Y(sc)), cz = f0(Z(sc));
    const float yz = adds(cz, cy), xy = adds(cy, cx), xz = adds(cz, cx);
    st(out, 0x00, mul(_mm_setr_ps(yz, f0(d0), f0(dz), 0), rho));
    st(out, 0x10, mul(_mm_setr_ps(f0(d0), xz, f0(dy), 0), rho));
    st(out, 0x20, mul(_mm_setr_ps(f0(dz), f0(dy), xy, 0), rho));
    st(out, 0x30, _mm_setzero_ps());
}

void* dmPolytope_AreaProjetada(const void* p, void* out, const void* dir) {
    V soma = _mm_setzero_ps();
    const char* face = ptr(p, 0x30);
    const u8* e = reinterpret_cast<const u8*>(ptr(p, 0x38));
    const char* vs = ptr(p, 0x20);
    auto vert = [&](u32 i) { return ld(vs, static_cast<i64>(i) * 16); };
    const i32 nf = rd<i32>(p, 0x44);
    for (i32 f = 0; f < nf; f++) {
        const u32 e0 = static_cast<u8>(face[f]);
        const V v0 = vert(e[e0 * 4 + 1]);
        const u32 e1 = e[e0 * 4 + 3];
        V ant = vert(e[e1 * 4 + 1]);
        u32 ei = e[e1 * 4 + 3];
        do {
            const V v2 = vert(e[ei * 4 + 1]);
            const V n = mul(cruz(sub(ant, v0), sub(v2, v0)), ld(dir));
            ant = v2;
            soma = add(soma, _mm_max_ps(dot3(n), _mm_setzero_ps()));
            ei = e[ei * 4 + 3];
        } while (ei != e0);
    }
    st(out, 0, mul(soma, k4(0.5f)));
    return out;
}

// ---------------------------------------------------------------- polytope

i32 polytope_suporte(const void* p, void* out, const void* dir) {
    const char* vs = ptr(p, 0x20);
    const i32 n = rd<i32>(p, 0x40);
    const V d = ld(dir);
    V melhor = ld(vs);
    V md = dot3(mul(d, melhor));
    V mi = _mm_setzero_ps();
    for (i32 i = 1; i < n; i++) {
        const V v = ld(vs, static_cast<i64>(i) * 16);
        const V di = dot3(mul(d, v));
        const V m = _mm_cmplt_ps(md, di);
        const V idx = _mm_castsi128_ps(_mm_cvtsi32_si128(i));
        melhor = _mm_or_ps(_mm_and_ps(m, v), _mm_andnot_ps(m, melhor));
        md = _mm_or_ps(_mm_and_ps(m, di), _mm_andnot_ps(m, md));
        mi = _mm_or_ps(_mm_and_ps(m, idx), _mm_andnot_ps(m, mi));
    }
    st(out, 0, melhor);
    return _mm_cvtsi128_si32(_mm_castps_si128(mi));
}

i32 polytope_face_incidente(const void* p, const void* dir, i32 vertice) {
    const i32 nf = rd<i32>(p, 0x44);
    float melhor = f0(kb(0xff7fffff));
    i32 res = -1;
    for (i32 f = 0; f < nf; f++) {
        const V d = dot3(mul(ld(dir), ld(ptr(p, 0x28), static_cast<i64>(f) * 16)));
        if (!(f0(d) > melhor)) continue;
        const u32 e0 = static_cast<u8>(ptr(p, 0x30)[f]);
        const u8* e = reinterpret_cast<const u8*>(ptr(p, 0x38));
        u32 ei = e0;
        do {
            if (e[ei * 4 + 1] == static_cast<u32>(vertice)) {
                melhor = f0(d);
                res = f;
                break;
            }
            ei = e[ei * 4 + 3];
        } while (ei != e0);
    }
    return res;
}

bool dmPolytope_RayCast(const void* p, void* out, const void* input, const void* xf) {
    const V q = ld(xf);
    const V q1 = ZXY(q), q2 = YZX(q), qw = W(q);
    auto local = [&](V v) {  // inverse rotation
        const V t0 = mul(ZXY(v), q2);
        V t = sub(mul(YZX(v), q1), t0);
        t = add(t, mul(v, qw));
        V u = sub(mul(YZX(t), q1), mul(ZXY(t), q2));
        return add(add(u, u), v);
    };
    const V p1 = local(sub(ld(input), ld(xf, 0x10)));
    const V dir = sub(local(sub(ld(input, 0x10), ld(xf, 0x10))), p1);
    const V maxf = ld(input, 0x20), raio = ld(input, 0x30);
    V lo = _mm_setzero_ps(), hi = maxf;
    const V zero = _mm_setzero_ps();
    i32 idx = -1;
    const i32 n = rd<i32>(p, 0x44);
    for (i32 i = 0; i < n; i++) {
        const V pl = ld(ptr(p, 0x28), static_cast<i64>(i) * 16);
        const V num = sub(add(W(pl), raio), dot3(mul(pl, p1)));
        const V den = dot3(mul(pl, dir));
        if (!menor(k4(kEps), mul(den, den))) {
            if (menor(num, zero)) return false;
        } else if (menor(den, zero) && menor(num, mul(den, lo))) {
            lo = mul(rcp_nr(den), num);
            idx = i;
        } else if (menor(zero, den) && menor(num, mul(den, hi))) {
            hi = mul(rcp_nr(den), num);
        }
        if (menor(hi, lo)) return false;
    }
    if (idx < 0) return false;
    st(out, 0x20, lo);
    st(out, 0, gira(ld(xf), ld(ptr(p, 0x28), static_cast<i64>(idx) * 16)));
    return true;
}

void polytope_calc_planos(void* p, void* verts, void* planos, void* arestas, void* face_aresta) {
    wr<u32>(p, 0x40, 3);
    wr(p, 0x20, verts);
    wr<u32>(p, 0x44, 2);
    wr(p, 0x28, planos);
    const V a = sub(ld(verts, 0x10), ld(verts));
    const V b = sub(ld(verts, 0x20), ld(verts));
    wr<u32>(p, 0x4c, 0);
    V n = cruz(a, b);
    const V n2 = dot3(mul(n, n));
    const float len = f0(_mm_sqrt_ps(n2));
    wr(p, 0x50, muls(len, 0.5f));
    const V h = k4(0.5f);
    n = mul(n, rsqrt_nr(n2, h));
    char* pl = ptr(p, 0x28);
    st(pl, 0, n);
    st(pl, 0x10, sub(_mm_setzero_ps(), n));
    const char* vs = ptr(p, 0x20);
    V c = add(add(ld(vs, 0x10), ld(vs)), ld(vs, 0x20));
    pl = ptr(p, 0x28);
    c = mul(c, kb(0x3eaaaaab));
    st(p, 0x10, c);
    const V d = dot3(mul(c, n));
    V w = ld(pl);
    w = SH(w, w, 0x27);
    w = _mm_move_ss(w, d);
    const V nd = sub(_mm_setzero_ps(), d);
    w = SH(w, w, 0x27);
    st(pl, 0, w);
    pl = ptr(p, 0x28);
    V w1 = ld(pl, 0x10);
    w1 = SH(w1, w1, 0x27);
    w1 = _mm_move_ss(w1, nd);
    w1 = SH(w1, w1, 0x27);
    st(pl, 0x10, w1);
    wr(p, 0x30, face_aresta);
    wr<u32>(p, 0x48, 6);
    wr(p, 0x38, arestas);
    wr<u8>(p, 0x60, 1);
}

void* manifold_aresta_ref(const void* p, void* out, i32 aresta) {
    const u8* e = reinterpret_cast<const u8*>(ptr(p, 0x38));
    const u32 v = e[static_cast<i64>(aresta) * 4 + 1];
    st(out, 0, ld(ptr(p, 0x20), static_cast<i64>(v) * 16));
    return out;
}

void manifold_consulta_face_assert(const void* ctx, void* out, i32 face) {
    const V pl = ld(ptr(ctx, 0x80), (static_cast<i64>(face) + 3) * 16);
    V t = add(mul(Y(pl), ld(ctx, 0x50)), mul(X(pl), ld(ctx, 0x40)));
    t = add(t, mul(Z(pl), ld(ctx, 0x60)));
    float dir[4], sup[4];
    _mm_storeu_ps(dir, sub(_mm_setzero_ps(), t));
    const i32 iv = polytope_suporte(ptr(ctx, 0x88), sup, dir);
    const V v = _mm_loadu_ps(sup);
    V w = add(mul(Y(v), ld(ctx, 0x10)), mul(X(v), ld(ctx)));
    w = add(w, mul(Z(v), ld(ctx, 0x20)));
    w = add(w, ld(ctx, 0x30));
    w = mul(w, pl);
    const V s = sub(sub(dot3(w), W(pl)), ld(ctx, 0x90));
    wr(out, 0x10, face);
    wr(out, 0x14, iv);
    wr<u32>(out, 0x18, 1);
    st(out, 0, s);
}

// ---------------------------------------------------------------- height field / tree mesh

namespace {
const char* hf_celula(const void* hf, i32 tri) {
    const i32 cols = static_cast<i32>(rd<u32>(hf, 0x1c) - 1);
    const i32 meio = tri >> 1;
    const i32 i = static_cast<i32>(static_cast<u32>(meio / cols) + static_cast<u32>(meio));
    return ptr(hf, 0x30) + static_cast<i64>(i) * 6;
}
}  // namespace

std::uint16_t dmHeightField_66700(const void* hf, i32 tri) { return rd<u16>(hf_celula(hf, tri), 2); }

std::uint8_t dmHeightField_slot12(const void* hf, i32 tri) {
    return static_cast<u8>(~rd<u8>(hf_celula(hf, tri), 4) & 1);
}

void dmHeightField_GetTriangle(const void* hf, void* out, i32 tri) {
    const i32 w = rd<i32>(hf, 0x1c);
    const char* data = ptr(hf, 0x30);
    const float cs = rd<float>(hf, 0x20), yoff = rd<float>(hf, 0x24), esc = rd<float>(hf, 0x28);
    const i32 cols = w - 1, meio = tri >> 1;
    const i32 lin = meio / cols;
    const i32 col = meio - cols * lin;
    const i32 r8 = w * lin + col;
    const i32 r11 = w * (lin + 1);
    const float x0 = muls(static_cast<float>(lin), cs);
    const float z0 = muls(static_cast<float>(col), cs);
    const float x1 = adds(cs, x0);
    const float z1 = adds(cs, z0);
    auto alt = [&](i32 i) {
        const float h = static_cast<float>(rd<std::int16_t>(data, static_cast<i64>(i) * 6));
        return adds(muls(h, esc), yoff);
    };
    const float h00 = alt(r8), h01 = alt(r8 + 1), h10 = alt(r11 + col), h11 = alt(r11 + col + 1);
    wr(out, 0x90, rd<u16>(data, static_cast<i64>(r8) * 6 + 2));
    wr<u16>(out, 0x92, 0xffff);
    const V p00 = _mm_setr_ps(x0, z0, h00, 0), p01 = _mm_setr_ps(x0, z1, h01, 0);
    const V p10 = _mm_setr_ps(x1, z0, h10, 0), p11 = _mm_setr_ps(x1, z1, h11, 0);
    const bool impar = tri & 1;
    if (((col ^ lin) & 1) == 0) {
        st(out, 0x10, p00);
        if (!impar) {
            st(out, 0x30, p11);
            st(out, 0x20, p10);
        } else {
            st(out, 0x20, p11);
            st(out, 0x30, p01);
        }
    } else {
        st(out, 0x30, p01);
        if (!impar) {
            st(out, 0x20, p10);
            st(out, 0x10, p00);
        } else {
            st(out, 0x10, p10);
            st(out, 0x20, p11);
        }
    }
}

namespace {
V malha_vert(const void* m, i32 i) {
    const V v = ld(ptr(m, 0x78), static_cast<i64>(i) * 16);
    return mul(add(v, ld(m, 0x20)), ld(m, 0x50));
}
const char* malha_tri(const void* m, i32 tri) { return ptr(m, 0x80) + static_cast<i64>(tri) * 0x1c; }
}  // namespace

void dmTreeMesh_GetTriangle(const void* m, void* out, i32 tri) {
    const char* t = malha_tri(m, tri);
    for (int k = 0; k < 3; k++) st(out, 0x10 + 16 * k, malha_vert(m, rd<i32>(t, 4 * k)));
}

void dmTreeMesh_slot15(const void* m, void* out, i32 tri) {
    const char* t = malha_tri(m, tri);
    const V v0 = malha_vert(m, rd<i32>(t, 0));
    st(out, 0x10, v0);
    const V v1 = malha_vert(m, rd<i32>(t, 4));
    st(out, 0x20, v1);
    V x0 = malha_vert(m, rd<i32>(t, 8));
    st(out, 0x30, x0);
    const V sem[3] = {x0, v0, v1};  // what remains when there is no neighbor
    for (int k = 0; k < 3; k++) {
        const i32 adj = rd<i32>(t, 0xc + 4 * k);
        u8 tem = 0;
        V r;
        if (adj != -1) {
            x0 = malha_vert(m, adj);
            r = x0;
            tem = 1;
        } else {
            r = k == 0 ? x0 : sem[k];
        }
        st(out, 0x40 + 16 * k, r);
        wr<u8>(out, 0x88 + k, tem);
    }
    for (int k = 0; k < 5; k++) wr(out, 0x70 + 4 * k, rd<u32>(t, 4 * k));
    const u32 t5 = rd<u32>(t, 0x14);
    wr(out, 0x8c, tri);
    wr(out, 0x84, t5);
    wr(out, 0x90, rd<u16>(t, 0x18));
    wr(out, 0x92, rd<u16>(t, 0x1a));
}

void dmTreeMesh_slot14(const void* m, void* out, i32 tri, const void* xf) {
    const char* t = malha_tri(m, tri);
    for (int k = 0; k < 3; k++) {
        const V q = ld(xf);
        const V v = malha_vert(m, rd<i32>(t, 4 * k));
        st(out, 0x10 + 16 * k, add(gira(q, v), ld(xf, 0x10)));
    }
}

// ---------------------------------------------------------------- hull builder

void hull_limpa_faces(void* hull) {
    for (i32 i = 0; i < rd<i32>(hull, 8); i++) wr<i32>(ptr(hull, 0), static_cast<i64>(i) * 0x40 + 0x10, -1);
    wr<i32>(hull, 0x18, 0);
    for (char* f = ptr(hull, 0x10); f; f = ptr(f, 0x18)) {
        char* e = ptr(f, 0);
        do {
            wr<i32>(ptr(e, 0), 0x10, 0);
            e = ptr(e, 0x18);
        } while (e != ptr(f, 0));
        wr<u32>(hull, 0x18, rd<u32>(hull, 0x18) + 1);
    }
    i32 novo = 0;
    for (i32 i = 0; i < rd<i32>(hull, 8); i++) {
        char* v = ptr(hull, 0) + static_cast<i64>(i) * 0x40;
        if (rd<i32>(v, 0x10) == 0) wr(v, 0x10, novo++);
    }
    for (char* f = ptr(hull, 0x10); f; f = ptr(f, 0x18)) {
        char* e = ptr(f, 0);
        do {
            const i64 idx = rd<i32>(ptr(e, 0), 0x10);
            wr(e, 0, ptr(hull, 0) + idx * 0x40);
            e = ptr(e, 0x18);
        } while (e != ptr(f, 0));
    }
    for (i32 i = 0; i < rd<i32>(hull, 8); i++) {
        char* base = ptr(hull, 0);
        const char* v = base + static_cast<i64>(i) * 0x40;
        const i32 idx = rd<i32>(v, 0x10);
        if (idx < 0) continue;
        char* d = base + static_cast<i64>(idx) * 0x40;
        for (int k = 0; k < 4; k++) st(d, 16 * k, ld(v, 16 * k));
    }
    wr(hull, 8, novo);
}

void hull_cria_faces_iniciais(const void* hull, void* out) {
    V sa = _mm_setzero_ps(), sb = _mm_setzero_ps();
    for (const char* f = ptr(hull, 0x10); f; f = ptr(f, 0x18)) {
        const char* e = ptr(f, 0);
        const V v0 = ld(ptr(e, 0));
        const char* e1 = ptr(e, 0x18);
        const V q0 = mul(v0, v0);
        V ant = ld(ptr(e1, 0));
        const char* ei = ptr(e1, 0x18);
        do {
            const V v2 = ld(ptr(ei, 0));
            ei = ptr(ei, 0x18);
            const V a = sub(ant, v0);
            V s10 = add(ant, v0);
            const V n = cruz(a, sub(v2, v0));
            const V soma = add(s10, v2);
            s10 = mul(s10, ant);
            ant = v2;
            const V f2 = add(add(s10, q0), mul(soma, v2));
            sa = add(sa, mul(X(soma), X(n)));
            sb = add(sb, mul(f2, n));
        } while (ei != e);
    }
    const V q = mul(sa, sa);
    V r = _mm_setzero_ps();
    if (menor(k4(kEps), dot3(q))) {
        const V h = k4(0.5f);
        r = mul(rcp_nr(sa), mul(mul(h, h), sb));
    }
    st(out, 0, r);
}

void hull_descarta_face(void* hull, void* face_) {
    char* face = static_cast<char*>(face_);
    if (char* ant = ptr(face, 0x10)) wr(ant, 0x18, ptr(face, 0x18));
    if (char* prox = ptr(face, 0x18)) wr(prox, 0x10, ptr(face, 0x10));
    if (face == ptr(hull, 0x10)) wr(hull, 0x10, ptr(face, 0x18));
    wr<char*>(face, 0x10, nullptr);
    wr(face, 0x18, ptr(hull, 0xc30));
    wr(hull, 0xc30, face);
    wr<u32>(face, 0x68, 1);
}

void* hull_proximo_conflito(const void* hull) {
    char* v = ptr(hull, 0xc38);
    if (!v) return nullptr;
    char* res = nullptr;
    const char* face = ptr(v, 0x28);
    V melhor = _mm_setzero_ps();
    for (; v && ptr(v, 0x28) == face; v = ptr(v, 0x20)) {
        const V d = sub(dot3(mul(ld(face, 0x20), ld(v))), ld(face, 0x50));
        if (menor(melhor, d)) {
            melhor = d;
            res = v;
        }
    }
    return res;
}

void hull_funde_arestas(void*, void* face_a, i32 na, void* face_b, i32 nb) {
    char* a = ptr(face_a, 0);
    for (i32 i = 0; i < na; i++) a = ptr(a, 0x18);
    char* b = ptr(face_b, 0);
    for (i32 i = 0; i < nb; i++) b = ptr(b, 0x18);
    wr(a, 0x20, b);
    wr(b, 0x20, a);
}

void hull_liga_arestas(void* a, void* b) {
    wr(a, 0x20, b);
    wr(b, 0x20, a);
}

void hull_nova_face(void* hull) {
    char* v = ptr(hull, 0xc40);
    while (v) {
        char* prox = ptr(v, 0x20);
        char* melhor_f = nullptr;
        V melhor = ld(hull, 0xc50);
        const i32 n = rd<i32>(hull, 0x420);
        for (i32 i = 0; i < n; i++) {
            char* f = ptr(hull, 0x428 + static_cast<i64>(i) * 8);
            if (rd<u32>(f, 0x68) == 1) continue;
            const V d = sub(dot3(mul(ld(f, 0x20), ld(v))), ld(f, 0x50));
            if (menor(melhor, d)) {
                melhor = d;
                melhor_f = f;
            }
        }
        if (melhor_f) {
            conflito_insere(hull, v, melhor_f);
        } else {
            wr<char*>(v, 0x28, nullptr);
            wr<char*>(v, 0x18, nullptr);
            wr<char*>(v, 0x20, nullptr);
        }
        v = prox;
    }
    wr<char*>(hull, 0xc40, nullptr);
}

// e50d10 only validates the face (asserts only): no effect in release.
void hull_valida_face(const void*) {}

}  // namespace d3priv::domino

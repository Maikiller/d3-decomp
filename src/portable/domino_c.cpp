// Pure functions of the Domino physics, class C (SIMD math). See include/d3priv/domino_c.hpp.
// In the exe the constants live in .data (14185e9b0..eae0), filled by the initializers
// 140109fd0..14010a100; here they are literals with the same bits.
#include "d3priv/domino_c.hpp"

#include <cstddef>
#include <cstring>
#include <immintrin.h>

namespace d3priv::domino_c {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;

u8* mut(const void* p, std::size_t o) { return static_cast<u8*>(const_cast<void*>(p)) + o; }
template <class T>
T le(const void* p, std::size_t o) { T v; std::memcpy(&v, mut(p, o), sizeof v); return v; }
template <class T>
void gr(void* p, std::size_t o, T v) { std::memcpy(mut(p, o), &v, sizeof v); }
__m128 lv(const void* p, std::size_t o = 0) { return _mm_loadu_ps(reinterpret_cast<const float*>(mut(p, o))); }
void gv(void* p, std::size_t o, __m128 v) { _mm_storeu_ps(reinterpret_cast<float*>(mut(p, o)), v); }
__m128 lf(const void* p, std::size_t o) { return _mm_set1_ps(le<float>(p, o)); }

#define SH(v, imm) _mm_shuffle_ps((v), (v), (imm))
__m128 sx(__m128 v) { return SH(v, 0x00); }
__m128 sy(__m128 v) { return SH(v, 0x55); }
__m128 sz(__m128 v) { return SH(v, 0xaa); }
__m128 sw(__m128 v) { return SH(v, 0xff); }
__m128 yzx(__m128 v) { return SH(v, 0xc9); }
__m128 zxy(__m128 v) { return SH(v, 0xd2); }
__m128 add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
__m128 sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
__m128 mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
// (y + x) + z / ((y + x) + z) + w
__m128 soma3(__m128 v) { return add(add(sy(v), sx(v)), sz(v)); }
__m128 soma4(__m128 v) { return add(soma3(v), sw(v)); }
__m128 cruz(__m128 a, __m128 b) { return sub(mul(yzx(a), zxy(b)), mul(zxy(a), yzx(b))); }

const __m128 kZero = _mm_setzero_ps();
__m128 k(float v) { return _mm_set1_ps(v); }
__m128 bits(u32 v) { return _mm_castsi128_ps(_mm_set1_epi32(static_cast<int>(v))); }
__m128 terco() { return bits(0x3eaaaaab); }
__m128 pi() { return bits(0x40490fdb); }
__m128 dois_pi() { return bits(0x40c90fdb); }
__m128 minusculo() { return bits(0x057a0000); }
__m128 epsilon() { return bits(0x34000000); }

__m128 absm(__m128 d) { return _mm_max_ps(sub(kZero, d), d); }
// 1/d with one Newton step; zero when |d| <= tiny
__m128 inv_seguro(__m128 d) {
    const __m128 r = _mm_rcp_ps(d);
    const __m128 e = mul(sub(k(2.0f), mul(d, r)), r);
    return _mm_and_ps(_mm_cmplt_ps(minusculo(), absm(d)), e);
}
// v * rsqrt(n) with one Newton step (quaternion normalization)
__m128 normaliza(__m128 v, __m128 n) {
    const __m128 h = mul(k(0.5f), n);
    const __m128 r = _mm_rsqrt_ps(n);
    const __m128 t = mul(mul(r, r), h);
    return mul(add(mul(sub(k(0.5f), t), r), r), v);
}
// rotation of v by quaternion q: 2 q x (q x v + w v) + v
__m128 rotaciona(__m128 q, __m128 v) {
    const __m128 t = add(sub(mul(zxy(v), yzx(q)), mul(yzx(v), zxy(q))), mul(sw(q), v));
    const __m128 u = sub(mul(zxy(t), yzx(q)), mul(yzx(t), zxy(q)));
    return add(add(u, u), v);
}

}  // namespace

// ---------------------------------------------------------------- matrices

void* mat22_inversa(void* out, const void* m) {
    const __m128 c0 = lv(m), c1 = lv(m, 0x10);
    const __m128 a = sx(c0), c = sy(c0), d = sy(c1);
    const __m128 det = sub(mul(d, a), mul(c, c));
    gv(out, 0x20, kZero);
    const __m128 e = inv_seguro(det);
    const __m128 menos = sub(kZero, e);
    const __m128 ed = mul(e, d), ea = mul(e, a), ec = mul(menos, c);
    gv(out, 0x10, _mm_movelh_ps(_mm_unpacklo_ps(ec, ea), kZero));
    gv(out, 0, _mm_movelh_ps(_mm_unpacklo_ps(ed, ec), kZero));
    return out;
}

void* mat33_inversa(void* out, const void* m) {
    const __m128 c0 = lv(m), c1 = lv(m, 0x10), c2 = lv(m, 0x20);
    const __m128 r0 = sub(mul(zxy(c2), yzx(c1)), mul(yzx(c2), zxy(c1)));
    const __m128 e = inv_seguro(soma3(mul(c0, r0)));
    const __m128 r2 = mul(sub(mul(yzx(c0), zxy(c1)), mul(zxy(c0), yzx(c1))), e);
    const __m128 r1 = mul(sub(mul(zxy(c0), yzx(c2)), mul(yzx(c0), zxy(c2))), e);
    const __m128 n0 = mul(e, r0);
    gv(out, 0, _mm_shuffle_ps(_mm_shuffle_ps(n0, r1, 0x00), r2, 0xc8));
    gv(out, 0x10, _mm_shuffle_ps(_mm_shuffle_ps(n0, r1, 0x55), r2, 0xd8));
    gv(out, 0x20, _mm_shuffle_ps(_mm_shuffle_ps(n0, r1, 0xaa), r2, 0xe8));
    return out;
}

namespace {
struct Cramer { __m128 inv, nx, ny, nz; };
Cramer cramer(const void* m, const void* bp) {
    const __m128 c0 = lv(m), c1 = lv(m, 0x10), c2 = lv(m, 0x20);
    const __m128 r0 = sub(mul(yzx(c1), zxy(c2)), mul(zxy(c1), yzx(c2)));
    const __m128 det = soma3(mul(r0, c0));
    const __m128 b = lv(bp);
    const __m128 u = mul(sub(mul(yzx(b), zxy(c2)), mul(zxy(b), yzx(c2))), c0);
    const __m128 w = mul(sub(mul(zxy(b), yzx(c1)), mul(yzx(b), zxy(c1))), c0);
    return {inv_seguro(det), soma3(mul(r0, b)), soma3(u), soma3(w)};
}
}  // namespace

__m128 mat33_resolve_a(const void* m, const void* b) {
    const Cramer c = cramer(m, b);
    return mul(c.inv, _mm_movelh_ps(_mm_unpacklo_ps(c.nx, c.ny), c.nz));
}

__m128 mat33_resolve_b(const void* m, const void* b) {
    const Cramer c = cramer(m, b);
    __m128 r = mul(c.ny, _mm_setr_ps(0, 1, 0, 0));
    r = add(r, mul(c.nx, _mm_setr_ps(1, 0, 0, 0)));
    r = add(r, mul(c.nz, _mm_setr_ps(0, 0, 1, 0)));
    return mul(c.inv, r);
}

__m128 mat22_resolve(const void* m, const void* bp) {
    const __m128 b = lv(bp), c1 = lv(m, 0x10), c0 = lv(m);
    const __m128 bx = sx(b), by = sy(b), a = sx(c0), c = sy(c0), d = sy(c1);
    const __m128 det = sub(mul(d, a), mul(c, c));
    const __m128 n0 = sub(mul(bx, d), mul(by, c));
    const __m128 n1 = sub(mul(by, a), mul(bx, c));
    return mul(inv_seguro(det), _mm_movelh_ps(_mm_unpacklo_ps(n0, n1), kZero));
}

// ---------------------------------------------------------------- shapes

void* dmTriangle_Centroide(const void* t, void* out) {
    gv(out, 0, mul(add(add(lv(t, 0x30), lv(t, 0x20)), lv(t, 0x10)), terco()));
    return out;
}

void dmCapsule_Scale(void* c, const void* sp) {
    const __m128 s = lv(sp);
    const __m128 media = mul(soma3(s), terco());
    gv(c, 0x10, mul(s, lv(c, 0x10)));
    const __m128 c2 = mul(lv(sp), lv(c, 0x20));
    const float r = _mm_cvtss_f32(_mm_mul_ss(media, _mm_load_ss(reinterpret_cast<const float*>(mut(c, 0xc)))));
    gv(c, 0x20, c2);
    gr<float>(c, 0xc, r);
}

void dmSphere_Scale(void* e, const void* sp) {
    const __m128 s = lv(sp);
    const __m128 media0 = add(sy(s), sx(s));
    const __m128 r = lf(e, 0xc);
    const __m128 centro = mul(s, lv(e, 0x10));
    const __m128 media = mul(add(media0, sz(s)), terco());
    gv(e, 0x10, centro);
    gr<float>(e, 0xc, _mm_cvtss_f32(mul(r, media)));
}

void* dmCapsule_Centro(const void* c, void* out) {
    gv(out, 0, mul(add(lv(c, 0x20), lv(c, 0x10)), k(0.5f)));
    return out;
}

void* dmCapsule_AreaProjetada(const void* c, void* out, const void* dp) {
    const __m128 dir = lv(dp);
    const __m128 eixo = sub(lv(c, 0x20), lv(c, 0x10));
    const __m128 r = lf(c, 0xc);
    const __m128 x = sub(mul(zxy(dir), yzx(eixo)), mul(yzx(dir), zxy(eixo)));
    const __m128 len = _mm_sqrt_ps(soma3(mul(x, x)));
    gv(out, 0, mul(add(len, mul(r, pi())), r));
    return out;
}

void* dmSphere_AreaProjetada(const void* e, void* out) {
    const __m128 r = lf(e, 0xc);
    gv(out, 0, mul(mul(r, pi()), r));
    return out;
}

void dmSphere_Empuxo(const void* e, void* out_volume, void* out_centro, const void* xf,
                     const void* normal, const void* desloc) {
    const __m128 c = lv(e, 0x10), q = lv(xf);
    const __m128 n = lv(normal);
    __m128 p = rotaciona(q, c);
    const __m128 r = lf(e, 0xc);
    p = add(p, lv(xf, 0x10));
    const __m128 prof = sub(soma3(mul(n, p)), lv(desloc));
    if (_mm_movemask_ps(_mm_cmplt_ps(prof, r)) != 0xf) {
        gv(out_centro, 0, kZero);
        gv(out_volume, 0, kZero);
        return;
    }
    __m128 dr = mul(r, k(2.0f));
    const __m128 h = sub(r, prof);
    __m128 tr = mul(r, k(3.0f));
    __m128 v = mul(terco(), pi());
    const __m128 m = _mm_min_ps(dr, h);
    tr = sub(tr, m);
    v = mul(v, m);
    dr = sub(dr, m);
    __m128 inv = _mm_rcp_ps(tr);
    dr = mul(dr, dr);
    __m128 q2 = mul(inv, inv);
    v = mul(v, m);
    inv = add(inv, inv);
    dr = mul(dr, n);
    v = mul(v, tr);
    q2 = mul(q2, tr);
    dr = mul(dr, k(0.75f));
    gv(out_volume, 0, v);
    inv = sub(inv, q2);
    inv = mul(inv, dr);
    gv(out_centro, 0, sub(p, inv));
}

void* dmCapsule_Area(const void* c, void* out) {
    const __m128 eixo = sub(lv(c, 0x20), lv(c, 0x10));
    const __m128 r = lf(c, 0xc);
    const __m128 l2 = soma3(mul(eixo, eixo));
    const __m128 lado = mul(_mm_sqrt_ps(l2), mul(r, dois_pi()));
    const __m128 tampas = mul(mul(mul(k(2.0f), dois_pi()), r), r);
    gv(out, 0, add(lado, tampas));
    return out;
}

void* dmSphere_Area(const void* e, void* out) {
    const __m128 r = lf(e, 0xc);
    gv(out, 0, mul(mul(mul(k(2.0f), dois_pi()), r), r));
    return out;
}

void* dmCapsule_Volume(const void* c, void* out) {
    const __m128 eixo = sub(lv(c, 0x20), lv(c, 0x10));
    const __m128 r = lf(c, 0xc);
    const __m128 l2 = soma3(mul(eixo, eixo));
    const __m128 area = mul(mul(r, pi()), r);
    const __m128 cil = mul(_mm_sqrt_ps(l2), area);
    const __m128 esf = mul(mul(mul(mul(mul(k(2.0f), dois_pi()), terco()), r), r), r);
    gv(out, 0, add(cil, esf));
    return out;
}

void* dmSphere_Volume(const void* e, void* out) {
    const __m128 r = lf(e, 0xc);
    gv(out, 0, mul(mul(mul(mul(mul(terco(), k(2.0f)), dois_pi()), r), r), r));
    return out;
}

// ---------------------------------------------------------------- body / sweep / contact

u8 dmBody_teste_repouso(const void* b, const void* lim) {
    __m128 w = lv(b, 0x40);
    const __m128 rel = sub(lv(b, 0x20), lv(b, 0x50));
    __m128 v = sub(mul(yzx(w), zxy(rel)), mul(zxy(w), yzx(rel)));
    w = mul(w, w);
    const __m128 w2 = soma3(w);
    v = add(v, lv(b, 0x30));
    v = mul(v, v);
    __m128 giro = mul(_mm_sqrt_ps(w2), lf(b, 0x180));
    giro = add(giro, _mm_sqrt_ps(soma3(v)));
    const __m128 quarto = mul(mul(k(0.5f), k(0.5f)), lf(b, 0x17c));
    giro = mul(giro, lv(lim));
    return _mm_movemask_ps(_mm_cmplt_ps(quarto, giro)) == 0xf;
}

void dmBody_SetTransform(void* b, const void* qp) {
    const __m128 q0 = lv(qp);
    const __m128 q = normaliza(q0, soma4(mul(q0, q0)));
    gv(b, 0x10, q);
    const __m128 p = lv(qp, 0x10);
    gv(b, 0x60, q);
    gv(b, 0x90, q);
    gv(b, 0x20, p);
    const __m128 c = lv(b, 0x70);
    const __m128 pos = add(rotaciona(q, c), p);
    gv(b, 0x50, pos);
    gv(b, 0x80, pos);
}

void dmSweep_Advance(void* s, const void* alpha) {
    const __m128 a0 = lv(s, 0x50);
    __m128 a = lv(alpha);
    if (_mm_movemask_ps(_mm_cmplt_ps(a0, a)) != 0xf) return;
    const __m128 d = sub(k(1.0f), a0);
    if (_mm_movemask_ps(_mm_cmplt_ps(epsilon(), d)) != 0xf) return;
    a = sub(a, a0);
    __m128 r = _mm_rcp_ps(d);
    const __m128 r2 = mul(mul(r, r), d);
    r = sub(add(r, r), r2);
    const __m128 beta = mul(r, a);
    gv(s, 0x30, add(mul(sub(lv(s), lv(s, 0x30)), beta), lv(s, 0x30)));
    const __m128 q = lv(s, 0x10);
    const __m128 neg = sub(kZero, q);
    const __m128 pos = _mm_cmplt_ps(kZero, soma4(mul(q, lv(s, 0x40))));
    __m128 q1 = _mm_or_ps(_mm_andnot_ps(pos, neg), _mm_and_ps(q, pos));
    q1 = add(mul(sub(q1, lv(s, 0x40)), beta), lv(s, 0x40));
    gv(s, 0x40, normaliza(q1, soma4(mul(q1, q1))));
    gv(s, 0x50, lv(alpha));
}

void* contato_transform_fixture(const void* ct, void* out, const void* mundo) {
    const i32 idx = le<i32>(ct, 0x40);
    if (le<i32>(ct, 0x74) == 1) {
        const u8* body = le<const u8*>(mundo, 0x250) + static_cast<std::ptrdiff_t>(idx) * 0x1a0;
        const u8 f = le<u8>(mundo, 0x488);
        if ((f & 0x10) && !(f & 0x20)) {
            const __m128 q0 = lv(body, 0x90);
            const __m128 q = normaliza(q0, soma4(mul(q0, q0)));
            const __m128 c = lv(body, 0x70);
            gv(out, 0, q);
            const __m128 pos = rotaciona(q, c);
            gv(out, 0x10, sub(lv(body, 0x80), pos));
            return out;
        }
        const __m128 a = lv(body, 0x10), b = lv(body, 0x20);
        gv(out, 0, a);
        gv(out, 0x10, b);
        return out;
    }
    const u8* e = le<const u8*>(mundo, 0x270) + static_cast<std::ptrdiff_t>(idx) * 0x50;
    const __m128 a = lv(e), b = lv(e, 0x10);
    gv(out, 0, a);
    gv(out, 0x10, b);
    return out;
}

// ---------------------------------------------------------------- hull

void hull_solda_vertices(void* conj, const void* tol) {
    const i32 n0 = le<i32>(conj, 8);
    if (n0 == 0) return;
    const __m128 t = lv(tol);
    if (_mm_movemask_ps(_mm_cmple_ps(t, kZero)) == 0xf) return;
    i32 novo = 0;
    if (n0 > 0) {
        u8* v = le<u8*>(conj, 0);
        __m128 mn = bits(0x7f7fffff);
        __m128 mx = sub(kZero, mn);
        for (i32 i = 0; i < n0; i++) {
            mn = _mm_min_ps(mn, lv(v + 0x40 * i));
            mx = _mm_max_ps(mx, lv(v + 0x40 * i));
        }
        const __m128 lim = mul(sub(mx, mn), t);
        i32 n = n0;
        i32 i = 0;
        do {
            if (v[0x40 * i + 0x30] == 0) {
                const __m128 p = lv(v + 0x40 * i);
                for (i32 j = i + 1; j < n; j++) {
                    u8* q = v + 0x40 * j;
                    if (q[0x30] == 0) {
                        const __m128 d = absm(sub(lv(q), p));
                        if ((_mm_movemask_ps(_mm_cmplt_ps(d, lim)) & 7) == 7) q[0x30] = 1;
                    }
                    n = le<i32>(conj, 8);
                }
            }
            i++;
        } while (i < n);
        for (i32 j = 0; j < le<i32>(conj, 8); j++) {
            const u8* s = v + 0x40 * j;
            if (s[0x30] != 0) continue;
            u8* d = v + 0x40 * novo++;
            for (int o = 0; o < 0x40; o += 16) gv(d, o, lv(s, o));
        }
    }
    gr<i32>(conj, 8, novo);
}

void hull_face_plano_newell(void* face) {
    u8* const e0 = le<u8*>(face, 0);
    gv(face, 0x30, kZero);
    gv(face, 0x20, kZero);
    gr<i32>(face, 0x60, 0);
    __m128 n = kZero, soma = kZero;
    u8* e = e0;
    i32 cont = 0;
    do {
        u8* prox = le<u8*>(e, 0x18);
        cont++;
        const __m128 a = lv(le<u8*>(e, 0));
        const __m128 b = lv(le<u8*>(prox, 0));
        e = prox;
        soma = add(soma, a);
        n = add(n, sub(mul(zxy(b), yzx(a)), mul(yzx(b), zxy(a))));
        gv(face, 0x20, n);
        gv(face, 0x30, soma);
        gr<i32>(face, 0x60, cont);
    } while (e != e0);
    const __m128 l2 = soma3(mul(n, n));
    gv(face, 0x40, l2);
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) == 0xf) {
        n = _mm_div_ps(n, _mm_sqrt_ps(l2));
        gv(face, 0x20, n);
    } else {
        gv(face, 0x20, kZero);
        n = kZero;
    }
    const float inv = 1.0f / static_cast<float>(cont);
    const __m128 centro = mul(k(inv), soma);
    gv(face, 0x30, centro);
    gv(face, 0x50, soma3(mul(centro, n)));
}

void hull_face_normal_tri(void* face) {
    const __m128 v0 = lv(le<u8*>(face, 0), 0x10);
    const __m128 c = sub(lv(le<u8*>(face, 0x10), 0x10), v0);
    const __m128 b = sub(lv(le<u8*>(face, 8), 0x10), v0);
    const __m128 n = sub(mul(yzx(b), zxy(c)), mul(zxy(b), yzx(c)));
    gv(face, 0x20, n);
    const __m128 l2 = soma3(mul(n, n));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) == 0xf)
        gv(face, 0x20, _mm_div_ps(n, _mm_sqrt_ps(l2)));
}

// ---------------------------------------------------------------- AABB

void* aabb_transforma_quat(void* out, const void* qp, const void* in) {
    const __m128 q = lv(qp);
    const __m128 q2 = add(q, q);
    __m128 qq = mul(q, q2);
    __m128 m1 = _mm_shuffle_ps(q, q, 0xd0);
    const __m128 ww = sw(q);
    const __m128 um = _mm_setr_ps(1, 1, 1, 0);
    const __m128 msk = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));
    __m128 diag = sub(um, _mm_and_ps(SH(qq, 0xc1), msk));
    diag = sub(diag, _mm_and_ps(SH(qq, 0xda), msk));
    m1 = mul(m1, SH(q2, 0xe6));
    const __m128 v0 = lv(in);
    const __m128 m3 = mul(yzx(q2), ww);
    __m128 a = add(m3, m1);
    m1 = sub(m1, m3);
    __m128 t = _mm_shuffle_ps(a, m1, 0x49);
    t = SH(t, 0x78);
    __m128 col1 = _mm_shuffle_ps(diag, t, 0x4c);
    __m128 col2 = _mm_shuffle_ps(diag, t, 0xed);
    a = _mm_shuffle_ps(a, m1, 0xa0);
    a = SH(a, 0x88);
    __m128 col0 = _mm_shuffle_ps(a, diag, 0xe4);
    const __m128 v1 = lv(in, 0x10);
    const __m128 centro0 = add(v0, v1);
    col2 = SH(col2, 0x72);
    const __m128 ext = mul(sub(v1, lv(in)), k(0.5f));
    col1 = SH(col1, 0x78);
    const __m128 centro = mul(centro0, k(0.5f));
    const __m128 p = add(rotaciona(q, centro), lv(qp, 0x10));
    __m128 e = mul(absm(col2), sy(ext));
    e = add(e, mul(absm(col1), sx(ext)));
    e = add(e, mul(absm(col0), sz(ext)));
    gv(out, 0, sub(p, e));
    gv(out, 0x10, add(e, p));
    return out;
}

// ---------------------------------------------------------------- AABB of polytope / tree mesh

namespace {
struct Caixa {
    __m128 mn = bits(0x7f7fffff);
    __m128 mx = sub(kZero, bits(0x7f7fffff));
    void junta(__m128 p) { mn = _mm_min_ps(mn, p); mx = _mm_max_ps(mx, p); }
    void grava(void* out, __m128 r) const {
        gv(out, 0, sub(mn, r));
        gv(out, 0x10, add(r, mx));
    }
};
__m128 yx_z(__m128 v, __m128 c0, __m128 c1, __m128 c2) {
    return add(add(mul(sy(v), c1), mul(sx(v), c0)), mul(sz(v), c2));
}
}  // namespace

void* dmPolytope_ComputeAABB(const void* poly, void* out, const void* xf) {
    Caixa cx;
    const u8* v = le<const u8*>(poly, 0x20);
    for (i32 i = 0, n = le<i32>(poly, 0x40); i < n; i++) {
        const __m128 p = lv(v + 16 * i);
        const __m128 t = add(add(add(mul(sx(p), lv(xf)), mul(sy(p), lv(xf, 0x10))),
                                 mul(sz(p), lv(xf, 0x20))), lv(xf, 0x30));
        cx.junta(t);
    }
    cx.grava(out, lf(poly, 0xc));
    return out;
}

void* dmPolytope_ComputeSweptAABB(const void* poly, void* out, const void* a, const void* b) {
    Caixa cx;
    const u8* v = le<const u8*>(poly, 0x20);
    for (i32 i = 0, n = le<i32>(poly, 0x40); i < n; i++) {
        const __m128 p = lv(v + 16 * i);
        const __m128 ta = add(yx_z(p, lv(a), lv(a, 0x10), lv(a, 0x20)), lv(a, 0x30));
        const __m128 tb = add(yx_z(p, lv(b), lv(b, 0x10), lv(b, 0x20)), lv(b, 0x30));
        cx.junta(ta);
        cx.junta(tb);
    }
    cx.grava(out, lf(poly, 0xc));
    return out;
}

__m128 polytope_integra_tetra(void* acc, const void* dp, const void* ap, const void* bp, const void* cp) {
    const __m128 a = lv(ap), b = lv(bp), c = lv(cp);
    const __m128 ba = sub(b, a), ca = sub(c, a);
    const __m128 d = lv(dp);
    const __m128 soma = add(add(add(b, a), c), d);
    const __m128 x = sub(mul(yzx(ca), zxy(ba)), mul(zxy(ca), yzx(ba)));
    const __m128 det = soma3(mul(x, sub(d, a)));
    const __m128 vol = mul(det, mul(k(0.5f), terco()));
    const __m128 peso = mul(mul(k(0.5f), k(0.5f)), vol);
    gv(acc, 0, add(mul(soma, peso), lv(acc)));
    return vol;
}

void* dmTreeMesh_ctor(void* m) {
    gr<std::uint64_t>(m, 0, 0x1412076c8ull);
    gr<u32>(m, 8, 4);
    gr<u32>(m, 0xc, 0);
    gr<std::uint64_t>(m, 0x10, 0);
    gv(m, 0x50, k(1.0f));
    gv(m, 0x60, k(1.0f));
    for (std::size_t o = 0x70; o <= 0x88; o += 8) gr<std::uint64_t>(m, o, 0);
    gr<u32>(m, 0x90, 0);
    return m;
}

void dmTreeMesh_SetDados(void* m, const void* def, const void* s) {
    gv(m, 0x50, lv(s));
    gv(m, 0x60, inv_seguro(lv(s)));
    for (int i = 0; i < 3; i++) {
        const std::size_t o = 0x18 + 0xc * i;
        const __m128 v = _mm_setr_ps(le<float>(def, o), le<float>(def, o + 4), le<float>(def, o + 8), 0.0f);
        gv(m, 0x20 + 0x10 * i, v);
    }
    gr<std::uint64_t>(m, 0x78, le<std::uint64_t>(def, 8));
    gr<std::uint64_t>(m, 0x80, le<std::uint64_t>(def, 0x10));
    gr<std::uint64_t>(m, 0x70, le<std::uint64_t>(def, 0));
    gr<u32>(m, 0x8c, le<u32>(def, 0x40));
    gr<u32>(m, 0x14, le<u32>(def, 0x44));
    gr<u32>(m, 0x88, le<u32>(def, 0x3c));
    gr<u32>(m, 0x90, le<u32>(def, 0x48));
}

void* dmTreeMesh_ComputeAABB(const void* m, void* out, const void* xf) {
    const i32 n = le<i32>(m, 0x8c);
    if (n == 0) {
        const __m128 um = k(1.0f);
        gv(out, 0x10, um);
        gv(out, 0, sub(kZero, um));
        return out;
    }
    const __m128 s = lv(m, 0x50);
    const __m128 c0 = mul(sx(s), lv(xf)), c1 = mul(sy(s), lv(xf, 0x10)), c2 = mul(sz(s), lv(xf, 0x20));
    const __m128 p = lv(xf, 0x30);
    Caixa cx;
    if (n > 0) {
        const u8* v = le<const u8*>(m, 0x78);
        const __m128 org = lv(m, 0x20);
        for (i32 i = 0; i < n; i++)
            cx.junta(add(yx_z(add(org, lv(v + 16 * i)), c0, c1, c2), p));
    }
    cx.grava(out, lf(m, 0xc));
    return out;
}

// ---------------------------------------------------------------- distance / raycast

__m128 closest_esfera_esfera(void* pa, void* pb, const void* a, const void* b) {
    const __m128 ca = lv(a, 0x10), ra = lf(a, 0xc), rb = lf(b, 0xc), cb = lv(b, 0x10);
    __m128 n = sub(cb, ca);
    const __m128 soma = add(rb, ra);
    const __m128 d2 = soma3(mul(n, n));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), d2)) != 0xf) {
        gv(pa, 0, ca);
        gv(pb, 0, ca);
        return kZero;
    }
    const __m128 r = _mm_rsqrt_ps(d2);
    const __m128 rr = mul(r, r);
    const __m128 h = k(0.5f);
    const __m128 inv = add(mul(sub(h, mul(rr, mul(h, d2))), r), r);
    if (_mm_movemask_ps(_mm_cmplt_ps(mul(soma, soma), d2)) == 0xf) {
        const __m128 dist = sub(_mm_sqrt_ps(d2), soma);
        n = mul(n, inv);
        gv(pa, 0, add(mul(ra, n), ca));
        gv(pb, 0, sub(cb, mul(rb, n)));
        return dist;
    }
    const __m128 meio = mul(add(mul(mul(inv, n), sub(ra, rb)), add(cb, ca)), h);
    gv(pa, 0, meio);
    gv(pb, 0, meio);
    return kZero;
}

u8 dmCapsule_SobrepoeEsfera(const void* cap, const void* esf) {
    __m128 p = lv(cap, 0x20);
    const __m128 c = lv(esf, 0x10), c1 = lv(cap, 0x10);
    const __m128 e = sub(p, c1);
    const __m128 l2 = soma3(mul(e, e));
    const __m128 t = soma3(mul(sub(c, c1), e));
    if (_mm_movemask_ps(_mm_cmple_ps(t, kZero)) == 0xf ||
        _mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) != 0xf) {
        p = c1;
    } else if (_mm_movemask_ps(_mm_cmple_ps(l2, t)) != 0xf) {
        __m128 r = _mm_rcp_ps(l2);
        const __m128 r2 = mul(mul(r, r), l2);
        r = sub(add(r, r), r2);
        p = add(mul(mul(r, t), e), c1);
    }
    __m128 d = sub(c, p);
    const __m128 rs = _mm_add_ss(_mm_load_ss(reinterpret_cast<const float*>(mut(esf, 0xc))),
                                 _mm_load_ss(reinterpret_cast<const float*>(mut(cap, 0xc))));
    d = mul(d, d);
    const __m128 rr = _mm_mul_ss(rs, rs);
    return _mm_movemask_ps(_mm_cmplt_ps(soma3(d), SH(rr, 0x00))) == 0xf;
}

u8 triangulo_RayCast_local(const void* tri, void* out, const void* p1p, const void* p2p,
                           const void* maxf) {
    const __m128 p = lv(p1p);
    const __m128 v2 = lv(tri, 0x30), v1 = lv(tri, 0x20), v0 = lv(tri, 0x10);
    const __m128 C = sub(v2, p), B = sub(v1, p), A = sub(v0, p);
    const __m128 d = sub(lv(p2p), p);
    const __m128 n1 = sub(mul(zxy(B), yzx(C)), mul(yzx(B), zxy(C)));
    const __m128 n2 = sub(mul(yzx(A), zxy(C)), mul(zxy(A), yzx(C)));
    const __m128 n3 = sub(mul(zxy(A), yzx(B)), mul(yzx(A), zxy(B)));
    const __m128 u = soma3(mul(n1, d)), v = soma3(mul(n2, d)), w = soma3(mul(n3, d));
    const __m128 m = _mm_min_ps(_mm_min_ps(u, v), w);
    if (_mm_movemask_ps(_mm_cmplt_ps(m, kZero)) == 0xf) return 0;
    const __m128 e2 = sub(v2, v0), e1 = sub(v1, v0);
    const __m128 n = sub(mul(zxy(e2), yzx(e1)), mul(yzx(e2), zxy(e1)));
    const __m128 den = sub(kZero, soma3(mul(n, d)));
    if (_mm_movemask_ps(_mm_cmplt_ps(den, epsilon())) == 0xf) return 0;
    const __m128 num = sub(kZero, soma3(mul(n, A)));
    if (_mm_movemask_ps(_mm_cmple_ps(kZero, num)) != 0xf) return 0;
    if (_mm_movemask_ps(_mm_cmple_ps(num, mul(den, lv(maxf)))) != 0xf) return 0;
    __m128 r = _mm_rcp_ps(den);
    const __m128 r2 = mul(mul(r, r), den);
    r = sub(add(r, r), r2);
    gv(out, 0x20, mul(r, num));
    gv(out, 0, normaliza(n, soma3(mul(n, n))));
    return 1;
}

namespace {
// inverse rotation (conjugate) of v by q
__m128 rotaciona_inv(__m128 q, __m128 v) {
    const __m128 t = add(sub(mul(yzx(v), zxy(q)), mul(zxy(v), yzx(q))), mul(sw(q), v));
    const __m128 u = sub(mul(yzx(t), zxy(q)), mul(zxy(t), yzx(q)));
    return add(add(u, u), v);
}
}  // namespace

u8 dmTriangle_RayCast(const void* tri, void* out, const void* ray, const void* xf) {
    const __m128 q = lv(xf);
    alignas(16) float p1[4], p2[4];
    _mm_store_ps(p1, rotaciona_inv(q, sub(lv(ray), lv(xf, 0x10))));
    _mm_store_ps(p2, rotaciona_inv(q, sub(lv(ray, 0x10), lv(xf, 0x10))));
    const u8 ok = triangulo_RayCast_local(tri, out, p1, p2, mut(ray, 0x20));
    if (ok) {
        const __m128 n = lv(out);
        gv(out, 0, rotaciona(lv(xf), n));
    }
    return ok;
}

u8 dmSphere_RayCast_local(const void* esf, void* out, const void* ray) {
    const __m128 p1 = lv(ray);
    const __m128 d = sub(lv(ray, 0x10), p1);
    const __m128 s = sub(p1, lv(esf, 0x10));
    const __m128 l2 = soma3(mul(d, d));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) != 0xf) return 0;
    const __m128 R = add(lf(esf, 0xc), lv(ray, 0x30));
    const __m128 RR = mul(R, R);
    if (_mm_movemask_ps(_mm_cmplt_ps(soma3(mul(s, s)), RR)) == 0xf) return 0;
    const __m128 len = _mm_sqrt_ps(l2);
    const __m128 dir = normaliza(d, l2);
    __m128 t = sub(kZero, soma3(mul(dir, s)));
    __m128 q = add(mul(t, dir), s);
    q = mul(q, q);
    const __m128 q2 = soma3(q);
    if (_mm_movemask_ps(_mm_cmplt_ps(RR, q2)) == 0xf) return 0;
    t = sub(t, _mm_sqrt_ps(sub(RR, q2)));
    if (_mm_movemask_ps(_mm_cmplt_ps(t, kZero)) == 0xf) return 0;
    if (_mm_movemask_ps(_mm_cmplt_ps(mul(lv(ray, 0x20), len), t)) == 0xf) return 0;
    __m128 p = add(mul(t, dir), s);
    const __m128 pp = soma3(mul(p, p));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), pp)) == 0xf)
        p = normaliza(p, pp);
    else
        p = sub(kZero, dir);
    gv(out, 0, p);
    gv(out, 0x20, mul(inv_seguro(len), t));
    return 1;
}

u8 dmSphere_RayCast(const void* esf, void* out, const void* ray, const void* xf) {
    const __m128 q = lv(xf);
    alignas(16) float local[16];
    _mm_store_ps(local, rotaciona_inv(q, sub(lv(ray), lv(xf, 0x10))));
    _mm_store_ps(local + 4, rotaciona_inv(q, sub(lv(ray, 0x10), lv(xf, 0x10))));
    _mm_store_ps(local + 12, lv(ray, 0x30));
    _mm_store_ps(local + 8, lv(ray, 0x20));
    const u8 ok = dmSphere_RayCast_local(esf, out, local);
    if (ok) {
        const __m128 n = lv(out);
        gv(out, 0, rotaciona(lv(xf), n));
    }
    return ok;
}

void* manifold_normal_tri(const void* dados, void* out, int i) {
    const __m128 base = lv(dados, 0xb0);
    const __m128 eixo = sub(lv(dados, 0xc0), base);
    const int j = i + 1 <= 2 ? i + 1 : 0;
    const __m128 vi = lv(dados, 16 * (i + 1));
    const __m128 ar = sub(lv(dados, 16 * (j + 1)), vi);
    __m128 n = sub(mul(zxy(eixo), yzx(ar)), mul(yzx(eixo), zxy(ar)));
    const __m128 l2 = soma3(mul(n, n));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) != 0xf) {
        gv(out, 0, sub(kZero, bits(0x7f7fffff)));
        return out;
    }
    const int m = j + 1 <= 2 ? j + 1 : 0;
    n = normaliza(n, l2);
    const float s = _mm_cvtss_f32(soma3(mul(sub(vi, lv(dados, 16 * (m + 1))), n)));
    if (!(s >= 0.0f)) n = sub(kZero, n);
    gv(out, 0, soma3(mul(sub(base, vi), n)));
    return out;
}

// ---------------------------------------------------------------- joints

void joint_ctor_70980(void* j, const void* def) {
    gv(j, 0x10, lv(def, 0x30));
    gv(j, 0x20, lv(def, 0x40));
    gv(j, 0x30, lv(def, 0x50));
    const __m128 v60 = lv(def, 0x60);
    gr<std::uint64_t>(j, 0x90, 0);
    gv(j, 0x70, kZero);
    gv(j, 0x40, v60);
    gv(j, 0x80, kZero);
    gr<u32>(j, 0x288, le<u32>(def, 0x7c));
    gv(j, 0x290, kZero);
    gv(j, 0x2a0, _mm_setr_ps(0, 0, 0, 1));
    gr<u32>(j, 0x2c0, le<u32>(def, 0x70));
    gr<u32>(j, 0x2c4, le<u32>(def, 0x74));
    const __m128 hi = _mm_min_ss(_mm_set_ss(le<float>(def, 0x78)), bits(0x403de44f));
    gr<float>(j, 0x2c8, _mm_cvtss_f32(_mm_max_ss(bits(0x3e32b8c3), hi)));
    gr<u32>(j, 0x2cc, le<u32>(def, 0x80));
    gr<u32>(j, 0x2d0, le<u8>(def, 0x84) != 0);
    gr<u32>(j, 0x2d4, 1);
    for (std::size_t o = 0xa0; o <= 0x270; o += 16) gv(j, o, kZero);
    gr<std::uint64_t>(j, 0x280, 0);
}

void joint_t2_resolve_velocidade(void* j, const void* data, const void* step) {
    const std::ptrdiff_t off = static_cast<std::ptrdiff_t>(le<i32>(step, 0xbc)) * 0x20;
    u8* vel = le<u8*>(data, 0x48) + off;
    const __m128 maxf = lf(j, 0x114);
    const __m128 imp = lv(j, 0x30), w = lv(vel, 0x10), v = lv(vel);
    const __m128 cdot = add(yx_z(w, lv(j, 0x40), lv(j, 0x50), lv(j, 0x60)), v);
    const __m128 gama = mul(lf(j, 0x110), imp);
    const __m128 r = sub(sub(lv(j, 0x100), cdot), gama);
    __m128 novo = add(add(add(mul(sy(r), lv(j, 0xd0)), mul(sx(r), lv(j, 0xc0))),
                          mul(sz(r), lv(j, 0xe0))), imp);
    gv(j, 0x30, novo);
    const __m128 lim = mul(maxf, lv(data));
    const __m128 l2 = soma3(mul(novo, novo));
    if (_mm_movemask_ps(_mm_cmplt_ps(mul(lim, lim), l2)) == 0xf) {
        novo = mul(normaliza(novo, l2), lim);
        gv(j, 0x30, novo);
    }
    vel = le<u8*>(data, 0x48) + off;
    const __m128 delta = sub(novo, imp);
    const __m128 dw = add(mul(sz(delta), lv(j, 0xa0)),
                          add(mul(sy(delta), lv(j, 0x90)), mul(sx(delta), lv(j, 0x80))));
    gv(vel, 0, add(mul(lf(step, 0x84), delta), v));
    vel = le<u8*>(data, 0x48) + off;
    gv(vel, 0x10, add(dw, w));
}

// ---------------------------------------------------------------- polytope

void dmPolytope_Scale(void* poly, const void* sp) {
    for (i32 i = 0; i < le<i32>(poly, 0x40); i++) {
        u8* v = le<u8*>(poly, 0x20) + 16 * i;
        gv(v, 0, mul(lv(v), lv(sp)));
    }
    for (i32 f = 0; f < le<i32>(poly, 0x44); f++) {
        const u8* faces = le<const u8*>(poly, 0x30);
        const u8* ar = le<const u8*>(poly, 0x38);
        const u8* vt = le<const u8*>(poly, 0x20);
        __m128 n = kZero, soma = kZero;
        i32 cont = 0;
        const u32 ini = faces[f];
        u32 e = ini;
        do {
            cont++;
            const u32 prox = ar[e * 4 + 3];
            const __m128 a = lv(vt + 16 * ar[e * 4 + 1]);
            soma = add(soma, a);
            const __m128 b = lv(vt + 16 * ar[prox * 4 + 1]);
            n = add(n, sub(mul(zxy(b), yzx(a)), mul(yzx(b), zxy(a))));
            e = prox;
        } while (e != ini);
        const __m128 l2 = soma3(mul(n, n));
        if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) != 0xf) continue;
        n = normaliza(n, l2);
        u8* plano = le<u8*>(poly, 0x28) + 16 * f;
        gv(plano, 0, n);
        const __m128 centro = mul(k(1.0f / static_cast<float>(cont)), soma);
        const __m128 dot = soma3(mul(centro, n));
        __m128 p = lv(plano);
        p = SH(p, 0x27);
        p = _mm_move_ss(p, dot);
        gv(plano, 0, SH(p, 0x27));
    }
}

// ---------------------------------------------------------------- capsule, simplex, height field

namespace {
// temporary sphere on the stack (only radius@0xc and center@0x10 are read by the callees)
struct EsferaTmp {
    alignas(16) u8 b[0x20];
    EsferaTmp(const void* cap, __m128 centro) {
        std::memset(b, 0, sizeof b);
        gr<float>(b, 0xc, le<float>(cap, 0xc));
        gv(b, 0x10, centro);
    }
};
}  // namespace

__m128 closest_capsula_esfera(void* pa, void* pb, const void* cap, const void* esf) {
    const __m128 c1 = lv(cap, 0x10), c2 = lv(cap, 0x20);
    const __m128 e = sub(c2, c1);
    const __m128 t = soma3(mul(sub(lv(esf, 0x10), c1), e));
    __m128 p = c1;
    if (_mm_movemask_ps(_mm_cmple_ps(t, kZero)) != 0xf) {
        const __m128 l2 = soma3(mul(e, e));
        if (_mm_movemask_ps(_mm_cmple_ps(l2, t)) == 0xf) {
            p = c2;
        } else {
            __m128 r = _mm_rcp_ps(l2);
            const __m128 r2 = mul(mul(r, r), l2);
            r = sub(add(r, r), r2);
            p = add(p, mul(mul(t, r), e));
        }
    }
    const EsferaTmp tmp(cap, p);
    return closest_esfera_esfera(pa, pb, tmp.b, esf);
}

u8 dmCapsule_RayCast(const void* cap, void* out, const void* ray, const void* xf) {
    const __m128 c1 = lv(cap, 0x10);
    const __m128 e = sub(lv(cap, 0x20), c1);
    const __m128 l2 = soma3(mul(e, e));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) != 0xf) {
        const EsferaTmp tmp(cap, mul(add(lv(cap, 0x20), lv(cap, 0x10)), k(0.5f)));
        return dmSphere_RayCast(tmp.b, out, ray, xf);
    }
    const __m128 q = lv(xf);
    __m128 s = sub(rotaciona_inv(q, sub(lv(ray), lv(xf, 0x10))), c1);
    const __m128 d = rotaciona_inv(q, sub(lv(ray, 0x10), lv(ray)));
    const __m128 dd = soma3(mul(d, d));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), dd)) != 0xf) return 0;
    const __m128 a = normaliza(e, l2);
    const __m128 L = _mm_sqrt_ps(l2);
    const __m128 n = normaliza(d, dd);
    const __m128 t0 = soma3(mul(a, s));
    const __m128 t1 = soma3(mul(add(mul(lv(ray, 0x20), d), s), a));
    const __m128 R = add(lv(ray, 0x30), lf(cap, 0xc));
    const __m128 menosR = sub(kZero, R);
    if (_mm_movemask_ps(_mm_cmplt_ps(t0, menosR)) == 0xf &&
        _mm_movemask_ps(_mm_cmplt_ps(t1, menosR)) == 0xf)
        return 0;
    const __m128 topo = add(R, L);
    if (_mm_movemask_ps(_mm_cmplt_ps(topo, t0)) == 0xf &&
        _mm_movemask_ps(_mm_cmplt_ps(topo, t1)) == 0xf)
        return 0;
    __m128 rad = sub(s, mul(t0, a));
    const __m128 RR = mul(R, R);
    rad = mul(rad, rad);
    if (_mm_movemask_ps(_mm_cmplt_ps(soma3(rad), RR)) == 0xf) {
        const __m128 preso = mul(_mm_max_ps(kZero, _mm_min_ps(t0, L)), a);
        __m128 w = sub(s, preso);
        w = mul(w, w);
        if (_mm_movemask_ps(_mm_cmplt_ps(soma3(w), RR)) == 0xf) return 0;
        const EsferaTmp tmp(cap, add(preso, lv(cap, 0x10)));
        return dmSphere_RayCast(tmp.b, out, ray, xf);
    }
    const __m128 na = soma3(mul(n, a));
    const __m128 den = sub(k(1.0f), mul(na, na));
    if (_mm_movemask_ps(_mm_cmplt_ps(den, epsilon())) == 0xf) return 0;
    const __m128 ns = soma3(mul(n, s));
    const __m128 inv = inv_seguro(den);
    const __m128 u = mul(mul(sub(t0, mul(ns, na)), inv), a);
    __m128 v = mul(sub(mul(na, t0), ns), inv);
    __m128 dif = sub(add(mul(v, n), s), u);
    dif = mul(dif, dif);
    const __m128 d2 = soma3(dif);
    if (_mm_movemask_ps(_mm_cmplt_ps(RR, d2)) == 0xf) return 0;
    v = sub(v, _mm_sqrt_ps(mul(sub(RR, d2), inv)));
    const __m128 axial = add(mul(v, na), t0);
    if (_mm_movemask_ps(_mm_cmplt_ps(axial, kZero)) == 0xf) {
        const EsferaTmp tmp(cap, lv(cap, 0x10));
        return dmSphere_RayCast(tmp.b, out, ray, xf);
    }
    if (_mm_movemask_ps(_mm_cmplt_ps(L, axial)) == 0xf) {
        const EsferaTmp tmp(cap, lv(cap, 0x20));
        return dmSphere_RayCast(tmp.b, out, ray, xf);
    }
    if (_mm_movemask_ps(_mm_cmplt_ps(v, kZero)) == 0xf) return 0;
    const __m128 len = _mm_sqrt_ps(dd);
    if (_mm_movemask_ps(_mm_cmplt_ps(mul(lv(ray, 0x20), len), v)) == 0xf) return 0;
    __m128 nr = sub(add(mul(v, n), s), mul(axial, a));
    const __m128 nn = soma3(mul(nr, nr));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), nn)) == 0xf)
        nr = normaliza(nr, nn);
    else
        nr = sub(kZero, n);
    __m128 r = _mm_rcp_ps(len);
    const __m128 r2 = mul(mul(r, r), len);
    r = sub(add(r, r), r2);
    gv(out, 0x20, mul(r, v));
    gv(out, 0, rotaciona(lv(xf), nr));
    return 1;
}

u8 dmSimplex_Solve2(void* dirp, void* sx_) {
    const __m128 B = lv(sx_, 0x50), A = lv(sx_);
    const __m128 e = sub(B, A);
    const __m128 v = sub(kZero, soma3(mul(e, A)));
    if (_mm_movemask_ps(_mm_cmple_ps(v, kZero)) == 0xf) {
        gv(sx_, 0x30, k(1.0f));
        gr<u32>(sx_, 0x140, 1);
        gv(dirp, 0, sub(kZero, A));
        return 1;
    }
    const __m128 u = soma3(mul(e, B));
    if (_mm_movemask_ps(_mm_cmple_ps(u, kZero)) == 0xf) {
        gv(sx_, 0x80, k(1.0f));
        gr<u32>(sx_, 0x140, 1);
        const __m128 v60 = lv(sx_, 0x60), v70 = lv(sx_, 0x70);
        gv(sx_, 0, B);
        gv(sx_, 0x10, v60);
        const __m128 v80 = lv(sx_, 0x80);
        gv(sx_, 0x20, v70);
        const __m128 v90 = lv(sx_, 0x90);
        gv(sx_, 0x30, v80);
        gv(sx_, 0x40, v90);
        gv(dirp, 0, sub(kZero, B));
        return 1;
    }
    const __m128 det = add(u, v);
    if (_mm_movemask_ps(_mm_cmple_ps(det, kZero)) == 0xf) return 0;
    const __m128 s = add(B, A);
    const __m128 inv = inv_seguro(det);
    gr<u32>(sx_, 0x140, 2);
    gv(sx_, 0x80, mul(inv, v));
    gv(sx_, 0x30, mul(inv, u));
    const __m128 n = sub(mul(yzx(s), zxy(e)), mul(zxy(s), yzx(e)));
    gv(dirp, 0, sub(mul(yzx(n), zxy(e)), mul(zxy(n), yzx(e))));
    return 1;
}

void* dmHeightField_ComputeAABB(const void* hf, void* out, const void* xf) {
    Caixa cx;
    const i32 linhas = le<i32>(hf, 0x18);
    const i32 cols = le<i32>(hf, 0x1c);
    for (i32 i = 0; i < linhas; i++) {
        const float dx = le<float>(hf, 0x20);
        const float X = static_cast<float>(i) * dx;
        for (i32 j = 0; j < cols; j++) {
            const u8* data = le<const u8*>(hf, 0x30);
            const float h = static_cast<float>(le<std::int16_t>(data, 6 * static_cast<std::size_t>(i * cols + j)));
            const __m128 p = _mm_setr_ps(X, static_cast<float>(j) * dx,
                                         h * le<float>(hf, 0x28) + le<float>(hf, 0x24), 0.0f);
            cx.junta(add(yx_z(p, lv(xf), lv(xf, 0x10), lv(xf, 0x20)), lv(xf, 0x30)));
        }
    }
    cx.grava(out, lf(hf, 0xc));
    return out;
}

// ---------------------------------------------------------------- clipping, manifold, tetra, capsules

namespace {
// 1/x with one Newton step in the form (r + r) - (r*r)*x
__m128 inv_newton(__m128 x) {
    const __m128 r = _mm_rcp_ps(x);
    const __m128 r2 = mul(mul(r, r), x);
    return sub(add(r, r), r2);
}
}  // namespace

__m128 polytope_integra_face(void* acc, const void* d, const void* p0, const void* p1, const void* p2,
                             const void* h0p, const void* h1p, const void* h2p) {
    const __m128 a = lv(p0), b = lv(p1), h0 = lv(h0p), h1 = lv(h1p), h2 = lv(h2p);
    alignas(16) float i01[4], j[4];
    _mm_store_ps(i01, add(mul(mul(inv_newton(sub(h0, h1)), h0), sub(b, a)), a));
    const bool neg0 = _mm_movemask_ps(_mm_cmplt_ps(h0, kZero)) == 0xf;
    const bool neg2 = _mm_movemask_ps(_mm_cmplt_ps(h2, kZero)) == 0xf;
    if (neg0) {
        if (neg2) {
            _mm_store_ps(j, add(mul(mul(inv_newton(sub(h1, h2)), h1), sub(lv(p2), b)), b));
            const __m128 v1 = polytope_integra_tetra(acc, d, i01, j, p0);
            const __m128 v2 = polytope_integra_tetra(acc, d, j, p2, p0);
            return add(v2, v1);
        }
        _mm_store_ps(j, add(mul(mul(inv_newton(sub(h0, h2)), h0), sub(lv(p2), a)), a));
        return polytope_integra_tetra(acc, d, i01, j, p0);
    }
    if (neg2) {
        _mm_store_ps(j, add(mul(mul(inv_newton(sub(h0, h2)), h0), sub(lv(p2), a)), a));
        const __m128 v1 = polytope_integra_tetra(acc, d, i01, p1, p2);
        const __m128 v2 = polytope_integra_tetra(acc, d, i01, p2, j);
        return add(v2, v1);
    }
    _mm_store_ps(j, add(mul(mul(inv_newton(sub(h1, h2)), h1), sub(lv(p2), b)), b));
    return polytope_integra_tetra(acc, d, i01, p1, j);
}

void* manifold_consulta_aresta(const void* ctx, void* out, void* query, const void* par) {
    gr<u32>(query, 0x10, le<u32>(par, 0));
    gr<u32>(query, 0x14, le<u32>(par, 4));
    gr<u32>(query, 0x18, 3);
    const u8* poly = le<const u8*>(ctx, 0x88);
    const i32 b = le<i32>(par, 4);
    const u8* tri = le<const u8*>(ctx, 0x80);
    const i32 a = le<i32>(par, 0);
    const u8* ar = le<const u8*>(poly, 0x38) + static_cast<std::ptrdiff_t>(b) * 4;
    const u8* pv = le<const u8*>(poly, 0x20);
    const __m128 ta = lv(tri + 16 * static_cast<std::ptrdiff_t>(a));
    const __m128 pa = lv(pv + 16 * ar[1]);
    const __m128 e1 = sub(lv(tri + 16 * static_cast<std::ptrdiff_t>((a + 1) % 3)), ta);
    const int rel = static_cast<signed char>(ar[0]);
    const __m128 e2 = sub(lv(pv + 16 * ar[rel * 4 + 1]), pa);
    const __m128 re = add(add(mul(sx(e2), lv(ctx)), mul(sy(e2), lv(ctx, 0x10))), mul(sz(e2), lv(ctx, 0x20)));
    __m128 n = sub(mul(zxy(re), yzx(e1)), mul(yzx(re), zxy(e1)));
    const __m128 l2 = soma3(mul(n, n));
    if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) != 0xf) {
        gv(out, 0, kZero);
        gv(query, 0, sub(kZero, bits(0x7f7fffff)));
        return out;
    }
    n = normaliza(n, l2);
    const __m128 lado = soma3(mul(sub(ta, lv(tri, 0x70)), n));
    if (_mm_movemask_ps(_mm_cmplt_ps(lado, kZero)) == 0xf) n = sub(kZero, n);
    gv(out, 0, n);
    __m128 p = add(add(mul(sx(pa), lv(ctx)), mul(sy(pa), lv(ctx, 0x10))), mul(sz(pa), lv(ctx, 0x20)));
    p = add(p, lv(ctx, 0x30));
    gv(query, 0, sub(soma3(mul(sub(p, ta), n)), lv(ctx, 0x90)));
    return out;
}

namespace {
// (normal, d) with d = dot(normal, v) in lane w
__m128 plano(__m128 n, __m128 v) {
    const __m128 d = soma3(mul(n, v));
    const __m128 p = SH(n, 0x27);
    return SH(_mm_move_ss(p, d), 0x27);
}
}  // namespace

void polytope_monta_tri(void* poly, const void* def) {
    const __m128 v1 = lv(def, 0x20), v0 = lv(def, 0x10), v2 = lv(def, 0x30);
    const __m128 a = sub(v1, v0), c = sub(v0, v2), b = sub(v2, v1);
    __m128 n0 = sub(mul(yzx(a), zxy(b)), mul(zxy(a), yzx(b)));
    n0 = normaliza(n0, soma3(mul(n0, n0)));
    gv(poly, 0x30, plano(n0, v0));
    const __m128 lim = bits(0x35a00000);
    // lateral normal: cross(p - base, edge); nearly coplanar and above -> repeats n0
    auto lateral = [&](std::size_t flag, std::size_t op, __m128 base, __m128 aresta) {
        if (le<u8>(def, flag) != 1) return sub(kZero, n0);
        const __m128 p = sub(lv(def, op), base);
        const __m128 dot = soma3(mul(p, n0));
        __m128 x = sub(mul(yzx(p), zxy(aresta)), mul(zxy(p), yzx(aresta)));
        x = normaliza(x, soma3(mul(x, x)));
        const __m128 m = _mm_cmplt_ps(lim, dot);
        return _mm_or_ps(_mm_andnot_ps(m, x), _mm_and_ps(m, n0));
    };
    gv(poly, 0x40, plano(lateral(0x88, 0x40, v0, a), v0));
    gv(poly, 0x50, plano(lateral(0x89, 0x50, v1, b), v1));
    const __m128 p3 = plano(lateral(0x8a, 0x60, v2, c), v2);
    gv(poly, 0x10, v1);
    gv(poly, 0, v0);
    gv(poly, 0x20, v2);
    gv(poly, 0x60, p3);
    gr<u32>(poly, 0x80, 4);
    gv(poly, 0x70, mul(add(add(v1, v0), v2), terco()));
}

__m128 closest_capsula_capsula(void* pa, void* pb, const void* A, const void* B) {
    const __m128 p1 = lv(A, 0x10), q1 = lv(A, 0x20), p2 = lv(B, 0x10), q2 = lv(B, 0x20);
    const __m128 d1 = sub(q1, p1), d2 = sub(q2, p2);
    const __m128 r = sub(p1, p2);
    const __m128 a = soma3(mul(d1, d1)), e = soma3(mul(d2, d2));
    const bool okA = _mm_movemask_ps(_mm_cmplt_ps(minusculo(), soma3(mul(a, a)))) == 0xf;
    const bool okB = _mm_movemask_ps(_mm_cmplt_ps(minusculo(), soma3(mul(e, e)))) == 0xf;
    if (!okA && !okB) {
        gv(pa, 0, p1);
        gv(pb, 0, p2);
        return _mm_sqrt_ps(soma3(mul(r, r)));
    }
    const __m128 um = k(1.0f);
    auto preso = [&](__m128 v) { return _mm_max_ps(kZero, _mm_min_ps(v, um)); };
    const __m128 f = soma3(mul(r, d2));
    __m128 s = kZero, t = kZero;
    if (!okA) {
        t = preso(mul(inv_newton(e), f));
    } else {
        const __m128 c = soma3(mul(r, d1));
        if (!okB) {
            s = preso(mul(sub(kZero, c), inv_newton(a)));
        } else {
            const __m128 b = soma3(mul(d2, d1));
            const __m128 den = sub(mul(e, a), mul(b, b));
            if (_mm_movemask_ps(_mm_cmplt_ps(minusculo(), soma3(mul(den, den)))) == 0xf)
                s = preso(mul(inv_newton(den), sub(mul(b, f), mul(c, e))));
            t = mul(add(mul(b, s), f), inv_newton(e));
            if (_mm_movemask_ps(_mm_cmplt_ps(t, kZero)) == 0xf) {
                s = preso(mul(inv_newton(a), sub(kZero, c)));
                t = kZero;
            } else if (_mm_movemask_ps(_mm_cmplt_ps(um, t)) == 0xf) {
                s = preso(mul(inv_newton(a), sub(b, c)));
                t = um;
            }
        }
    }
    const EsferaTmp sa(A, add(mul(s, d1), p1));
    const EsferaTmp sb(B, add(mul(t, d2), p2));
    return closest_esfera_esfera(pa, pb, sa.b, sb.b);
}

// ---------------------------------------------------------------- velocity solvers (t6, t5)

namespace {
__m128 lin_xyz(__m128 v, const void* m, std::size_t c0) {
    return add(add(mul(sy(v), lv(m, c0 + 0x10)), mul(sx(v), lv(m, c0))), mul(sz(v), lv(m, c0 + 0x20)));
}
u8* corpo(const void* data, std::size_t campo, const void* step, std::size_t qual, std::size_t stride) {
    return le<u8*>(data, campo) + static_cast<std::ptrdiff_t>(le<i32>(step, qual)) * static_cast<std::ptrdiff_t>(stride);
}
}  // namespace

void joint_t6_resolve_velocidade(void* j, const void* data, const void* step) {
    const u8* vA = corpo(data, 0x48, step, 0xb8, 0x20);
    const u8* vB = corpo(data, 0x48, step, 0xbc, 0x20);
    const u8* iA = corpo(data, 0x50, step, 0xb8, 0x40);
    const u8* iB = corpo(data, 0x50, step, 0xbc, 0x40);
    const __m128 a1 = lv(j, 0xb0), a0 = lv(j, 0xa0), a2 = lv(j, 0xc0);
    const __m128 b0 = lv(j, 0xe0), b1 = lv(j, 0xf0), b2 = lv(j, 0x100);
    __m128 lA = lv(vA), wA = lv(vA, 0x10), lB = lv(vB), wB = lv(vB, 0x10);
    const __m128 iA0 = lv(iA), iA1 = lv(iA, 0x10), iA2 = lv(iA, 0x20);
    const __m128 iB0 = lv(iB), iB1 = lv(iB, 0x10), iB2 = lv(iB, 0x20);

    const __m128 jb = add(add(add(mul(sy(wB), b1), mul(sx(wB), b0)), mul(sz(wB), b2)), lB);
    const __m128 ja = add(add(mul(sy(wA), a1), mul(sx(wA), a0)), mul(sz(wA), a2));
    const __m128 menos = sub(kZero, sub(sub(jb, lA), ja));
    const __m128 imp = lin_xyz(menos, j, 0x50);
    lA = sub(lA, mul(lf(step, 0x80), imp));
    const __m128 pa0 = soma3(mul(a0, imp)), pa1 = soma3(mul(a1, imp)), pa2 = soma3(mul(a2, imp));
    const __m128 pA = _mm_shuffle_ps(_mm_shuffle_ps(pa0, pa1, 0x00), pa2, 0x08);
    wA = sub(wA, add(add(mul(sy(pA), iA1), mul(sx(pA), iA0)), mul(sz(pA), iA2)));
    lB = add(lB, mul(lf(step, 0x84), imp));
    const __m128 pb0 = soma3(mul(b0, imp)), pb1 = soma3(mul(b1, imp)), pb2 = soma3(mul(b2, imp));
    const __m128 pB = _mm_shuffle_ps(_mm_shuffle_ps(pb0, pb1, 0x00), pb2, 0x08);
    const __m128 acum = add(imp, lv(j, 0x90));
    const __m128 dB = add(add(mul(sy(pB), iB1), mul(sx(pB), iB0)), mul(sz(pB), iB2));
    gv(j, 0x90, acum);
    wB = add(wB, dB);

    if (le<float>(j, 0x170) > 0.0f) {
        const __m128 velho = lv(j, 0x160);
        const __m128 lim = mul(lf(j, 0x170), lv(data));
        const __m128 m = sub(kZero, sub(wB, wA));
        __m128 novo = add(lin_xyz(m, j, 0x120), velho);
        const __m128 l2 = soma3(mul(novo, novo));
        if (_mm_movemask_ps(_mm_cmplt_ps(mul(lim, lim), l2)) == 0xf &&
            _mm_movemask_ps(_mm_cmplt_ps(minusculo(), l2)) == 0xf)
            novo = mul(normaliza(novo, l2), lim);
        const __m128 d = sub(novo, velho);
        gv(j, 0x160, novo);
        const __m128 dy = sy(d), dx = sx(d), dz = sz(d);
        const __m128 dA = add(add(mul(iA0, dx), mul(iA1, dy)), mul(iA2, dz));
        const __m128 dBm = add(add(mul(iB0, dx), mul(iB1, dy)), mul(iB2, dz));
        wA = sub(wA, dA);
        wB = add(wB, dBm);
    }
    gv(corpo(data, 0x48, step, 0xb8, 0x20), 0, lA);
    gv(corpo(data, 0x48, step, 0xb8, 0x20), 0x10, wA);
    gv(corpo(data, 0x48, step, 0xbc, 0x20), 0, lB);
    gv(corpo(data, 0x48, step, 0xbc, 0x20), 0x10, wB);
}

void joint_t5_resolve_velocidade(void* j, const void* data, const void* step) {
    const u8* vA = corpo(data, 0x48, step, 0xb8, 0x20);
    const u8* vB = corpo(data, 0x48, step, 0xbc, 0x20);
    const u8* iA = corpo(data, 0x50, step, 0xb8, 0x40);
    const u8* iB = corpo(data, 0x50, step, 0xbc, 0x40);
    const __m128 mB = lf(step, 0x84), mA = lf(step, 0x80);
    __m128 lA = lv(vA), wA = lv(vA, 0x10), lB = lv(vB), wB = lv(vB, 0x10);
    const __m128 iA0 = lv(iA), iA1 = lv(iA, 0x10), iA2 = lv(iA, 0x20);
    const __m128 iB0 = lv(iB), iB1 = lv(iB, 0x10), iB2 = lv(iB, 0x20);

    if (le<u32>(j, 0x2cc) != 0 && le<float>(j, 0x288) > 0.0f) {
        const __m128 velho = lv(j, 0x80);
        const __m128 lim = mul(lf(j, 0x288), lv(data));
        const __m128 m = sub(kZero, sub(sub(wB, wA), lv(j, 0x2b0)));
        __m128 novo = add(lin_xyz(m, j, 0x240), velho);
        const __m128 lim2 = mul(lim, lim);
        const __m128 l2 = soma3(mul(novo, novo));
        if (_mm_movemask_ps(_mm_cmplt_ps(soma3(lim2), l2)) == 0xf) novo = mul(normaliza(novo, l2), lim);
        const __m128 d = sub(novo, velho);
        gv(j, 0x80, novo);
        const __m128 dy = sy(d), dx = sx(d), dz = sz(d);
        const __m128 dA = add(add(mul(iA0, dx), mul(iA1, dy)), mul(iA2, dz));
        const __m128 dBm = add(add(mul(iB0, dx), mul(iB1, dy)), mul(iB2, dz));
        wA = sub(wA, dA);
        wB = add(wB, dBm);
    }

    const u32 tipo = le<u32>(j, 0x2d0);
    const __m128 sinal = bits(0x80000000u);
    if (tipo > 1) {
        __m128 l = soma3(mul(sub(wB, wA), lv(j, 0x1a0)));
        l = mul(l, _mm_xor_ps(lf(j, 0x280), sinal));
        if (tipo == 4) {
            gr<float>(j, 0x90, _mm_cvtss_f32(_mm_add_ss(l, _mm_load_ss(reinterpret_cast<const float*>(mut(j, 0x90))))));
        } else if (tipo == 2 || tipo == 3) {
            const __m128 velho = lf(j, 0x90);
            __m128 t = add(velho, l);
            t = tipo == 2 ? _mm_max_ps(t, kZero) : _mm_min_ps(t, kZero);
            gr<float>(j, 0x90, _mm_cvtss_f32(t));
            l = sub(t, velho);
        }
        wA = sub(wA, mul(lv(j, 0x1b0), l));
        wB = add(wB, mul(lv(j, 0x1c0), l));
    }
    if (le<u32>(j, 0x2d4) == 3) {
        const __m128 velho = lf(j, 0x94);
        __m128 t = soma3(mul(sub(wB, wA), lv(j, 0x1d0)));
        t = mul(t, _mm_xor_ps(lf(j, 0x284), sinal));
        t = _mm_min_ps(add(t, velho), kZero);
        gr<float>(j, 0x94, _mm_cvtss_f32(t));
        const __m128 d = sub(t, velho);
        wA = sub(wA, mul(lv(j, 0x1e0), d));
        wB = add(wB, mul(lv(j, 0x1f0), d));
    }

    __m128 jb = add(mul(sy(wB), lv(j, 0xf0)), mul(sx(wB), lv(j, 0xe0)));
    jb = add(add(jb, mul(sz(wB), lv(j, 0x100))), sub(lB, lA));
    const __m128 ja = add(add(mul(sy(wA), lv(j, 0xb0)), mul(sx(wA), lv(j, 0xa0))), mul(sz(wA), lv(j, 0xc0)));
    const __m128 m = sub(kZero, sub(jb, ja));
    const __m128 imp = lin_xyz(m, j, 0x200);
    gv(j, 0x70, add(lv(j, 0x70), imp));
    const __m128 ix = sx(imp), iy = sy(imp), iz = sz(imp);
    const __m128 angA = add(add(mul(lv(j, 0x130), iy), mul(ix, lv(j, 0x120))), mul(lv(j, 0x140), iz));
    const __m128 angB = add(mul(lv(j, 0x180), iz), add(mul(lv(j, 0x170), iy), mul(ix, lv(j, 0x160))));
    lA = sub(lA, mul(imp, mA));
    wA = sub(wA, angA);
    wB = add(angB, wB);
    lB = add(mul(imp, mB), lB);
    gv(corpo(data, 0x48, step, 0xb8, 0x20), 0, lA);
    gv(corpo(data, 0x48, step, 0xb8, 0x20), 0x10, wA);
    gv(corpo(data, 0x48, step, 0xbc, 0x20), 0, lB);
    gv(corpo(data, 0x48, step, 0xbc, 0x20), 0x10, wB);
}

}  // namespace d3priv::domino_c

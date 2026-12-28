// Pure functions of the Domino physics (0xe40000-0xe80000), batches 1 and 2. See include/d3priv/domino.hpp.
// The order of the SSE operands and the read/write order follow the assembly (NaN and aliasing).
#include "d3priv/domino.hpp"

#include <cstddef>
#include <cstring>
#include <immintrin.h>  // SSE/AVX intrinsics (MSVC does not bring them in transitively like GCC)

namespace d3priv::domino {
namespace {

// exe vtables (image addresses; the functions only store them).
constexpr u64 kVtShape = 0x141204738ull;
constexpr u64 kVtPolytope = 0x1412071b8ull;
constexpr u64 kVtHeightField = 0x141207508ull;

u8* mut(const void* p, std::size_t o) { return static_cast<u8*>(const_cast<void*>(p)) + o; }
template <class T>
T le(const void* p, std::size_t o) { T v; std::memcpy(&v, mut(p, o), sizeof v); return v; }
template <class T>
void gr(void* p, std::size_t o, T v) { std::memcpy(mut(p, o), &v, sizeof v); }

__m128 lv(const void* p, std::size_t o) { return _mm_loadu_ps(reinterpret_cast<const float*>(mut(p, o))); }
void gv(void* p, std::size_t o, __m128 v) { _mm_storeu_ps(reinterpret_cast<float*>(mut(p, o)), v); }
void copia16(void* d, std::size_t od, const void* s, std::size_t os) { gv(d, od, lv(s, os)); }
void copia32(void* d, std::size_t od, const void* s, std::size_t os) { gr<u32>(d, od, le<u32>(s, os)); }

__m128 sx(__m128 v) { return _mm_shuffle_ps(v, v, 0x00); }
__m128 sy(__m128 v) { return _mm_shuffle_ps(v, v, 0x55); }
__m128 sz(__m128 v) { return _mm_shuffle_ps(v, v, 0xaa); }
// (y + x) + z in all lanes
__m128 soma3(__m128 v) { return _mm_add_ps(_mm_add_ps(sy(v), sx(v)), sz(v)); }

struct Xf { __m128 c0, c1, c2, p; };
Xf le_xf(const void* x) { return {lv(x, 0), lv(x, 0x10), lv(x, 0x20), lv(x, 0x30)}; }
// ((y*c1 + x*c0) + z*c2) + p   (Capsule/Sphere/Triangle simple AABB)
__m128 aplica_yx(__m128 v, const Xf& t) {
    __m128 r = _mm_add_ps(_mm_mul_ps(sy(v), t.c1), _mm_mul_ps(sx(v), t.c0));
    r = _mm_add_ps(r, _mm_mul_ps(sz(v), t.c2));
    return _mm_add_ps(r, t.p);
}
// ((x*c0 + y*c1) + z*c2) + p   (swept ones)
__m128 aplica_xy(__m128 v, const Xf& t) {
    __m128 r = _mm_add_ps(_mm_mul_ps(sx(v), t.c0), _mm_mul_ps(sy(v), t.c1));
    r = _mm_add_ps(r, _mm_mul_ps(sz(v), t.c2));
    return _mm_add_ps(r, t.p);
}

}  // namespace

// ---------------------------------------------------------------- batch 1

void dmBody_SetAwake(void* b, u8 acordado) {
    const u8 f = le<u8>(b, 8);
    if (acordado == (f & 1)) return;
    const __m128 z = _mm_setzero_ps();
    gv(b, 0x30, z);
    gr<u8>(b, 8, static_cast<u8>((f & 0xfe) | acordado));
    gv(b, 0x40, z);
    gv(b, 0x130, z);
    gv(b, 0x140, z);
    if (!acordado) gr<u32>(b, 0x178, 0);
}

void obj_ctor_vt_shape(void* o) { gr<u64>(o, 0, kVtShape); }
bool u16_igual(u16 a, u16 b) { return a == b; }
bool u16_diferente(u16 a, u16 b) { return a != b; }

void* dmShape_vec_zero(const void*, void* out) {
    gv(out, 0, _mm_setzero_ps());
    return out;
}

void dmShape_massa_zero(const void*, void* out) {
    const __m128 z = _mm_setzero_ps();
    gr<u32>(out, 0x50, 0);
    gv(out, 0x40, z);
    for (std::size_t o = 0; o < 0x40; o += 0x10) gv(out, o, z);
}

void* dmShape_par_zero(const void*, void* a, void* b) {
    gv(b, 0, _mm_setzero_ps());
    gv(a, 0, _mm_setzero_ps());
    return a;
}

void* dmTriangle_ComputeAABB(const void* tri, void* out, const void* xf) {
    const Xf t = le_xf(xf);
    const __m128 p0 = aplica_yx(lv(tri, 0x10), t);
    const __m128 p1 = aplica_yx(lv(tri, 0x20), t);
    const __m128 p2 = aplica_yx(lv(tri, 0x30), t);
    const __m128 mx = _mm_max_ps(_mm_max_ps(p0, p1), p2);
    const __m128 mn = _mm_min_ps(_mm_min_ps(p0, p1), p2);
    gv(out, 0x10, mx);
    gv(out, 0, mn);
    return out;
}

void* dmTriangle_ComputeSweptAABB(const void* tri, void* out, const void* xa, const void* xb) {
    const Xf a = le_xf(xa), b = le_xf(xb);
    const __m128 v1 = lv(tri, 0x10), v2 = lv(tri, 0x20), v3 = lv(tri, 0x30);
    const __m128 a1 = aplica_xy(v1, a), a2 = aplica_xy(v2, a), a3 = aplica_xy(v3, a);
    const __m128 b1 = aplica_xy(v1, b), b2 = aplica_xy(v2, b), b3 = aplica_xy(v3, b);
    __m128 mn = _mm_min_ps(a1, a2), mx = _mm_max_ps(a1, a2);
    __m128 mnb = _mm_min_ps(b1, b2), mxb = _mm_max_ps(b1, b2);
    mn = _mm_min_ps(mn, a3);
    mnb = _mm_min_ps(mnb, b3);
    mxb = _mm_max_ps(mxb, b3);
    mx = _mm_max_ps(mx, a3);
    mn = _mm_min_ps(mn, mnb);
    mx = _mm_max_ps(mx, mxb);
    gv(out, 0, mn);
    gv(out, 0x10, mx);
    return out;
}

bool filtro_bits(const void* f, const void* mask) {
    const u16 m = le<u16>(mask, 0);
    if (!(le<u16>(f, 0) & m)) return false;
    return (le<u16>(f, 2) & m) == 0;
}

void* dmShape_centro(const void* s, void* out) {
    copia16(out, 0, s, 0x10);
    return out;
}

bool dmContactFilter_ShouldCollide(const void* a, const void* b) {
    const i32 g = le<i32>(a, 4);
    if (g == le<i32>(b, 4) && g != 0) return g > 0;
    return (le<u16>(a, 2) & le<u16>(b, 0)) && (le<u16>(b, 2) & le<u16>(a, 0));
}

void dmHullFace_ctor(void* face) {
    gr<u32>(face, 0x64, 0xffffffffu);
    for (std::size_t o = 0; o < 0x20; o += 8) gr<u64>(face, o, 0);
    gr<u32>(face, 0x68, 0);
}

void* zera32(void* o) {
    for (std::size_t k = 0; k < 0x20; k += 8) gr<u64>(o, k, 0);
    return o;
}

void obj_init_51d20(void* o, const void* v) {
    copia16(o, 0x10, v, 0);
    gr<u64>(o, 0x108, 0);
    gr<u32>(o, 0x100, 0);
    gr<u32>(o, 0, 0xffffffffu);
    gr<u8>(o, 0x110, 1);
}

bool contem_ptr3(const void* t, const void* p) {
    const u64 v = reinterpret_cast<u64>(p);
    return v == le<u64>(t, 0) || v == le<u64>(t, 8) || v == le<u64>(t, 0x10);
}

void set_f32(void* o, float v) { gr(o, 0, v); }
float get_f32(const void* o) { return le<float>(o, 0); }
u32 get_u32(const void* o) { return le<u32>(o, 0); }
void set_u32(void* o, u32 v) { gr(o, 0, v); }

u32 dmDynamicTree_GetHeight(const void* tree) {
    const i32 raiz = le<i32>(tree, 0x14);
    if (raiz == -1) return 0;
    const u8* nos = le<const u8*>(tree, 0);
    return le<u32>(nos + static_cast<std::int64_t>(raiz) * 0x40, 0x34);
}

void dmCapsule_set(void* cap, const void* c1, const void* c2, float r) {
    copia16(cap, 0x10, c1, 0);
    copia16(cap, 0x20, c2, 0);
    gr(cap, 0xc, r);
}

void dmSphere_set(void* s, const void* c, float r) {
    copia16(s, 0x10, c, 0);
    gr(s, 0xc, r);
}

void* dmCapsule_ComputeAABB(const void* cap, void* out, const void* xf) {
    const Xf t = le_xf(xf);
    const __m128 p1 = aplica_yx(lv(cap, 0x10), t);
    const __m128 p2 = aplica_yx(lv(cap, 0x20), t);
    const __m128 r = sx(_mm_load_ss(reinterpret_cast<const float*>(mut(cap, 0xc))));
    const __m128 mx = _mm_add_ps(_mm_max_ps(p1, p2), r);
    const __m128 mn = _mm_sub_ps(_mm_min_ps(p1, p2), r);
    gv(out, 0x10, mx);
    gv(out, 0, mn);
    return out;
}

void* dmSphere_ComputeAABB(const void* s, void* out, const void* xf) {
    const __m128 r = sx(_mm_load_ss(reinterpret_cast<const float*>(mut(s, 0xc))));
    const __m128 p = aplica_yx(lv(s, 0x10), le_xf(xf));
    gv(out, 0x10, _mm_add_ps(p, r));
    gv(out, 0, _mm_sub_ps(p, r));
    return out;
}

void* dmCapsule_ComputeSweptAABB(const void* cap, void* out, const void* xa, const void* xb) {
    const __m128 r = sx(_mm_load_ss(reinterpret_cast<const float*>(mut(cap, 0xc))));
    const Xf a = le_xf(xa), b = le_xf(xb);
    const __m128 v1 = lv(cap, 0x10), v2 = lv(cap, 0x20);
    const __m128 a1 = aplica_xy(v1, a), a2 = aplica_xy(v2, a);
    const __m128 b1 = aplica_xy(v1, b), b2 = aplica_xy(v2, b);
    __m128 mxa = _mm_max_ps(a1, a2);
    const __m128 mxb = _mm_max_ps(b1, b2);
    __m128 mna = _mm_min_ps(a1, a2);
    mxa = _mm_max_ps(mxa, mxb);
    const __m128 mnb = _mm_min_ps(b1, b2);
    mxa = _mm_add_ps(mxa, r);
    mna = _mm_min_ps(mna, mnb);
    gv(out, 0x10, mxa);
    gv(out, 0, _mm_sub_ps(mna, r));
    return out;
}

void* dmSphere_ComputeSweptAABB(const void* s, void* out, const void* xa, const void* xb) {
    const __m128 r = sx(_mm_load_ss(reinterpret_cast<const float*>(mut(s, 0xc))));
    const __m128 c = lv(s, 0x10);
    const __m128 pa = aplica_yx(c, le_xf(xa));
    const Xf b = le_xf(xb);
    __m128 pb = _mm_add_ps(_mm_mul_ps(sy(c), b.c1), _mm_mul_ps(sx(c), b.c0));
    pb = _mm_add_ps(_mm_add_ps(pb, _mm_mul_ps(sz(c), b.c2)), b.p);
    const __m128 mn = _mm_sub_ps(_mm_min_ps(pa, pb), r);
    const __m128 mx = _mm_add_ps(_mm_max_ps(pa, pb), r);
    gv(out, 0, mn);
    gv(out, 0x10, mx);
    return out;
}

bool dmSphere_SobrepoeEsfera(const void* a, const void* b) {
    __m128 d = _mm_sub_ps(lv(a, 0x10), lv(b, 0x10));
    __m128 r = _mm_add_ss(_mm_load_ss(reinterpret_cast<const float*>(mut(b, 0xc))),
                          _mm_load_ss(reinterpret_cast<const float*>(mut(a, 0xc))));
    d = _mm_mul_ps(d, d);
    r = _mm_mul_ss(r, r);
    return _mm_comigt_ss(r, soma3(d)) != 0;
}

void obj_zera_5e470(void* o) {
    gv(o, 0x10, _mm_setzero_ps());
    gv(o, 0x20, _mm_setzero_ps());
    gr<u64>(o, 0x38, 0);
    gr<u64>(o, 0x30, 0);
}

void* polytope_splat_50(const void* p, void* out) {
    gv(out, 0, sx(_mm_load_ss(reinterpret_cast<const float*>(mut(p, 0x50)))));
    return out;
}

void* polytope_splat_4c(const void* p, void* out) {
    gv(out, 0, sx(_mm_load_ss(reinterpret_cast<const float*>(mut(p, 0x4c)))));
    return out;
}

void dmMesh_dtor_base(void* mesh) { gr<u64>(mesh, 0, kVtShape); }

void joint_cache_init_69480(void* c, const void* def) {
    copia16(c, 0x10, def, 0x30);
    copia16(c, 0x20, def, 0x40);
    gv(c, 0xb0, sx(_mm_load_ss(reinterpret_cast<const float*>(mut(def, 0x50)))));
    gv(c, 0xa0, _mm_setzero_ps());
}

void flag_ou_menos1_785d0(void* o, i32 a, i32 b) {
    if (a == 3 && b == a) gr<u8>(o, 0xa, 0);
    else gr<u32>(o, 8, 0xffffffffu);
}

void obj_ctor_78c60(void* o) {
    gr<u64>(o, 0xa0, kVtShape);
    gr<u64>(o, 0, kVtShape);
}

// ---------------------------------------------------------------- batch 2

bool dmBody_ShouldCollide(const void* w, const void* a, const void* b) {
    if ((le<u8>(a, 4) & 7) != 0 && (le<u8>(b, 4) & 7) != 0) return false;
    i32 aresta = le<i32>(a, 0x15c);
    if (aresta == -1) return true;
    const u8* juntas = le<const u8*>(w, 0x310);
    const u32 id_b = le<u32>(b, 0);
    do {
        const int lado = aresta & 1;
        const u8* j = juntas + static_cast<std::int64_t>(aresta >> 1) * 0xd0;
        const i32 prox = le<i32>(j, lado * 12 + 0xa4);
        const int outro = (lado - 1) & 1;
        if (le<u32>(j, outro * 12 + 0xa0) == id_b && le<u8>(j, 0xc2) == 0) return false;
        aresta = prox;
    } while (aresta != -1);
    return true;
}

void dmBody_estatisticas(void* w, void* out) {
    copia32(w, 0x158, w, 0x50);
    gr<u32>(w, 0x15c, dmDynamicTree_GetHeight(mut(w, 8)));
    const float razao = dmDynamicTree_GetAreaRatio(mut(w, 8));
    const i32 n = le<i32>(w, 0x260);
    const u8* corpo = le<const u8*>(w, 0x250);
    gr(w, 0x160, razao);
    gr<u64>(w, 0x148, 0);
    gr<u64>(w, 0x150, 0);
    auto inc = [w](std::size_t o) { gr<u32>(w, o, le<u32>(w, o) + 1); };
    for (i32 i = 0; i < n; i++, corpo += 0x1a0) {
        if (le<u32>(corpo, 0) != static_cast<u32>(i)) continue;  // free slot: id != index
        const i32 tipo = static_cast<i32>(le<u32>(corpo, 4) << 29) >> 29;
        if (tipo == 0) {
            inc(0x148);
            if (!(le<u8>(corpo, 8) & 1)) inc(0x154);
        } else if (tipo == 1) {
            inc(0x14c);
        } else if (tipo == 2) {
            inc(0x150);
        }
    }
    for (std::size_t o = 0; o < 0x50; o += 0x10) copia16(out, o, w, 0x110 + o);
    copia32(out, 0x50, w, 0x160);
}

void dmWorld_limpa_indices_ilha(void* w) {
    auto limpa = [w](std::size_t n_off, std::size_t p_off, std::size_t passo, std::size_t campo) {
        for (i32 i = 0; i < le<i32>(w, n_off); i++)
            gr<u32>(le<u8*>(w, p_off), static_cast<std::size_t>(i) * passo + campo, 0);
    };
    limpa(0x260, 0x250, 0x1a0, 0x184);
    limpa(0x2c0, 0x2b0, 0x58, 0x4c);
    limpa(0x320, 0x310, 0xd0, 0x90);
}

namespace {

struct Pool { std::size_t passo, base, campo; };  // stride 0 = type without anchor

__m128 distancia_ancora(const void* j, const void* w, std::size_t corpo_off, const Pool (&t)[7]) {
    const std::int64_t corpo = le<i32>(j, corpo_off);
    const u32 tipo = le<u32>(j, 0x94) - 1;
    const u8* corpos = le<const u8*>(w, 0x250);
    if (tipo > 6 || t[tipo].passo == 0) return _mm_setzero_ps();
    const std::int64_t idx = le<i32>(j, 0x98);
    const u8* pool = le<const u8*>(w, t[tipo].base);
    __m128 d = lv(pool + idx * static_cast<std::int64_t>(t[tipo].passo), t[tipo].campo);
    d = _mm_sub_ps(d, lv(corpos + corpo * 0x1a0, 0x70));
    d = _mm_mul_ps(d, d);
    return _mm_sqrt_ps(soma3(d));
}

}  // namespace

__m128 dmJoint_distancia_ancora_A(const void* j, const void* w) {
    static constexpr Pool t[7] = {{0xd0, 0x330, 0x10},  {0, 0, 0},           {0x1c0, 0x370, 0x20},
                                  {0x2c0, 0x390, 0x20}, {0x2e0, 0x3b0, 0x20}, {0x180, 0x3d0, 0x10},
                                  {0x1e0, 0x3f0, 0x20}};
    return distancia_ancora(j, w, 0xa0, t);
}

__m128 dmJoint_distancia_ancora_B(const void* j, const void* w) {
    static constexpr Pool t[7] = {{0xd0, 0x330, 0x20},  {0x120, 0x350, 0x10}, {0x1c0, 0x370, 0x40},
                                  {0x2c0, 0x390, 0x40}, {0x2e0, 0x3b0, 0x40}, {0x180, 0x3d0, 0x20},
                                  {0x1e0, 0x3f0, 0x40}};
    return distancia_ancora(j, w, 0xac, t);
}

void* dmHullBuilder_ctor(void* h) {
    gr<u64>(h, 0, 0);
    gr<u32>(h, 8, 0);
    gr<u64>(h, 0x10, 0);
    gr<u32>(h, 0x18, 0);
    gr<u32>(h, 0x420, 0);
    gr<u32>(h, 0xc28, 0);
    gr<u64>(h, 0xc30, 0);
    gr<u64>(h, 0xc38, 0);
    gr<u64>(h, 0xc40, 0);
    gv(h, 0xc50, _mm_setzero_ps());
    return h;
}

float dmDynamicTree_GetAreaRatio(const void* tree) {
    const i32 raiz = le<i32>(tree, 0x14);
    if (raiz == -1) return 0.0f;
    const u8* nos = le<const u8*>(tree, 0);
    const std::int64_t cap = le<i32>(tree, 8);
    // 2 * (x*(z+y) + z*y), only lane 0 is used
    auto area = [](const u8* no) {
        const __m128 d = _mm_sub_ps(lv(no, 0x10), lv(no, 0));
        __m128 z = sz(d);
        const __m128 y = sy(d);
        const __m128 zy = _mm_add_ps(z, y);
        z = _mm_mul_ps(z, y);
        const __m128 r = _mm_add_ps(_mm_mul_ps(sx(d), zy), z);
        return _mm_add_ps(r, r);
    };
    const __m128 total = area(nos + static_cast<std::int64_t>(raiz) * 0x40);
    __m128 soma = _mm_setzero_ps();
    for (std::int64_t i = 0; i < cap; i++) {
        const u8* no = nos + i * 0x40;
        if (le<i32>(no, 0x34) >= 0) soma = _mm_add_ss(soma, area(no));
    }
    return _mm_cvtss_f32(_mm_div_ss(soma, total));
}

void dmBroadPhase_UnBufferMove(void* bp, i32 id) {
    for (i32 i = 0; i < le<i32>(bp, 0x34); i++) {
        u8* buf = le<u8*>(bp, 0x28);
        if (le<i32>(buf, static_cast<std::size_t>(i) * 4) == id)
            gr<i32>(buf, static_cast<std::size_t>(i) * 4, -1);
    }
}

void* dmPolytope_ctor(void* p) {
    gr<u64>(p, 0, kVtPolytope);
    gr<u64>(p, 8, 3);
    gr<u64>(p, 0x44, 0);
    gr<u64>(p, 0x38, 0);
    gr<u32>(p, 0x40, 0);
    gr<u64>(p, 0x20, 0);
    gr<u64>(p, 0x30, 0);
    gr<u64>(p, 0x28, 0);
    gr<u32>(p, 0xc, 0x3d066219u);
    gr<u64>(p, 0x58, 0);
    gr<u8>(p, 0x60, 0);
    return p;
}

bool normal_valida_60dd0(const void* dados, const void* n) {
    const __m128 v = lv(n, 0), nf = lv(dados, 0x30);
    const __m128 lim = _mm_castsi128_ps(_mm_set1_epi32(0x3f7f064f));  // cos 5 degrees (.rdata 12073c0)
    if (_mm_movemask_ps(_mm_cmplt_ps(lim, soma3(_mm_mul_ps(v, nf)))) == 0xf) return true;

    const __m128 c = lv(dados, 0x70);
    const __m128 p0 = lv(dados, 0), p1 = lv(dados, 0x10), p2 = lv(dados, 0x20);
    const __m128 v_yzx = _mm_shuffle_ps(v, v, 0xc9), v_zxy = _mm_shuffle_ps(v, v, 0xd2);
    auto lado = [&](__m128 p) {  // dot(cross(p - c, v), normal)
        const __m128 a = _mm_sub_ps(p, c);
        const __m128 e = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xd2), v_yzx);
        __m128 d = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), v_zxy);
        d = _mm_mul_ps(_mm_sub_ps(d, e), nf);
        return soma3(d);
    };
    const __m128 d0 = lado(p0), d1 = lado(p1), d2 = lado(p2);
    const __m128 z = _mm_setzero_ps();
    auto aresta = [&](std::size_t off, __m128 de, __m128 ate) {
        const __m128 e = lv(dados, off);
        const __m128 dir = _mm_sub_ps(ate, de);
        __m128 r = _mm_mul_ps(_mm_shuffle_ps(e, e, 0xd2), v_yzx);
        r = _mm_sub_ps(r, _mm_mul_ps(_mm_shuffle_ps(e, e, 0xc9), v_zxy));
        return _mm_mul_ps(r, dir);
    };
    __m128 r;
    if (_mm_movemask_ps(_mm_cmple_ps(z, d0)) == 0xf && _mm_movemask_ps(_mm_cmplt_ps(d1, z)) == 0xf)
        r = aresta(0x40, p0, p1);
    else if (_mm_movemask_ps(_mm_cmple_ps(z, d1)) == 0xf && _mm_movemask_ps(_mm_cmplt_ps(d2, z)) == 0xf)
        r = aresta(0x50, p1, p2);
    else
        r = aresta(0x60, p2, p0);
    return _mm_movemask_ps(_mm_cmple_ps(z, soma3(r))) == 0xf;
}

float dmPolytope_raio_externo(const void* p) {
    const std::int64_t n = le<i32>(p, 0x40);
    __m128 acc = _mm_setzero_ps();
    if (n > 0) {
        const u8* v = le<const u8*>(p, 0x20);
        for (std::int64_t i = 0; i < n; i++) {
            __m128 q = lv(v + i * 16, 0);
            q = _mm_mul_ps(q, q);
            acc = _mm_max_ss(acc, _mm_move_ss(_mm_setzero_ps(), soma3(q)));
        }
    }
    return _mm_cvtss_f32(_mm_sqrt_ss(acc));
}

float dmPolytope_raio_interno(const void* p) {
    const i32 n = le<i32>(p, 0x44);
    __m128 acc = _mm_set_ss(3.402823466e+38f);
    if (n > 0) {
        const u8* planos = le<const u8*>(p, 0x28);
        const __m128 c = lv(p, 0x10);
        for (i32 i = 0; i < n; i++) {
            const __m128 pl = lv(planos + static_cast<std::int64_t>(i) * 16, 0);
            const __m128 w = _mm_shuffle_ps(pl, pl, 0xff);
            const __m128 s = _mm_sub_ss(w, soma3(_mm_mul_ps(pl, c)));
            acc = _mm_min_ss(acc, _mm_move_ss(_mm_setzero_ps(), s));
        }
    }
    return _mm_cvtss_f32(acc);
}

i32 dmPolytope_AchaAresta(const void* p, i32 v1, i32 v2) {
    const i32 n = le<i32>(p, 0x48);
    if (n > 0) {
        const u8* e = le<const u8*>(p, 0x38);
        for (i32 i = 0; i < n; i++, e += 4) {
            if (e[1] != static_cast<u32>(v1)) continue;
            const std::int64_t off = static_cast<std::int8_t>(e[0]);
            if (e[off * 4 + 1] == static_cast<u32>(v2)) return i & 0xfffe;
        }
    }
    return -1;
}

i32 suporte_eixos_62ca0(const void* eixos, void* out, const void* dir) {
    const __m128 d = lv(dir, 0);
    const __m128 e0 = lv(eixos, 0), e1 = lv(eixos, 0x10), e2 = lv(eixos, 0x20);
    const __m128 d0 = soma3(_mm_mul_ps(d, e0));
    const __m128 d1 = soma3(_mm_mul_ps(d, e1));
    const __m128 d2 = soma3(_mm_mul_ps(d, e2));
    auto sel = [](__m128 m, __m128 sim, __m128 nao) {
        return _mm_or_ps(_mm_and_ps(m, sim), _mm_andnot_ps(m, nao));
    };
    const __m128 m1 = _mm_cmplt_ps(d0, d1);
    const __m128 eixo01 = sel(m1, e1, e0);
    const __m128 melhor = sel(m1, d1, d0);
    const __m128 i01 = _mm_and_ps(m1, _mm_castsi128_ps(_mm_setr_epi32(1, 0, 0, 0)));
    const __m128 m2 = _mm_cmplt_ps(melhor, d2);
    const __m128 r = sel(m2, e2, eixo01);
    const __m128 idx = sel(m2, _mm_castsi128_ps(_mm_setr_epi32(2, 0, 0, 0)), i01);
    gv(out, 0, r);
    return _mm_cvtsi128_si32(_mm_castps_si128(idx));
}

void* dmHeightField_ctor(void* h) {
    gr<u64>(h, 0, kVtHeightField);
    gr<u64>(h, 8, 4);
    gr<u64>(h, 0x10, 1);
    gr<u64>(h, 0x1c, 0);
    gr<u32>(h, 0x18, 0);
    gr<u64>(h, 0x30, 0);
    gr<u64>(h, 0x24, 0);
    return h;
}

void dmHeightField_SetDados(void* h, const void* def) {
    copia32(h, 0x20, def, 8);
    const u32 w = le<u32>(def, 0);
    gr<u32>(h, 0x18, w);
    const u32 alt = le<u32>(def, 4);
    gr<u32>(h, 0x1c, alt);
    gr<u64>(h, 0x30, le<u64>(def, 0x10));
    copia32(h, 0x28, def, 0x1c);
    copia32(h, 0x24, def, 0x18);
    gr<u32>(h, 0x14, (w * 2u - 2u) * (alt - 1u));
}

void dmTreeMesh_Scale(void* mesh, const void* s) {
    gv(mesh, 0x50, _mm_mul_ps(lv(s, 0), lv(mesh, 0x50)));
    __m128 x = _mm_rcp_ps(lv(s, 0));
    __m128 t = _mm_mul_ps(x, x);
    x = _mm_add_ps(x, x);
    t = _mm_mul_ps(t, lv(s, 0));
    x = _mm_sub_ps(x, t);
    gv(mesh, 0x60, _mm_mul_ps(x, lv(mesh, 0x60)));
}

void joint_ctor_6a170(void* j, const void* def) {
    copia16(j, 0x20, def, 0x30);
    copia16(j, 0x10, def, 0x40);
    copia32(j, 0x118, def, 0x54);
    copia32(j, 0x11c, def, 0x58);
    copia32(j, 0x114, def, 0x50);
    gv(j, 0x30, _mm_setzero_ps());
    gr<u32>(j, 0x110, 0);
    gv(j, 0x100, _mm_setzero_ps());
}

void joint_ctor_6a7d0(void* j, const void* def) {
    for (std::size_t k = 0; k < 4; k++) copia16(j, 0x10 + k * 0x10, def, 0x30 + k * 0x10);
    gr<u32>(j, 0x1a4, le<u8>(def, 0x78) != 0);
    copia32(j, 0x1a8, def, 0x70);
    copia32(j, 0x1ac, def, 0x74);
    copia32(j, 0x160, def, 0x7c);
    gr<u32>(j, 0x164, 0);
    gr<u32>(j, 0x174, 0);
    copia32(j, 0x168, def, 0x80);
}

void joint_ctor_6d740(void* j, const void* def) {
    for (std::size_t k = 0; k < 4; k++) copia16(j, 0x10 + k * 0x10, def, 0x30 + k * 0x10);
    copia32(j, 0x29c, def, 0x7c);
    copia32(j, 0x2a0, def, 0x78);
    gr<u32>(j, 0x2ac, le<u8>(def, 0x80) != 0);
    gr<u64>(j, 0x2a4, 0);
    copia32(j, 0x2b0, def, 0x70);
    copia32(j, 0x2b4, def, 0x74);
    const __m128 z = _mm_setzero_ps();
    gv(j, 0x280, z);
    gv(j, 0x270, z);
    gr<u64>(j, 0x290, 0);
    gr<u32>(j, 0x260, 0);
    gv(j, 0xc0, z);
    gv(j, 0xd0, z);
    for (std::size_t o = 0x160; o <= 0x1d0; o += 0x10) gv(j, o, z);
}

void jointdef_init_t_73cd0(void* j, const void* def) {
    const __m128 z = _mm_setzero_ps();
    gv(j, 0x30, z);
    gv(j, 0x40, z);
    copia16(j, 0x10, def, 0x30);
    copia16(j, 0x20, def, 0x40);
    gv(j, 0x90, z);
    copia32(j, 0x170, def, 0x50);
    gv(j, 0x160, z);
}

void joint_ctor_75520(void* j, const void* def) {
    copia16(j, 0x10, def, 0x30);
    copia16(j, 0x20, def, 0x40);
    copia16(j, 0x30, def, 0x50);
    const __m128 quarto = lv(def, 0x60);
    gv(j, 0x40, quarto);
    gv(j, 0xb0, _mm_setzero_ps());
    gv(j, 0x100, _mm_setzero_ps());
    copia32(j, 0x1d0, def, 0x70);
    copia32(j, 0x1d4, def, 0x78);
    copia32(j, 0x1d8, def, 0x74);
    copia32(j, 0x1dc, def, 0x7c);
}

}  // namespace d3priv::domino

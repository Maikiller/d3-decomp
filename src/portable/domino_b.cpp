// Puras da física Domino (0xe40000-0xe80000), lotes 3 e 4. Ver include/d3priv/domino_b.hpp.
// A ordem dos operandos SSE e a ordem de leitura/escrita seguem o assembly (NaN e alias).
#include "d3priv/domino_b.hpp"

#include <cstddef>
#include <cstring>
#include <immintrin.h>

namespace d3priv::domino_b {
namespace {

u8* mut(const void* p, std::size_t o) { return static_cast<u8*>(const_cast<void*>(p)) + o; }
template <class T>
T le(const void* p, std::size_t o = 0) { T v; std::memcpy(&v, mut(p, o), sizeof v); return v; }
template <class T>
void gr(void* p, std::size_t o, T v) { std::memcpy(mut(p, o), &v, sizeof v); }
u8* ptr(const void* p, std::size_t o) { return le<u8*>(p, o); }

__m128 lv(const void* p, std::size_t o = 0) { return _mm_loadu_ps(reinterpret_cast<const float*>(mut(p, o))); }
void gv(void* p, std::size_t o, __m128 v) { _mm_storeu_ps(reinterpret_cast<float*>(mut(p, o)), v); }
__m128 ls(const void* p, std::size_t o) { return _mm_load_ss(reinterpret_cast<const float*>(mut(p, o))); }
void gs(void* p, std::size_t o, __m128 v) { _mm_store_ss(reinterpret_cast<float*>(mut(p, o)), v); }

__m128 add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
__m128 sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
__m128 mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
__m128 mn(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
__m128 mx(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
__m128 zero() { return _mm_setzero_ps(); }
__m128 sx(__m128 v) { return _mm_shuffle_ps(v, v, 0x00); }
__m128 sy(__m128 v) { return _mm_shuffle_ps(v, v, 0x55); }
__m128 sz(__m128 v) { return _mm_shuffle_ps(v, v, 0xaa); }
// (y + x) + z em todas as raias
__m128 soma3(__m128 v) { return add(add(sy(v), sx(v)), sz(v)); }
bool todas(__m128 m) { return _mm_movemask_ps(m) == 0xf; }
// 1/x por rcpps + um passo de Newton: (r + r) - (r*r)*x
__m128 rcp_nr(__m128 x) {
    const __m128 r = _mm_rcp_ps(x);
    return sub(add(r, r), mul(mul(r, r), x));
}
i32 maxi(i32 a, i32 b) { return b > a ? b : a; }  // cmovg

// ---------------------------------------------------------------- pools
void pool_compacta(void* p, std::size_t stride, std::size_t idoff) {
    const i32 marca = le<i32>(p, 0x18);
    i32 primeiro = le<i32>(p, 0x14);
    if (primeiro == marca) return;
    if (primeiro > marca) {
        gr<i32>(p, 0x18, primeiro);
        return;
    }
    if (primeiro == -1) return;
    const i32 cap = le<i32>(p, 0x10);
    const i32 lim = marca < cap ? marca : cap;
    auto id = [&](std::int64_t k) { return ptr(p, 0) + k * static_cast<std::int64_t>(stride) + idoff; };
    for (i32 i = 0; i < lim; i++) {
        if (le<i32>(id(i)) != i) {
            gr<i32>(p, 0x14, i);
            break;
        }
    }
    i32 ult = le<i32>(p, 0x14);
    for (std::int64_t k = static_cast<std::int64_t>(ult) + 1; k < lim; k++) {
        const i32 ki = static_cast<i32>(k);
        if (le<i32>(id(k)) != ki) {
            gr<i32>(id(ult), 0, ki);
            ult = ki;
        }
    }
    const i32 n = le<i32>(p, 0xc);
    const i32 ate = marca < n ? marca : n;
    i32 prox = lim;
    for (std::int64_t k = lim; k < ate; k++) {
        gr<i32>(id(ult), 0, prox);
        ult = prox;
        prox++;
    }
    const i32 total = le<i32>(p, 0xc);
    i32 fim = marca;
    for (i32 j = marca; j < total; j++) {
        if (le<i32>(id(j)) != j) {
            gr<i32>(id(ult), 0, j);
            fim = j;
            break;
        }
    }
    if (le<i32>(id(ult)) != fim) gr<i32>(id(ult), 0, -1);
    gr<i32>(p, 0x18, le<i32>(p, 0x14));
}

// ---------------------------------------------------------------- árvore
u8* no(const void* t, std::int64_t id) { return ptr(t, 0) + id * 0x40; }
void uniao(u8* dst, const u8* a, const u8* b) {
    gv(dst, 0, mn(lv(a), lv(b)));
    gv(dst, 0x10, mx(lv(a, 0x10), lv(b, 0x10)));
}
i32 alt(const u8* n) { return le<i32>(n, 0x34); }
void troca_filho(void* t, i32 pai, i32 antigo, i32 novo) {
    if (pai == -1) {
        gr<i32>(t, 0x14, novo);
        return;
    }
    u8* p = no(t, pai);
    gr<i32>(p, le<i32>(p, 0x2c) == antigo ? 0x2c : 0x30, novo);
}

}  // namespace

// ---------------------------------------------------------------- pools (14 irmãs)
void pool_compacta_1a0(void* p) { pool_compacta(p, 0x1a0, 0); }
void pool_compacta_58(void* p) { pool_compacta(p, 0x58, 0); }
void pool_compacta_48f60(void* p) { pool_compacta(p, 0x10, 0); }
void pool_compacta_d0(void* p) { pool_compacta(p, 0xd0, 0); }
void pool_compacta_49220(void* p) { pool_compacta(p, 0x80, 0x68); }
void pool_compacta_49390(void* p) { pool_compacta(p, 0xd0, 0x9c); }
void pool_compacta_49520(void* p) { pool_compacta(p, 0x40, 0); }
void pool_compacta_49670(void* p) { pool_compacta(p, 0x120, 0); }
void pool_compacta_497e0(void* p) { pool_compacta(p, 0x50, 0x20); }
void pool_compacta_1c0(void* p) { pool_compacta(p, 0x1c0, 0); }
void pool_compacta_2c0(void* p) { pool_compacta(p, 0x2c0, 0); }
void pool_compacta_2e0(void* p) { pool_compacta(p, 0x2e0, 0); }
void pool_compacta_49da0(void* p) { pool_compacta(p, 0x180, 0); }
void pool_compacta_1e0(void* p) { pool_compacta(p, 0x1e0, 0); }

// ---------------------------------------------------------------- corpos
void dmBody_propaga_massa(void* body, void* world, float a, float b, void* pai) {
    gr<u8>(body, 8, static_cast<u8>(le<u8>(body, 8) | 0x10));
    if ((le<u8>(body, 4) & 7) == 0) {
        float maior = 0.0f;
        i32 e = le<i32>(body, 0x15c);
        while (e != -1) {
            const i32 lado = e & 1;
            u8* j = ptr(world, 0x310) + static_cast<std::int64_t>(e >> 1) * 0xd0;
            e = le<i32>(j, 0xa4 + 12 * lado);
            const __m128 d = lado == 0 ? domino::dmJoint_distancia_ancora_A(j, world)
                                       : domino::dmJoint_distancia_ancora_B(j, world);
            maior = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(maior), d));
        }
        const __m128 b0 = lv(body, 0xb0);
        __m128 r = _mm_max_ss(ls(body, 0xc4), ls(body, 0xd8));
        r = _mm_max_ss(b0, r);
        r = _mm_mul_ss(r, ls(body, 0x164));
        const float raio = _mm_cvtss_f32(_mm_sqrt_ss(r));
        float f = a;
        if (_mm_comigt_ss(_mm_set_ss(maior), _mm_set_ss(raio)) && _mm_comigt_ss(_mm_set_ss(raio), zero())) {
            __m128 q = _mm_div_ss(_mm_set_ss(maior), _mm_set_ss(raio));
            q = _mm_mul_ss(q, q);
            f = _mm_cvtss_f32(_mm_mul_ss(q, _mm_set_ss(a)));
        }
        if (pai && _mm_comigt_ss(ls(pai, 0x160), zero())) {
            const __m128 lim = _mm_mul_ss(ls(pai, 0x160), _mm_set_ss(b));
            const __m128 m = ls(body, 0x160);
            const __m128 nm = _mm_min_ss(m, lim);
            const __m128 mf = _mm_mul_ss(nm, _mm_set_ss(f));
            const __m128 s = sx(_mm_div_ss(mf, m));
            const __m128 c0 = mul(lv(body, 0xc0), s);
            const __m128 nb0 = mul(b0, s);
            gv(body, 0xc0, c0);
            const __m128 d0 = mul(lv(body, 0xd0), s);
            gv(body, 0xb0, nb0);
            gv(body, 0xd0, d0);
            gv(body, 0xe0, mul(lv(body, 0xe0), s));
            const __m128 inv = sx(_mm_div_ss(ls(body, 0x160), mf));
            gv(body, 0xf0, mul(inv, lv(body, 0xf0)));
            gv(body, 0x100, mul(inv, lv(body, 0x100)));
            gv(body, 0x110, mul(inv, lv(body, 0x110)));
            gv(body, 0x120, mul(inv, lv(body, 0x120)));
            gs(body, 0x164, _mm_div_ss(_mm_set_ss(1.0f), nm));
            gs(body, 0x160, nm);
        } else {
            const __m128 s = sx(_mm_set_ss(f));
            const __m128 nb0 = mul(b0, s);
            const __m128 c0 = mul(s, lv(body, 0xc0));
            gv(body, 0xb0, nb0);
            gv(body, 0xc0, c0);
            const __m128 d0 = mul(s, lv(body, 0xd0));
            const __m128 e0 = mul(s, lv(body, 0xe0));
            gv(body, 0xd0, d0);
            gv(body, 0xe0, e0);
            const __m128 inv = sx(_mm_div_ss(_mm_set_ss(1.0f), _mm_set_ss(f)));
            gv(body, 0xf0, mul(inv, lv(body, 0xf0)));
            gv(body, 0x100, mul(lv(body, 0x100), inv));
            gv(body, 0x110, mul(lv(body, 0x110), inv));
            gv(body, 0x120, mul(lv(body, 0x120), inv));
        }
    }
    i32 e = le<i32>(body, 0x15c);
    while (e != -1) {
        const i32 lado = e & 1;
        u8* j = ptr(world, 0x310) + static_cast<std::int64_t>(e >> 1) * 0xd0;
        e = le<i32>(j, 0xa4 + 12 * lado);
        const i32 outro = le<i32>(j, 0xa0 + 12 * ((lado - 1) & 1));
        u8* c = ptr(world, 0x250) + static_cast<std::int64_t>(outro) * 0x1a0;
        if (c != pai && !(le<u8>(c, 8) & 0x10)) dmBody_propaga_massa(c, world, a, b, body);
    }
}

// ---------------------------------------------------------------- hull
// vértice: pos@0, prev@0x18, next@0x20, face@0x28; face: conflitos@8
void hull_conflito_insere(void* hull, void* v, void* f) {
    gr<void*>(v, 0x28, f);
    u8* h = ptr(f, 8);
    if (!h) {
        gr<u64>(v, 0x18, 0);
        gr<u8*>(v, 0x20, ptr(hull, 0xc38));
        u8* cab = ptr(hull, 0xc38);
        if (cab) gr<void*>(cab, 0x18, v);
        gr<void*>(hull, 0xc38, v);
        gr<void*>(f, 8, v);
        return;
    }
    gr<u8*>(v, 0x18, ptr(h, 0x18));
    u8* p = ptr(h, 0x18);
    if (!p) gr<void*>(hull, 0xc38, v);
    else gr<void*>(p, 0x20, v);
    gr<u8*>(v, 0x20, h);
    gr<void*>(h, 0x18, v);
    gr<void*>(f, 8, v);
}

void* hull_distancia_face(const void*, void* out, const void* c) {
    const u8* a = ptr(c, 0x20);
    const u8* f = ptr(c, 8);
    const u8* v = ptr(a, 8);
    gv(out, 0, sub(soma3(mul(lv(v, 0x30), lv(f, 0x20))), lv(f, 0x50)));
    return out;
}

void hull_conflito_remove(void* hull, void* v) {
    u8* f = ptr(v, 0x28);
    if (v == ptr(f, 8)) {
        u8* n = ptr(v, 0x20);
        if (n && ptr(n, 0x28) == f) gr<u8*>(f, 8, n);
        else gr<u64>(f, 8, 0);
    }
    u8* p = ptr(v, 0x18);
    if (p) gr<u8*>(p, 0x20, ptr(v, 0x20));
    u8* n = ptr(v, 0x20);
    if (n) gr<u8*>(n, 0x18, ptr(v, 0x18));
    if (v == ptr(hull, 0xc38)) gr<u8*>(hull, 0xc38, ptr(v, 0x20));
    gr<u64>(v, 0x18, 0);
    gr<u64>(v, 0x20, 0);
    gr<u64>(v, 0x28, 0);
}

// face: aresta@0, normal@0x20, offset@0x50, marca@0x68; aresta: face@8, next@0x18, twin@0x20
void hull_horizonte_DFS(void* hull, const void* olho, void* e, void* f) {
    gr<u32>(f, 0x68, 2);
    const i32 nf = le<i32>(hull, 0xc28);
    gr<void*>(hull, 0x828 + static_cast<std::int64_t>(nf) * 8, f);
    gr<u32>(hull, 0xc28, le<u32>(hull, 0xc28) + 1);
    u8* ini;
    u8* cur;
    if (!e) {
        ini = ptr(f, 0);
        cur = ini;
    } else {
        ini = static_cast<u8*>(e);
        cur = ptr(e, 0x18);
    }
    do {
        u8* tw = ptr(cur, 0x20);
        u8* g = ptr(tw, 8);
        if (le<u32>(g, 0x68) == 0) {
            const __m128 d = sub(soma3(mul(lv(g, 0x20), lv(olho))), lv(g, 0x50));
            if (todas(_mm_cmplt_ps(lv(hull, 0xc50), d))) {
                hull_horizonte_DFS(hull, olho, tw, g);
            } else {
                const i32 ne = le<i32>(hull, 0x420);
                gr<u8*>(hull, 0x20 + static_cast<std::int64_t>(ne) * 8, cur);
                gr<u32>(hull, 0x420, le<u32>(hull, 0x420) + 1);
            }
        }
        cur = ptr(cur, 0x18);
    } while (cur != ini);
}

void hull_conflitos_redistribui(void* hull, void* antiga, void* nova) {
    u8* v = ptr(antiga, 8);
    if (!v) return;
    u8* ult = v;
    for (u8* n = ptr(v, 0x20); n && ptr(n, 0x28) == antiga; n = ptr(n, 0x20)) ult = n;
    u8* ant = ptr(v, 0x18);
    if (ant) gr<u8*>(ant, 0x20, ptr(ult, 0x20));
    u8* seg = ptr(ult, 0x20);
    if (seg) gr<u8*>(seg, 0x18, ptr(v, 0x18));
    if (v == ptr(hull, 0xc38)) gr<u8*>(hull, 0xc38, ptr(ult, 0x20));
    gr<u64>(v, 0x18, 0);
    gr<u64>(ult, 0x20, 0);
    if (!nova) {
        gr<u8*>(ult, 0x20, ptr(hull, 0xc40));
        gr<u8*>(hull, 0xc40, v);
    } else {
        do {
            u8* prox = ptr(v, 0x20);
            const __m128 pos = lv(v);
            gr<u64>(v, 0x20, 0);
            gr<u64>(v, 0x18, 0);
            gr<u64>(v, 0x28, 0);
            const __m128 d = sub(soma3(mul(pos, lv(nova, 0x20))), lv(nova, 0x50));
            if (todas(_mm_cmplt_ps(lv(hull, 0xc50), d))) {
                hull_conflito_insere(hull, v, nova);
            } else {
                gr<u8*>(v, 0x20, ptr(hull, 0xc40));
                gr<u8*>(hull, 0xc40, v);
            }
            v = prox;
        } while (v);
    }
    gr<u64>(antiga, 8, 0);
}

// ---------------------------------------------------------------- árvore dinâmica
// nó (0x40): min@0, max@0x10, pai@0x28, filho1@0x2c, filho2@0x30, altura@0x34
i32 dmDynamicTree_Balance(void* t, i32 ia) {
    u8* A = no(t, ia);
    const i32 ib = le<i32>(A, 0x2c);
    if (ib == -1 || alt(A) < 2) return ia;
    const i32 ic = le<i32>(A, 0x30);
    u8* B = no(t, ib);
    u8* C = no(t, ic);
    const i32 bal = static_cast<i32>(static_cast<u32>(alt(C)) - static_cast<u32>(alt(B)));
    if (bal > 1) {
        const i32 i_f = le<i32>(C, 0x2c), ig = le<i32>(C, 0x30);
        u8* F = no(t, i_f);
        u8* G = no(t, ig);
        gr<i32>(C, 0x2c, ia);
        gr<i32>(C, 0x28, le<i32>(A, 0x28));
        gr<i32>(A, 0x28, ic);
        troca_filho(t, le<i32>(C, 0x28), ia, ic);
        const bool fmaior = alt(F) > alt(G);
        u8* fica = fmaior ? F : G;   // continua filho de C
        u8* desce = fmaior ? G : F;  // passa para A
        gr<i32>(C, 0x30, fmaior ? i_f : ig);
        gr<i32>(A, 0x30, fmaior ? ig : i_f);
        gr<i32>(desce, 0x28, ia);
        const __m128 minA = mn(lv(B), lv(desce));
        gv(A, 0, minA);
        gv(A, 0x10, mx(lv(B, 0x10), lv(desce, 0x10)));
        gv(C, 0, mn(minA, lv(fica)));
        gv(C, 0x10, mx(lv(A, 0x10), lv(fica, 0x10)));
        const i32 h = maxi(alt(B), alt(desce)) + 1;
        gr<i32>(A, 0x34, h);
        gr<i32>(C, 0x34, maxi(h, alt(fica)) + 1);
        return ic;
    }
    if (bal >= -1) return ia;
    const i32 id = le<i32>(B, 0x2c), ie = le<i32>(B, 0x30);
    u8* D = no(t, id);
    u8* E = no(t, ie);
    gr<i32>(B, 0x2c, ia);
    gr<i32>(B, 0x28, le<i32>(A, 0x28));
    gr<i32>(A, 0x28, ib);
    troca_filho(t, le<i32>(B, 0x28), ia, ib);
    const bool dmaior = alt(D) > alt(E);
    u8* fica = dmaior ? D : E;
    u8* desce = dmaior ? E : D;
    gr<i32>(B, 0x30, dmaior ? id : ie);
    gr<i32>(A, 0x2c, dmaior ? ie : id);
    gr<i32>(desce, 0x28, ia);
    const __m128 minA = mn(lv(C), lv(desce));
    gv(A, 0, minA);
    gv(A, 0x10, mx(lv(C, 0x10), lv(desce, 0x10)));
    gv(B, 0, mn(minA, lv(fica)));
    gv(B, 0x10, mx(lv(A, 0x10), lv(fica, 0x10)));
    const i32 h = maxi(alt(C), alt(desce)) + 1;
    gr<i32>(A, 0x34, h);
    gr<i32>(B, 0x34, maxi(h, alt(fica)) + 1);
    return ib;
}

void dmDynamicTree_FreeNode(void* t, i32 id) {
    if (id < 0 || le<i32>(t, 8) <= id || le<u32>(t, 0xc) == 0) return;
    const std::size_t o = static_cast<std::size_t>(id) * 0x40;
    gr<u32>(ptr(t, 0), o + 0x28, le<u32>(t, 0x10));
    gr<u32>(ptr(t, 0), o + 0x2c, 0x69f6bc7u);
    gr<u32>(ptr(t, 0), o + 0x30, 0x69f6bc7u);
    gr<i32>(ptr(t, 0), o + 0x34, -1);
    gr<u32>(t, 0xc, le<u32>(t, 0xc) - 1);
    gr<i32>(t, 0x10, id);
}

void dmDynamicTree_RemoveLeaf(void* t, i32 folha) {
    if (folha < 0 || le<i32>(t, 8) <= folha) return;
    u8* f = no(t, folha);
    if (le<i32>(f, 0x2c) != -1) return;
    if (folha == le<i32>(t, 0x14)) {
        gr<i32>(t, 0x14, -1);
        return;
    }
    const i32 pai = le<i32>(f, 0x28);
    u8* P = no(t, pai);
    i32 irmao = le<i32>(P, 0x2c);
    i32 avo = le<i32>(P, 0x28);
    if (irmao == folha) irmao = le<i32>(P, 0x30);
    if (avo == -1) {
        gr<i32>(t, 0x14, irmao);
        gr<i32>(no(t, irmao), 0x28, -1);
        dmDynamicTree_FreeNode(t, pai);
        return;
    }
    troca_filho(t, avo, pai, irmao);
    gr<i32>(no(t, irmao), 0x28, avo);
    dmDynamicTree_FreeNode(t, pai);
    do {
        const i32 i = dmDynamicTree_Balance(t, avo);
        u8* n = no(t, i);
        u8* c1 = no(t, le<i32>(n, 0x2c));
        u8* c2 = no(t, le<i32>(n, 0x30));
        uniao(n, c1, c2);
        gr<i32>(n, 0x34, maxi(alt(c1), alt(c2)) + 1);
        avo = le<i32>(n, 0x28);
    } while (avo != -1);
}

void dmDynamicTree_DestroyProxy(void* t, i32 id) {
    if (id < 0 || le<i32>(t, 8) <= id) return;
    if (le<i32>(no(t, id), 0x2c) != -1) return;
    gr<u8>(t, 0x20, 1);
    dmDynamicTree_RemoveLeaf(t, id);
    dmDynamicTree_FreeNode(t, id);
    gr<u32>(t, 0x18, le<u32>(t, 0x18) - 1);
    gr<u8>(t, 0x20, 0);
}

void dmDynamicTree_OtimizaNo(void* t, i32 ia) {
    if (ia == -1) return;
    u8* A = no(t, ia);
    if (alt(A) < 2) return;
    const i32 ic = le<i32>(A, 0x30), ib = le<i32>(A, 0x2c);
    u8* C = no(t, ic);
    u8* B = no(t, ib);
    if (alt(B) < 1 || alt(C) < 1) return;
    const i32 id = le<i32>(B, 0x2c), ig = le<i32>(C, 0x30), ie = le<i32>(B, 0x30), i_f = le<i32>(C, 0x2c);
    u8* D = no(t, id);
    u8* E = no(t, ie);
    u8* F = no(t, i_f);
    u8* G = no(t, ig);
    const __m128 fmin = lv(F), fmax = lv(F, 0x10), emin = lv(E), emax = lv(E, 0x10);
    const __m128 gmin = lv(G), gmax = lv(G, 0x10), dmin = lv(D), dmax = lv(D, 0x10);
    // 2 * (x*(z+y) + z*y) de uma extensão
    auto area2 = [](__m128 d) {
        const __m128 m = add(mul(sx(d), add(sz(d), sy(d))), mul(sz(d), sy(d)));
        return add(m, m);
    };
    const __m128 fg = area2(sub(mx(fmax, gmax), mn(fmin, gmin)));
    const __m128 de = area2(sub(mx(dmax, emax), mn(dmin, emin)));
    const __m128 ef = area2(sub(mx(emax, fmax), mn(emin, fmin)));
    const __m128 dg = area2(sub(mx(dmax, gmax), mn(dmin, gmin)));
    const __m128 df = area2(sub(mx(dmax, fmax), mn(dmin, fmin)));
    const __m128 eg = area2(sub(mx(emax, gmax), mn(emin, gmin)));
    const __m128 c0 = add(de, fg), c1 = add(dg, ef), c2 = add(df, eg);
    if (todas(_mm_cmple_ps(c0, mn(c1, c2)))) return;
    __m128 cmin;
    if (todas(_mm_cmple_ps(c1, c2))) {  // troca E <-> G
        gr<i32>(B, 0x30, ig);
        gr<i32>(G, 0x28, ib);
        uniao(B, D, G);
        gr<i32>(B, 0x34, maxi(alt(D), alt(G)) + 1);
        gr<i32>(C, 0x30, ie);
        gr<i32>(E, 0x28, ic);
        cmin = mn(lv(F), lv(E));
        gv(C, 0, cmin);
        gv(C, 0x10, mx(lv(F, 0x10), lv(E, 0x10)));
        gr<i32>(C, 0x34, maxi(alt(F), alt(E)) + 1);
    } else {  // troca E <-> F
        gr<i32>(B, 0x30, i_f);
        gr<i32>(F, 0x28, ib);
        uniao(B, D, F);
        gr<i32>(B, 0x34, maxi(alt(D), alt(F)) + 1);
        gr<i32>(C, 0x2c, ie);
        gr<i32>(E, 0x28, ic);
        cmin = mn(lv(E), lv(G));
        gv(C, 0, cmin);
        gv(C, 0x10, mx(lv(E, 0x10), lv(G, 0x10)));
        gr<i32>(C, 0x34, maxi(alt(E), alt(G)) + 1);
    }
    gv(A, 0, mn(lv(B), cmin));
    gv(A, 0x10, mx(lv(B, 0x10), lv(C, 0x10)));
    const i32 h = maxi(alt(B), alt(C));
    i32 p = le<i32>(A, 0x28);
    gr<i32>(A, 0x34, h + 1);
    while (p != -1) {
        u8* n = no(t, p);
        u8* a = no(t, le<i32>(n, 0x2c));
        u8* b = no(t, le<i32>(n, 0x30));
        uniao(n, a, b);
        gr<i32>(n, 0x34, maxi(alt(a), alt(b)) + 1);
        p = le<i32>(n, 0x28);
    }
}

void dmDynamicTree_Rebalance(void* t, i32 iter) {
    if (le<i32>(t, 0x14) == -1 || iter <= 0) return;
    i32 cap = le<i32>(t, 8);
    do {
        i32 i = le<i32>(t, 0x1c);
        while (le<i32>(no(t, i), 0x34) == -1) {
            i++;
            gr<i32>(t, 0x1c, i);
            if (i == cap) {
                gr<i32>(t, 0x1c, 0);
                i = 0;
            }
        }
        dmDynamicTree_OtimizaNo(t, i);
        gr<u32>(t, 0x1c, le<u32>(t, 0x1c) + 1);
        cap = le<i32>(t, 8);
        if (le<i32>(t, 0x1c) == cap) gr<i32>(t, 0x1c, 0);
    } while (--iter);
}

void dmBroadPhase_DestroyProxy(void* bp, i32 id) {
    domino::dmBroadPhase_UnBufferMove(bp, id);
    gr<u32>(bp, 0x48, le<u32>(bp, 0x48) - 1);
    dmDynamicTree_DestroyProxy(bp, id);
}

// ---------------------------------------------------------------- clipping / manifold
// vértice de clip (0x20): pos@0, id@0x10 (dword), extra@0x18
i32 dmClipSegmentoPlano(void* out, const void* in, const void* n, const void* off, u8 aresta) {
    const __m128 nn = lv(n);
    const __m128 d0 = sub(soma3(mul(nn, lv(in, 0))), lv(off));
    const __m128 d1 = sub(soma3(mul(nn, lv(in, 0x20))), lv(off));
    i32 c = 0;
    if (todas(_mm_cmple_ps(d0, zero()))) {
        gv(out, 0, lv(in, 0));
        c = 1;
        gv(out, 0x10, lv(in, 0x10));
    }
    if (todas(_mm_cmple_ps(d1, zero()))) {
        const std::size_t o = static_cast<std::size_t>(c++) * 0x20;
        gv(out, o, lv(in, 0x20));
        gv(out, o + 0x10, lv(in, 0x30));
    }
    if (!todas(_mm_cmplt_ps(mul(d1, d0), zero()))) return c;
    const std::size_t o = static_cast<std::size_t>(c) * 0x20;
    __m128 r = rcp_nr(sub(d0, d1));
    const __m128 delta = sub(lv(in, 0x20), lv(in, 0));
    r = add(mul(mul(r, d0), delta), lv(in, 0));
    gr<u64>(out, o + 0x10, 0);
    gr<std::uint16_t>(out, o + 0x12, 0x101);
    gv(out, o, r);
    gr<u8>(out, o + 0x10, aresta);
    return c + 1;
}

i32 dmClipPoligonoPlano(void* out_, const void* in_, i32 n, const void* plano, const void* off,
                        u8 aresta) {
    u8* out = static_cast<u8*>(out_);
    const u8* in = static_cast<const u8*>(in_);
    i32 c = 0;
    if (n > 2) {
        const u8* ant = in + static_cast<std::int64_t>(n) * 0x20 - 0x20;
        const u8* cur = in;
        for (i32 i = 0; i < n; i++, ant = cur, cur += 0x20) {
            const __m128 pl = lv(plano);
            __m128 p7 = lv(ant);
            __m128 p5 = lv(cur);
            const __m128 dp = sub(soma3(mul(pl, p7)), lv(off));
            const __m128 dc = sub(soma3(mul(pl, p5)), lv(off));
            if (todas(_mm_cmple_ps(dp, zero()))) {
                gv(out, 0, p7);
                c++;
                gv(out, 0x10, lv(ant, 0x10));
                out += 0x20;
                p7 = lv(ant);
                p5 = lv(cur);
            }
            if (todas(_mm_cmplt_ps(mul(dc, dp), zero()))) {
                gr<u64>(out, 0x18, 0);
                const __m128 delta = sub(p5, p7);
                gr<u8>(out, 0x18, aresta);
                __m128 r = rcp_nr(sub(dp, dc));
                c++;
                r = add(mul(mul(r, dp), delta), p7);
                gv(out, 0, r);
                gr<u8>(out, 0x19, le<u8>(ant, 0x10));
                gr<std::uint16_t>(out, 0x1a, 0x101);
                gr<u32>(out, 0x10, le<u32>(ant, 0x10));
                out += 0x20;
            }
        }
        return c;
    }
    if (n == 2) {
        const __m128 pl = lv(plano);
        const __m128 d1 = sub(soma3(mul(pl, lv(in, 0x20))), lv(off));
        const __m128 d0 = sub(soma3(mul(pl, lv(in, 0))), lv(off));
        if (todas(_mm_cmple_ps(d0, zero()))) {
            gv(out, 0, lv(in, 0));
            c = 1;
            gv(out, 0x10, lv(in, 0x10));
        }
        if (todas(_mm_cmple_ps(d1, zero()))) {
            const std::size_t o = static_cast<std::size_t>(c++) * 0x20;
            gv(out, o, lv(in, 0x20));
            gv(out, o + 0x10, lv(in, 0x30));
        }
        if (!todas(_mm_cmplt_ps(mul(d1, d0), zero()))) return c;
        u8* d = out + static_cast<std::size_t>(c) * 0x20;
        __m128 r = rcp_nr(sub(d0, d1));
        const __m128 delta = sub(lv(in, 0x20), lv(in, 0));
        r = add(mul(mul(r, d0), delta), lv(in, 0));
        gr<u64>(d, 0x18, 0);
        gr<u8>(d, 0x18, aresta);
        gv(d, 0, r);
        gr<u8>(d, 0x19, le<u8>(in, 0x10));
        gr<std::uint16_t>(d, 0x1a, 0x101);
        return c + 1;
    }
    if (n == 1) {
        const __m128 d0 = sub(soma3(mul(lv(in, 0), lv(plano))), lv(off));
        if (todas(_mm_cmple_ps(d0, zero()))) {
            gv(out, 0, lv(in, 0));
            gv(out, 0x10, lv(in, 0x10));
            return n;
        }
    }
    return 0;
}

// ctx: eixos 0/0x10/0x20, transf 0x40..0x70, ponto 0x90, triângulo*@0x80, politopo*@0x88
bool manifold_arestas_Minkowski(const void* ctx, const i32* par) {
    const u8* poly = ptr(ctx, 0x88);
    const std::int64_t i2 = par[1];
    const __m128 c0 = lv(ctx, 0), c2 = lv(ctx, 0x20);
    const u8* e2 = ptr(poly, 0x38) + i2 * 4;
    const std::int64_t i1 = par[0];
    const u8* planos = ptr(poly, 0x28);
    const __m128 na = lv(planos, static_cast<std::size_t>(e2[2]) * 16);
    const __m128 nb = lv(planos, static_cast<std::size_t>(e2[6]) * 16);
    const std::int64_t rel = static_cast<std::int8_t>(e2[0]);
    const std::size_t v1 = e2[rel * 4 + 1];
    const std::size_t v0 = e2[1];
    const u8* verts = ptr(poly, 0x20);
    const u8* tri = ptr(ctx, 0x80);
    const __m128 ed = sub(lv(verts, v1 * 16), lv(verts, v0 * 16));
    const __m128 c1 = lv(ctx, 0x10);
    const __m128 E = add(add(mul(sx(ed), c0), mul(sy(ed), c1)), mul(sz(ed), c2));
    const std::int32_t k = static_cast<std::int32_t>(i1) + 1;
    const std::int64_t j = k - (k / 3) * 3;
    const __m128 t = sub(lv(tri + j * 16), lv(tri + i1 * 16));
    const __m128 ra = add(add(mul(sx(na), c0), mul(sy(na), c1)), mul(sz(na), c2));
    const __m128 da = soma3(mul(ra, t));
    __m128 rb = add(add(mul(sx(nb), c0), mul(sy(nb), c1)), mul(sz(nb), c2));
    rb = mul(rb, t);
    const __m128 n30 = sub(zero(), lv(tri, 0x30));
    const __m128 ni = sub(zero(), lv(tri + (i1 + 4) * 16));
    const __m128 a3 = mul(n30, E);
    const __m128 d4 = soma3(mul(ni, E));
    const __m128 db = mul(soma3(rb), da);
    if (todas(_mm_cmple_ps(zero(), db))) return false;
    const __m128 d3 = mul(soma3(a3), d4);
    if (todas(_mm_cmple_ps(zero(), d3))) return false;
    return !todas(_mm_cmple_ps(mul(d4, da), zero()));
}

void* manifold_consulta_face(const void* ctx, void* out, void* q, i32 idx) {
    const u8* poly = ptr(ctx, 0x88);
    const __m128 P = lv(ptr(poly, 0x28), static_cast<std::size_t>(static_cast<std::int64_t>(idx) * 16));
    __m128 n = add(mul(sy(P), lv(ctx, 0x10)), mul(sx(P), lv(ctx, 0)));
    n = add(n, mul(sz(P), lv(ctx, 0x20)));
    alignas(16) float dir[4], s[4];
    _mm_store_ps(dir, sub(zero(), n));
    const i32 v = domino::suporte_eixos_62ca0(ptr(ctx, 0x80), s, dir);
    const __m128 sv = _mm_load_ps(s);
    __m128 t = add(mul(sy(sv), lv(ctx, 0x50)), mul(sx(sv), lv(ctx, 0x40)));
    t = add(t, mul(sz(sv), lv(ctx, 0x60)));
    t = add(t, lv(ctx, 0x70));
    t = mul(t, P);
    const __m128 w = _mm_shuffle_ps(P, P, 0xff);
    __m128 d = add(add(sy(t), sx(t)), sz(t));
    gv(out, 0, _mm_load_ps(dir));
    d = sub(d, w);
    d = sub(d, lv(ctx, 0x90));
    gr<i32>(q, 0x10, v);
    gr<i32>(q, 0x14, idx);
    gv(q, 0, d);
    gr<u32>(q, 0x18, 2);
    return out;
}

// ---------------------------------------------------------------- solvers de junta
// data: h/dt@0, velocidades@0x48 (0x20: v, w), inércias@0x50 (0x40: 3 colunas);
// step: invMassa@0x80/0x84, índices@0xb8/0xbc
namespace {
struct Passo {
    std::size_t va, vb, ia, ib;
    __m128 ma, mb;
};
Passo le_passo(const void* step) {
    const std::int64_t a = le<i32>(step, 0xb8), b = le<i32>(step, 0xbc);
    return {static_cast<std::size_t>(a * 0x20), static_cast<std::size_t>(b * 0x20),
            static_cast<std::size_t>(a * 0x40), static_cast<std::size_t>(b * 0x40),
            sx(ls(step, 0x80)), sx(ls(step, 0x84))};
}
}  // namespace

void joint_t1_resolve_velocidade(void* j, const void* data, const void* step) {
    u8* V = ptr(data, 0x48);
    __m128 eixo = lv(j, 0x50);
    const Passo s = le_passo(step);
    __m128 va = lv(V, s.va), wb_in = lv(V, s.vb + 0x10);
    const __m128 vb = lv(V, s.vb);
    __m128 wa = lv(V, s.va + 0x10);
    const __m128 lin = mul(sub(vb, va), eixo);
    const __m128 angB = mul(wb_in, lv(j, 0x70));
    const __m128 angA = mul(wa, lv(j, 0x60));
    __m128 c = add(soma3(lin), soma3(angB));
    c = sub(c, soma3(angA));
    const __m128 imp = mul(c, sub(zero(), lv(j, 0xc0)));
    const __m128 P = mul(eixo, imp);
    gv(j, 0xa0, add(imp, lv(j, 0xa0)));
    const __m128 ja = mul(imp, lv(j, 0x80));
    V = ptr(data, 0x48);
    __m128 jb = mul(imp, lv(j, 0x90));
    wa = sub(wa, ja);
    jb = add(jb, wb_in);
    va = sub(va, mul(sx(ls(step, 0x80)), P));
    const __m128 nvb = add(mul(sx(ls(step, 0x84)), P), vb);
    gv(V, s.va, va);
    gv(ptr(data, 0x48), s.va + 0x10, wa);
    gv(ptr(data, 0x48), s.vb, nvb);
    gv(ptr(data, 0x48), s.vb + 0x10, jb);
}

void joint_t3_resolve_velocidade(void* j, const void* data, const void* step) {
    const u8* I = ptr(data, 0x50);
    const Passo s = le_passo(step);
    const __m128 J90 = lv(j, 0x90), J190 = lv(j, 0x190), J180 = lv(j, 0x180);
    const __m128 mA = s.ma, mB = s.mb;
    const __m128 ia0 = lv(I, s.ia), ia1 = lv(I, s.ia + 0x10), ia2 = lv(I, s.ia + 0x20);
    const __m128 ib0 = lv(I, s.ib), ib1 = lv(I, s.ib + 0x10), ib2 = lv(I, s.ib + 0x20);
    const u8* V = ptr(data, 0x48);
    __m128 va = lv(V, s.va), vb = lv(V, s.vb), wa = lv(V, s.va + 0x10), wb = lv(V, s.vb + 0x10);
    const __m128 rA = add(add(mul(sy(J180), ia1), mul(sx(J180), ia0)), mul(sz(J180), ia2));
    const __m128 rB = add(add(mul(sy(J190), ib1), mul(sx(J190), ib0)), mul(sz(J190), ib2));

    if (le<u32>(j, 0x160) != 0 && le<u32>(j, 0x1a4) != 4) {  // motor
        const __m128 acc = sx(ls(j, 0x1a0));
        const __m128 a2 = mul(J180, wa);
        const __m128 a3 = mul(J190, wb);
        const __m128 a1 = mul(sub(vb, va), J90);
        const __m128 lim = mul(sx(ls(j, 0x168)), lv(data, 0));
        __m128 c = soma3(a1);
        const __m128 s1 = soma3(a2), s2 = soma3(a3);
        const __m128 alvo = sx(ls(j, 0x170));
        c = add(c, s1);
        const __m128 massa = sx(_mm_xor_ps(ls(j, 0x16c), _mm_set1_ps(-0.0f)));
        c = add(c, s2);
        c = sub(c, alvo);
        const __m128 neg = sub(zero(), lim);
        c = mul(c, massa);
        c = add(c, acc);
        c = mn(c, lim);
        const __m128 novo = mx(neg, c);
        const __m128 j90 = lv(j, 0x90);
        gs(j, 0x1a0, novo);
        const __m128 d = sub(novo, acc);
        __m128 P = mul(d, j90);
        const __m128 Pa = mul(P, mA);
        P = mul(P, mB);
        vb = add(vb, P);
        va = sub(va, Pa);
        wa = add(wa, mul(d, rA));
        wb = add(wb, mul(d, rB));
    }
    const u32 estado = le<u32>(j, 0x1a4);
    if (estado > 1) {  // limite
        const __m128 a8 = mul(J180, wa);
        const __m128 a7 = mul(J190, wb);
        const __m128 a2 = mul(sub(vb, va), lv(j, 0x90));
        __m128 c = add(soma3(a8), soma3(a2));
        c = add(c, soma3(a7));
        __m128 imp = mul(c, sx(_mm_xor_ps(ls(j, 0x16c), _mm_set1_ps(-0.0f))));
        __m128 acc = sx(ls(j, 0x1b0));
        if (estado == 4) {
            acc = add(acc, imp);
        } else if (estado == 2 || estado == 3) {
            __m128 n = add(acc, imp);
            n = estado == 2 ? mx(n, zero()) : mn(n, zero());
            imp = sub(n, acc);
            acc = n;
        }
        gs(j, 0x1b0, acc);
        __m128 P = mul(imp, lv(j, 0x90));
        const __m128 Pa = mul(P, mA);
        P = mul(P, mB);
        vb = add(vb, P);
        va = sub(va, Pa);
        wa = add(wa, mul(imp, rA));
        wb = add(wb, mul(imp, rB));
    }
    // ponto
    {
        const __m128 dw = sub(wa, wb);
        __m128 t = add(mul(sy(dw), lv(j, 0x120)), mul(sx(dw), lv(j, 0x110)));
        t = add(t, mul(sz(dw), lv(j, 0x130)));
        const __m128 acc150 = add(t, lv(j, 0x150));
        const __m128 ya = mul(sy(t), ia1);
        const __m128 yb = mul(sy(t), ib1);
        gv(j, 0x150, acc150);
        const __m128 xb = mul(sx(t), ib0);
        const __m128 xa = mul(sx(t), ia0);
        const __m128 Jc0 = lv(j, 0xc0), J80 = lv(j, 0x80);
        const __m128 db = add(add(xb, yb), mul(sz(t), ib2));
        const __m128 da = add(add(ya, xa), mul(sz(t), ia2));
        wa = sub(wa, da);
        const __m128 dv = sub(vb, va);
        const __m128 Je0 = lv(j, 0xe0);
        wb = add(wb, db);
        const __m128 a2 = mul(dv, J80);
        const __m128 a6 = mul(dv, lv(j, 0x70));
        const __m128 a4 = mul(Je0, wb);
        const __m128 a9 = mul(Jc0, wb);
        const __m128 Jb0 = lv(j, 0xb0);
        const __m128 a7 = mul(Jb0, wa);
        const __m128 Jd0 = lv(j, 0xd0);
        const __m128 a1 = mul(Jd0, wa);
        const __m128 e1 = sub(zero(), add(add(soma3(a1), soma3(a2)), soma3(a4)));
        const __m128 f4 = sx(ls(j, 0xf4));
        const __m128 f0 = sx(ls(j, 0xf0));
        const __m128 f8 = sx(ls(j, 0xf8));
        const __m128 e2 = sub(zero(), add(add(soma3(a6), soma3(a7)), soma3(a9)));
        const __m128 L = add(mul(f0, e2), mul(f4, e1));
        const __m128 M = add(mul(f8, e1), mul(f4, e2));
        gs(j, 0xfc, _mm_add_ss(L, ls(j, 0xfc)));
        __m128 P = mul(M, J80);
        gs(j, 0x100, _mm_add_ss(M, ls(j, 0x100)));
        P = add(P, mul(L, lv(j, 0x70)));
        V = ptr(data, 0x48);
        const __m128 Pb = mul(P, mB);
        const __m128 nva = sub(va, mul(P, mA));
        gv(const_cast<u8*>(V), s.va, nva);
        const __m128 ib_b0 = add(add(mul(sy(Jb0), ia1), mul(sx(Jb0), ia0)), mul(sz(Jb0), ia2));
        const __m128 ib_d0 = add(add(mul(sy(Jd0), ia1), mul(sx(Jd0), ia0)), mul(sz(Jd0), ia2));
        gv(ptr(data, 0x48), s.va + 0x10, add(add(mul(ib_b0, L), mul(ib_d0, M)), wa));
        const __m128 nvb = add(Pb, vb);
        const __m128 ic0 = add(add(mul(sy(Jc0), ib1), mul(sx(Jc0), ib0)), mul(sz(Jc0), ib2));
        const __m128 ie0 = add(add(mul(sy(Je0), ib1), mul(sx(Je0), ib0)), mul(sz(Je0), ib2));
        gv(ptr(data, 0x48), s.vb, nvb);
        gv(ptr(data, 0x48), s.vb + 0x10, add(add(mul(ic0, L), mul(ie0, M)), wb));
    }
}

void joint_t4_resolve_velocidade(void* j, const void* data, const void* step) {
    const Passo s = le_passo(step);
    const u8* V = ptr(data, 0x48);
    const __m128 mA = s.ma, mB = s.mb;
    const __m128 sinal = _mm_set_ss(-0.0f);
    __m128 vb = lv(V, s.vb), wb = lv(V, s.vb + 0x10), va = lv(V, s.va), wa = lv(V, s.va + 0x10);
    const u8* I = ptr(data, 0x50);
    const __m128 ib1 = lv(I, s.ib + 0x10), ib2 = lv(I, s.ib + 0x20), ib0 = lv(I, s.ib);
    const __m128 ia0 = lv(I, s.ia), ia1 = lv(I, s.ia + 0x10), ia2 = lv(I, s.ia + 0x20);

    if (le<u32>(j, 0x29c) != 0 && le<u32>(j, 0x2ac) != 4) {  // motor
        const __m128 acc = ls(j, 0x290);
        const __m128 dw = sub(wb, wa);
        const __m128 b0 = lv(j, 0xb0);
        const __m128 maxI = _mm_mul_ss(lv(data, 0), ls(j, 0x2a0));
        __m128 c = soma3(mul(b0, dw));
        c = _mm_sub_ss(c, ls(j, 0x298));
        c = _mm_mul_ss(c, ls(j, 0x260));
        __m128 v = _mm_sub_ss(acc, c);
        const __m128 pos = _mm_move_ss(zero(), maxI);
        const __m128 neg = _mm_move_ss(zero(), _mm_xor_ps(maxI, sinal));
        v = _mm_min_ss(v, pos);
        const __m128 r = _mm_max_ss(neg, v);
        gs(j, 0x290, r);
        const __m128 d = sx(_mm_sub_ss(r, acc));
        wa = sub(wa, mul(lv(j, 0xc0), d));
        wb = add(wb, mul(lv(j, 0xd0), d));
    }
    const u32 estado = le<u32>(j, 0x2ac);
    if (estado > 1) {  // limite
        __m128 c = soma3(mul(lv(j, 0xb0), sub(wb, wa)));
        c = _mm_mul_ss(c, ls(j, 0x260));
        __m128 imp = _mm_xor_ps(c, sinal);
        if (estado == 4) {
            gs(j, 0x294, _mm_add_ss(imp, ls(j, 0x294)));
        } else if (estado == 2 || estado == 3) {
            const __m128 acc = ls(j, 0x294);
            __m128 n = _mm_add_ss(acc, imp);
            n = estado == 2 ? _mm_max_ss(n, zero()) : _mm_min_ss(n, zero());
            gs(j, 0x294, n);
            imp = _mm_sub_ss(n, acc);
        }
        const __m128 d = sx(imp);
        wa = sub(wa, mul(lv(j, 0xc0), d));
        wb = add(wb, mul(lv(j, 0xd0), d));
    }
    // bloco angular 3x3
    {
        const __m128 J1e0 = lv(j, 0x1e0);
        const __m128 dw = sub(wb, wa);
        __m128 t = add(mul(sy(dw), lv(j, 0x1f0)), mul(sx(dw), J1e0));
        t = add(t, mul(sz(dw), lv(j, 0x200)));
        t = sub(zero(), t);
        __m128 lam = add(mul(sy(t), lv(j, 0x230)), mul(sx(t), lv(j, 0x220)));
        lam = add(lam, mul(sz(t), lv(j, 0x240)));
        const __m128 px = mul(J1e0, lam);
        gv(j, 0x270, add(lam, lv(j, 0x270)));
        const __m128 py = mul(lv(j, 0x1f0), lam);
        const __m128 pz = mul(lv(j, 0x200), lam);
        __m128 v = _mm_shuffle_ps(soma3(px), soma3(py), 0x00);
        v = _mm_shuffle_ps(v, soma3(pz), 0x08);
        const __m128 db = add(add(mul(ib0, sx(v)), mul(ib1, sy(v))), mul(ib2, sz(v)));
        const __m128 da = add(add(mul(ia0, sx(v)), mul(ia1, sy(v))), mul(ia2, sz(v)));
        wb = add(wb, db);
        wa = sub(wa, da);
    }
    // ponto
    {
        __m128 b = add(mul(sy(wb), lv(j, 0x130)), mul(sx(wb), lv(j, 0x120)));
        const __m128 ay = mul(sy(wa), lv(j, 0xf0));
        b = add(b, mul(sz(wb), lv(j, 0x140)));
        const __m128 dv = sub(vb, va);
        b = add(b, dv);
        const __m128 az = mul(sz(wa), lv(j, 0x100));
        const __m128 a = add(add(ay, mul(sx(wa), lv(j, 0xe0))), az);
        const __m128 c = sub(zero(), sub(b, a));
        __m128 lam = add(mul(sy(c), lv(j, 0x80)), mul(sx(c), lv(j, 0x70)));
        lam = add(lam, mul(sz(c), lv(j, 0x90)));
        const __m128 lx = sx(lam), ly = sy(lam), lz = sz(lam);
        const __m128 acc = add(lam, lv(j, 0x280));
        gv(j, 0x280, acc);
        const __m128 J170 = lv(j, 0x170), J160 = lv(j, 0x160), J1b0 = lv(j, 0x1b0), J180 = lv(j, 0x180);
        const __m128 wax = mul(J160, lx);
        const __m128 wbx = mul(lx, lv(j, 0x1a0));
        const __m128 way = mul(J170, ly);
        const __m128 wby = mul(J1b0, ly);
        const __m128 J1c0 = lv(j, 0x1c0);
        const __m128 pa = add(way, wax);
        const __m128 wbz = mul(J1c0, lz);
        const __m128 pb = add(wby, wbx);
        const __m128 waz = mul(J180, lz);
        const __m128 nvb = add(mul(lam, mB), vb);
        va = sub(va, mul(lam, mA));
        const __m128 nwb = add(add(wbz, pb), wb);
        wa = sub(wa, add(waz, pa));
        gv(ptr(data, 0x48), s.va, va);
        gv(ptr(data, 0x48), s.va + 0x10, wa);
        gv(ptr(data, 0x48), s.vb, nvb);
        gv(ptr(data, 0x48), s.vb + 0x10, nwb);
    }
}

void joint_t7_resolve_velocidade(void* j, const void* data, const void* step) {
    const Passo s = le_passo(step);
    const __m128 Jb0 = lv(j, 0xb0);
    const u8* V = ptr(data, 0x48);
    const __m128 wbi = lv(V, s.vb + 0x10), wai = lv(V, s.va + 0x10);
    __m128 x2 = sub(wbi, wai);
    const __m128 va = lv(V, s.va), vb = lv(V, s.vb);
    const u8* I = ptr(data, 0x50);
    x2 = add(x2, lv(j, 0x1a0));
    const __m128 bias = mul(Jb0, lv(j, 0x190));
    const __m128 ia0 = lv(I, s.ia), ia2 = lv(I, s.ia + 0x20), ib0 = lv(I, s.ib), ib1 = lv(I, s.ib + 0x10);
    x2 = add(x2, bias);
    const __m128 ib2 = lv(I, s.ib + 0x20), ia1 = lv(I, s.ia + 0x10);
    __m128 t = add(mul(sy(x2), lv(j, 0x80)), mul(sx(x2), lv(j, 0x70)));
    t = add(t, mul(sz(x2), lv(j, 0x90)));
    const __m128 lam = sub(zero(), t);
    const __m128 dA = add(add(mul(sy(lam), ia1), mul(sx(lam), ia0)), mul(sz(lam), ia2));
    const __m128 dB = add(add(mul(sx(lam), ib0), mul(sy(lam), ib1)), mul(sz(lam), ib2));
    const __m128 wa = sub(wai, dA);
    const __m128 wb = add(wbi, dB);
    gv(j, 0xb0, add(Jb0, lam));

    const __m128 J110 = lv(j, 0x110), J160 = lv(j, 0x160), J150 = lv(j, 0x150), J120 = lv(j, 0x120),
                 J130 = lv(j, 0x130), J100 = lv(j, 0x100);
    const __m128 mA = ls(step, 0x80);
    const __m128 z170 = mul(sz(wb), lv(j, 0x170));
    __m128 b = add(mul(sy(wb), J160), mul(sx(wb), J150));
    b = add(b, z170);
    __m128 a = add(mul(sy(wa), J120), mul(sx(wa), J110));
    a = add(a, mul(sz(wa), J130));
    const __m128 soft = mul(J100, lv(j, 0x1b0));
    b = add(b, vb);
    b = sub(b, va);
    b = sub(b, a);
    b = add(b, lv(j, 0x1c0));
    b = add(b, soft);
    __m128 u = add(mul(sy(b), lv(j, 0xd0)), mul(sx(b), lv(j, 0xc0)));
    u = add(u, mul(sz(b), lv(j, 0xe0)));
    const __m128 lam2 = sub(zero(), u);
    const __m128 n100 = add(J100, lam2);
    __m128 PA = add(mul(sx(lam2), J110), mul(sy(lam2), J120));
    const __m128 mB = ls(step, 0x84);
    PA = add(PA, mul(sz(lam2), J130));
    __m128 PB = add(mul(sx(lam2), J150), mul(sy(lam2), J160));
    PB = add(PB, mul(sz(lam2), lv(j, 0x170)));
    const __m128 ix = mul(sx(mA), lam2);
    gv(j, 0x100, n100);
    const __m128 nva = sub(va, ix);
    gv(ptr(data, 0x48), s.va, nva);
    const __m128 iA = add(add(mul(sy(PA), ia1), mul(sx(PA), ia0)), mul(sz(PA), ia2));
    const __m128 nwa = sub(wa, sub(zero(), iA));
    const __m128 jx = mul(sx(mB), lam2);
    gv(ptr(data, 0x48), s.va + 0x10, nwa);
    const __m128 nvb = add(jx, vb);
    gv(ptr(data, 0x48), s.vb, nvb);
    const __m128 iB = add(add(mul(sy(PB), ib1), mul(sx(PB), ib0)), mul(sz(PB), ib2));
    gv(ptr(data, 0x48), s.vb + 0x10, add(sub(zero(), iB), wb));
}

// solver: constraints(0x1f0)@0x10, pontos(0x60)@0x20, n@0x30
void dmContactSolver_StoreImpulses(void* sv) {
    for (i32 i = 0; i < le<i32>(sv, 0x30); i++) {
        const u8* c = ptr(sv, 0x10) + static_cast<std::int64_t>(i) * 0x1f0;
        u8* dst = ptr(c, 0x1d0);
        for (i32 k = 0; k < le<i32>(c, 0x1ec); k++) {
            const std::int64_t p = static_cast<std::int64_t>(le<i32>(c, 0x1e8)) + k;
            gr<u32>(dst, 0x14 + static_cast<std::size_t>(k) * 0x30, le<u32>(ptr(sv, 0x20) + p * 0x60, 0x4c));
        }
        const __m128 v = lv(c, 0x190);
        const __m128 t = add(mul(sy(v), lv(c, 0xe0)), mul(sx(v), lv(c, 0xd0)));
        gv(dst, 0xd0, t);
        gr<u32>(dst, 0xf0, le<u32>(c, 0x19c));
        gv(dst, 0xe0, lv(c, 0x1a0));
    }
}

}  // namespace d3priv::domino_b

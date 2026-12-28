// F4BC runner — TIER B leaf_le_global (le tabela global const). Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4-leaf-global-b.csv.
//
// ENCADEADO = a função faz deref de um ponteiro CARREGADO de uma base que NÃO é
// o próprio arg (ex.: p = [rcx+0x10]; usa [p+0x8]). Para validar na arena, no
// lambda `setup` escreva um ponteiro VÁLIDO dentro da arena no offset de onde a
// função carrega, p/ o deref cair numa região mapeada. Ex.:
//   roda("nome", N, seed,
//        [](Rng& r, char* m){ wq(m, R0+0x10, end_de(m+R1)); /* [obj+0x10] -> R1 */
//                             preenche_aleatorio(r, m+R1, 0x80); },
//        [&](char* m){ o(m+R0); return fecha(m); },
//        [&](char* m){ nossa(m+R0); return fecha(m); });
// Regras (docs/f4-layout.md): PROIBIDO chamar a original / inline asm / truque;
// ordem FP = ordem do disasm; int = comparação estrita (hash do buffer).
// Normalize ponteiros p/ dentro do buffer via fecha()/norm_self (ver f4b_int_a_runner).
// Disasm (exe r-------- do d3rea):
//   objdump -d --start-address=0xVA --stop-address=0x(VA+tam) D3_280_x64.exe
//   uso: f4lg_b_runner <exe> [N]
#include <immintrin.h>

#include <algorithm>

#include "f4b_arena.hpp"

using namespace f4b;

namespace {

// ---- harness proprio (NAO usa roda(): os ponteiros do setup precisam valer nos 2 lados) ----
// Um unico buffer `work` (mesmo endereco p/ original e reimpl): o setup monta a
// entrada em `base` com ponteiros apontando p/ dentro de `work`; cada lado roda
// sobre uma copia fresca de `base` em `work`, sem normalizar ponteiro nenhum.
// Globais preenchidos em runtime (.data/BSS) sao armados pelo setup via ar.at().

constexpr int kMax = 0x4000;
alignas(64) char g_work[kMax];

inline void w64(char* p, int off, u64 v) { std::memcpy(p + off, &v, 8); }
inline void w32(char* p, int off, u32 v) { std::memcpy(p + off, &v, 4); }
inline void w16(char* p, int off, unsigned v) { const std::uint16_t x = static_cast<std::uint16_t>(v); std::memcpy(p + off, &x, 2); }
inline void w8(char* p, int off, unsigned v) { p[off] = static_cast<char>(v); }
inline void wf(char* p, int off, float v) { std::memcpy(p + off, &v, 4); }
inline u64 r64(const char* p, std::int64_t off = 0) { u64 v; std::memcpy(&v, p + off, 8); return v; }
inline u32 r32(const char* p, std::int64_t off = 0) { u32 v; std::memcpy(&v, p + off, 4); return v; }
inline std::int32_t s32(const char* p, std::int64_t off = 0) { std::int32_t v; std::memcpy(&v, p + off, 4); return v; }
inline float rf(const char* p, std::int64_t off = 0) { float v; std::memcpy(&v, p + off, 4); return v; }
inline u8 r8u(const char* p, std::int64_t off = 0) { return static_cast<u8>(p[off]); }
inline char* ptr(u64 v) { return reinterpret_cast<char*>(v); }
inline u64 end_w(int off) { return reinterpret_cast<u64>(g_work + off); }
inline char* G(u64 va) { return static_cast<char*>(ar.at(va)); }

// float aleatorio: maioria "manso", parte especial; no modo extremo, maioria especial.
inline float rndf(Rng& r) {
    const u32 k = static_cast<u32>(r.g() % 16);
    if (r.extremo ? k < 8 : k == 0) return r.especial();
    if (k < 11) return r.uni(-4.0f, 4.0f);
    if (k < 14) return static_cast<float>(static_cast<int>(r.g() % 5) - 2);
    return r.uni(-2000.0f, 2000.0f);
}
inline void enche(Rng& r, char* b, int n) {
    for (int i = 0; i < n; i += 4) wf(b, i, rndf(r));
}
// global vetorial de runtime: valor plausivel na maioria, lixo no resto.
inline void arma_vec(Rng& r, u64 va, float plausivel) {
    for (int i = 0; i < 4; i++) wf(G(va), 4 * i, (r.g() % 4) ? plausivel : rndf(r));
}

template <class Setup, class Orig, class Nossa>
void testa(const char* nome, long N, u64 seed, int tam, bool estrita, Setup setup, Orig o, Nossa nv) {
    Rng rng(seed);
    static char base[kMax], saida[kMax];
    long difs = 0, casos = 0, efeito = 0;
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        setup(rng, base);
        std::memcpy(g_work, base, tam);
        const u64 ro = o(g_work);
        std::memcpy(saida, g_work, tam);
        std::memcpy(g_work, base, tam);
        const u64 rn = nv(g_work);
        casos++;
        if (std::memcmp(saida, base, tam) != 0) efeito++;
        bool dif = ro != rn;
        int onde = -1;
        if (std::memcmp(saida, g_work, tam) != 0) {
            for (int k = 0; k < tam; k += 4) {
                if (std::memcmp(saida + k, g_work + k, 4) == 0) continue;
                if (!estrita && std::isnan(rf(saida, k)) && std::isnan(rf(g_work, k))) continue;
                dif = true;
                onde = k;
                break;
            }
        }
        if (dif) {
            if (difs < 3)
                std::printf("  DIF %s caso=%ld ret=%llx/%llx off=0x%x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            difs++;
            g_total++;
        }
    }
    std::printf("%-12s casos=%ld difs=%ld efeito=%ld %s\n", nome, casos, difs, efeito,
                difs == 0 ? "OK" : "XX");
}

// ---- helpers SSE ----
using V = __m128;
inline V ld(const char* p) { return _mm_loadu_ps(reinterpret_cast<const float*>(p)); }
inline void st(char* p, V v) { _mm_storeu_ps(reinterpret_cast<float*>(p), v); }
#define SH(x, i) _mm_shuffle_ps((x), (x), (i))
inline V add(V a, V b) { return _mm_add_ps(a, b); }
inline V sub(V a, V b) { return _mm_sub_ps(a, b); }
inline V mul(V a, V b) { return _mm_mul_ps(a, b); }
inline int msk(V a) { return _mm_movemask_ps(a); }
// x+y+z nas 4 lanes: (yyyy + xxxx) + zzzz
inline V soma3(V a) { return add(add(SH(a, 0x55), SH(a, 0x00)), SH(a, 0xaa)); }
// rsqrtps + 1 passo de Newton, na ordem do exe (k = global 0x14185e9c0)
inline V rsqrt_nr(V k, V d) {
    const V e = _mm_rsqrt_ps(d);
    return add(mul(sub(k, mul(mul(e, e), mul(k, d))), e), e);
}

// ---- reimpls portaveis ----

// 0x140e134d0: acha na lista encadeada o no com as 3 chaves iguais; devolve o elo.
u64 n_e134d0(char*, char* elo, const char* chave) {
    char* r10 = elo;
    const char* no = ptr(r64(elo));
    if (!no) return reinterpret_cast<u64>(r10);
    const char* def = ptr(r64(G(0x141808a70)));
    const char* k20 = ptr(r64(chave, 0x20));
    auto igual = [&](const char* a, const char* b) {
        return r64(a, 0x18) == r64(b, 0x18) && r64(a, 0x20) == r64(b, 0x20);
    };
    auto ou = [&](const char* p, int off) { return p ? p : ptr(r64(def, off)); };
    do {
        const char* a = ou(ptr(r64(no, 0x28)), 0x20);
        const char* b = ou(k20, 0x20);
        if (igual(a, b)) {
            a = ou(ptr(r64(no, 0x30)), 0x28);
            b = ou(ptr(r64(chave, 0x28)), 0x28);
            if (igual(a, b)) {
                a = ou(ptr(r64(no, 0x20)), 0x18);
                b = ou(ptr(r64(chave, 0x18)), 0x18);
                if (igual(a, b)) break;
            }
        }
        r10 = const_cast<char*>(no);
        no = ptr(r64(no));
    } while (no);
    return reinterpret_cast<u64>(r10);
}

// 0x140e683f0: AABB dos vertices transformados, inflado pelo raio [rcx+0xc].
u64 n_e683f0(const char* s, char* out, const char* m) {
    const std::int32_t n = s32(s, 0x8c);
    if (n == 0) {
        const V a = ld(G(0x14185e9d0));
        const V b = sub(_mm_setzero_ps(), a);
        st(out + 0x10, a);
        st(out, b);
        return reinterpret_cast<u64>(out);
    }
    const V c = ld(s + 0x50);
    const V k = ld(G(0x14185ea00));
    V mx = sub(_mm_setzero_ps(), k);
    const V c0 = mul(SH(c, 0x00), ld(m));
    const V c1 = mul(SH(c, 0x55), ld(m + 0x10));
    const V c2 = mul(SH(c, 0xaa), ld(m + 0x20));
    const V t = ld(m + 0x30);
    V mn = k;
    if (n > 0) {
        const char* p = ptr(r64(s, 0x78));
        const V off = ld(s + 0x20);
        for (std::int32_t i = 0; i < n; i++, p += 16) {
            const V v = add(off, ld(p));
            const V w = add(add(add(mul(SH(v, 0x55), c1), mul(SH(v, 0x00), c0)), mul(SH(v, 0xaa), c2)), t);
            mn = _mm_min_ps(mn, w);
            mx = _mm_max_ps(mx, w);
        }
    }
    const V raio = _mm_set1_ps(rf(s, 0xc));
    st(out, sub(mn, raio));
    st(out + 0x10, add(raio, mx));
    return reinterpret_cast<u64>(out);
}

// 0x140e4f130: normal (Newell), centroide e distancia do plano de uma face.
void n_e4f130(char* f) {
    const char* ini = ptr(r64(f));
    const char* he = ini;
    const V z = _mm_setzero_ps();
    st(f + 0x30, z);
    st(f + 0x20, z);
    w32(f, 0x60, 0);
    V nrm = z, sum = z;
    u32 n = 0;
    do {
        const char* prox = ptr(r64(he, 0x18));
        ++n;
        const V a = ld(ptr(r64(he)));
        const V b = ld(ptr(r64(prox)));
        sum = add(sum, a);
        const V t1 = mul(SH(b, 0xc9), SH(a, 0xd2));
        const V t2 = mul(SH(b, 0xd2), SH(a, 0xc9));
        nrm = add(nrm, sub(t2, t1));
        st(f + 0x20, nrm);
        st(f + 0x30, sum);
        w32(f, 0x60, n);
        he = prox;
    } while (he != ini);
    const V len2 = soma3(mul(nrm, nrm));
    st(f + 0x40, len2);
    if (msk(_mm_cmplt_ps(ld(G(0x14185ea30)), len2)) == 0xf) {
        nrm = _mm_div_ps(nrm, _mm_sqrt_ps(len2));
        st(f + 0x20, nrm);
    } else {
        st(f + 0x20, z);
        nrm = z;
    }
    const float inv = rf(G(0x140fce4fc)) / static_cast<float>(static_cast<std::int32_t>(n));
    const V cen = mul(_mm_set1_ps(inv), sum);
    st(f + 0x30, cen);
    st(f + 0x50, soma3(mul(cen, nrm)));
}

// 0x1401c5060: acumulador com decaimento por tick (global 0x1416f5250 -> relogio em +0x54).
u8 n_1c5060(char* s, float x2) {
    const u32 agora = r32(ptr(r64(G(0x1416f5250))), 0x54);
    if (agora - r32(s, 4) > 0x258u) {
        w32(s, 0, 0);
        w32(s, 4, 0);
        w32(s, 8, 0);
        w32(s, 0xc, 0);
        w32(s, 0x10, 0xa);
    } else {
        const u32 el = r32(s, 0xc) - r32(s, 8) + agora;
        w32(s, 0xc, el);
        if (el != 0) {
            const float q = static_cast<float>(static_cast<long long>(el)) * rf(G(0x140fe5bfc));
            std::int32_t n = _mm_cvttss_si32(_mm_set_ss(q));
            if (!(q >= 0.0f)) n--;
            std::int32_t feito = 0;
            if (n >= 4) {
                float v = rf(s);
                const float k = rf(G(0x140fe6820));
                u32 c = (static_cast<u32>(n - 4) >> 2) + 1;
                feito = static_cast<std::int32_t>(c * 4);
                for (; c; c--) v *= k;
                wf(s, 0, v);
            }
            if (feito < n) {
                float v = rf(s);
                const float k = rf(G(0x140fe6824));
                for (u32 c = static_cast<u32>(n - feito); c; c--) v *= k;
                wf(s, 0, v);
            }
            w32(s, 0xc, r32(s, 0xc) - static_cast<u32>(n) * 60u);
        }
    }
    w32(s, 8, agora);
    bool r = false;
    if (x2 > rf(G(0x140fcd9d4))) {
        float v = rf(s);
        if (x2 > v) {
            v *= rf(G(0x140fe6828));
            w32(s, 4, agora);
            wf(s, 0, x2);
            w32(s, 0xc, 0);
            r = x2 > v;
        }
    }
    const u32 c = r32(s, 0x10);
    if (c == 0) return r;
    w32(s, 0x10, c - 1);
    return 0;
}

// 0x140e63010: AABB dos pontos sob duas transformacoes, inflado por [rcx+0xc].
u64 n_e63010(const char* s, char* out, const char* a, const char* b) {
    const std::int64_t n = s32(s, 0x40);
    V mn = ld(G(0x14185ea00));
    V mx = sub(_mm_setzero_ps(), mn);
    if (n > 0) {
        const V a0 = ld(a), a1 = ld(a + 0x10), a3 = ld(a + 0x30), a2 = ld(a + 0x20);
        const char* p = ptr(r64(s, 0x20));
        const V b0 = ld(b), b1 = ld(b + 0x10), b3 = ld(b + 0x30), b2 = ld(b + 0x20);
        for (std::int64_t i = 0; i < n; i++, p += 16) {
            const V v = ld(p);
            const V x = SH(v, 0x00), y = SH(v, 0x55), zz = SH(v, 0xaa);
            const V ra = add(add(add(mul(y, a1), mul(a0, x)), mul(zz, a2)), a3);
            const V rb = add(add(add(mul(y, b1), mul(b0, x)), mul(zz, b2)), b3);
            mn = _mm_min_ps(mn, ra);
            mx = _mm_max_ps(mx, ra);
            mn = _mm_min_ps(mn, rb);
            mx = _mm_max_ps(mx, rb);
        }
    }
    const V raio = _mm_set1_ps(rf(s, 0xc));
    st(out, sub(mn, raio));
    st(out + 0x10, add(raio, mx));
    return reinterpret_cast<u64>(out);
}

// 0x140e03f40: hash combinado de 3 chaves de 128 bits (null -> default do global).
inline u64 fmix(u64 x) {
    x = ((x >> 33) ^ x) * 0xff51afd7ed558ccdull;
    x = ((x >> 33) ^ x) * 0xc4ceb9fe1a85ec53ull;
    return (x >> 33) ^ x;
}
u64 n_e03f40(char*, const char* o) {
    constexpr u64 K = 0x9e3779b9ull;
    const char* def = ptr(r64(G(0x141808a70)));
    auto parte = [&](int off_o, int off_def) {
        const char* p = ptr(r64(o, off_o));
        if (!p) p = ptr(r64(def, off_def));
        const u64 a = fmix(r64(p, 0x18)) + K;
        const u64 b = fmix(r64(p, 0x20));
        return (b + (a << 6) + K + (a >> 2)) ^ a;
    };
    const u64 h1 = parte(0x18, 0x18) + K;
    const u64 p2 = parte(0x28, 0x28);
    const u64 h2 = h1 ^ ((h1 >> 2) + (h1 << 6) + p2 + K);
    const u64 p3 = parte(0x20, 0x20);
    return ((h2 << 6) + p3 + K + (h2 >> 2)) ^ h2;
}

// 0x140e4ed10: marca pontos quase coincidentes (entradas de 0x40) e compacta a lista.
void n_e4ed10(char* l, const char* tol) {
    const std::int32_t n = s32(l, 8);
    if (n == 0) return;
    const V t = ld(tol);
    const V z = _mm_setzero_ps();
    if (msk(_mm_cmple_ps(t, z)) == 0xf) return;
    V mn = ld(G(0x14185ea00));
    V mx = sub(z, mn);
    if (n <= 0) {
        w32(l, 8, 0);
        return;
    }
    char* e = ptr(r64(l));
    for (std::int32_t i = 0; i < n; i++) {
        mn = _mm_min_ps(mn, ld(e + 0x40 * i));
        mx = _mm_max_ps(mx, ld(e + 0x40 * i));
    }
    const V eps = mul(sub(mx, mn), t);
    for (std::int32_t i = 0; i < n; i++) {
        if (e[0x40 * i + 0x30] != 0) continue;
        const V a = ld(e + 0x40 * i);
        for (std::int32_t j = i + 1; j < n; j++) {
            if (e[0x40 * j + 0x30] != 0) continue;
            const V d = sub(ld(e + 0x40 * j), a);
            const V ad = _mm_max_ps(sub(z, d), d);
            if ((msk(_mm_cmplt_ps(ad, eps)) & 7) == 7) e[0x40 * j + 0x30] = 1;
        }
    }
    std::int32_t m = 0;
    for (std::int32_t k = 0; k < n; k++) {
        if (e[0x40 * k + 0x30] != 0) continue;
        for (int q = 0; q < 0x40; q += 16) st(e + 0x40 * m + q, ld(e + 0x40 * k + q));
        m++;
    }
    w32(l, 8, static_cast<u32>(m));
}

// ---- handles de fisica: tabela global de mundos 0x14185eaf0 (preenchida em runtime) ----
inline char* mundo_de(u64 h) {
    const u64 i = h >> 48;
    if (i >= 0x80) return nullptr;
    return ptr(r64(G(0x14185eaf0), static_cast<std::int64_t>(8 * i)));
}
// entrada de junta (0xd0 bytes) valida p/ o handle
inline char* junta_de(char* w, u64 h) {
    const std::int32_t i = static_cast<std::int32_t>(h);
    if (i == -1 || i < 0 || i >= s32(w, 0x31c)) return nullptr;
    char* e = ptr(r64(w, 0x310)) + static_cast<std::int64_t>(i) * 0xd0;
    if (s32(e, 0x9c) != i) return nullptr;
    std::uint16_t g;
    std::memcpy(&g, e + 0xc0, 2);
    if (static_cast<std::uint16_t>(h >> 32) != g) return nullptr;
    return e;
}
inline void acorda(char* c, u32 zero) {
    const u8 f = r8u(c, 8);
    if (!(f & 1)) return;
    w32(c, 0x178, zero);
    const V z = _mm_setzero_ps();
    st(c + 0x30, z);
    w8(c, 8, f & 0xfe);
    st(c + 0x40, z);
    st(c + 0x130, z);
    st(c + 0x140, z);
}

// 0x140e4e7f0: muda o alvo de uma junta tipo 5 e acorda os 2 corpos.
void n_e4e7f0(u64 h, const char* v, std::int32_t flag) {
    char* w = mundo_de(h);
    if (!w) return;
    char* e = junta_de(w, h);
    if (!e) return;
    const std::int64_t cb = s32(e, 0xac);
    if (s32(e, 0x94) != 5) return;
    char* o = ptr(r64(w, 0x3b0)) + static_cast<std::int64_t>(s32(e, 0x98)) * 0x2e0;
    V d = sub(ld(o + 0x2a0), ld(v));
    d = mul(d, d);
    const V len = _mm_sqrt_ps(soma3(d));
    if (msk(_mm_cmplt_ps(ld(G(0x14185ea20)), len)) != 0xf) return;
    if (flag == 0) {
        acorda(ptr(r64(w, 0x250)) + static_cast<std::int64_t>(s32(e, 0xa0)) * 0x1a0, 0);
        acorda(ptr(r64(w, 0x250)) + cb * 0x1a0, 0);
    }
    st(o + 0x2a0, ld(v));
}

// 0x140e4e560: recalcula o angulo (2*atan aproximado) de uma junta tipo 4.
void n_e4e560(u64 h, const char* v, std::int32_t flag) {
    char* w = mundo_de(h);
    if (!w) return;
    char* e = junta_de(w, h);
    if (!e) return;
    const std::int64_t ca = s32(e, 0xa0);
    const std::int64_t cb = s32(e, 0xac);
    if (s32(e, 0x94) != 4) return;
    const V k = ld(G(0x14185ea70));
    char* o = ptr(r64(w, 0x390)) + static_cast<std::int64_t>(s32(e, 0x98)) * 0x2c0;
    V x6 = ld(v);
    const V q = ld(o + 0x10);
    const V q2 = SH(q, 0xd2), q3 = SH(q, 0xc9);
    const V t0 = mul(SH(k, 0xc9), q2);
    V t = add(sub(mul(SH(k, 0xd2), q3), t0), mul(SH(q, 0xff), k));
    const V u0 = mul(SH(t, 0xc9), q2);
    t = sub(mul(SH(t, 0xd2), q3), u0);
    t = mul(add(add(t, t), k), x6);
    x6 = SH(x6, 0xff);
    const float c = _mm_cvtss_f32(x6);
    const float d = _mm_cvtss_f32(soma3(t));
    float x2 = 0.0f;
    if (!(c < 0.0f || c > 0.0f)) {  // ucomiss: igual ou nao-ordenado
        if (d > 0.0f)
            x2 = rf(G(0x140fce504));
        else if (d < 0.0f || d > 0.0f)
            x2 = rf(G(0x140fce51c));
    } else {
        const float um = rf(G(0x140fce4fc));
        float x3 = d / c;
        float x0 = x3;
        const float mod = _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(x3), ld(G(0x140fcd9e0))));
        const float k28 = rf(G(0x1412046f0));
        const float pi = rf(G(0x140fce508));
        if (!(mod >= um)) {
            x0 *= k28;
            x0 *= x3;
            x0 += um;
            x3 /= x0;
            if (c >= 0.0f)
                x2 = x3;
            else if (d >= 0.0f)
                x2 = x3 + pi;
            else
                x2 = x3 - pi;
        } else {
            float x1 = x3 * x3;
            x3 = rf(G(0x140fce504));
            x1 += k28;
            x0 /= x1;
            x3 -= x0;
            if (d >= 0.0f)
                x2 = x3;
            else
                x2 = x3 - pi;
        }
    }
    x2 += x2;
    const float ant = rf(o, 0x2a8);
    if (!(x2 < ant || x2 > ant)) return;
    if (flag == 0) {
        acorda(ptr(r64(w, 0x250)) + ca * 0x1a0, 0);
        acorda(ptr(r64(w, 0x250)) + cb * 0x1a0, 0);
    }
    wf(o, 0x2a8, x2);
}

// 0x140e41cc0: aplica impulso v no ponto p de um corpo (velocidade linear + angular).
void n_e41cc0(u64 h, const char* v, const char* p, std::int32_t flag) {
    char* w = mundo_de(h);
    if (!w) return;
    const std::int32_t i = static_cast<std::int32_t>(h);
    if (i == -1 || i < 0 || i >= s32(w, 0x25c)) return;
    char* c = ptr(r64(w, 0x250)) + static_cast<std::int64_t>(i) * 0x1a0;
    if (s32(c, 0) != i) return;
    std::uint16_t g;
    std::memcpy(&g, c + 0x188, 2);
    if (static_cast<std::uint16_t>(h >> 32) != g) return;
    const V inf = ld(G(0x14185eac0));
    if (msk(_mm_cmpeq_ps(_mm_and_ps(ld(v), inf), inf)) & 7) return;
    if (msk(_mm_cmpeq_ps(_mm_and_ps(ld(p), inf), inf)) & 7) return;
    if (flag == 0) acorda(c, 0);
    if (r8u(c, 8) & 1) return;
    st(c + 0x30, add(mul(_mm_set1_ps(rf(c, 0x164)), ld(v)), ld(c + 0x30)));
    const V q = ld(c + 0x10);
    const V f = ld(v);
    const V r = sub(ld(p), ld(c + 0x50));
    const V q6 = SH(q, 0xd2), q5 = SH(q, 0xc9), qw = SH(q, 0xff);
    const V m1 = mul(SH(f, 0xc9), SH(r, 0xd2));
    const V tq = sub(mul(SH(f, 0xd2), SH(r, 0xc9)), m1);
    V a = mul(SH(tq, 0xd2), q5);
    V b = add(sub(mul(SH(tq, 0xc9), q6), a), mul(qw, tq));
    a = mul(SH(b, 0xd2), q5);
    b = sub(mul(SH(b, 0xc9), q6), a);
    b = add(add(b, b), tq);
    const V l = add(add(mul(SH(b, 0x55), ld(c + 0x100)), mul(SH(b, 0x00), ld(c + 0xf0))),
                    mul(SH(b, 0xaa), ld(c + 0x110)));
    const V ql = mul(qw, l);
    V m = mul(SH(l, 0xc9), q6);
    V n = add(sub(mul(SH(l, 0xd2), q5), m), ql);
    m = mul(SH(n, 0xd2), q5);
    n = mul(SH(n, 0xc9), q6);
    m = sub(m, n);
    m = add(add(m, m), l);
    st(c + 0x40, add(m, ld(c + 0x40)));
}

// 0x140e99f70: escala tabela int16[64] pela qualidade [rcx+8] (quantizacao JPEG).
void n_e99f70(const char* o, char* out, const char* in) {
    const std::int32_t n = s32(o, 8);
    const std::int32_t q = n < 0x32 ? 0x1388 / n
                                    : static_cast<std::int32_t>((0x64u - static_cast<u32>(n)) * 2u);
    const u64 od = reinterpret_cast<u64>(out), id = reinterpret_cast<u64>(in);
    if (s32(G(0x141415068)) >= 2 && (od > id + 0x7e || od + 0xfc < id)) {
        const char* c5 = G(0x14120ad60);
        const char* c4 = G(0x14120ad70);
        const char* mx = G(0x140fc77d0);
        const char* mn = G(0x14106b090);
        for (int i = 0; i < 64; i++) {
            std::int16_t s;
            std::memcpy(&s, in + 2 * i, 2);
            const int l = i & 3;
            const std::int32_t v = static_cast<std::int32_t>(
                static_cast<u32>(static_cast<std::int32_t>(s)) * static_cast<u32>(q) + r32(c5, 4 * l));
            const long long pr = static_cast<long long>(v) * s32(c4, (l & 1) ? 8 : 0);
            std::int32_t d = static_cast<std::int32_t>(static_cast<u64>(pr) >> 32) >> 5;
            d = static_cast<std::int32_t>(static_cast<u32>(d) + (static_cast<u32>(d) >> 31));
            d = std::max(d, s32(mn, 4 * l));
            d = std::min(d, s32(mx, 4 * l));
            w32(out, 4 * i, static_cast<u32>(d));
        }
        return;
    }
    for (int i = 0; i < 64; i++) {
        std::int16_t s;
        std::memcpy(&s, in + 2 * i, 2);
        const std::int32_t v = static_cast<std::int32_t>(
            static_cast<u32>(static_cast<std::int32_t>(s)) * static_cast<u32>(q) + 0x32u);
        std::int32_t d = static_cast<std::int32_t>((static_cast<long long>(v) * 0x51eb851f) >> 32) >> 5;
        d = static_cast<std::int32_t>(static_cast<u32>(d) + (static_cast<u32>(d) >> 31));
        const std::int32_t a = d > 1 ? d : 1;
        w32(out, 4 * i, static_cast<u32>(a < 0xff ? a : 0xff));
    }
}

// 0x140aad920: "twist" do MT19937 (estado em [rcx], indice em +0x9c0).
void n_aad920(char* s) {
    auto M = [&](int i) { return r32(s, 4 * i); };
    int i = 0;
    if (s32(G(0x141415068)) >= 2) {
        const char* alto = G(0x140fcd9e0);
        const char* bit = G(0x140fce530);
        const char* mag = G(0x14115f6c0);
        const char* um = G(0x14106b090);
        for (; i < 224; i++) {
            const int l = 4 * (i & 3);
            const u32 y = (M(i + 1) & r32(alto, l)) | (M(i) & r32(bit, l));
            w32(s, 4 * i, ((y & r32(um, l)) * r32(mag, l)) ^ M(i + 397) ^ (y >> 1));
        }
    }
    auto y_de = [](u32 a, u32 b) { return ((a ^ b) & 0x7fffffffu) ^ a; };
    do {
        const u32 y = y_de(M(i), M(i + 1));
        w32(s, 4 * i, ((y & 1) * 0x9908b0dfu) ^ M(i + 397) ^ (y >> 1));
        i++;
    } while (i < 227);
    for (int j = 227; j < 623; j++) {
        const u32 y = y_de(M(j), M(j + 1));
        w32(s, 4 * j, ((y & 1) * 0x9908b0dfu) ^ M(j - 227) ^ (y >> 1));
    }
    const u32 y = y_de(M(623), M(0));
    w32(s, 0x9c0, 0);
    w32(s, 0x9bc, ((y & 1) * 0x9908b0dfu) ^ M(396) ^ (y >> 1));
}

// 0x14062fae0: find() em hashmap encadeado; devolve iterador {no, bucket, fim}.
inline u64 fmix32(u32 v) {
    u64 x = static_cast<u64>(v) * 0xff51afd7ed558ccdull;
    x = ((x >> 33) ^ x) * 0xc4ceb9fe1a85ec53ull;
    return (x >> 33) ^ x;
}
u64 n_62fae0(const char* m, char* out, const char* k) {
    constexpr u64 K = 0x9e3779b9ull;
    char* tab = ptr(r64(m, 8));
    if (!tab) {
        const u64 fim = r64(m) << 3;
        w64(out, 8, fim);
        w64(out, 0x10, fim);
        w64(out, 0, 0);
        return reinterpret_cast<u64>(out);
    }
    const char* k18 = ptr(r64(k, 0x18));
    const char* def = ptr(r64(G(0x141808780)));
    const u32 k24 = r32(k, 0x24);
    u64 h = fmix32(k24) + K;
    const char* g = k18 ? k18 : ptr(r64(def, 0x18));
    const u64 a = fmix32(r32(g, 0x18)) + K;
    const u32 k20 = r32(k, 0x20);
    const u64 b = (fmix32(r32(g, 0x1c)) + (a << 6) + K + (a >> 2)) ^ a;
    h ^= (h >> 2) + (h << 6) + b + K;
    const u64 n = r64(m);
    u64 idx = (fmix32(k20) + (h >> 2) + K + (h << 6)) ^ h;
    idx &= n - 1;
    char* balde = tab + 8 * idx;
    char* elo = balde;
    for (char* no = ptr(r64(elo)); no; no = ptr(r64(no))) {
        if (k24 == r32(no, 0x2c)) {
            const char* x = ptr(r64(no, 0x20));
            if (!x) x = ptr(r64(def, 0x18));
            const char* y = k18 ? k18 : ptr(r64(def, 0x18));
            if (r32(y, 0x18) == r32(x, 0x18) && r32(y, 0x1c) == r32(x, 0x1c) && k20 == r32(no, 0x28)) break;
        }
        elo = no;
    }
    const u64 achou = r64(elo);
    char* fim = tab + 8 * n;
    w64(out, 0, achou);
    w64(out, 8, reinterpret_cast<u64>(achou ? balde : fim));
    w64(out, 0x10, reinterpret_cast<u64>(fim));
    return reinterpret_cast<u64>(out);
}

// 0x140eb4f30: integra/rotaciona um transform (quaternion + translacao), tudo escalar.
void n_eb4f30(char* out, const char* in, float a2, float a3) {
    const float g1 = rf(G(0x1413e0c40)), g2 = rf(G(0x1413e0c44)), g3 = rf(G(0x1413e0c48));
    const float x = rf(in, 0), y = rf(in, 4), z = rf(in, 8), w = rf(in, 0xc);
    float x8 = y * g3;
    x8 -= z * g2;
    x8 += w * g1;
    float x13 = z * g1;
    x13 -= x * g3;
    x13 += w * g2;
    float x7 = x * g2;
    x7 -= y * g1;
    x7 += w * g3;
    float x3 = x * g1;
    x3 += y * g2;
    x3 += z * g3;
    float x4 = x8 * z;
    float x5 = x7 * y;
    x5 -= x13 * z;
    x5 += x * x3;
    x5 += x8 * w;
    x4 -= x7 * x;
    x5 *= a3;
    x4 += y * x3;
    x4 += x13 * w;
    x4 *= a3;
    x13 *= x;
    x13 -= x8 * y;
    x13 += z * x3;
    x13 += x7 * w;
    const float t0 = rf(in, 0x10) - x5;
    const float t1 = rf(in, 0x14) - x4;
    float t2 = rf(in, 0x18);
    x13 *= a3;
    wf(out, 0, t0);
    t2 -= x13;
    wf(out, 4, t1);
    wf(out, 8, t2);
    x13 += rf(in, 0x18);
    x5 += rf(in, 0x10);
    x4 += rf(in, 0x14);
    wf(out, 0x18, a2);
    wf(out, 0x14, x13);
    wf(out, 0xc, x5);
    wf(out, 0x10, x4);
}

// parte comum dos 2 testes de aresta x aresta (SAT)
inline V eixo_sat(const char* t, V ea, V eb) {
    const V d = add(add(mul(SH(eb, 0x55), ld(t + 0x10)), mul(SH(eb, 0x00), ld(t))),
                    mul(SH(eb, 0xaa), ld(t + 0x20)));
    const V m = mul(SH(d, 0xc9), SH(ea, 0xd2));
    return sub(mul(SH(d, 0xd2), SH(ea, 0xc9)), m);
}
inline V transforma(const char* t, V p) {
    return add(add(add(mul(SH(p, 0x00), ld(t)), mul(SH(p, 0x55), ld(t + 0x10))),
                   mul(SH(p, 0xaa), ld(t + 0x20))),
               ld(t + 0x30));
}

// 0x140e82d90: separacao no eixo aresta x aresta entre dois cascos.
void n_e82d90(const char* t, char* out, const char* par) {
    w32(out, 0x10, r32(par, 0));
    w32(out, 0x14, r32(par, 4));
    w32(out, 0x18, 3);
    const char* a = ptr(r64(t, 0x80));
    const std::int64_t i = s32(par, 0), j = s32(par, 4);
    const char* va = ptr(r64(a, 0x20));
    const char* ea = ptr(r64(a, 0x38)) + i * 4;
    const char* b = ptr(r64(t, 0x88));
    const char* eb = ptr(r64(b, 0x38)) + j * 4;
    const char* vb = ptr(r64(b, 0x20));
    const V p = ld(va + 16 * r8u(ea, 1));
    const V q = ld(vb + 16 * r8u(eb, 1));
    const std::int64_t da = static_cast<std::int8_t>(ea[0]);
    const std::int64_t db = static_cast<std::int8_t>(eb[0]);
    const V d1 = sub(ld(va + 16 * r8u(ea, da * 4 + 1)), p);
    const V d2 = sub(ld(vb + 16 * r8u(eb, db * 4 + 1)), q);
    V n = eixo_sat(t, d1, d2);
    const V len2 = soma3(mul(n, n));
    const V z = _mm_setzero_ps();
    if (msk(_mm_cmplt_ps(ld(G(0x14185ea30)), len2)) != 0xf) {
        st(out, sub(z, ld(G(0x14185ea00))));
        return;
    }
    const V inv = rsqrt_nr(ld(G(0x14185e9c0)), len2);
    const V rel = sub(p, ld(a + 0x10));
    n = mul(n, inv);
    if (msk(_mm_cmplt_ps(soma3(mul(rel, n)), z)) == 0xf) n = sub(z, n);
    const V s = mul(sub(transforma(t, q), p), n);
    st(out, sub(soma3(s), ld(t + 0x90)));
}

// 0x140e7c2f0: idem, aresta de triangulo x casco; devolve eixo e separacao.
u64 n_e7c2f0(const char* t, char* eixo, char* out, const char* par) {
    w32(out, 0x10, r32(par, 0));
    w32(out, 0x14, r32(par, 4));
    w32(out, 0x18, 3);
    const char* b = ptr(r64(t, 0x88));
    const std::int64_t j = s32(par, 4);
    const char* tri = ptr(r64(t, 0x80));
    const std::int32_t i = s32(par, 0);
    const char* eb = ptr(r64(b, 0x38)) + j * 4;
    const char* vb = ptr(r64(b, 0x20));
    const V p = ld(tri + 16 * static_cast<std::int64_t>(i));
    const V q = ld(vb + 16 * r8u(eb, 1));
    const std::int32_t i1 = static_cast<std::int32_t>(static_cast<u32>(i) + 1u);
    const std::int32_t k = i1 % 3;
    const V d1 = sub(ld(tri + 16 * static_cast<std::int64_t>(k)), p);
    const std::int64_t db = static_cast<std::int8_t>(eb[0]);
    const V d2 = sub(ld(vb + 16 * r8u(eb, db * 4 + 1)), q);
    V n = eixo_sat(t, d1, d2);
    const V len2 = soma3(mul(n, n));
    const V z = _mm_setzero_ps();
    if (msk(_mm_cmplt_ps(ld(G(0x14185ea30)), len2)) != 0xf) {
        const V m = sub(z, ld(G(0x14185ea00)));
        st(eixo, z);
        st(out, m);
        return reinterpret_cast<u64>(eixo);
    }
    const V inv = rsqrt_nr(ld(G(0x14185e9c0)), len2);
    const V rel = sub(p, ld(tri + 0x70));
    n = mul(n, inv);
    if (msk(_mm_cmplt_ps(soma3(mul(rel, n)), z)) == 0xf) n = sub(z, n);
    st(eixo, n);
    const V s = mul(sub(transforma(t, q), p), n);
    st(out, sub(soma3(s), ld(t + 0x90)));
    return reinterpret_cast<u64>(eixo);
}

// 0x140e60be0: escala vertices do casco e recalcula o plano de cada face.
void n_e60be0(const char* h, const char* esc) {
    for (std::int32_t i = 0; i < s32(h, 0x40); i++) {
        char* v = ptr(r64(h, 0x20)) + 16 * i;
        st(v, mul(ld(v), ld(esc)));
    }
    if (s32(h, 0x44) <= 0) return;
    const float um = rf(G(0x140fce4fc));
    std::int32_t f = 0;
    do {
        const char* face = ptr(r64(h, 0x30));
        const char* ar_ = ptr(r64(h, 0x38));
        const char* vs = ptr(r64(h, 0x20));
        const u32 e0 = r8u(face, f);
        u32 e = e0, n = 0;
        V nrm = _mm_setzero_ps(), sum = _mm_setzero_ps();
        do {
            const u32 cur = e;
            ++n;
            e = r8u(ar_, 4 * cur + 3);
            const V a = ld(vs + 16 * r8u(ar_, 4 * cur + 1));
            const V b = ld(vs + 16 * r8u(ar_, 4 * e + 1));
            sum = add(sum, a);
            const V t1 = mul(SH(b, 0xc9), SH(a, 0xd2));
            nrm = add(nrm, sub(mul(SH(b, 0xd2), SH(a, 0xc9)), t1));
        } while (e != e0);
        const V len2 = soma3(mul(nrm, nrm));
        if (msk(_mm_cmplt_ps(ld(G(0x14185ea30)), len2)) == 0xf && n != 0) {
            nrm = mul(nrm, rsqrt_nr(ld(G(0x14185e9c0)), len2));
            const float inv = um / static_cast<float>(static_cast<std::int32_t>(n));
            st(ptr(r64(h, 0x28)) + 16 * f, nrm);
            char* pl = ptr(r64(h, 0x28)) + 16 * f;
            const V d = soma3(mul(mul(_mm_set1_ps(inv), sum), nrm));
            V r = SH(ld(pl), 0x27);
            r = _mm_move_ss(r, d);
            st(pl, SH(r, 0x27));
        }
        f++;
    } while (f < s32(h, 0x44));
}

// 0x140e59010: raio x triangulo (rcx+0x10/0x20/0x30), com t maximo no 5o arg.
u8 n_e59010(const char* tr, char* out, const char* org, const char* fim, const char* tmax) {
    const V o = ld(org);
    V a = ld(tr + 0x30), b = ld(tr + 0x20);
    const V c = ld(tr + 0x10);
    const V ao = sub(a, o), bo = sub(b, o), co = sub(c, o);
    const V d = sub(ld(fim), o);
    const V a2 = SH(ao, 0xc9), a3 = SH(ao, 0xd2);
    const V b4 = SH(bo, 0xd2), b6 = SH(bo, 0xc9);
    const V c8 = SH(co, 0xd2), c1 = SH(co, 0xc9);
    V x7 = sub(mul(b4, a2), mul(b6, a3));
    const V x1 = mul(c1, b4);
    const V x0 = mul(c8, a2);
    V x5 = mul(c1, a3);
    V x8 = mul(c8, b6);
    x7 = mul(x7, d);
    x8 = sub(x8, x1);
    x5 = sub(x5, x0);
    const V s3 = soma3(x7);
    const V s1 = soma3(mul(x5, d));
    const V s2 = soma3(mul(x8, d));
    const V z = _mm_setzero_ps();
    const V menor = _mm_min_ps(_mm_min_ps(s3, s1), s2);
    if (msk(_mm_cmplt_ps(menor, z)) == 0xf) return 0;
    a = sub(a, c);
    b = sub(b, c);
    const V m = mul(SH(a, 0xc9), SH(b, 0xd2));
    const V n = sub(mul(SH(a, 0xd2), SH(b, 0xc9)), m);
    const V den = sub(z, soma3(mul(n, d)));
    if (msk(_mm_cmplt_ps(den, ld(G(0x14185ea20)))) == 0xf) return 0;
    const V num = sub(z, soma3(mul(n, co)));
    if (msk(_mm_cmple_ps(z, num)) != 0xf) return 0;
    if (msk(_mm_cmple_ps(num, mul(den, ld(tmax)))) != 0xf) return 0;
    V r = _mm_rcp_ps(den);
    const V rr = mul(mul(r, r), den);
    r = sub(add(r, r), rr);
    const V nn = mul(n, n);
    st(out + 0x20, mul(r, num));
    const V inv = rsqrt_nr(ld(G(0x14185e9c0)), soma3(nn));
    st(out, mul(inv, n));
    return 1;
}

// 0x1409260d0: UTF-16 -> UTF-8. modo: 0 ignora, 1 troca por `sub`, 3 falha.
u8 n_9260d0(const char* src, char* dst, char* n, std::int32_t modo, u8 subst) {
    w64(n, 0, 0);
    const u8 flag = r8u(G(0x1418080bc));
    const u64 len = r64(src, 8);
    if (len == 0) return 1;
    auto unidade = [&](u64 k) {
        std::uint16_t v;
        std::memcpy(&v, ptr(r64(src)) + 2 * k, 2);
        return static_cast<u32>(v);
    };
    auto poe = [&](u32 b) {
        dst[r64(n)] = static_cast<char>(b);
        w64(n, 0, r64(n) + 1);
    };
    enum Acao { IGNORA, TROCA, FALHA, SEGUE };
    auto trata = [&]() {
        if (modo == 0) return IGNORA;
        if (modo == 1) return TROCA;
        if (modo == 3) return FALHA;
        while (*static_cast<volatile const u8*>(&flag) != 0) {
        }
        return SEGUE;
    };
#define ERRO_UTF()                     \
    do {                               \
        const Acao ac = trata();       \
        if (ac == FALHA) return 0;     \
        if (ac == TROCA) poe(subst);   \
        if (ac != SEGUE) goto proximo; \
    } while (0)
    for (u64 i = 0; i < len;) {
        u32 cp = unidade(i);
        ++i;
        if ((cp & 0xf800) == 0xd800) {
            if (cp & 0x400) ERRO_UTF();  // surrogate baixo solto
            if (!(i < len)) {
                ERRO_UTF();
                return 0;
            }
            const u32 d = unidade(i);
            if ((d & 0xfc00) == 0xdc00)
                ++i;
            else
                ERRO_UTF();
            cp = (cp << 10) + 0xfca02400u + d;
        }
        if (!(cp <= 0xd7ff || cp - 0xe000 <= 0x101fff)) ERRO_UTF();
        {
            u32 v = cp, q = 1;
            if (cp == 0) {
                ERRO_UTF();
            } else if (cp <= 0x7f) {
            } else if (cp <= 0x7ff) {
                v = ((cp | 0x203000u) >> 6) | ((cp & 0x3f) << 8);
                q = 2;
            } else if (cp <= 0xffff) {
                v = (((((cp & 0x3f) << 14) | (cp & 0xfc0)) | 0x202038u) << 2) | (cp >> 12);
                q = 3;
            } else if (cp <= 0x10ffff) {
                u32 c = (((cp & 0x3f) << 14) | (cp & 0xfc0)) << 10;
                c |= ((cp & 0x3f000u) | (cp >> 14)) >> 4;
                v = c | 0x808080f0u;
                q = 4;
            } else {
                if (modo == 1) poe(subst);
                if (modo == 3) return 0;
                goto proximo;
            }
            for (; q; q--) {
                poe(v);
                v >>= 8;
            }
        }
    proximo:;
    }
    return 1;
#undef ERRO_UTF
}

// 0x14018afe0: quaternion que leva o vetor a ao vetor b.
void n_18afe0(char* out, const char* a, const char* b) {
    auto f = [](float v) { return _mm_set_ss(v); };
    auto raiz = [&](float v) { return _mm_cvtss_f32(_mm_sqrt_ss(f(v))); };
    const float um = rf(G(0x140fce4fc)), eps = rf(G(0x140fcd918));
    float bx = rf(b, 0), by = rf(b, 4), bz = rf(b, 8);
    float ax = rf(a, 0), ay = rf(a, 4), az = rf(a, 8);
    float la = raiz((ay * ay + ax * ax) + az * az);
    float lb = 0.0f;
    if (la > eps) {
        const float k = um / la;
        ax *= k;
        ay *= k;
        az *= k;
    } else {
        la = 0.0f;
    }
    const float t = raiz((by * by + bx * bx) + bz * bz);
    if (t > eps) {
        lb = t;
        const float k = um / t;
        bx *= k;
        by *= k;
        bz *= k;
    }
    auto copia = [&](u64 g, int q) {
        for (int i = 0; i < q; i++) wf(out, 4 * i, rf(G(g), 4 * i));
    };
    if (!(la >= eps) || !(lb >= eps)) {
        copia(0x1413e0b70, 4);
        return;
    }
    float d = (ax * bx + ay * by) + az * bz;
    if (d > rf(G(0x140fd1c84))) {
        copia(0x1413e0b70, 4);
        return;
    }
    if (!(d >= rf(G(0x140fd1c90)))) {
        copia(0x1413e0c40, 3);
        w32(out, 0xc, 0);
        return;
    }
    d += d;
    d += rf(G(0x140fd1c88));
    const float cx = ay * bz - az * by;
    const float cz = ax * by - bx * ay;
    const float cy = bx * az - ax * bz;
    if (d >= eps) {
        float s = raiz(d);
        const float k = um / s;
        s *= rf(G(0x140fce4f4));
        wf(out, 0, k * cx);
        wf(out, 4, k * cy);
        wf(out, 8, k * cz);
        wf(out, 0xc, s);
        return;
    }
    wf(out, 0, cx);
    wf(out, 4, cy);
    wf(out, 8, cz);
    const float l = raiz((cx * cx + cy * cy) + cz * cz);
    if (l > eps) {
        const float k = um / l;
        wf(out, 4, k * cy);
        wf(out, 0, cx * k);
        wf(out, 8, cz * k);
    }
    w32(out, 0xc, 0);
}

// ---- deblocking 8 linhas: s[10] = amostras atraves da borda ----
inline void atividade(const int* s, std::int32_t* acc0, std::int32_t* acc1, int& r9, int& r8) {
    r9 = 0;
    r8 = 0;
    for (int i = 0; i < 4; i++) {
        r9 += std::abs(s[i + 1] - s[i]);
        r8 += std::abs(s[5 + i] - s[6 + i]);
    }
    char* p0 = reinterpret_cast<char*>(acc0);
    char* p1 = reinterpret_cast<char*>(acc1);
    w32(p0, 0, r32(p0) + static_cast<u32>(r9 < 0xff ? r9 : 0xff));
    w32(p1, 0, r32(p1) + static_cast<u32>(r8 < 0xff ? r8 : 0xff));
}
inline void filtra(const int* s, int* o) {
    o[0] = (s[4] + 3 * s[0] + 2 * (s[1] + 2) + s[3] + s[2]) >> 3;
    o[1] = (s[5] + 2 * (s[0] + 2 + s[2]) + s[1] + s[4] + s[3]) >> 3;
    o[2] = (s[6] + 2 * (s[3] + 2) + s[2] + s[0] + s[1] + s[5] + s[4]) >> 3;
    o[3] = (s[6] + 2 * (s[4] + 2) + s[7] + s[2] + s[3] + s[1] + s[5]) >> 3;
    o[4] = (s[6] + 2 * (s[5] + 2) + s[8] + s[7] + s[2] + s[3] + s[4]) >> 3;
    o[5] = (s[8] + 4 + 2 * s[6] + s[9] + s[7] + s[3] + s[5] + s[4]) >> 3;
    o[6] = (s[8] + 2 * (s[9] + 2 + s[7]) + s[6] + s[5] + s[4]) >> 3;
    o[7] = (s[7] + 3 * s[9] + 2 * (s[8] + 2) + s[6] + s[5]) >> 3;
}

// 0x140dc0b40: deblock forte no lugar (borda vertical), soma atividade em acc[0..1].
void n_dc0b40(char* p, std::int32_t passo, std::int32_t alfa, std::int32_t lim, char* acc) {
    for (int l = 0; l < 8; l++, p += passo) {
        int s[10], o[8], r9, r8;
        for (int k = 0; k < 10; k++) s[k] = r8u(p, k - 1);
        atividade(s, reinterpret_cast<std::int32_t*>(acc),
                  reinterpret_cast<std::int32_t*>(acc + 4), r9, r8);
        if (r9 >= lim || r8 >= lim || s[5] - s[4] >= alfa || s[4] - s[5] >= alfa) continue;
        filtra(s, o);
        for (int k = 0; k < 8; k++) w8(p, k, static_cast<u32>(o[k]));
    }
}

// 0x140dc06a0: idem p/ borda horizontal, de src (passo ss) p/ dst (passo ds).
void n_dc06a0(char* dst, std::int32_t ds, const char* src, std::int32_t ss, std::int32_t alfa, std::int32_t lim,
              std::int32_t* acc0, std::int32_t* acc1) {
    const std::int64_t d = ds, st_ = ss;
    for (int c = 0; c < 8; c++) {
        int s[10], o[8], r9, r8;
        for (int k = 0; k < 10; k++) s[k] = r8u(src, c + k * st_);
        atividade(s, acc0, acc1, r9, r8);
        if (r9 >= lim || r8 >= lim || s[5] - s[4] >= alfa || s[4] - s[5] >= alfa)
            for (int k = 0; k < 8; k++) o[k] = s[k + 1];
        else
            filtra(s, o);
        for (int k = 0; k < 8; k++) dst[c + k * d] = static_cast<char>(o[k]);
    }
}

// 0x140e66340: AABB de um heightfield (amostras int16 de 6 bytes) transformado.
u64 n_e66340(const char* h, char* out, const char* m) {
    V mn = ld(G(0x14185ea00));
    V mx = sub(_mm_setzero_ps(), mn);
    const std::int32_t lin = s32(h, 0x18);
    if (lin > 0) {
        const std::int64_t col = s32(h, 0x1c);
        const float dz = rf(h, 0x20);
        for (std::int32_t i = 0; i < lin; i++) {
            const float x = static_cast<float>(i) * dz;
            for (std::int32_t j = 0; j < col; j++) {
                const char* am = ptr(r64(h, 0x30)) + 6 * static_cast<std::int64_t>(
                                     static_cast<std::int32_t>(j + static_cast<std::int32_t>(col) * i));
                std::int16_t a;
                std::memcpy(&a, am, 2);
                const float y = static_cast<float>(j) * dz;
                const float z = static_cast<float>(a) * rf(h, 0x28) + rf(h, 0x24);
                const V r = add(add(add(mul(_mm_set1_ps(y), ld(m + 0x10)), mul(_mm_set1_ps(x), ld(m))),
                                    mul(_mm_set1_ps(z), ld(m + 0x20))),
                                ld(m + 0x30));
                mn = _mm_min_ps(mn, r);
                mx = _mm_max_ps(mx, r);
            }
        }
    }
    const V raio = _mm_set1_ps(rf(h, 0xc));
    st(out, sub(mn, raio));
    st(out + 0x10, add(raio, mx));
    return reinterpret_cast<u64>(out);
}

// ---- setups + casos ----

// globais vetoriais de runtime (BSS) lidos pelas rotinas de fisica
void arma_simd(Rng& r) {
    arma_vec(r, 0x14185e9c0, 0.5f);
    arma_vec(r, 0x14185e9d0, 3.402823466e38f);
    arma_vec(r, 0x14185ea00, 3.402823466e38f);
    arma_vec(r, 0x14185ea20, 1.1920929e-7f);
    arma_vec(r, 0x14185ea30, 1.0e-12f);
    arma_vec(r, 0x14185ea70, 1.0f);
}

constexpr int W = 0x000, JU = 0x400, OB = 0x800, CO = 0x1000, AV = 0x1800, AP = 0x1840;
constexpr int kFis = 0x1900;

// monta mundo/juntas/corpos e devolve o handle
u64 monta_mundo(Rng& r, char* b) {
    enche(r, b, kFis);
    const u32 wi = static_cast<u32>(r.g() % 3) * 63;
    std::memset(G(0x14185eaf0), 0, 0x80 * 8);
    if (r.g() % 16) w64(G(0x14185eaf0), static_cast<int>(8 * wi), end_w(W));
    w64(b, W + 0x250, end_w(CO));
    w32(b, W + 0x25c, 3);
    w64(b, W + 0x310, end_w(JU));
    w32(b, W + 0x31c, 3);
    w64(b, W + 0x390, end_w(OB));
    w64(b, W + 0x3b0, end_w(OB));
    const u32 idx = static_cast<u32>(r.g() % 3);
    const u32 ger = static_cast<u32>(r.g() & 0xffff);
    for (int k = 0; k < 3; k++) {
        const int e = JU + k * 0xd0;
        w32(b, e + 0x9c, (r.g() % 8) ? static_cast<u32>(k) : 7u);
        w16(b, e + 0xc0, (r.g() % 8) ? ger : ger + 1);
        w32(b, e + 0x94, 4 + static_cast<u32>(r.g() % 2));
        w32(b, e + 0x98, static_cast<u32>(r.g() % 2));
        w32(b, e + 0xa0, static_cast<u32>(r.g() % 3));
        w32(b, e + 0xac, static_cast<u32>(r.g() % 3));
        const int c = CO + k * 0x1a0;
        w32(b, c, (r.g() % 8) ? static_cast<u32>(k) : 9u);
        w16(b, c + 0x188, (r.g() % 8) ? ger : ger + 1);
        w8(b, c + 8, static_cast<u32>(r.g() & 0xff));
    }
    u64 h = (static_cast<u64>(wi) << 48) | (static_cast<u64>(ger) << 32) | idx;
    if (r.g() % 16 == 0) h = (h & ~0xffffffffull) | ((r.g() & 1) ? 0xffffffffull : (r.g() & 0x80000007ull));
    if (r.g() % 32 == 0) h |= 0x80ull << 48;
    return h;
}

void casos_a(long N, u64 seed) {
    static u64 h;
    static float f2, f3;
    static std::int32_t flag;

    testa("e134d0", N, seed, 0x600, true,
          [](Rng& r, char* b) {
              enche(r, b, 0x600);
              // 0x000 elo; 0x010 chave; 0x100.. 4 nos; 0x300 default; 0x400.. 4 objetos
              auto obj = [&] { return (r.g() % 3) ? end_w(0x400 + 0x30 * static_cast<int>(r.g() % 4)) : 0ull; };
              for (int k = 0; k < 4; k++) {
                  w64(b, 0x400 + 0x30 * k + 0x18, r.g() % 2);
                  w64(b, 0x400 + 0x30 * k + 0x20, r.g() % 8 == 0);
              }
              const int n = static_cast<int>(r.g() % 5);
              w64(b, 0, n ? end_w(0x100) : 0);
              for (int k = 0; k < n; k++) {
                  const int no = 0x100 + 0x40 * k;
                  w64(b, no, k + 1 < n ? end_w(no + 0x40) : 0);
                  w64(b, no + 0x20, obj());
                  w64(b, no + 0x28, obj());
                  w64(b, no + 0x30, obj());
              }
              for (int off = 0x18; off <= 0x28; off += 8) {
                  w64(b, 0x10 + off, obj());
                  w64(b, 0x300 + off, end_w(0x400 + 0x30 * static_cast<int>(r.g() % 4)));
              }
              w64(G(0x141808a70), 0, end_w(0x300));
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*, void*)>(ar.at(0x140e134d0))(nullptr, m, m + 0x10); },
          [](char* m) { return n_e134d0(nullptr, m, m + 0x10); });

    testa("e683f0", N, seed, 0x300, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x300);
              arma_simd(r);
              w32(b, 0x8c, static_cast<u32>(static_cast<int>(r.g() % 8) - 1));
              w64(b, 0x78, end_w(0x100));
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*, void*)>(ar.at(0x140e683f0))(m, m + 0xa0, m + 0x200); },
          [](char* m) { return n_e683f0(m, m + 0xa0, m + 0x200); });

    testa("e4f130", N, seed, 0x400, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x400);
              arma_simd(r);
              const int n = 1 + static_cast<int>(r.g() % 6);
              w64(b, 0, end_w(0x100));
              for (int k = 0; k < n; k++) {
                  w64(b, 0x100 + 0x20 * k, end_w(0x200 + 0x10 * static_cast<int>(r.g() % 8)));
                  w64(b, 0x100 + 0x20 * k + 0x18, end_w(0x100 + 0x20 * ((k + 1) % n)));
              }
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*)>(ar.at(0x140e4f130))(m); return u64{0}; },
          [](char* m) { n_e4f130(m); return u64{0}; });

    testa("1c5060", N, seed, 0x100, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x100);
              const u32 agora = static_cast<u32>(r.g());
              w32(b, 0x80 + 0x54, agora);
              w32(b, 4, (r.g() % 4) ? agora - static_cast<u32>(r.g() % 0x260) : static_cast<u32>(r.g()));
              const u32 ini = static_cast<u32>(r.g());
              w32(b, 8, ini);
              // elapsed limitado (a original faz n/4 iteracoes)
              const u32 el = (r.g() % 8) ? static_cast<u32>(r.g() % 3000) : 0u;
              w32(b, 0xc, el + ini - agora);
              w32(b, 0x10, (r.g() % 2) ? 0u : static_cast<u32>(r.g() % 12));
              f2 = rndf(r);
              // bordas: acumulador em fracao exata do novo valor
              if (r.g() % 4 == 0) {
                  const float fr[4] = {0.5f, 1.0f, 2.0f, 1.0f / rf(G(0x140fe6828))};
                  wf(b, 0, f2 * fr[r.g() % 4]);
                  w32(b, 0xc, ini - agora);
                  w32(b, 4, agora);
              }
              w64(G(0x1416f5250), 0, end_w(0x80));
          },
          [](char* m) { return static_cast<u64>(reinterpret_cast<u8(MS*)(void*, float)>(ar.at(0x1401c5060))(m, f2)); },
          [](char* m) { return static_cast<u64>(n_1c5060(m, f2)); });

    testa("e63010", N, seed, 0x300, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x300);
              arma_simd(r);
              w32(b, 0x40, static_cast<u32>(static_cast<int>(r.g() % 8) - 1));
              w64(b, 0x20, end_w(0x100));
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*, void*, void*)>(ar.at(0x140e63010))(m, m + 0x60, m + 0x200, m + 0x240); },
          [](char* m) { return n_e63010(m, m + 0x60, m + 0x200, m + 0x240); });

    testa("e03f40", N, seed, 0x300, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0x300; k += 8) w64(b, k, r.g());
              for (int off = 0x18; off <= 0x28; off += 8) {
                  w64(b, off, (r.g() % 3) ? end_w(0x100 + 0x30 * static_cast<int>(r.g() % 4)) : 0);
                  w64(b, 0x80 + off, end_w(0x100 + 0x30 * static_cast<int>(r.g() % 4)));
              }
              w64(G(0x141808a70), 0, end_w(0x80));
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*)>(ar.at(0x140e03f40))(nullptr, m); },
          [](char* m) { return n_e03f40(nullptr, m); });

    testa("e4ed10", N, seed, 0x300, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x300);
              arma_simd(r);
              const int n = static_cast<int>(r.g() % 10) - 1;
              w64(b, 0, end_w(0x40));
              w32(b, 8, static_cast<u32>(n));
              for (int k = 0; k < n; k++) {
                  const int e = 0x40 + 0x40 * k;
                  if (r.g() % 2)
                      for (int q = 0; q < 3; q++) wf(b, e + 4 * q, static_cast<float>(r.g() % 2));
                  w8(b, e + 0x30, r.g() % 8 == 0);
              }
              if (r.g() % 2)
                  for (int q = 0; q < 4; q++) wf(b, 0x20 + 4 * q, r.uni(0.0f, 0.6f));
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, void*)>(ar.at(0x140e4ed10))(m, m + 0x20); return u64{0}; },
          [](char* m) { n_e4ed10(m, m + 0x20); return u64{0}; });

    testa("e4e7f0", N, seed, kFis, false,
          [](Rng& r, char* b) {
              h = monta_mundo(r, b);
              arma_simd(r);
              flag = static_cast<std::int32_t>(r.g() % 4 == 0);
          },
          [](char* m) { reinterpret_cast<void(MS*)(u64, void*, std::int32_t)>(ar.at(0x140e4e7f0))(h, m + AV, flag); return u64{0}; },
          [](char* m) { n_e4e7f0(h, m + AV, flag); return u64{0}; });

    testa("e4e560", N, seed, kFis, false,
          [](Rng& r, char* b) {
              h = monta_mundo(r, b);
              arma_simd(r);
              flag = static_cast<std::int32_t>(r.g() % 4 == 0);
              if (r.g() % 8 == 0) wf(b, AV + 12, 0.0f);
          },
          [](char* m) { reinterpret_cast<void(MS*)(u64, void*, std::int32_t)>(ar.at(0x140e4e560))(h, m + AV, flag); return u64{0}; },
          [](char* m) { n_e4e560(h, m + AV, flag); return u64{0}; });

    testa("e41cc0", N, seed, kFis, false,
          [](Rng& r, char* b) {
              h = monta_mundo(r, b);
              arma_simd(r);
              for (int q = 0; q < 4; q++)
                  w32(G(0x14185eac0), 4 * q, (r.g() % 8) ? 0x7f800000u : static_cast<u32>(r.g()));
              flag = static_cast<std::int32_t>(r.g() % 4 == 0);
          },
          [](char* m) { reinterpret_cast<void(MS*)(u64, void*, void*, std::int32_t)>(ar.at(0x140e41cc0))(h, m + AV, m + AP, flag); return u64{0}; },
          [](char* m) { n_e41cc0(h, m + AV, m + AP, flag); return u64{0}; });

    testa("e99f70", N, seed, 0x400, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0x400; k += 8) w64(b, k, r.g());
              int n = static_cast<int>(r.g() % 140) - 20;
              if (r.g() % 16 == 0) n = static_cast<int>(r.g());
              if (n == 0) n = 1;
              if (n == -1) n = -2;
              w32(b, 8, static_cast<u32>(n));
              w32(G(0x141415068), 0, static_cast<u32>(r.g() % 4));
              flag = (r.g() % 4) ? 0x200 : 0x100 + 2 * static_cast<int>(r.g() % 128) - 0x80;
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, void*, void*)>(ar.at(0x140e99f70))(m, m + 0x100, m + flag); return u64{0}; },
          [](char* m) { n_e99f70(m, m + 0x100, m + flag); return u64{0}; });

    testa("aad920", N, seed, 0xa00, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0xa00; k += 8) w64(b, k, r.g());
              w32(G(0x141415068), 0, static_cast<u32>(r.g() % 4));
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*)>(ar.at(0x140aad920))(m); return u64{0}; },
          [](char* m) { n_aad920(m); return u64{0}; });

    testa("62fae0", N, seed, 0x600, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0x600; k += 8) w64(b, k, r.g());
              // 0x000 map; 0x020 out; 0x040 chave; 0x080 default; 0x100 buckets; 0x200 nos; 0x400 guids
              auto guid = [&] { return end_w(0x400 + 0x30 * static_cast<int>(r.g() % 3)); };
              for (int k = 0; k < 3; k++) {
                  w32(b, 0x400 + 0x30 * k + 0x18, static_cast<u32>(r.g() % 2));
                  w32(b, 0x400 + 0x30 * k + 0x1c, r.g() % 8 == 0);
              }
              const u32 nb = 1u << (r.g() % 4 == 0 ? r.g() % 4 : 0);
              w64(b, 0, nb);
              w64(b, 8, (r.g() % 16) ? end_w(0x100) : 0);
              const int n = static_cast<int>(r.g() % 5);
              for (u32 k = 0; k < nb; k++) w64(b, 0x100 + 8 * static_cast<int>(k), n ? end_w(0x200) : 0);
              for (int k = 0; k < n; k++) {
                  const int no = 0x200 + 0x40 * k;
                  w64(b, no, k + 1 < n ? end_w(no + 0x40) : 0);
                  w64(b, no + 0x20, (r.g() % 3) ? guid() : 0);
                  w32(b, no + 0x28, static_cast<u32>(r.g() % 2));
                  w32(b, no + 0x2c, static_cast<u32>(r.g() % 2));
              }
              w64(b, 0x40 + 0x18, (r.g() % 3) ? guid() : 0);
              w32(b, 0x40 + 0x20, static_cast<u32>(r.g() % 2));
              w32(b, 0x40 + 0x24, static_cast<u32>(r.g() % 2));
              w64(b, 0x80 + 0x18, guid());
              w64(G(0x141808780), 0, end_w(0x80));
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*, void*)>(ar.at(0x14062fae0))(m, m + 0x20, m + 0x40); },
          [](char* m) { return n_62fae0(m, m + 0x20, m + 0x40); });

    testa("eb4f30", N, seed, 0x100, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x100);
              f2 = rndf(r);
              f3 = rndf(r);
              flag = (r.g() % 8) ? 0x40 : 4 * static_cast<int>(r.g() % 8);
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, void*, float, float)>(ar.at(0x140eb4f30))(m + flag, m, f2, f3); return u64{0}; },
          [](char* m) { n_eb4f30(m + flag, m, f2, f3); return u64{0}; });
}

// cascos p/ os testes SAT: T@0, A@0x100, B@0x140, par@0x180, out@0x1a0/0x1c0,
// arestas 0x200/0x240, verts 0x300/0x400 (triangulo+normal tambem em 0x300).
void monta_sat(Rng& r, char* b) {
    enche(r, b, 0x600);
    arma_simd(r);
    w64(b, 0x80, end_w(0x100));
    w64(b, 0x88, end_w(0x140));
    w64(b, 0x100 + 0x20, end_w(0x300));
    w64(b, 0x100 + 0x38, end_w(0x200));
    w64(b, 0x140 + 0x20, end_w(0x400));
    w64(b, 0x140 + 0x38, end_w(0x240));
    for (int e = 0; e < 8; e++) {
        for (int base : {0x200, 0x240}) {
            const int alvo = static_cast<int>(r.g() % 8);
            w8(b, base + 4 * e, static_cast<u32>(alvo - e) & 0xff);
            w8(b, base + 4 * e + 1, static_cast<u32>(r.g() % 8));
        }
    }
}

void casos_b(long N, u64 seed) {
    testa("e82d90", N, seed, 0x600, false,
          [](Rng& r, char* b) {
              monta_sat(r, b);
              w32(b, 0x180, static_cast<u32>(r.g() % 8));
              w32(b, 0x184, static_cast<u32>(r.g() % 8));
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, void*, void*)>(ar.at(0x140e82d90))(m, m + 0x1a0, m + 0x180); return u64{0}; },
          [](char* m) { n_e82d90(m, m + 0x1a0, m + 0x180); return u64{0}; });

    testa("e7c2f0", N, seed, 0x600, false,
          [](Rng& r, char* b) {
              monta_sat(r, b);
              w64(b, 0x80, end_w(0x300));
              w32(b, 0x180, static_cast<u32>(r.g() % 3));
              w32(b, 0x184, static_cast<u32>(r.g() % 8));
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*, void*, void*)>(ar.at(0x140e7c2f0))(m, m + 0x1a0, m + 0x1c0, m + 0x180); },
          [](char* m) { return n_e7c2f0(m, m + 0x1a0, m + 0x1c0, m + 0x180); });

    testa("e60be0", N, seed, 0x400, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x400);
              arma_simd(r);
              w64(b, 0x20, end_w(0x100));
              w64(b, 0x28, end_w(0x200));
              w64(b, 0x30, end_w(0x80));
              w64(b, 0x38, end_w(0xa0));
              w32(b, 0x40, static_cast<u32>(static_cast<int>(r.g() % 10) - 1));
              w32(b, 0x44, static_cast<u32>(static_cast<int>(r.g() % 6) - 1));
              // ciclo(s) de arestas: permutacao em "prox" (byte 3)
              int perm[8] = {0, 1, 2, 3, 4, 5, 6, 7};
              for (int i = 7; i > 0; i--) std::swap(perm[i], perm[r.g() % (i + 1)]);
              for (int e = 0; e < 8; e++) {
                  w8(b, 0xa0 + 4 * e + 1, static_cast<u32>(r.g() % 8));
                  w8(b, 0xa0 + 4 * e + 3, static_cast<u32>(perm[e]));
              }
              for (int f = 0; f < 8; f++) w8(b, 0x80 + f, static_cast<u32>(r.g() % 8));
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, void*)>(ar.at(0x140e60be0))(m, m + 0x60); return u64{0}; },
          [](char* m) { n_e60be0(m, m + 0x60); return u64{0}; });

    testa("e59010", N, seed, 0x200, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x200);
              arma_simd(r);
              if (r.g() % 2) {  // triangulo manso p/ cobrir o caminho de acerto
                  const float tri[3][3] = {{-2, -2, 0}, {0, 2, 0}, {2, -2, 0}};
                  const int rot = static_cast<int>(r.g() & 1);
                  for (int v = 0; v < 3; v++)
                      for (int q = 0; q < 3; q++)
                          wf(b, 0x10 + 0x10 * v + 4 * q, tri[rot ? v : 2 - v][q] + r.uni(-0.3f, 0.3f));
                  const float z = r.uni(0.5f, 3.0f) * ((r.g() & 1) ? 1.0f : -1.0f);
                  for (int q = 0; q < 2; q++) {
                      wf(b, 0x50 + 4 * q, r.uni(-1.0f, 1.0f));
                      wf(b, 0x60 + 4 * q, r.uni(-1.0f, 1.0f));
                  }
                  wf(b, 0x58, z);
                  wf(b, 0x68, -z * r.uni(0.0f, 2.0f));
                  for (int q = 0; q < 4; q++) wf(b, 0x70 + 4 * q, 1.0f);
              }
          },
          [](char* m) {
              return static_cast<u64>(reinterpret_cast<u8(MS*)(void*, void*, void*, void*, void*)>(ar.at(0x140e59010))(
                  m, m + 0x80, m + 0x50, m + 0x60, m + 0x70));
          },
          [](char* m) { return static_cast<u64>(n_e59010(m, m + 0x80, m + 0x50, m + 0x60, m + 0x70)); });
}

void casos_c(long N, u64 seed) {
    static std::int32_t modo, ds, ss, alfa, lim;
    static u8 subst;

    testa("9260d0", N, seed, 0x400, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0x400; k += 8) w64(b, k, r.g());
              // 0x000 src{ptr,len}; 0x020 n; 0x040 unidades; 0x100 destino
              const int len = static_cast<int>(r.g() % 12);
              w64(b, 0, end_w(0x40));
              w64(b, 8, static_cast<u64>(len));
              for (int k = 0; k < len; k++) {
                  u32 v = static_cast<u32>(r.g() & 0xffff);
                  switch (r.g() % 8) {
                      case 0: v = static_cast<u32>(r.g() % 0x80); break;
                      case 1: v = static_cast<u32>(r.g() % 0x800); break;
                      case 2: v = 0xd800 + static_cast<u32>(r.g() % 0x400); break;
                      case 3: v = 0xdc00 + static_cast<u32>(r.g() % 0x400); break;
                      case 4: v = 0; break;
                      case 5: {
                          const u32 bordas[8] = {0x7f, 0x80, 0x7ff, 0x800, 0xd7ff, 0xe000, 0xffff, 0xdbff};
                          v = bordas[r.g() % 8];
                          break;
                      }
                      default: break;
                  }
                  w16(b, 0x40 + 2 * k, v);
              }
              const std::int32_t m[6] = {0, 1, 3, 2, 4, -1};
              modo = m[r.g() % 6];
              subst = static_cast<u8>(r.g());
              w8(G(0x1418080bc), 0, 0);  // flag != 0 faz a original girar p/ sempre
          },
          [](char* m) {
              return static_cast<u64>(reinterpret_cast<u8(MS*)(void*, void*, void*, std::int32_t, u8)>(ar.at(0x1409260d0))(
                  m, m + 0x100, m + 0x20, modo, subst));
          },
          [](char* m) { return static_cast<u64>(n_9260d0(m, m + 0x100, m + 0x20, modo, subst)); });

    testa("18afe0", N, seed, 0x100, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x100);
              const u32 k = static_cast<u32>(r.g() % 8);
              if (k < 4) {  // vetores mansos: paralelos, opostos, quase opostos
                  for (int q = 0; q < 3; q++) wf(b, 0x40 + 4 * q, r.uni(-3.0f, 3.0f));
                  const float e = k == 0 ? 1.0f : -1.0f;
                  for (int q = 0; q < 3; q++)
                      wf(b, 0x80 + 4 * q, e * rf(b, 0x40 + 4 * q) + (k >= 2 ? r.uni(-0.01f, 0.01f) : 0.0f));
              }
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, void*, void*)>(ar.at(0x14018afe0))(m, m + 0x40, m + 0x80); return u64{0}; },
          [](char* m) { n_18afe0(m, m + 0x40, m + 0x80); return u64{0}; });

    // imagem com bordas suaves p/ passar nos limiares
    static auto imagem = [](Rng& r, char* b, int de, int n) {
        const u32 base = static_cast<u32>(r.g() % 240), amp = 1 + static_cast<u32>(r.g() % 16);
        for (int k = 0; k < n; k++)
            w8(b, de + k, (r.g() % 64) ? base + static_cast<u32>(r.g() % amp) : static_cast<u32>(r.g() & 0xff));
    };

    testa("dc0b40", N, seed, 0x400, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0x400; k += 8) w64(b, k, r.g());
              imagem(r, b, 0x80, 0x300);
              ds = static_cast<std::int32_t>(r.g() % 49) - 24;
              alfa = static_cast<std::int32_t>(r.g() % 40) - 4;
              lim = static_cast<std::int32_t>(r.g() % 80) - 4;
              if (r.g() % 16 == 0) lim = 2000;
              w32(G(0x141415068), 0, static_cast<u32>(r.g() % 4));
          },
          [](char* m) { reinterpret_cast<void(MS*)(void*, std::int32_t, std::int32_t, std::int32_t, void*)>(ar.at(0x140dc0b40))(m + 0x200, ds, alfa, lim, m + 0x10); return u64{0}; },
          [](char* m) { n_dc0b40(m + 0x200, ds, alfa, lim, m + 0x10); return u64{0}; });

    testa("dc06a0", N, seed, 0x500, true,
          [](Rng& r, char* b) {
              for (int k = 0; k < 0x500; k += 8) w64(b, k, r.g());
              imagem(r, b, 0x80, 0x480);
              ss = static_cast<std::int32_t>(r.g() % 33) - 16;
              ds = static_cast<std::int32_t>(r.g() % 33) - 16;
              alfa = static_cast<std::int32_t>(r.g() % 40) - 4;
              lim = static_cast<std::int32_t>(r.g() % 80) - 4;
              if (r.g() % 16 == 0) lim = 2000;
              w32(G(0x141415068), 0, static_cast<u32>(r.g() % 4));
          },
          [](char* m) {
              auto* a = reinterpret_cast<std::int32_t*>(m + 0x10);
              reinterpret_cast<void(MS*)(void*, std::int32_t, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t*, std::int32_t*)>(
                  ar.at(0x140dc06a0))(m + 0x200, ds, m + 0x380, ss, alfa, lim, a, a + 1);
              return u64{0};
          },
          [](char* m) {
              auto* a = reinterpret_cast<std::int32_t*>(m + 0x10);
              n_dc06a0(m + 0x200, ds, m + 0x380, ss, alfa, lim, a, a + 1);
              return u64{0};
          });

    testa("e66340", N, seed, 0x400, false,
          [](Rng& r, char* b) {
              enche(r, b, 0x400);
              arma_simd(r);
              w32(b, 0x18, static_cast<u32>(static_cast<int>(r.g() % 5) - 1));
              w32(b, 0x1c, static_cast<u32>(static_cast<int>(r.g() % 11) - 1));
              w64(b, 0x30, end_w(0x100));
              for (int k = 0x100; k < 0x280; k += 8) w64(b, k, r.g());
          },
          [](char* m) { return reinterpret_cast<u64(MS*)(void*, void*, void*)>(ar.at(0x140e66340))(m, m + 0x60, m + 0x300); },
          [](char* m) { return n_e66340(m, m + 0x60, m + 0x300); });
}

void run(long N, u64 seed) {
    std::printf("--- semente %llx\n", (unsigned long long)seed);
    casos_a(N, seed);
    casos_b(N, seed);
    casos_c(N, seed);
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 300000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    // .data/BSS graveis: o setup arma os globais de runtime (so neste processo).
    if (mprotect(ar.at(0x1413de000), 0x141873000ull - 0x1413de000ull, PROT_READ | PROT_WRITE) != 0) {
        std::perror("mprotect .data");
        return 2;
    }
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) run(N, s);
    std::printf("\n=== F4 leaf-global B: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

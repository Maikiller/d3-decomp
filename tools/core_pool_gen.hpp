// PURAS-CORE: geradores e testes dos pools com id, comuns aos runners de lote.
#pragma once

#include "core_harness.hpp"

namespace {

constexpr u32 kLivre = ~0u;

// Pool: cabecalho na palavra 0, elementos a partir da 128. passo em palavras; blocos: ids
// coerentes (16 bits baixos = indice). x.a = n, x.b = indice sorteado, x.i = id de consulta.
constexpr int kElem = 128;
int pos_elem(const Args& x, int passo, bool blocos, int i) {
    if (!blocos) return kElem + i * passo;
    const int b = i >> x.c;
    return kElem + (((b ^ x.d) << x.c) + (i & ((1 << x.c) - 1))) * passo;  // blocos fora de ordem
}
void gera_pool(Rng& r, float* m, Args& x, int passo, bool blocos, int nmax) {
    const int n = 1 + r.n(nmax);
    x.a = n;
    bytes_rand(r, m, 64, 6);
    poe<u32>(m, 64, static_cast<u32>(n));
    if (blocos) {
        x.c = r.n(4);
        x.d = r.n(2);
        poe<u32>(m, 90, (r.w() << 8) | static_cast<u32>(x.c));
        const int nb = ((n - 1) >> x.c) + 1;
        for (int b = 0; b < nb; b++) x.ptr(m, 96 + 2 * b, pos_elem(x, passo, true, b << x.c));
        x.ptr(m, 72, 96);
        x.usado = kElem + ((((nb - 1) | 1) + 1) << x.c) * passo;
    } else {
        x.ptr(m, 72, kElem);
        x.usado = kElem + n * passo;
    }
    int maior = 0xffff;
    const int modo = r.n(4);  // 0 = quase vazio
    for (int i = 0; i < n; i++) {
        const bool livre = modo == 0 ? r.n(5) != 0 : r.n(3) == 0;
        const int e = pos_elem(x, passo, blocos, i);
        poe<u32>(m, e, livre ? kLivre : (r.w() << 16) | static_cast<u32>(i));
        if (!livre) maior = i;
    }
    if (r.n(8) == 0) maior = r.n(2) ? 0xffff : n - 1;
    poe<u32>(m, 66, (r.w() << 16) | static_cast<u32>(maior));
    x.b = maior < n && r.n(2) ? maior : r.n(n);
    const u32 id = pega<u32>(m, pos_elem(x, passo, blocos, x.b));
    switch (r.n(6)) {
        case 0: x.i = kLivre; break;
        case 1: x.i = r.w(); break;
        case 2: x.i = (r.w() << 16) | static_cast<u32>(r.n(n + 2)); break;
        default: x.i = id;
    }
}
void gera_iter(Rng& r, float* m, Args& x, int passo, bool blocos, int nmax) {
    gera_pool(r, m, x, passo, blocos, nmax);
    if (r.n(3) == 0) {  // inicio
        poe<u32>(m, 100, 0xabcdffffu);
        x.b = 0;
    } else {
        poe<u32>(m, 100, 0xabcd0000u | static_cast<u32>(x.b));
    }
    x.ptr(m, 104, pos_elem(x, passo, blocos, x.b));
}

template <class Z>
void t_zera(const char* nome, long N, u64 seed, u64 va, Z nossa, int passo, bool blocos, int nmax) {
    typedef MS void (*T)(void*);
    roda(nome, N, seed,
         [=](Rng& r, float* m, Args& x) { gera_pool(r, m, x, passo, blocos, nmax); x.e = r.n(500) == 0; },
         [=](float* m, const Args& x) -> u64 { ORIG(T, va)(x.e ? nullptr : m); return 0; },
         [=](float* m, const Args& x) -> u64 { nossa(x.e ? nullptr : m); return 0; }, ESTRITO);
}
template <class L>
void t_libera(const char* nome, long N, u64 seed, u64 va, L nossa, int passo, bool blocos, int nmax) {
    typedef MS void (*T)(void*, void*);
    roda(nome, N, seed,
         [=](Rng& r, float* m, Args& x) { gera_pool(r, m, x, passo, blocos, nmax); },
         [=](float* m, const Args& x) -> u64 { ORIG(T, va)(m, m + pos_elem(x, passo, blocos, x.b)); return 0; },
         [=](float* m, const Args& x) -> u64 { nossa(m, m + pos_elem(x, passo, blocos, x.b)); return 0; },
         ESTRITO);
}
template <class L>
void t_libera_id(const char* nome, long N, u64 seed, u64 va, L nossa, int passo, bool blocos, int nmax) {
    typedef MS void (*T)(void*, u32);
    roda(nome, N, seed,
         [=](Rng& r, float* m, Args& x) { gera_pool(r, m, x, passo, blocos, nmax); },
         [=](float* m, const Args& x) -> u64 { ORIG(T, va)(m, static_cast<u32>(x.i)); return 0; },
         [=](float* m, const Args& x) -> u64 { nossa(m, static_cast<u32>(x.i)); return 0; }, ESTRITO);
}
template <class B>
void t_busca(const char* nome, long N, u64 seed, u64 va, B nossa, int passo, bool blocos, int nmax) {
    typedef MS void* (*T)(const void*, u32);
    roda(nome, N, seed,
         [=](Rng& r, float* m, Args& x) { gera_pool(r, m, x, passo, blocos, nmax); },
         [=](float* m, const Args& x) -> u64 { return rel(m, ORIG(T, va)(m, static_cast<u32>(x.i))); },
         [=](float* m, const Args& x) -> u64 { return rel(m, nossa(m, static_cast<u32>(x.i))); }, ESTRITO);
}
template <class P>
void t_proximo(const char* nome, long N, u64 seed, u64 va, P nossa, int passo, bool blocos, int nmax) {
    typedef MS void* (*T)(const void*, std::uint16_t*, void**);
    roda(nome, N, seed,
         [=](Rng& r, float* m, Args& x) { gera_iter(r, m, x, passo, blocos, nmax); },
         [=](float* m, const Args&) -> u64 {
             return rel(m, ORIG(T, va)(m, em<std::uint16_t>(m, 100), em<void*>(m, 104))); },
         [=](float* m, const Args&) -> u64 {
             return rel(m, nossa(m, em<std::uint16_t>(m, 100), em<void*>(m, 104))); }, ESTRITO);
}

}  // namespace

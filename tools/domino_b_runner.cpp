// Phase 3 DOMINO (batches 3 and 4): differential of the pure Domino physics functions against the originals
// of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Adapted copy of domino_runner.
// Pointers written by the function (absolute, different base on the two sides) are normalized:
// every aligned u64 that falls inside the buffer becomes an offset before the comparison.
// Usage: domino_b_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N cases per function (default 300000) + N/2 extremes.
// Each case builds a single buffer (16-aligned), copies it to both sides and compares the WHOLE
// buffer and the return. NaN on both sides with different bits is only tolerated in FLOAT mode.
// Pointer returns become an offset inside the buffer; bool compares only AL.
#include "d3priv/domino_b.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <utility>
#include <random>
#include <vector>

#define MS __attribute__((ms_abi))

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

struct Arena {
    char* base = nullptr;
    void* at(u64 va) const { return base + (va - 0x140000000ull); }
    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) { u32 x; std::memcpy(&x, &d[o], 4); return x; };
        const std::size_t pe = r(0x3c), op = pe + 24;
        std::uint16_t ns, so;
        std::memcpy(&ns, &d[pe + 6], 2);
        std::memcpy(&so, &d[pe + 20], 2);
        void* m = mmap(reinterpret_cast<void*>(0x140000000ull), r(op + 56), PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (m != reinterpret_cast<void*>(0x140000000ull)) return false;
        base = static_cast<char*>(m);
        for (int i = 0; i < ns; i++) {
            const std::size_t s = op + so + 40 * i;
            std::memcpy(base + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
        }
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

Arena ar;

struct Rng {
    std::mt19937_64 g;
    bool extremo = false;
    explicit Rng(u64 s) : g(s) {}
    int n(int k) { return static_cast<int>(g() % static_cast<u64>(k)); }
    u32 w() { return static_cast<u32>(g()); }
    float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
    double unid(double a, double b) { return std::uniform_real_distribution<double>(a, b)(g); }
    float especial() {
        static const u32 esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000, 0xff800000,
            0x7fc00000, 0x7fc0dead, 0xffc00000, 0x7f800001, 0x7fabcdef, 1, 0x807fffff, 0x800000,
            0x7f7fffff, 0xff7fffff, 0x358637bd, 0x358637be, 0x358637bc, 0xb58637bd, 0x3f7fbe77,
            0xbf7fbe77, 0x3f000000, 0x4f000000, 0xcf000000, 0x5f000000};
        const u32 u = (g() & 1) ? esp[g() % 26] : w();
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
};

template <class T>
void poe(float* m, int palavra, T v) { std::memcpy(m + palavra, &v, sizeof v); }
template <class T>
T pega(const float* m, int palavra) { T v; std::memcpy(&v, m + palavra, sizeof v); return v; }
template <class T>
T* em(float* m, int palavra) { return reinterpret_cast<T*>(m + palavra); }
template <class T>
u64 cru(T v) { u64 r = 0; std::memcpy(&r, &v, sizeof v); return r; }

constexpr int kMax = 2048;

struct Args {
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    i64 i = 0, j = 0;
    float f[4] = {};
    double g[3] = {};
    int np = 0;
    int p[512];  // words that contain a pointer (stored as a byte offset)
    int usado = 512;
    void ptr(float* m, int palavra, int alvo_palavra) {
        poe<u64>(m, palavra, static_cast<u64>(alvo_palavra) * 4);
        p[np++] = palavra;
    }
};

enum Nan { ESTRITO, FLOAT, DUPLO };
enum Ret { INT, RF, RD };

long g_total_difs = 0;
const char* g_filtro = nullptr;

void para_endereco(float* m, const Args& x) {
    for (int k = 0; k < x.np; k++) poe(m, x.p[k], pega<u64>(m, x.p[k]) + reinterpret_cast<u64>(m));
}

void normaliza(float* m, std::size_t bytes) {
    const u64 base = reinterpret_cast<u64>(m);
    for (std::size_t k = 0; k + 2 <= bytes / 4; k += 2) {
        const u64 v = pega<u64>(m, static_cast<int>(k));
        if (v - base < bytes) poe<u64>(m, static_cast<int>(k), v - base);
    }
}

template <class Gera, class Orig, class Nossa>
void roda(const char* nome, long N, u64 seed, Gera gera, Orig o, Nossa nv, Nan modo, Ret rm = INT) {
    if (g_filtro && !std::strstr(nome, g_filtro)) return;
    u64 h = seed;
    for (const char* c = nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    long casos = 0, difs = 0, nan_only = 0, nz = 0;
    alignas(16) static float base[kMax], mo[kMax], mn[kMax];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kMax; k++) base[k] = -7777.25f;
        Args x;
        gera(rng, base, x);
        const std::size_t bytes = static_cast<std::size_t>(x.usado) * 4;
        std::memcpy(mo, base, bytes);
        std::memcpy(mn, base, bytes);
        para_endereco(mo, x);
        para_endereco(mn, x);
        u64 ro = o(mo, x), rn = nv(mn, x);
        normaliza(mo, bytes);
        normaliza(mn, bytes);
        bool dif = false, nan = false;
        if (ro != rn) {
            if (rm == RF && std::isnan(pega<float>(reinterpret_cast<float*>(&ro), 0)) &&
                std::isnan(pega<float>(reinterpret_cast<float*>(&rn), 0)))
                nan = true;
            else if (rm == RD && std::isnan(pega<double>(reinterpret_cast<float*>(&ro), 0)) &&
                     std::isnan(pega<double>(reinterpret_cast<float*>(&rn), 0)))
                nan = true;
            else dif = true;
        }
        if (ro != 0) nz++;
        int onde = -1;
        if (std::memcmp(mo, mn, bytes) != 0)
            for (int k = 0; k < x.usado; k++) {
                if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
                if (modo == FLOAT && std::isnan(mo[k]) && std::isnan(mn[k])) { nan = true; continue; }
                if (modo == DUPLO && std::isnan(pega<double>(mo, k & ~1)) &&
                    std::isnan(pega<double>(mn, k & ~1))) { nan = true; continue; }
                dif = true;
                if (onde < 0) onde = k;
            }
        casos++;
        if (dif) {
            if (difs < 4) {
                std::printf("  DIF %s caso=%ld ret=%llx/%llx mem[%d]=%08x/%08x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde,
                            onde >= 0 ? pega<u32>(mo, onde) : 0, onde >= 0 ? pega<u32>(mn, onde) : 0);
            }
            difs++;
            g_total_difs++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-32s casos=%ld difs=%ld nan_only=%ld ret!=0=%ld%%\n", nome, casos, difs, nan_only,
                casos ? nz * 100 / casos : 0);
    std::fflush(stdout);
}

// ---- generators ----
void bytes_rand(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, r.n(16) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(5) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
// vectors of 4 floats; sometimes small integers (ties)
void fl(Rng& r, float* m, int palavra, int np, float esc) {
    for (int k = 0; k < np; k++) m[palavra + k] = fv(r, -esc, esc);
    if (r.n(12) == 0) for (int k = 0; k < np; k++) m[palavra + k] = static_cast<float>(r.n(5) - 2);
}
u64 off(const void* p, const float* m) {
    return static_cast<u64>(reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(m));
}
u8* by(float* m) { return reinterpret_cast<u8*>(m); }

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
// GEN(nome, body) / lambdas of the two sides
#define GEN [](Rng& r, float* m, Args& x)
#define LADO [](float* m, const Args& x) -> u64

// ---- dynamic tree ----
// header @0: nodes*@0, cap@2, count@3, free@4, root@5, proxies@6, cursor@7, flag@8,
// moveBuffer*@10, n@13, counter@18; nodes (16 words) @64; moveBuffer @1500
struct Arv {
    int cap, raiz;
    std::vector<int> folhas, internos;
};
Arv monta_arvore(Rng& r, float* m, Args& x) {
    x.usado = kMax;
    const int nf = 1 + r.n(r.n(4) == 0 ? 4 : 30);
    const int livres = r.n(4);
    const int total = 2 * nf - 1 + livres;
    std::vector<int> perm(total);
    for (int k = 0; k < total; k++) perm[k] = k;
    for (int k = total - 1; k > 0; k--) std::swap(perm[k], perm[r.n(k + 1)]);
    bytes_rand(r, m, 64, 16 * total);
    auto no = [&](int i) { return m + 64 + 16 * i; };
    Arv a;
    a.cap = total;
    int prox = 0;
    std::vector<int> pend;
    std::vector<int> h(total, 0);
    for (int k = 0; k < nf; k++) {
        const int i = perm[prox++];
        float* n = no(i);
        fl(r, n, 0, 4, 50.0f);
        for (int c = 0; c < 4; c++) n[4 + c] = n[c] + fv(r, 0, 20);
        poe<i32>(n, 10, -1);
        poe<i32>(n, 11, -1);
        poe<i32>(n, 12, -1);
        poe<i32>(n, 13, 0);
        pend.push_back(i);
        a.folhas.push_back(i);
    }
    const bool torto = r.n(3) == 0;  // chains (force rotations)
    while (pend.size() > 1) {
        const int ka = torto ? static_cast<int>(pend.size()) - 1 : r.n(static_cast<int>(pend.size()));
        const int ia = pend[ka];
        pend.erase(pend.begin() + ka);
        const int kb = r.n(static_cast<int>(pend.size()));
        const int ib = pend[kb];
        pend.erase(pend.begin() + kb);
        const int i = perm[prox++];
        float* n = no(i);
        if (r.n(6) == 0) {
            fl(r, n, 0, 8, 60.0f);
        } else {
            for (int c = 0; c < 4; c++) {
                n[c] = std::fmin(no(ia)[c], no(ib)[c]);
                n[4 + c] = std::fmax(no(ia)[4 + c], no(ib)[4 + c]);
            }
        }
        const bool inv = r.n(2);
        poe<i32>(n, 10, -1);
        poe<i32>(n, 11, inv ? ib : ia);
        poe<i32>(n, 12, inv ? ia : ib);
        h[i] = 1 + std::max(h[ia], h[ib]);
        poe<i32>(n, 13, h[i]);
        poe<i32>(no(ia), 10, i);
        poe<i32>(no(ib), 10, i);
        pend.push_back(i);
        a.internos.push_back(i);
    }
    a.raiz = pend[0];
    for (int k = 0; k < livres; k++) {
        float* n = no(perm[prox++]);
        poe<i32>(n, 11, 0x69f6bc7);
        poe<i32>(n, 12, 0x69f6bc7);
        poe<i32>(n, 13, -1);
    }
    x.ptr(m, 0, 64);
    poe<i32>(m, 2, total);
    poe<i32>(m, 3, r.n(12) == 0 ? 0 : 2 * nf - 1);
    poe<i32>(m, 4, r.n(total + 1) - 1);
    poe<i32>(m, 5, a.raiz);
    poe<i32>(m, 6, nf);
    poe<i32>(m, 7, r.n(total));
    bytes_rand(r, m, 8, 1);
    return a;
}
int escolhe_id(Rng& r, const Arv& a, const std::vector<int>& pref) {
    const int k = r.n(12);
    if (k == 0) return -1 - r.n(2);
    if (k == 1) return a.cap + r.n(2);
    if (k < 4 || pref.empty()) return r.n(a.cap);
    return pref[r.n(static_cast<int>(pref.size()))];
}

// ---- pools ----
// pool @0: items*@0, n@3, cap@4, first@5, mark@6; items @64
void gera_pool(Rng& r, float* m, Args& x, int stride, int idoff) {
    x.usado = kMax;
    int maxn = (kMax * 4 - 256) / stride - 2;
    if (maxn > 40) maxn = 40;
    const int n = 1 + r.n(maxn);
    bytes_rand(r, m, 64, (n + 1) * stride / 4);
    const int densidade = r.n(5);
    for (int k = 0; k <= n; k++) {
        const int w = 64 + (k * stride + idoff) / 4;
        poe<i32>(m, w, r.n(4) < densidade ? k : r.n(n + 2) - 1);
    }
    x.ptr(m, 0, 64);
    poe<i32>(m, 3, r.n(4) == 0 ? r.n(n + 1) : n);
    poe<i32>(m, 4, r.n(4) == 0 ? r.n(n + 1) : n);  // cap < 0 would go out of the buffer
    int primeiro = r.n(n + 1) - 1, marca = r.n(n + 2) - 1;
    if (r.n(3) && primeiro > marca) std::swap(primeiro, marca);
    if (r.n(3) == 0) primeiro = 0;
    poe<i32>(m, 5, primeiro);
    poe<i32>(m, 6, marca);
}

// ---- hull ----
// hull @0 (800 words; free@0xc40, cab@0xc38, tol@0xc50), faces(28)@800, edges(10)@1024,
// vertices(12)@1280, eye@1500
constexpr int kF = 800, kE = 1024, kV = 1280;
struct Hul {
    int nf, nv;
    std::vector<int> lista;  // vertices in the conflict list, in order
    std::vector<int> face_de;
};
Hul monta_conflitos(Rng& r, float* m, Args& x) {
    x.usado = kMax;
    Hul h;
    h.nf = 2 + r.n(6);
    h.nv = 2 + r.n(14);
    h.face_de.assign(16, -1);
    bytes_rand(r, m, kF, 28 * 8);
    bytes_rand(r, m, kV, 12 * 16);
    for (int v = 0; v < h.nv; v++) fl(r, m + kV + 12 * v, 0, 4, 10.0f);
    for (int f = 0; f < h.nf; f++) {
        float* face = m + kF + 28 * f;
        fl(r, face, 8, 4, 1.0f);
        fl(r, face, 20, 4, 5.0f);
        poe<u64>(face, 2, 0);
    }
    fl(r, m, 788, 4, 0.5f);
    // contiguous blocks per face, in a prefix of the vertices
    const int na_lista = r.n(h.nv);  // at least one vertex is left out
    std::vector<int> ordem_f(h.nf);
    for (int f = 0; f < h.nf; f++) ordem_f[f] = f;
    for (int k = h.nf - 1; k > 0; k--) std::swap(ordem_f[k], ordem_f[r.n(k + 1)]);
    int v = 0;
    for (int k = 0; k < h.nf && v < na_lista; k++) {
        const int f = ordem_f[k];
        int tam = 1 + r.n(5);
        if (k == h.nf - 1 || tam > na_lista - v) tam = na_lista - v;
        x.ptr(m, kF + 28 * f + 2, kV + 12 * v);
        for (int t = 0; t < tam; t++, v++) {
            h.lista.push_back(v);
            h.face_de[v] = f;
        }
    }
    for (int k = 0; k < static_cast<int>(h.lista.size()); k++) {
        const int w = kV + 12 * h.lista[k];
        if (k) x.ptr(m, w + 6, kV + 12 * h.lista[k - 1]);
        else poe<u64>(m, w + 6, 0);
        if (k + 1 < static_cast<int>(h.lista.size())) x.ptr(m, w + 8, kV + 12 * h.lista[k + 1]);
        else poe<u64>(m, w + 8, 0);
        x.ptr(m, w + 10, kF + 28 * h.face_de[h.lista[k]]);
    }
    if (h.lista.empty()) poe<u64>(m, 782, 0);
    else x.ptr(m, 782, kV + 12 * h.lista[0]);
    if (r.n(2)) poe<u64>(m, 784, 0);
    else x.ptr(m, 784, kF);
    return h;
}

// ---- solvers ----
// joint @0, data @256 (vel*@0x48, inertia*@0x50), step @300, vel @400, inertia @480
void gera_solver(Rng& r, float* m, Args& x) {
    x.usado = 1024;
    fl(r, m, 0, 200, 3.0f);
    fl(r, m, 256, 16, 2.0f);
    fl(r, m, 300, 64, 2.0f);
    fl(r, m, 400, 32, 10.0f);
    fl(r, m, 480, 64, 2.0f);
    x.ptr(m, 256 + 0x48 / 4, 400);
    x.ptr(m, 256 + 0x50 / 4, 480);
    const int a = r.n(4);
    poe<i32>(m, 300 + 0xb8 / 4, a);
    poe<i32>(m, 300 + 0xbc / 4, r.n(8) == 0 ? a : (a + 1 + r.n(3)) % 4);
    poe<i32>(m, 0x160 / 4, r.n(3) == 0 ? 0 : 1);
    poe<i32>(m, 0x1a4 / 4, r.n(7));
    poe<i32>(m, 0x29c / 4, r.n(3) == 0 ? 0 : 1);
    poe<i32>(m, 0x2ac / 4, r.n(7));
}

void testes(long N, u64 seed) {
    namespace d = d3priv::domino_b;
    using d::i32;
    using V = void*;
    using C = const void*;

    // ---- pools ----
#define POOL(nome, va, fn, stride, idoff)                                               \
    {                                                                                   \
        typedef MS void (*T)(V);                                                        \
        roda(nome, N / 4, seed, GEN { gera_pool(r, m, x, stride, idoff); },             \
             LADO { (void)x; ORIG(T, va)(m); return 0; },                               \
             LADO { (void)x; d::fn(m); return 0; }, ESTRITO);                           \
    }
    POOL("e48ca0_pool_1a0", 0x140e48ca0, pool_compacta_1a0, 0x1a0, 0)
    POOL("e48e10_pool_58", 0x140e48e10, pool_compacta_58, 0x58, 0)
    POOL("e48f60_pool_10", 0x140e48f60, pool_compacta_48f60, 0x10, 0)
    POOL("e490b0_pool_d0", 0x140e490b0, pool_compacta_d0, 0xd0, 0)
    POOL("e49220_pool_80", 0x140e49220, pool_compacta_49220, 0x80, 0x68)
    POOL("e49390_pool_d0_9c", 0x140e49390, pool_compacta_49390, 0xd0, 0x9c)
    POOL("e49520_pool_40", 0x140e49520, pool_compacta_49520, 0x40, 0)
    POOL("e49670_pool_120", 0x140e49670, pool_compacta_49670, 0x120, 0)
    POOL("e497e0_pool_50", 0x140e497e0, pool_compacta_497e0, 0x50, 0x20)
    POOL("e49950_pool_1c0", 0x140e49950, pool_compacta_1c0, 0x1c0, 0)
    POOL("e49ac0_pool_2c0", 0x140e49ac0, pool_compacta_2c0, 0x2c0, 0)
    POOL("e49c30_pool_2e0", 0x140e49c30, pool_compacta_2e0, 0x2e0, 0)
    POOL("e49da0_pool_180", 0x140e49da0, pool_compacta_49da0, 0x180, 0)
    POOL("e49f10_pool_1e0", 0x140e49f10, pool_compacta_1e0, 0x1e0, 0)

    // ---- tree ----
#define ARV(nome, va, fn, pref)                                                         \
    {                                                                                   \
        typedef MS void (*T)(V, i32);                                                   \
        roda(nome, N, seed,                                                             \
             GEN { const Arv a = monta_arvore(r, m, x); x.a = escolhe_id(r, a, pref); },\
             LADO { ORIG(T, va)(m, x.a); return 0; },                                   \
             LADO { d::fn(m, x.a); return 0; }, FLOAT);                                 \
    }
    {
        typedef MS i32 (*T)(V, i32);
        roda("e53cb0_arvore_balance", N, seed,
             GEN { const Arv a = monta_arvore(r, m, x);
                   x.a = a.internos.empty() || r.n(8) == 0
                             ? r.n(a.cap) : a.internos[r.n(static_cast<int>(a.internos.size()))]; },
             LADO { return static_cast<d3priv::domino_b::u32>(ORIG(T, 0x140e53cb0)(m, x.a)); },
             LADO { return static_cast<d3priv::domino_b::u32>(d::dmDynamicTree_Balance(m, x.a)); }, FLOAT);
    }
    {
        typedef MS void (*T)(V, i32);
        roda("e541d0_arvore_free_node", N, seed,
             GEN { const Arv a = monta_arvore(r, m, x); x.a = escolhe_id(r, a, a.folhas); },
             LADO { ORIG(T, 0x140e541d0)(m, x.a); return 0; },
             LADO { d::dmDynamicTree_FreeNode(m, x.a); return 0; }, ESTRITO);
    }
    ARV("e54170_arvore_destroy_proxy", 0x140e54170, dmDynamicTree_DestroyProxy, a.folhas)
    ARV("e54a70_arvore_remove_leaf", 0x140e54a70, dmDynamicTree_RemoveLeaf, a.folhas)
    ARV("e54bb0_arvore_otimiza_no", 0x140e54bb0, dmDynamicTree_OtimizaNo, a.internos)
    {
        typedef MS void (*T)(V, i32);
        roda("e549e0_arvore_rebalance", N / 2, seed,
             GEN { const Arv a = monta_arvore(r, m, x); (void)a;
                   if (r.n(12) == 0) poe<i32>(m, 5, -1);
                   x.a = r.n(12) - 2; },
             LADO { ORIG(T, 0x140e549e0)(m, x.a); return 0; },
             LADO { d::dmDynamicTree_Rebalance(m, x.a); return 0; }, FLOAT);
        roda("e551d0_broadphase_destroy", N, seed,
             GEN {
                 const Arv a = monta_arvore(r, m, x);
                 x.a = escolhe_id(r, a, a.folhas);
                 x.ptr(m, 10, 1500);
                 poe<i32>(m, 13, r.n(34) - 1);
                 for (int k = 0; k < 32; k++) poe<i32>(m, 1500 + k, r.n(3) == 0 ? x.a : r.n(8) - 1);
                 bytes_rand(r, m, 18, 1);
             },
             LADO { ORIG(T, 0x140e551d0)(m, x.a); return 0; },
             LADO { d::dmBroadPhase_DestroyProxy(m, x.a); return 0; }, FLOAT);
    }

    // ---- bodies ----
    {
        // world @0, bodies(104)@300 (4 + 1 extra "parent"), joints(52)@820, pools @1140
        typedef MS void (*T)(V, V, float, float, V);
        roda("e415d0_body_propaga_massa", N / 2, seed,
             GEN {
                 x.usado = kMax;
                 fl(r, m, 300, 520, 10.0f);
                 const int nb = 1 + r.n(4), nj = r.n(7);
                 x.ptr(m, 0x250 / 4, 300);
                 x.ptr(m, 0x310 / 4, 820);
                 for (int o = 0x330; o <= 0x3f0; o += 0x20) x.ptr(m, o / 4, 1140);
                 fl(r, m, 1140, 560, 100.0f);
                 int cabeca[4] = {-1, -1, -1, -1};
                 for (int k = 0; k < nj; k++) {
                     float* j = m + 820 + 52 * k;
                     bytes_rand(r, j, 0, 52);
                     poe<i32>(j, 0x94 / 4, r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(9));
                     poe<i32>(j, 0x98 / 4, r.n(3));
                     const int a = r.n(nb), b = r.n(nb);
                     poe<i32>(j, 0xa0 / 4, a);
                     poe<i32>(j, 0xac / 4, b);
                     for (int lado = 0; lado < 2; lado++) {
                         const int c = lado ? b : a;
                         poe<i32>(j, (0xa4 + 12 * lado) / 4, cabeca[c]);
                         cabeca[c] = 2 * k + lado;
                     }
                 }
                 for (int k = 0; k < 5; k++) {
                     float* c = m + 300 + 104 * k;
                     by(c)[4] = static_cast<u8>(r.n(6) == 0 ? r.w() : r.n(2) * 8);
                     by(c)[8] = static_cast<u8>(r.n(5) == 0 ? r.w() : r.w() & ~0x10u);
                     poe<i32>(c, 0x15c / 4, k < 4 ? cabeca[k] : -1);
                     for (int o : {0xc4, 0xd8, 0x160, 0x164}) c[o / 4] = fv(r, -1.0f, 10.0f);
                 }
                 x.a = r.n(3);  // 0 = no parent, 1 = extra parent, 2 = one of the bodies
                 x.b = r.n(nb);
                 x.c = r.n(nb);
                 x.f[0] = fv(r, 0.0f, 10.0f);
                 x.f[1] = fv(r, 0.0f, 2.0f);
             },
             LADO { ORIG(T, 0x140e415d0)(m + 300 + 104 * x.b, m, x.f[0], x.f[1],
                                         x.a == 0 ? nullptr : m + 300 + 104 * (x.a == 1 ? 4 : x.c));
                    return 0; },
             LADO { d::dmBody_propaga_massa(m + 300 + 104 * x.b, m, x.f[0], x.f[1],
                                            x.a == 0 ? nullptr : m + 300 + 104 * (x.a == 1 ? 4 : x.c));
                    return 0; }, FLOAT);
    }

    // ---- hull ----
    {
        typedef MS void (*T)(V, V, V);
        roda("e4e9e0_hull_conflito_insere", N, seed,
             GEN {
                 const Hul h = monta_conflitos(r, m, x);
                 x.a = static_cast<int>(h.lista.size()) + r.n(h.nv - static_cast<int>(h.lista.size()));
                 x.b = r.n(h.nf);
             },
             LADO { ORIG(T, 0x140e4e9e0)(m, m + kV + 12 * x.a, m + kF + 28 * x.b); return 0; },
             LADO { d::hull_conflito_insere(m, m + kV + 12 * x.a, m + kF + 28 * x.b); return 0; }, FLOAT);
        typedef MS void (*TR)(V, V);
        roda("e508f0_hull_conflito_remove", N, seed,
             GEN {
                 Hul h = monta_conflitos(r, m, x);
                 while (h.lista.empty()) { x.np = 0; h = monta_conflitos(r, m, x); }
                 x.a = h.lista[r.n(static_cast<int>(h.lista.size()))];
             },
             LADO { ORIG(TR, 0x140e508f0)(m, m + kV + 12 * x.a); return 0; },
             LADO { d::hull_conflito_remove(m, m + kV + 12 * x.a); return 0; }, FLOAT);
        roda("e50bd0_hull_redistribui", N, seed,
             GEN {
                 const Hul h = monta_conflitos(r, m, x);
                 x.a = r.n(h.nf);
                 x.b = r.n(6) == 0 ? -1 : (x.a + 1 + r.n(h.nf - 1)) % h.nf;
             },
             LADO { ORIG(T, 0x140e50bd0)(m, m + kF + 28 * x.a, x.b < 0 ? nullptr : m + kF + 28 * x.b); return 0; },
             LADO { d::hull_conflitos_redistribui(m, m + kF + 28 * x.a, x.b < 0 ? nullptr : m + kF + 28 * x.b);
                    return 0; }, FLOAT);
        typedef MS void (*TD)(V, C, V, V);
        roda("e50af0_hull_horizonte_dfs", N / 2, seed,
             GEN {
                 x.usado = kMax;
                 const int nf = 2 * (1 + r.n(4));
                 bytes_rand(r, m, kF, 28 * nf);
                 bytes_rand(r, m, kE, 30 * nf);
                 fl(r, m, 1500, 4, 1.0f);
                 fl(r, m, 788, 4, 0.5f);
                 std::vector<int> ar_(3 * nf);
                 for (int k = 0; k < 3 * nf; k++) ar_[k] = k;
                 for (int k = 3 * nf - 1; k > 0; k--) std::swap(ar_[k], ar_[r.n(k + 1)]);
                 for (int k = 0; k + 1 < 3 * nf; k += 2) {
                     x.ptr(m, kE + 10 * ar_[k] + 8, kE + 10 * ar_[k + 1]);
                     x.ptr(m, kE + 10 * ar_[k + 1] + 8, kE + 10 * ar_[k]);
                 }
                 for (int f = 0; f < nf; f++) {
                     float* face = m + kF + 28 * f;
                     fl(r, face, 8, 4, 1.0f);
                     fl(r, face, 20, 4, 1.0f);
                     poe<i32>(face, 26, r.n(5) == 0 ? 1 + r.n(2) : 0);
                     x.ptr(m, kF + 28 * f, kE + 30 * f + 10 * r.n(3));
                     for (int e = 0; e < 3; e++) {
                         x.ptr(m, kE + 30 * f + 10 * e + 2, kF + 28 * f);
                         x.ptr(m, kE + 30 * f + 10 * e + 6, kE + 30 * f + 10 * ((e + 1) % 3));
                     }
                 }
                 poe<i32>(m, 264, r.n(4));
                 poe<i32>(m, 778, r.n(4));
                 x.a = r.n(nf);
                 x.b = r.n(2) ? -1 : r.n(3);
             },
             LADO { ORIG(TD, 0x140e50af0)(m, m + 1500, x.b < 0 ? nullptr : m + kE + 30 * x.a + 10 * x.b,
                                          m + kF + 28 * x.a); return 0; },
             LADO { d::hull_horizonte_DFS(m, m + 1500, x.b < 0 ? nullptr : m + kE + 30 * x.a + 10 * x.b,
                                          m + kF + 28 * x.a); return 0; }, FLOAT);
    }
    {
        typedef MS V (*T)(C, V, C);
        roda("e50320_hull_distancia_face", N, seed,
             GEN {
                 x.ptr(m, 8, 64);
                 x.ptr(m, 2, 128);
                 x.ptr(m, 66, 200);
                 fl(r, m, 136, 4, 10.0f);
                 fl(r, m, 148, 4, 10.0f);
                 fl(r, m, 212, 4, 10.0f);
                 x.a = r.n(6) == 0 ? (r.n(2) ? 136 : 212) : 300;
             },
             LADO { return off(ORIG(T, 0x140e50320)(nullptr, m + x.a, m), m); },
             LADO { return off(d::hull_distancia_face(nullptr, m + x.a, m), m); }, FLOAT);
    }

    // ---- clipping ----
    {
        // in: n vertices of 8 words @0; plane @128; off @136; out @200 (sometimes overlapping)
        auto g = GEN {
            x.usado = 1024;
            bytes_rand(r, m, 0, 128);
            for (int k = 0; k < 12; k++) fl(r, m + 8 * k, 0, 4, 2.0f);
            fl(r, m, 128, 4, 1.0f);
            const float o = fv(r, -1.0f, 1.0f);
            for (int k = 0; k < 4; k++) m[136 + k] = o;
            if (r.n(6) == 0) fl(r, m, 136, 4, 1.0f);
            x.a = r.n(10) == 0 ? 8 * r.n(4) : 200;
            x.b = r.n(2) ? 2 + r.n(8) : r.n(4);
            x.c = static_cast<int>(r.w() & 0xff);
        };
        typedef MS i32 (*T)(V, C, C, C, u8);
        roda("e78c90_clip_segmento", N, seed, g,
             LADO { return static_cast<d3priv::domino_b::u32>(
                        ORIG(T, 0x140e78c90)(m + x.a, m, m + 128, m + 136, static_cast<u8>(x.c))); },
             LADO { return static_cast<d3priv::domino_b::u32>(
                        d::dmClipSegmentoPlano(m + x.a, m, m + 128, m + 136, static_cast<u8>(x.c))); },
             FLOAT);
        typedef MS i32 (*TP)(V, C, i32, C, C, u8);
        roda("e7cde0_clip_poligono", N, seed, g,
             LADO { return static_cast<d3priv::domino_b::u32>(
                        ORIG(TP, 0x140e7cde0)(m + x.a, m, x.b, m + 128, m + 136, static_cast<u8>(x.c))); },
             LADO { return static_cast<d3priv::domino_b::u32>(
                        d::dmClipPoligonoPlano(m + x.a, m, x.b, m + 128, m + 136, static_cast<u8>(x.c))); },
             FLOAT);
    }

    // ---- manifold ----
    {
        // ctx @0, triangle @64, polytope @128, edges @200, planes @300, verts @400
        auto g = GEN {
            x.usado = 1024;
            fl(r, m, 0, 40, 2.0f);
            fl(r, m, 64, 48, 2.0f);
            fl(r, m, 300, 64, 1.0f);
            fl(r, m, 400, 64, 3.0f);
            x.ptr(m, 0x80 / 4, 64);
            x.ptr(m, 0x88 / 4, 128);
            x.ptr(m, 128 + 0x20 / 4, 400);
            x.ptr(m, 128 + 0x28 / 4, 300);
            x.ptr(m, 128 + 0x38 / 4, 200);
            u8* e = by(m + 200);
            for (int k = 0; k < 24; k++) {
                e[4 * k] = static_cast<u8>(static_cast<std::int8_t>(r.n(24) - k));
                e[4 * k + 1] = static_cast<u8>(r.n(16));
                e[4 * k + 2] = static_cast<u8>(r.n(16));
                e[4 * k + 3] = static_cast<u8>(r.w());
            }
            poe<i32>(m, 500, r.n(3));
            poe<i32>(m, 501, r.n(23));
        };
        typedef MS u8 (*T)(C, C);
        roda("e7c0f0_arestas_minkowski", N, seed, g,
             LADO { (void)x; return ORIG(T, 0x140e7c0f0)(m, m + 500); },
             LADO { (void)x; return d::manifold_arestas_Minkowski(m, reinterpret_cast<const i32*>(m + 500)); },
             ESTRITO);
        typedef MS V (*TF)(C, V, V, i32);
        roda("e7cc40_consulta_face", N, seed,
             GEN {
                 fl(r, m, 0, 40, 2.0f);
                 fl(r, m, 64, 12, 1.0f);
                 if (r.n(8) == 0) for (int k = 0; k < 4; k++) m[68 + k] = m[64 + k];
                 fl(r, m, 300, 64, 1.0f);
                 x.ptr(m, 0x80 / 4, 64);
                 x.ptr(m, 0x88 / 4, 128);
                 x.ptr(m, 128 + 0x28 / 4, 300);
                 x.a = r.n(16);
                 x.b = r.n(8) == 0 ? 36 : 440;
                 x.c = r.n(8) == 0 ? 36 : 460;
             },
             LADO { return off(ORIG(TF, 0x140e7cc40)(m, m + x.b, m + x.c, x.a), m); },
             LADO { return off(d::manifold_consulta_face(m, m + x.b, m + x.c, x.a), m); }, FLOAT);
    }

    // ---- solvers ----
#define SOLVER(nome, va, fn)                                                                \
    {                                                                                       \
        typedef MS void (*T)(V, C, C);                                                      \
        roda(nome, N, seed, GEN { gera_solver(r, m, x); },                                  \
             LADO { (void)x; ORIG(T, va)(m, m + 256, m + 300); return 0; },                 \
             LADO { (void)x; d::fn(m, m + 256, m + 300); return 0; }, FLOAT);               \
    }
    SOLVER("e69ff0_joint_t1_vel", 0x140e69ff0, joint_t1_resolve_velocidade)
    SOLVER("e6d010_joint_t3_vel", 0x140e6d010, joint_t3_resolve_velocidade)
    SOLVER("e70370_joint_t4_vel", 0x140e70370, joint_t4_resolve_velocidade)
    SOLVER("e776a0_joint_t7_vel", 0x140e776a0, joint_t7_resolve_velocidade)
    {
        // solver @0, constraints(124)@64, points(24)@600, manifolds(80)@1200
        typedef MS void (*T)(V);
        roda("e7fe20_store_impulses", N, seed,
             GEN {
                 x.usado = kMax;
                 fl(r, m, 64, 496, 10.0f);
                 fl(r, m, 600, 576, 10.0f);
                 const int n = r.n(5);
                 x.ptr(m, 4, 64);
                 x.ptr(m, 8, 600);
                 poe<i32>(m, 12, n);
                 for (int k = 0; k < 4; k++) {
                     float* c = m + 64 + 124 * k;
                     x.ptr(m, 64 + 124 * k + 0x1d0 / 4, 1200 + 80 * (r.n(8) == 0 ? 0 : k));
                     poe<i32>(c, 0x1e8 / 4, r.n(16));
                     poe<i32>(c, 0x1ec / 4, r.n(6) - 1);
                 }
             },
             LADO { (void)x; ORIG(T, 0x140e7fe20)(m); return 0; },
             LADO { (void)x; d::dmContactSolver_StoreImpulses(m); return 0; }, FLOAT);
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = nullptr;
    long N = 300000;
    u64 seed = 1;
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!std::strcmp(argv[i], "--so") && i + 1 < argc) g_filtro = argv[++i];
        else if (!exe) exe = argv[i];
        else N = std::strtol(argv[i], nullptr, 0);
    }
    if (!exe || N <= 0) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--so nome]\n", argv[0]);
        return 2;
    }
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", exe);
        return 2;
    }
    testes(N, seed);
    std::printf("TOTAL difs=%ld seed=%llu N=%ld\n", g_total_difs, (unsigned long long)seed, N);
    return g_total_difs ? 1 : 0;
}

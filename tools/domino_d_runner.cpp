// Fase 3 DOMINO classe D: diferencial das puras que passam por assert contra as originais do
// exe mapeado em 0x140000000 (ms_abi + mmap, Linux x86-64). Base: domino_runner.
// Uso: domino_d_runner <exe> [N] [--seed S] [--so <trecho-do-nome>]
//   N casos por funcao (padrao 300000) + N/2 extremos.
// Preparacao: roda os inicializadores das constantes SIMD e liga a flag 14185e970 (assert
// vira no-op), entao os geradores tambem exercitam os caminhos com entrada invalida.
#include "d3priv/domino_d.hpp"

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
        if (mprotect(base, r(op + 56), PROT_READ | PROT_WRITE | PROT_EXEC) != 0) return false;
        // globais SIMD: os inicializadores 140109fd0..14010a100 (movaps/movaps/ret)
        for (u64 va = 0x140109fd0; va <= 0x14010a100; va += 0x10)
            reinterpret_cast<void (MS*)()>(at(va))();
        *static_cast<u8*>(at(0x14185e970)) = 1;  // assert vira no-op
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

constexpr int kMax = 2048;

struct Args {
    int a = 0, b = 0, c = 0;
    float f = 0;
    int np = 0;
    int p[512];             // palavras com ponteiro (guardado como deslocamento em bytes)
    int usado = 1024;
    int ign = 0, nign = 0;  // palavras fora da comparacao (lixo de pilha do original)
    void ptr(float* m, int palavra, int alvo) {
        const u64 v = static_cast<u64>(alvo) * 4;
        std::memcpy(m + palavra, &v, 8);
        p[np++] = palavra;
    }
};

long g_total_difs = 0;
const char* g_filtro = nullptr;

// Os dois lados rodam no MESMO buffer (w), entao ponteiros gravados comparam direto.
// float_ok: NaN nos dois lados com bits diferentes e tolerado.
template <class Gera, class Orig, class Nossa>
void roda(const char* nome, long N, u64 seed, Gera gera, Orig o, Nossa nv, bool float_ok) {
    if (g_filtro && !std::strstr(nome, g_filtro)) return;
    u64 h = seed;
    for (const char* c = nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    long casos = 0, difs = 0, nan_only = 0, nz = 0;
    alignas(16) static float base[kMax], w[kMax], mo[kMax];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kMax; k++) base[k] = -7777.25f;
        Args x;
        gera(rng, base, x);
        for (int k = 0; k < x.np; k++) {
            u64 v;
            std::memcpy(&v, base + x.p[k], 8);
            v += reinterpret_cast<u64>(w);
            std::memcpy(base + x.p[k], &v, 8);
        }
        const std::size_t bytes = static_cast<std::size_t>(x.usado) * 4;
        std::memcpy(w, base, sizeof w);
        const u64 ro = o(w, x);
        std::memcpy(mo, w, bytes);
        std::memcpy(w, base, sizeof w);
        const u64 rn = nv(w, x);
        bool dif = ro != rn, nan = false;
        if (ro != 0) nz++;
        int onde = -1;
        for (int k = 0; k < x.usado; k++) {
            if (k >= x.ign && k < x.ign + x.nign) continue;
            if (std::memcmp(mo + k, w + k, 4) == 0) continue;
            if (float_ok && std::isnan(mo[k]) && std::isnan(w[k])) { nan = true; continue; }
            dif = true;
            if (onde < 0) onde = k;
        }
        casos++;
        if (dif) {
            if (difs < 4)
                std::printf("  DIF %s caso=%ld ret=%llx/%llx mem[%d]=%08x/%08x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde,
                            onde >= 0 ? pega<u32>(mo, onde) : 0, onde >= 0 ? pega<u32>(w, onde) : 0);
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

// ---------------------------------------------------------------- geradores
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(8) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
void fl(Rng& r, float* m, int palavra, int np, float esc) {
    for (int k = 0; k < np; k++) m[palavra + k] = fv(r, -esc, esc);
    if (r.n(12) == 0)
        for (int k = 0; k < np; k++) m[palavra + k] = static_cast<float>(r.n(5) - 2);
}
u8* by(float* m, int palavra) { return reinterpret_cast<u8*>(m + palavra); }
// quaternion (quase sempre unitario)
void quat(Rng& r, float* m, int palavra) {
    float q[4], s = 0;
    for (float& v : q) { v = r.uni(-1, 1); s += v * v; }
    const float k = r.n(10) == 0 ? 1.0f : 1.0f / std::sqrt(s);
    for (int i = 0; i < 4; i++) m[palavra + i] = q[i] * k;
    if (r.n(8) == 0) { m[palavra] = m[palavra + 1] = m[palavra + 2] = 0; m[palavra + 3] = 1; }
    if (r.extremo && r.n(8) == 0) m[palavra + r.n(4)] = r.especial();
}

// lacos de vertices (prisma de k lados ou tetraedro) -> half-edges {?, vertice, ?, prox}
struct Topo {
    int nv, nf, ne;
    int face_edge[16];
    u8 vert[64], prox[64];
};
Topo topologia(Rng& r) {
    Topo t{};
    int lacos[16][8], tam[16];
    if (r.n(4) == 0) {
        t.nv = 4;
        t.nf = 4;
        const int tet[4][3] = {{0, 2, 1}, {0, 1, 3}, {1, 2, 3}, {0, 3, 2}};
        for (int f = 0; f < 4; f++) {
            tam[f] = 3;
            for (int k = 0; k < 3; k++) lacos[f][k] = tet[f][k];
        }
    } else {
        const int k = 3 + r.n(6);
        t.nv = 2 * k;
        t.nf = k + 2;
        tam[0] = tam[1] = k;
        for (int i = 0; i < k; i++) {
            lacos[0][i] = k - 1 - i;
            lacos[1][i] = k + i;
            const int j = (i + 1) % k;
            const int q[4] = {i, j, k + j, k + i};
            tam[2 + i] = 4;
            for (int c = 0; c < 4; c++) lacos[2 + i][c] = q[c];
        }
    }
    t.ne = 0;
    for (int f = 0; f < t.nf; f++) t.ne += tam[f];
    int perm[64];
    for (int i = 0; i < t.ne; i++) perm[i] = i;
    std::shuffle(perm, perm + t.ne, r.g);
    int pos = 0;
    for (int f = 0; f < t.nf; f++) {
        t.face_edge[f] = perm[pos + r.n(tam[f])];
        for (int i = 0; i < tam[f]; i++) {
            const int e = perm[pos + i];
            t.vert[e] = static_cast<u8>(lacos[f][i]);
            t.prox[e] = static_cast<u8>(perm[pos + (i + 1) % tam[f]]);
        }
        pos += tam[f];
    }
    return t;
}
// polytope: struct @b, verts @b+64, planos @b+256, face->aresta @b+400, arestas @b+440 (ate b+700)
Topo polytope(Rng& r, float* m, Args& x, int b) {
    const Topo t = topologia(r);
    fl(r, m, b, 32, 10.0f);
    fl(r, m, b + 64, 4 * 24, 10.0f);
    // planos de um convexo em torno da origem
    for (int i = 0; i < 16; i++) {
        float n[3], s = 0;
        for (float& v : n) { v = r.uni(-1, 1); s += v * v; }
        for (int k = 0; k < 3; k++) m[b + 256 + 4 * i + k] = n[k] / std::sqrt(s);
        if (r.n(6) == 0)
            for (int k = 0; k < 3; k++) m[b + 256 + 4 * i + k] = i % 6 / 2 == k ? (i & 1 ? -1.f : 1.f) : 0.f;
        m[b + 256 + 4 * i + 3] = fv(r, -0.5f, 4.0f);
    }
    x.ptr(m, b + 8, b + 64);
    x.ptr(m, b + 10, b + 256);
    x.ptr(m, b + 12, b + 400);
    x.ptr(m, b + 14, b + 440);
    u8* fe = by(m, b + 400);
    u8* e = by(m, b + 440);
    for (int i = 0; i < 64; i++) fe[i] = static_cast<u8>(r.n(t.ne));
    for (int i = 0; i < 1024; i++) e[i] = static_cast<u8>(r.n(t.nv));
    for (int f = 0; f < t.nf; f++) fe[f] = static_cast<u8>(t.face_edge[f]);
    for (int i = 0; i < t.ne; i++) {
        e[4 * i + 1] = t.vert[i];
        e[4 * i + 3] = t.prox[i];
    }
    // contagens: as vezes menores que o real (exercita o caminho do assert)
    poe<i32>(m, b + 16, r.n(12) == 0 ? r.n(t.nv + 1) : t.nv);
    poe<i32>(m, b + 17, r.n(16) == 0 ? r.n(t.nf + 1) : t.nf);
    poe<i32>(m, b + 18, r.n(12) == 0 ? r.n(t.ne + 1) : t.ne);
    return t;
}

// anel de half-edges: {+0 vertice*, +8 face*, +0x18 prox, +0x20 gemea}, 12 palavras cada
void anel(float* m, Args& x, int e0, int n) {
    for (int i = 0; i < n; i++) x.ptr(m, e0 + 12 * i + 6, e0 + 12 * ((i + 1) % n));
}

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define GEN [](Rng& r, float* m, Args& x)
#define LADO [](float* m, const Args& x) -> u64

u64 off(const void* p, const float* m) {
    return p ? static_cast<u64>(reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(m)) : 0;
}

void testes(long N, u64 seed) {
    namespace d = d3priv::domino;
    using V = void*;
    using C = const void*;
    // -------------------------------------------------- matematica / shapes
    {
        typedef MS V (*T)(V, C, C, float);
        auto g = GEN {
            fl(r, m, 0, 12, 50.f);
            fl(r, m, 16, 4, 10.f);
            x.f = fv(r, 0, 20);
            x.a = r.n(8) == 0 ? 0 : 64;
        };
        roda("e43160_inercia_diagonal", N, seed, g,
             LADO { return off(ORIG(T, 0x140e43160)(m + x.a, m, m + 16, x.f), m); },
             LADO { return off(d::inercia_diagonal_43160(m + x.a, m, m + 16, x.f), m); }, true);
    }
    {
        typedef MS V (*T)(C, V);
        roda("e46e70_swept_aabb_default", N, seed, GEN { fl(r, m, 0, 32, 10.f); x.a = 4 * r.n(8); },
             LADO { return off(ORIG(T, 0x140e46e70)(m, m + x.a), m); },
             LADO { return off(d::dmShape_ComputeSweptAABB_default(m, m + x.a), m); }, false);
    }
    {
        typedef MS void (*T)(V, C);
        roda("e59df0_proxy_set", N, seed,
             GEN {
                 fl(r, m, 0, 64, 10.f);
                 poe<i32>(m, 2, r.n(6) == 0 ? static_cast<i32>(r.w()) : r.n(4));
                 x.ptr(m, 8, 32);
                 poe<i32>(m, 16, r.n(64));
             },
             LADO { (void)x; ORIG(T, 0x140e59df0)(m + 80, m); return 0; },
             LADO { (void)x; d::dmProxy_Set(m + 80, m); return 0; }, false);
    }
    {
        typedef MS V (*T)(C, V, i32);
        roda("e56ce0_proxy_get_vertex", N, seed,
             GEN {
                 fl(r, m, 32, 128, 10.f);
                 const int n = 1 + r.n(16);
                 x.ptr(m, 0, 64);
                 poe<i32>(m, 2, n);
                 x.a = r.n(n + 4) - 2;
                 x.b = 160 + r.n(8);
             },
             LADO { return off(ORIG(T, 0x140e56ce0)(m, m + x.b, x.a), m); },
             LADO { return off(d::dmProxy_GetVertex(m, m + x.b, x.a), m); }, false);
    }
    {
        typedef MS void (*T)(C, V, float);
        roda("e57d10_sphere_mass", N, seed,
             GEN {
                 fl(r, m, 0, 16, 20.f);
                 m[3] = fv(r, 0, 5);
                 x.f = fv(r, 0, 10);
                 x.ign = 64 + 12;
                 x.nign = 4;
             },
             LADO { ORIG(T, 0x140e57d10)(m, m + 64, x.f); return 0; },
             LADO { d::dmSphere_ComputeMass(m, m + 64, x.f); return 0; }, true);
        roda("e577e0_capsule_mass", N, seed,
             GEN {
                 fl(r, m, 0, 16, 20.f);
                 m[3] = fv(r, 0, 5);
                 const int k = r.n(12);
                 if (k < 3) {  // degenerada / alinhada ao eixo Y (ramos alternativos)
                     for (int i = 0; i < 4; i++) m[8 + i] = m[4 + i];
                     if (k == 1) m[9] -= r.uni(0, 3);
                     if (k == 2) { m[9] += r.uni(0, 3); m[8] += r.uni(-1e-4f, 1e-4f); }
                 } else if (k == 3) {
                     for (int i = 0; i < 4; i++) m[8 + i] = m[4 + i];
                     m[9] -= r.uni(0, 3);
                     m[8] += r.uni(-1e-3f, 1e-3f);
                 }
                 x.f = fv(r, 0, 10);
                 x.ign = 64 + 12;
                 x.nign = 4;
             },
             LADO { ORIG(T, 0x140e577e0)(m, m + 64, x.f); return 0; },
             LADO { d::dmCapsule_ComputeMass(m, m + 64, x.f); return 0; }, true);
        roda("e60fe0_polytope_mass", N, seed,
             GEN {
                 polytope(r, m, x, 0);
                 x.f = fv(r, 0, 10);
                 x.ign = 800 + 12;
                 x.nign = 4;
             },
             LADO { ORIG(T, 0x140e60fe0)(m, m + 800, x.f); return 0; },
             LADO { d::dmPolytope_ComputeMass(m, m + 800, x.f); return 0; }, true);
    }
    {
        typedef MS V (*T)(C, V, C);
        roda("e61980_area_projetada", N, seed,
             GEN { polytope(r, m, x, 0); fl(r, m, 840, 4, 1.f); },
             LADO { (void)x; return off(ORIG(T, 0x140e61980)(m, m + 800, m + 840), m); },
             LADO { (void)x; return off(d::dmPolytope_AreaProjetada(m, m + 800, m + 840), m); }, true);
    }
    // -------------------------------------------------- polytope
    {
        typedef MS i32 (*T)(C, V, C);
        roda("e62da0_suporte", N, seed,
             GEN { polytope(r, m, x, 0); fl(r, m, 840, 4, 1.f); },
             LADO { (void)x; return static_cast<u32>(ORIG(T, 0x140e62da0)(m, m + 800, m + 840)); },
             LADO { (void)x; return static_cast<u32>(d::polytope_suporte(m, m + 800, m + 840)); }, true);
    }
    {
        typedef MS i32 (*T)(C, C, i32);
        roda("e62ee0_face_incidente", N, seed,
             GEN {
                 const Topo t = polytope(r, m, x, 0);
                 fl(r, m, 840, 4, 1.f);
                 x.a = r.n(t.nv + 2);
             },
             LADO { return static_cast<u32>(ORIG(T, 0x140e62ee0)(m, m + 840, x.a)); },
             LADO { return static_cast<u32>(d::polytope_face_incidente(m, m + 840, x.a)); }, true);
    }
    {
        typedef MS u8 (*T)(C, V, C, C);
        roda("e63160_polytope_raycast", N, seed,
             GEN {
                 polytope(r, m, x, 0);
                 poe<i32>(m, 17, r.n(14) == 0 ? 0 : 4 + r.n(13));
                 quat(r, m, 900);
                 fl(r, m, 904, 4, 3.f);
                 fl(r, m, 920, 8, 12.f);  // p1, p2
                 for (int k = 0; k < 4; k++) {  // p2 perto do centro
                     if (r.n(2)) m[924 + k] = m[904 + k] + r.uni(-1, 1);
                 }
                 const float mf = fv(r, -0.1f, 1.5f), raio = r.n(2) ? 0.f : fv(r, 0, 1);
                 for (int k = 0; k < 4; k++) { m[928 + k] = mf; m[932 + k] = raio; }
                 (void)x;
             },
             LADO { (void)x; return ORIG(T, 0x140e63160)(m, m + 960, m + 920, m + 900); },
             LADO { (void)x; return d::dmPolytope_RayCast(m, m + 960, m + 920, m + 900); }, true);
    }
    {
        typedef MS void (*T)(V, V, V, V, V);
        roda("e634c0_calc_planos", N, seed,
             GEN {
                 fl(r, m, 0, 64, 10.f);
                 fl(r, m, 64, 12, 20.f);
                 if (r.n(16) == 0)  // triangulo degenerado
                     for (int k = 0; k < 4; k++) m[72 + k] = m[68 + k];
                 (void)x;
             },
             LADO { (void)x; ORIG(T, 0x140e634c0)(m, m + 64, m + 96, m + 128, m + 160); return 0; },
             LADO { (void)x; d::polytope_calc_planos(m, m + 64, m + 96, m + 128, m + 160); return 0; },
             true);
    }
    {
        typedef MS V (*T)(C, V, i32);
        roda("e7c030_aresta_ref", N, seed,
             GEN {
                 const Topo t = polytope(r, m, x, 0);
                 x.a = r.n(t.ne + 3) - (r.n(8) == 0 ? 2 : 0);
             },
             LADO { return off(ORIG(T, 0x140e7c030)(m, m + 800, x.a), m); },
             LADO { return off(d::manifold_aresta_ref(m, m + 800, x.a), m); }, false);
    }
    {
        typedef MS void (*T)(C, V, i32);
        roda("e7caf0_consulta_face", N, seed,
             GEN {
                 polytope(r, m, x, 128);
                 fl(r, m, 0, 16, 3.f);
                 quat(r, m, 16);
                 quat(r, m, 20);
                 fl(r, m, 36, 4, 1.f);
                 fl(r, m, 900, 96, 2.f);
                 const int n = 1 + r.n(12);
                 poe<i32>(m, 932, n);
                 x.ptr(m, 32, 900);
                 x.ptr(m, 34, 128);
                 x.a = r.n(n + 2) - (r.n(8) == 0 ? 1 : 0);
             },
             LADO { ORIG(T, 0x140e7caf0)(m, m + 848, x.a); return 0; },
             LADO { d::manifold_consulta_face_assert(m, m + 848, x.a); return 0; }, true);
    }
    // -------------------------------------------------- height field / tree mesh
    auto g_hf = GEN {
        const int w = 2 + r.n(11), h = 2 + r.n(11), ntri = (w - 1) * (h - 1) * 2;
        for (int k = 0; k < 4 * 128; k++) poe<u32>(m, 64 + k, r.w());
        poe<i32>(m, 5, ntri);
        poe<i32>(m, 6, r.n(16) == 0 ? r.n(2) : h);
        poe<i32>(m, 7, w);
        m[8] = fv(r, 0.1f, 5.f);
        m[9] = fv(r, -10, 10);
        m[10] = fv(r, -0.01f, 0.01f);
        x.ptr(m, 12, 128);
        x.a = r.n(ntri + 2) - (r.n(10) == 0 ? 2 : 0);
    };
    {
        typedef MS std::uint16_t (*T)(C, i32);
        roda("e66700_hf_material", N, seed, g_hf,
             LADO { return ORIG(T, 0x140e66700)(m, x.a); },
             LADO { return d::dmHeightField_66700(m, x.a); }, false);
        typedef MS u8 (*T2)(C, i32);
        roda("e67290_hf_slot12", N, seed, g_hf,
             LADO { return ORIG(T2, 0x140e67290)(m, x.a); },
             LADO { return d::dmHeightField_slot12(m, x.a); }, false);
        typedef MS void (*T3)(C, V, i32);
        roda("e667c0_hf_get_triangle", N, seed, g_hf,
             LADO { ORIG(T3, 0x140e667c0)(m, m + 900, x.a); return 0; },
             LADO { d::dmHeightField_GetTriangle(m, m + 900, x.a); return 0; }, true);
    }
    auto g_malha = GEN {
        const int nv = 3 + r.n(14), nt = 1 + r.n(8);
        fl(r, m, 0, 64, 4.f);
        fl(r, m, 64, 64, 20.f);
        poe<i32>(m, 5, nt);
        for (int t = 0; t < 8; t++) {
            const int b = 160 + 7 * t;
            for (int k = 0; k < 3; k++) poe<i32>(m, b + k, r.n(nv));
            for (int k = 3; k < 6; k++) poe<i32>(m, b + k, r.n(3) == 0 ? -1 : r.n(nv));
            poe<u32>(m, b + 6, r.w());
        }
        x.ptr(m, 30, 64);
        x.ptr(m, 32, 160);
        quat(r, m, 320);
        fl(r, m, 324, 4, 50.f);
        x.a = r.n(nt);
    };
    {
        typedef MS void (*T)(C, V, i32);
        roda("e684f0_mesh_get_triangle", N, seed, g_malha,
             LADO { ORIG(T, 0x140e684f0)(m, m + 256, x.a); return 0; },
             LADO { d::dmTreeMesh_GetTriangle(m, m + 256, x.a); return 0; }, true);
        roda("e685b0_mesh_slot15", N, seed, g_malha,
             LADO { ORIG(T, 0x140e685b0)(m, m + 256, x.a); return 0; },
             LADO { d::dmTreeMesh_slot15(m, m + 256, x.a); return 0; }, true);
        typedef MS void (*T2)(C, V, i32, C);
        roda("e68750_mesh_slot14", N, seed, g_malha,
             LADO { ORIG(T2, 0x140e68750)(m, m + 256, x.a, m + 320); return 0; },
             LADO { d::dmTreeMesh_slot14(m, m + 256, x.a, m + 320); return 0; }, true);
    }
    // -------------------------------------------------- hull builder
    // hull @0; faces @800+28i; vertices de conflito @1100+12i; arestas @1300+12i
    {
        typedef MS void (*T)(V);
        roda("e4fe40_limpa_faces", N, seed,
             GEN {
                 const int nv = 4 + r.n(13), nf = r.n(7);
                 fl(r, m, 64, 16 * 16, 10.f);
                 x.ptr(m, 0, 64);
                 poe<i32>(m, 2, nv);
                 if (nf) x.ptr(m, 4, 512);
                 else poe<u64>(m, 4, 0);
                 int e = 800;
                 for (int f = 0; f < nf; f++) {
                     const int b = 512 + 28 * f, n = 3 + r.n(3);
                     x.ptr(m, b, e);
                     if (f + 1 < nf) x.ptr(m, b + 6, b + 28);
                     else poe<u64>(m, b + 6, 0);
                     anel(m, x, e, n);
                     for (int i = 0; i < n; i++) x.ptr(m, e + 12 * i, 64 + 16 * r.n(nv));
                     e += 12 * n;
                 }
                 x.usado = 1280;
             },
             LADO { (void)x; ORIG(T, 0x140e4fe40)(m); return 0; },
             LADO { (void)x; d::hull_limpa_faces(m); return 0; }, false);
    }
    {
        typedef MS void (*T)(C, V);
        roda("e4ef20_centroide_faces", N, seed,
             GEN {
                 const int nf = r.n(7);
                 fl(r, m, 64, 16 * 4, 10.f);
                 poe<i32>(m, 2, r.n(8) == 0 ? r.n(3) : 4 + r.n(12));
                 if (nf) x.ptr(m, 4, 512);
                 else poe<u64>(m, 4, 0);
                 int e = 800;
                 for (int f = 0; f < nf; f++) {
                     const int b = 512 + 28 * f, n = 3 + r.n(3);
                     x.ptr(m, b, e);
                     if (f + 1 < nf) x.ptr(m, b + 6, b + 28);
                     else poe<u64>(m, b + 6, 0);
                     poe<i32>(m, b + 24, r.n(8) == 0 ? r.n(3) : n);
                     anel(m, x, e, n);
                     for (int i = 0; i < n; i++) x.ptr(m, e + 12 * i, 64 + 4 * r.n(16));
                     e += 12 * n;
                 }
                 x.usado = 1280;
             },
             LADO { (void)x; ORIG(T, 0x140e4ef20)(m, m + 32); return 0; },
             LADO { (void)x; d::hull_cria_faces_iniciais(m, m + 32); return 0; }, true);
    }
    {
        typedef MS void (*T)(V, V);
        roda("e50170_descarta_face", N, seed,
             GEN {
                 for (int k = 0; k < 256; k++) poe<u32>(m, 800 + k, r.w());
                 const int a = r.n(8);
                 x.a = 800 + 28 * a;
                 for (int w : {4, 6}) {
                     if (r.n(3) == 0) poe<u64>(m, x.a + w, 0);
                     else x.ptr(m, x.a + w, 800 + 28 * ((a + 1 + r.n(7)) % 8));
                 }
                 x.ptr(m, 4, r.n(2) ? x.a : 800 + 28 * r.n(8));
                 if (r.n(3) == 0) poe<u64>(m, 780, 0);
                 else x.ptr(m, 780, 800 + 28 * r.n(8));
                 poe<i32>(m, x.a + 26, r.n(3));
             },
             LADO { ORIG(T, 0x140e50170)(m, m + x.a); return 0; },
             LADO { d::hull_descarta_face(m, m + x.a); return 0; }, false);
    }
    // cadeia de conflitos em hull+0xc38 (vertices 8..15), agrupada por face
    static const auto cadeia = [](Rng& r, float* m, Args& x, int nf, bool cabecas) {
        const int n = r.n(9);
        if (!n) poe<u64>(m, 782, 0);
        else x.ptr(m, 782, 1100 + 12 * 8);
        int face = r.n(nf), ult = -1;
        int cab[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
        for (int i = 0; i < n; i++) {
            const int v = 1100 + 12 * (8 + i);
            if (r.n(3) == 0) face = r.n(nf);
            x.ptr(m, v + 10, 800 + 28 * face);
            if (cab[face] < 0) cab[face] = v;
            if (ult < 0) poe<u64>(m, v + 6, 0);
            else x.ptr(m, v + 6, ult);
            if (i + 1 < n) x.ptr(m, v + 8, v + 12);
            else poe<u64>(m, v + 8, 0);
            ult = v;
        }
        if (cabecas)
            for (int f = 0; f < nf; f++) {
                if (cab[f] < 0) poe<u64>(m, 800 + 28 * f + 2, 0);
                else x.ptr(m, 800 + 28 * f + 2, cab[f]);
            }
    };
    static const auto faces = [](Rng& r, float* m) {
        for (int f = 0; f < 8; f++) {
            const int b = 800 + 28 * f;
            fl(r, m, b + 8, 4, 1.f);
            const float o = fv(r, -5, 5);
            for (int k = 0; k < 4; k++) m[b + 20 + k] = r.n(10) == 0 ? fv(r, -5, 5) : o;
            poe<i32>(m, b + 26, r.n(12) == 0 ? 2 : r.n(4) == 0 ? 1 : 0);
        }
    };
    {
        typedef MS V (*T)(C);
        roda("e50250_proximo_conflito", N, seed,
             GEN {
                 faces(r, m);
                 fl(r, m, 1100, 16 * 12, 10.f);
                 cadeia(r, m, x, 1 + r.n(3), true);
                 x.usado = 1300;
             },
             LADO { (void)x; return off(ORIG(T, 0x140e50250)(m), m); },
             LADO { (void)x; return off(d::hull_proximo_conflito(m), m); }, false);
    }
    {
        typedef MS void (*T)(V);
        roda("e50980_nova_face", N, seed,
             GEN {
                 faces(r, m);
                 fl(r, m, 1100, 16 * 12, 10.f);
                 const int nf = 1 + r.n(8), nv = r.n(9);
                 cadeia(r, m, x, nf, true);
                 poe<i32>(m, 264, r.n(10) == 0 ? 0 : nf);
                 for (int f = 0; f < 8; f++) x.ptr(m, 266 + 2 * f, 800 + 28 * f);
                 const float lim = fv(r, -1, 2);
                 for (int k = 0; k < 4; k++) m[788 + k] = lim;
                 if (!nv) poe<u64>(m, 784, 0);
                 else x.ptr(m, 784, 1100);
                 for (int i = 0; i < nv; i++) {
                     if (i + 1 < nv) x.ptr(m, 1100 + 12 * i + 8, 1100 + 12 * (i + 1));
                     else poe<u64>(m, 1100 + 12 * i + 8, 0);
                 }
                 x.usado = 1300;
             },
             LADO { (void)x; ORIG(T, 0x140e50980)(m); return 0; },
             LADO { (void)x; d::hull_nova_face(m); return 0; }, false);
    }
    // dois aneis: face A @800, face B @828; arestas @1300 e @1400
    static const auto dois_aneis = [](Rng& r, float* m, Args& x) {
        for (int k = 0; k < 2; k++) {
            const int e = 1300 + 100 * k, n = 3 + r.n(4);
            x.ptr(m, 800 + 28 * k, e);
            anel(m, x, e, n);
            for (int i = 0; i < n; i++) {
                x.ptr(m, e + 12 * i, 64 + 4 * r.n(8));
                if (r.n(8) == 0) x.ptr(m, e + 12 * i + 8, 64);  // gemea ja ligada -> assert
                else poe<u64>(m, e + 12 * i + 8, 0);
            }
        }
        x.usado = 1500;
    };
    {
        typedef MS void (*T)(V, V, i32, V, i32);
        roda("e50380_funde_arestas", N, seed,
             GEN { dois_aneis(r, m, x); x.a = r.n(10) - 1; x.b = r.n(10) - 1; },
             LADO { ORIG(T, 0x140e50380)(m, m + 800, x.a, m + 828, x.b); return 0; },
             LADO { d::hull_funde_arestas(m, m + 800, x.a, m + 828, x.b); return 0; }, false);
        typedef MS void (*T2)(V, V);
        roda("e504b0_liga_arestas", N, seed,
             GEN { dois_aneis(r, m, x); x.a = 1300 + 12 * r.n(3); x.b = 1400 + 12 * r.n(3); },
             LADO { ORIG(T2, 0x140e504b0)(m + x.a, m + x.b); return 0; },
             LADO { d::hull_liga_arestas(m + x.a, m + x.b); return 0; }, false);
    }
    {
        typedef MS void (*T)(C);
        roda("e50d10_valida_face", N, seed,
             GEN {
                 const int n = 3 + r.n(4);
                 x.ptr(m, 0, 64);
                 poe<i32>(m, 24, r.n(8) == 0 ? r.n(3) : n);
                 anel(m, x, 64, n);
                 for (int i = 0; i < n; i++) {
                     const int e = 64 + 12 * i;
                     x.ptr(m, e, 400 + 4 * r.n(4));
                     x.ptr(m, e + 2, 500 + 28 * r.n(2));
                     x.ptr(m, e + 8, 64 + 12 * r.n(n));
                 }
                 for (int f = 0; f < 2; f++) poe<i32>(m, 500 + 28 * f + 26, r.n(2));
             },
             LADO { (void)x; ORIG(T, 0x140e50d10)(m); return 0; },
             LADO { (void)x; d::hull_valida_face(m); return 0; }, false);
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

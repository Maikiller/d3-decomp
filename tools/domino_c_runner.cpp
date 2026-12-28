// Fase 3 DOMINO classe C: diferencial contra o exe mapeado. Copia adaptada de domino_runner.
// Uso: domino_c_runner <exe> [N] [--seed S] [--so <trecho-do-nome>]
// Antes dos testes roda os inicializadores 140109fd0..14010a100 (constantes SIMD em .data).
#include "d3priv/domino_c.hpp"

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
        // .data precisa continuar gravavel para os inicializadores: imagem RWX.
        if (mprotect(base, r(op + 56), PROT_READ | PROT_WRITE | PROT_EXEC) != 0) return false;
        // inicializadores das constantes SIMD: movaps xmm0,[rdata]; movaps [data],xmm0; ret
        for (std::uint64_t va = 0x140109fd0ull; va <= 0x14010a100ull; va += 0x10)
            reinterpret_cast<void(__attribute__((ms_abi))*)()>(at(va))();
        // confere alguns valores: sem isso o diferencial compararia contra zeros
        auto p32 = [&](std::uint64_t va) { std::uint32_t v; std::memcpy(&v, at(va), 4); return v; };
        return p32(0x14185e9d0) == 0x3f800000u && p32(0x14185ea30) == 0x057a0000u &&
               p32(0x14185eaa0) == 0x40c90fdbu && p32(0x14185eae0) == 0xffffffffu;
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
    int p[24];  // palavras que contem ponteiro (guardado como deslocamento em bytes)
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

void para_endereco(float* m, const Args& x, bool ida) {
    for (int k = 0; k < x.np; k++) {
        u64 v = pega<u64>(m, x.p[k]);
        const u64 base = reinterpret_cast<u64>(m);
        if (ida) v += base;
        else v -= base;
        poe(m, x.p[k], v);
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
        para_endereco(mo, x, true);
        para_endereco(mn, x, true);
        u64 ro = o(mo, x), rn = nv(mn, x);
        para_endereco(mo, x, false);
        para_endereco(mn, x, false);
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

// ---- geradores ----
void bytes_rand(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, r.n(16) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(5) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
// vetores de 4 floats; as vezes inteiros pequenos (empates)
void fl(Rng& r, float* m, int palavra, int np, float esc) {
    for (int k = 0; k < np; k++) m[palavra + k] = fv(r, -esc, esc);
    if (r.n(12) == 0) for (int k = 0; k < np; k++) m[palavra + k] = static_cast<float>(r.n(5) - 2);
}
u64 off(const void* p, const float* m) {
    return static_cast<u64>(reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(m));
}
u8* by(float* m) { return reinterpret_cast<u8*>(m); }

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define GEN [](Rng& r, float* m, Args& x)
#define LADO [](float* m, const Args& x) -> u64

// retorno vec4 (xmm0): grava na palavra indicada para entrar na comparacao de memoria
void guarda(float* m, int palavra, __m128 v) { _mm_storeu_ps(m + palavra, v); }

void testes_mat(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    // matriz @0 (3 colunas), b @16, saida @64 (as vezes sobre a entrada)
    auto g_mat = GEN {
        fl(r, m, 0, 12, 10.0f);
        fl(r, m, 16, 4, 10.0f);
        if (r.n(6) == 0) m[4] = m[1];
        if (r.n(10) == 0) for (int k = 0; k < 4; k++) m[4 + k] = m[k];  // singular
        x.a = r.n(8) == 0 ? 4 * r.n(4) : 64;
    };
#define M_OUT(nome, va, fn)                                                       \
    {                                                                             \
        typedef MS V (*T)(V, C);                                                  \
        roda(nome, N, seed, g_mat,                                                \
             LADO { return off(ORIG(T, va)(m + x.a, m), m); },                    \
             LADO { return off(d::fn(m + x.a, m), m); }, FLOAT);                  \
    }
    M_OUT("e433c0_mat22_inversa", 0x140e433c0, mat22_inversa)
    M_OUT("e43460_mat33_inversa", 0x140e43460, mat33_inversa)
#define M_VEC(nome, va, fn)                                                                  \
    {                                                                                        \
        typedef MS __m128 (*T)(C, C);                                                        \
        roda(nome, N, seed, g_mat,                                                           \
             LADO { (void)x; guarda(m, 128, ORIG(T, va)(m, m + 16)); return 0; },            \
             LADO { (void)x; guarda(m, 128, d::fn(m, m + 16)); return 0; }, FLOAT);          \
    }
    M_VEC("e43590_mat33_resolve_a", 0x140e43590, mat33_resolve_a)
    M_VEC("e436f0_mat22_resolve", 0x140e436f0, mat22_resolve)
    M_VEC("e437b0_mat33_resolve_b", 0x140e437b0, mat33_resolve_b)
}

void testes_forma(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    // forma @0 (r@3, c1@4, c2@8, v3@12), vetor @16, xf @24, saida @64
    auto g_forma = GEN {
        fl(r, m, 0, 16, 20.0f);
        m[3] = fv(r, 0, 5);
        fl(r, m, 16, 4, 3.0f);
        x.a = r.n(8) == 0 ? 4 * r.n(4) : 64;
    };
#define F_OUT(nome, va, fn)                                                       \
    {                                                                             \
        typedef MS V (*T)(C, V);                                                  \
        roda(nome, N, seed, g_forma,                                              \
             LADO { return off(ORIG(T, va)(m, m + x.a), m); },                    \
             LADO { return off(d::fn(m, m + x.a), m); }, FLOAT);                  \
    }
    F_OUT("e45420_tri_centroide", 0x140e45420, dmTriangle_Centroide)
    F_OUT("e577c0_capsule_centro", 0x140e577c0, dmCapsule_Centro)
    F_OUT("e57e30_sphere_area_proj", 0x140e57e30, dmSphere_AreaProjetada)
    F_OUT("e58190_capsule_area", 0x140e58190, dmCapsule_Area)
    F_OUT("e581f0_sphere_area", 0x140e581f0, dmSphere_Area)
    F_OUT("e58220_capsule_volume", 0x140e58220, dmCapsule_Volume)
    F_OUT("e58290_sphere_volume", 0x140e58290, dmSphere_Volume)
#define F_IN(nome, va, fn)                                                                  \
    {                                                                                       \
        typedef MS void (*T)(V, C);                                                         \
        roda(nome, N, seed, g_forma,                                                        \
             LADO { const int o = x.a == 64 ? 16 : x.a; ORIG(T, va)(m, m + o); return 0; }, \
             LADO { const int o = x.a == 64 ? 16 : x.a; d::fn(m, m + o); return 0; }, FLOAT); \
    }
    F_IN("e57730_capsule_scale", 0x140e57730, dmCapsule_Scale)
    F_IN("e57780_sphere_scale", 0x140e57780, dmSphere_Scale)
    {
        typedef MS V (*T)(C, V, C);
        roda("e57dc0_capsule_area_proj", N, seed, g_forma,
             LADO { return off(ORIG(T, 0x140e57dc0)(m, m + x.a, m + 16), m); },
             LADO { return off(d::dmCapsule_AreaProjetada(m, m + x.a, m + 16), m); }, FLOAT);
    }
    {
        // esfera @0, xf @16 (q,p), normal @32, desloc @40, saidas @48 e @52
        typedef MS void (*T)(C, V, V, C, C, C);
        roda("e58050_sphere_empuxo", N, seed,
             GEN { fl(r, m, 0, 16, 5.0f);
                   m[3] = fv(r, 0, 5);
                   fl(r, m, 16, 4, 1.0f);
                   fl(r, m, 20, 4, 5.0f);
                   fl(r, m, 32, 4, 1.0f);
                   fl(r, m, 40, 4, 8.0f);
                   if (r.n(2)) m[33] = m[34] = m[32];
                   x.a = r.n(8) == 0 ? 48 : 52; },
             LADO { ORIG(T, 0x140e58050)(m, m + 48, m + x.a, m + 16, m + 32, m + 40); return 0; },
             LADO { d::dmSphere_Empuxo(m, m + 48, m + x.a, m + 16, m + 32, m + 40); return 0; }, FLOAT);
    }
}

void testes_corpo(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    {
        typedef MS u8 (*T)(C, C);
        roda("e405d0_body_repouso", N, seed,
             GEN { (void)x; fl(r, m, 0, 100, 2.0f); fl(r, m, 128, 4, 10.0f); m[95] = fv(r, 0, 10); m[96] = fv(r, 0, 3); },
             LADO { (void)x; return ORIG(T, 0x140e405d0)(m, m + 128); },
             LADO { (void)x; return d::dmBody_teste_repouso(m, m + 128); }, ESTRITO);
    }
    {
        typedef MS void (*T)(V, C);
        roda("e40e40_body_set_transform", N, seed,
             GEN { fl(r, m, 0, 64, 5.0f); fl(r, m, 128, 8, 2.0f); x.a = r.n(8) == 0 ? 4 * r.n(8) : 128; },
             LADO { ORIG(T, 0x140e40e40)(m, m + x.a); return 0; },
             LADO { d::dmBody_SetTransform(m, m + x.a); return 0; }, FLOAT);
        roda("e55330_sweep_advance", N, seed,
             GEN { (void)x; fl(r, m, 0, 24, 3.0f); fl(r, m, 64, 4, 1.0f);
                   const float a0 = fv(r, 0, 1.1f), a = fv(r, 0, 1.2f);
                   for (int k = 0; k < 4; k++) { m[20 + k] = a0; m[64 + k] = a; }
                   if (r.n(8) == 0) m[64 + r.n(4)] = fv(r, -1, 1); },
             LADO { (void)x; ORIG(T, 0x140e55330)(m, m + 64); return 0; },
             LADO { (void)x; d::dmSweep_Advance(m, m + 64); return 0; }, FLOAT);
    }
    {
        // contato @0, mundo @64 (0x490 bytes), corpos @400 (4 x 0x1a0), transforms @900, saida @1200
        typedef MS V (*T)(C, V, C);
        roda("e4bff0_contato_transform", N, seed,
             GEN { fl(r, m, 400, 500, 3.0f); fl(r, m, 900, 80, 3.0f);
                   poe<i32>(m, 16, r.n(4)); poe<i32>(m, 29, r.n(3));
                   x.ptr(m, 64 + 148, 400); x.ptr(m, 64 + 156, 900);
                   poe<u32>(m, 64 + 290, r.w()); x.usado = 1300; },
             LADO { (void)x; return off(ORIG(T, 0x140e4bff0)(m, m + 1200, m + 64), m); },
             LADO { (void)x; return off(d::contato_transform_fixture(m, m + 1200, m + 64), m); }, FLOAT);
    }
}

void testes_hull(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    {
        // conjunto @0 {ptr, n@2}, tol @4, pontos @16 (0x40 cada)
        typedef MS void (*T)(V, C);
        roda("e4ed10_hull_solda", N, seed,
             GEN { const int n = r.n(10);
                   x.ptr(m, 0, 16); poe<i32>(m, 2, n);
                   fl(r, m, 4, 4, 1.0f);
                   if (r.n(2)) for (int k = 0; k < 4; k++) m[4 + k] = fv(r, 0, 0.3f);
                   for (int i = 0; i < n; i++) {
                       fl(r, m, 16 + 16 * i, 12, 2.0f);
                       if (r.n(2)) for (int k = 0; k < 4; k++) m[16 + 16 * i + k] = static_cast<float>(r.n(3));
                       poe<u32>(m, 16 + 16 * i + 12, r.n(5) == 0 ? 1u : 0u);
                   } },
             LADO { (void)x; ORIG(T, 0x140e4ed10)(m, m + 4); return 0; },
             LADO { (void)x; d::hull_solda_vertices(m, m + 4); return 0; }, FLOAT);
    }
    {
        // face @0, arestas @64 (0x20 cada: vertice@0, proxima@0x18), vertices @200
        typedef MS void (*T)(V);
        roda("e4f130_hull_newell", N, seed,
             GEN { const int n = 1 + r.n(7);
                   x.ptr(m, 0, 64);
                   for (int i = 0; i < n; i++) {
                       x.ptr(m, 64 + 8 * i, 200 + 4 * r.n(8));
                       x.ptr(m, 64 + 8 * i + 6, 64 + 8 * ((i + 1) % n));
                   }
                   fl(r, m, 200, 32, 10.0f); },
             LADO { (void)x; ORIG(T, 0x140e4f130)(m); return 0; },
             LADO { (void)x; d::hull_face_plano_newell(m); return 0; }, FLOAT);
        roda("e51bf0_hull_normal_tri", N, seed,
             GEN { for (int i = 0; i < 3; i++) x.ptr(m, 2 * i, 64 + 8 * r.n(4));
                   fl(r, m, 64, 32, 10.0f); },
             LADO { (void)x; ORIG(T, 0x140e51bf0)(m); return 0; },
             LADO { (void)x; d::hull_face_normal_tri(m); return 0; }, FLOAT);
    }
    {
        // qp @0, aabb @16, saida @64
        typedef MS V (*T)(V, C, C);
        roda("e534d0_aabb_transforma", N, seed,
             GEN { fl(r, m, 0, 8, 2.0f); fl(r, m, 16, 8, 20.0f); x.a = r.n(8) == 0 ? 4 * r.n(5) : 64; },
             LADO { return off(ORIG(T, 0x140e534d0)(m + x.a, m, m + 16), m); },
             LADO { return off(d::aabb_transforma_quat(m + x.a, m, m + 16), m); }, FLOAT);
    }
}


void testes_bloco2(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    // polytope @0 (r@3, verts ptr@8, n@16), verts @32, xfA @128, xfB @144, saida @192
    auto g_poly = GEN {
        fl(r, m, 0, 4, 5.0f);
        m[3] = fv(r, 0, 3);
        x.ptr(m, 8, 32);
        poe<i32>(m, 16, r.n(12) - (r.n(8) == 0 ? 2 : 0));
        fl(r, m, 32, 48, 10.0f);
        fl(r, m, 128, 32, 3.0f);
    };
    {
        typedef MS V (*T)(C, V, C);
        roda("e62bf0_polytope_aabb", N, seed, g_poly,
             LADO { (void)x; return off(ORIG(T, 0x140e62bf0)(m, m + 192, m + 128), m); },
             LADO { (void)x; return off(d::dmPolytope_ComputeAABB(m, m + 192, m + 128), m); }, FLOAT);
    }
    {
        typedef MS V (*T)(C, V, C, C);
        roda("e63010_polytope_aabb_varrida", N, seed, g_poly,
             LADO { (void)x; return off(ORIG(T, 0x140e63010)(m, m + 192, m + 128, m + 144), m); },
             LADO { (void)x; return off(d::dmPolytope_ComputeSweptAABB(m, m + 192, m + 128, m + 144), m); },
             FLOAT);
    }
    {
        typedef MS __m128 (*T)(V, C, C, C, C);
        roda("e63930_integra_tetra", N, seed, GEN { (void)x; fl(r, m, 0, 20, 10.0f); },
             LADO { (void)x; guarda(m, 128, ORIG(T, 0x140e63930)(m, m + 4, m + 8, m + 12, m + 16)); return 0; },
             LADO { (void)x; guarda(m, 128, d::polytope_integra_tetra(m, m + 4, m + 8, m + 12, m + 16)); return 0; },
             FLOAT);
    }
    {
        typedef MS V (*T)(V);
        roda("e68250_treemesh_ctor", N, seed, GEN { (void)x; bytes_rand(r, m, 0, 48); },
             LADO { (void)x; return off(ORIG(T, 0x140e68250)(m), m); },
             LADO { (void)x; return off(d::dmTreeMesh_ctor(m), m); }, ESTRITO);
    }
    {
        typedef MS void (*T)(V, C, C);
        roda("e68340_treemesh_set_dados", N, seed,
             GEN { (void)x; bytes_rand(r, m, 0, 48); bytes_rand(r, m, 64, 20); fl(r, m, 96, 4, 4.0f); },
             LADO { (void)x; ORIG(T, 0x140e68340)(m, m + 64, m + 96); return 0; },
             LADO { (void)x; d::dmTreeMesh_SetDados(m, m + 64, m + 96); return 0; }, FLOAT);
    }
    {
        // mesh @0 (r@3, org@8, s@20, verts ptr@30, n@35), xf @64, verts @128, saida @256
        typedef MS V (*T)(C, V, C);
        roda("e683f0_treemesh_aabb", N, seed,
             GEN { fl(r, m, 0, 28, 3.0f); m[3] = fv(r, 0, 2); x.ptr(m, 30, 128);
                   poe<i32>(m, 35, r.n(10) - (r.n(8) == 0 ? 2 : 0));
                   fl(r, m, 64, 16, 3.0f); fl(r, m, 128, 40, 10.0f); },
             LADO { (void)x; return off(ORIG(T, 0x140e683f0)(m, m + 256, m + 64), m); },
             LADO { (void)x; return off(d::dmTreeMesh_ComputeAABB(m, m + 256, m + 64), m); }, FLOAT);
    }
    {
        // esferas @0 e @16; saidas @32 e @36
        typedef MS __m128 (*T)(V, V, C, C);
        auto g = GEN { (void)x; const float e = r.n(3) == 0 ? 0.0f : 4.0f;
                       fl(r, m, 0, 8, e + 1.0f); fl(r, m, 16, 8, e + 1.0f);
                       m[3] = fv(r, 0, 3); m[19] = fv(r, 0, 3);
                       if (r.n(12) == 0) std::memcpy(m + 20, m + 4, 16); };
        roda("e5a380_closest_esferas", N, seed, g,
             LADO { (void)x; guarda(m, 128, ORIG(T, 0x140e5a380)(m + 32, m + 36, m, m + 16)); return 0; },
             LADO { (void)x; guarda(m, 128, d::closest_esfera_esfera(m + 32, m + 36, m, m + 16)); return 0; },
             FLOAT);
        typedef MS u8 (*U)(C, C);
        roda("e593e0_capsule_sobrepoe", N, seed,
             GEN { (void)x; fl(r, m, 0, 12, 5.0f); fl(r, m, 16, 8, 5.0f);
                   m[3] = fv(r, 0, 3); m[19] = fv(r, 0, 3);
                   if (r.n(12) == 0) std::memcpy(m + 8, m + 4, 16); },
             LADO { (void)x; return ORIG(U, 0x140e593e0)(m, m + 16); },
             LADO { (void)x; return d::dmCapsule_SobrepoeEsfera(m, m + 16); }, ESTRITO);
    }
    // triangulo @0 (verts @4,8,12), ray @16 (p1,p2,maxf,raio), xf @40 (q,p), saida @64
    auto g_ray = GEN {
        (void)x;
        fl(r, m, 0, 16, 5.0f);
        fl(r, m, 16, 8, 8.0f);
        if (r.n(2)) {  // raio atravessando o centro
            for (int c = 0; c < 3; c++) {
                const float cen = (m[4 + c] + m[8 + c] + m[12 + c]) / 3.0f;
                const float alvo = r.n(2) ? cen : m[4 + c];
                m[20 + c] = 2 * alvo - m[16 + c];
            }
        }
        const float mf = fv(r, 0, 2);
        for (int c = 0; c < 4; c++) m[24 + c] = mf;
        const float rr = r.n(2) ? 0.0f : fv(r, 0, 1);
        for (int c = 0; c < 4; c++) m[28 + c] = rr;
        float q[4], l = 0;
        for (float& v : q) { v = r.uni(-1, 1); l += v * v; }
        for (int c = 0; c < 4; c++) m[40 + c] = q[c] / std::sqrt(l);
        fl(r, m, 44, 4, 2.0f);
        if (r.n(10) == 0) fl(r, m, 40, 4, 1.0f);
    };
    {
        typedef MS u8 (*T)(C, V, C, C, C);
        roda("e59010_tri_raycast_local", N, seed, g_ray,
             LADO { (void)x; return ORIG(T, 0x140e59010)(m, m + 64, m + 16, m + 20, m + 24); },
             LADO { (void)x; return d::triangulo_RayCast_local(m, m + 64, m + 16, m + 20, m + 24); }, FLOAT);
    }
    {
        typedef MS u8 (*T)(C, V, C, C);
        roda("e592a0_tri_raycast", N, seed, g_ray,
             LADO { (void)x; return ORIG(T, 0x140e592a0)(m, m + 64, m + 16, m + 40); },
             LADO { (void)x; return d::dmTriangle_RayCast(m, m + 64, m + 16, m + 40); }, FLOAT);
    }
    // esfera @0 (r@3, c@4), ray @16, xf @40
    auto g_esf = GEN {
        (void)x;
        fl(r, m, 0, 8, 3.0f);
        m[3] = fv(r, 0, 3);
        fl(r, m, 16, 8, 8.0f);
        if (r.n(2)) for (int c = 0; c < 3; c++) m[20 + c] = 2 * m[4 + c] - m[16 + c] + r.uni(-2, 2);
        const float mf = fv(r, 0, 2), rr = r.n(2) ? 0.0f : fv(r, 0, 1);
        for (int c = 0; c < 4; c++) { m[24 + c] = mf; m[28 + c] = rr; }
        if (r.n(2)) {
            for (int c = 0; c < 4; c++) m[40 + c] = c == 3 ? 1.0f : 0.0f;
            for (int c = 0; c < 4; c++) m[44 + c] = 0.0f;
        } else {
            fl(r, m, 40, 4, 1.0f);
            fl(r, m, 44, 4, 1.0f);
        }
    };
    {
        typedef MS u8 (*T)(C, V, C);
        roda("e58c90_sphere_raycast_local", N, seed, g_esf,
             LADO { (void)x; return ORIG(T, 0x140e58c90)(m, m + 64, m + 16); },
             LADO { (void)x; return d::dmSphere_RayCast_local(m, m + 64, m + 16); }, FLOAT);
        typedef MS u8 (*U)(C, V, C, C);
        roda("e58ec0_sphere_raycast", N, seed, g_esf,
             LADO { (void)x; return ORIG(U, 0x140e58ec0)(m, m + 64, m + 16, m + 40); },
             LADO { (void)x; return d::dmSphere_RayCast(m, m + 64, m + 16, m + 40); }, FLOAT);
    }
    {
        typedef MS V (*T)(C, V, int);
        roda("e7a380_manifold_normal_tri", N, seed,
             GEN { fl(r, m, 0, 52, 5.0f); x.a = r.n(3); if (r.n(10) == 0) std::memcpy(m + 8, m + 4, 16); },
             LADO { return off(ORIG(T, 0x140e7a380)(m, m + 64, x.a), m); },
             LADO { return off(d::manifold_normal_tri(m, m + 64, x.a), m); }, FLOAT);
    }
    {
        typedef MS void (*T)(V, C);
        roda("e70980_joint_ctor", N, seed,
             GEN { x.usado = 512; bytes_rand(r, m, 0, 200); bytes_rand(r, m, 256, 40); m[256 + 30] = fv(r, -1, 4); },
             LADO { (void)x; ORIG(T, 0x140e70980)(m, m + 256); return 0; },
             LADO { (void)x; d::joint_ctor_70980(m, m + 256); return 0; }, ESTRITO);
    }
    {
        // joint @0 (0x118), data @128 (h@0, vel ptr@+0x48), step @160 (+0x84, +0xbc), vel @256
        typedef MS void (*T)(V, C, C);
        roda("e6a630_joint_t2_velocidade", N, seed,
             GEN { fl(r, m, 0, 72, 2.0f); m[68] = fv(r, 0, 2); m[69] = fv(r, 0, 40);
                   fl(r, m, 128, 4, 1.0f); x.ptr(m, 128 + 18, 256);
                   m[160 + 33] = fv(r, 0, 2); poe<i32>(m, 160 + 47, r.n(4)); fl(r, m, 256, 32, 5.0f); },
             LADO { (void)x; ORIG(T, 0x140e6a630)(m, m + 128, m + 160); return 0; },
             LADO { (void)x; d::joint_t2_resolve_velocidade(m, m + 128, m + 160); return 0; }, FLOAT);
    }
    {
        // poly @0, verts @64, planos @128, faceEdge(bytes) @192, edges @208
        typedef MS void (*T)(V, C);
        roda("e60be0_polytope_scale", N, seed,
             GEN { const int nv = 3 + r.n(10), nf = r.n(5);
                   x.ptr(m, 8, 64); x.ptr(m, 10, 128); x.ptr(m, 12, 192); x.ptr(m, 14, 208);
                   poe<i32>(m, 16, nv); poe<i32>(m, 17, nf);
                   u8* face = reinterpret_cast<u8*>(m + 192);
                   u8* ar = reinterpret_cast<u8*>(m + 208);
                   int e = 0;
                   for (int f = 0; f < nf; f++) {
                       const int c = 1 + r.n(5);
                       face[f] = static_cast<u8>(e);
                       for (int i = 0; i < c; i++, e++) {
                           ar[4 * e] = static_cast<u8>(r.w());
                           ar[4 * e + 1] = static_cast<u8>(r.n(nv));
                           ar[4 * e + 2] = static_cast<u8>(r.w());
                           ar[4 * e + 3] = static_cast<u8>(i + 1 == c ? face[f] : e + 1);
                       }
                   }
                   fl(r, m, 64, 48, 10.0f); fl(r, m, 128, 20, 1.0f); fl(r, m, 256, 4, 3.0f); },
             LADO { (void)x; ORIG(T, 0x140e60be0)(m, m + 256); return 0; },
             LADO { (void)x; d::dmPolytope_Scale(m, m + 256); return 0; }, FLOAT);
    }
}


void testes_bloco3(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    {
        // capsula @0 (r@3, c1@4, c2@8), esfera @16, saidas @32 e @36
        typedef MS __m128 (*T)(V, V, C, C);
        roda("e5a280_closest_capsula_esfera", N, seed,
             GEN { (void)x; fl(r, m, 0, 12, 4.0f); fl(r, m, 16, 8, 4.0f); m[3] = fv(r, 0, 2); m[19] = fv(r, 0, 2);
                   if (r.n(12) == 0) std::memcpy(m + 8, m + 4, 16); },
             LADO { (void)x; guarda(m, 128, ORIG(T, 0x140e5a280)(m + 32, m + 36, m, m + 16)); return 0; },
             LADO { (void)x; guarda(m, 128, d::closest_capsula_esfera(m + 32, m + 36, m, m + 16)); return 0; }, FLOAT);
    }
    {
        // capsula @0, ray @16 (p1,p2,maxf,raio), xf @40, saida @64
        typedef MS u8 (*T)(C, V, C, C);
        roda("e585d0_capsule_raycast", N, seed,
             GEN { (void)x; fl(r, m, 0, 12, 3.0f); m[3] = fv(r, 0, 2); fl(r, m, 16, 8, 8.0f);
                   if (r.n(2)) {
                       const float t = r.uni(-0.3f, 1.3f);
                       for (int c = 0; c < 3; c++)
                           m[20 + c] = 2 * (m[4 + c] + t * (m[8 + c] - m[4 + c])) - m[16 + c] + r.uni(-2, 2);
                   }
                   if (r.n(12) == 0) std::memcpy(m + 8, m + 4, 16);
                   const float mf = fv(r, 0, 2), rr = r.n(2) ? 0.0f : fv(r, 0, 1);
                   for (int c = 0; c < 4; c++) { m[24 + c] = mf; m[28 + c] = rr; }
                   if (r.n(2)) {
                       for (int c = 0; c < 4; c++) m[40 + c] = c == 3 ? 1.0f : 0.0f;
                       for (int c = 0; c < 4; c++) m[44 + c] = 0.0f;
                   } else {
                       fl(r, m, 40, 4, 1.0f);
                       fl(r, m, 44, 4, 1.0f);
                   } },
             LADO { (void)x; return ORIG(T, 0x140e585d0)(m, m + 64, m + 16, m + 40); },
             LADO { (void)x; return d::dmCapsule_RayCast(m, m + 64, m + 16, m + 40); }, FLOAT);
    }
    {
        // simplex @0 (vertices de 0x50, n@0x140), dir @128
        typedef MS u8 (*T)(V, V);
        roda("e5b650_simplex_solve2", N, seed,
             GEN { (void)x; fl(r, m, 0, 82, 5.0f); if (r.n(10) == 0) std::memcpy(m + 20, m, 16); },
             LADO { (void)x; return ORIG(T, 0x140e5b650)(m + 128, m); },
             LADO { (void)x; return d::dmSimplex_Solve2(m + 128, m); }, FLOAT);
    }
    {
        // hf @0 (r@3, linhas@6, cols@7, dx@8, base@9, escala@10, data ptr@12), xf @32, dados @64, saida @256
        typedef MS V (*T)(C, V, C);
        roda("e66340_heightfield_aabb", N, seed,
             GEN { fl(r, m, 0, 12, 3.0f); m[3] = fv(r, 0, 2);
                   poe<i32>(m, 6, r.n(6) - (r.n(8) == 0)); poe<i32>(m, 7, r.n(12) - (r.n(8) == 0));
                   x.ptr(m, 12, 64); fl(r, m, 32, 16, 3.0f); bytes_rand(r, m, 64, 120); },
             LADO { (void)x; return off(ORIG(T, 0x140e66340)(m, m + 256, m + 32), m); },
             LADO { (void)x; return off(d::dmHeightField_ComputeAABB(m, m + 256, m + 32), m); }, FLOAT);
    }
}


void testes_bloco4(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    {
        typedef MS __m128 (*T)(V, C, C, C, C, C, C, C);
        auto g = GEN { (void)x; fl(r, m, 0, 20, 10.0f);
                       for (int h = 0; h < 3; h++) { const float v = fv(r, -3, 3); for (int c = 0; c < 4; c++) m[20 + 4 * h + c] = v; }
                       if (r.n(12) == 0) fl(r, m, 20, 12, 2.0f); };
        roda("e63730_integra_face", N, seed, g,
             LADO { (void)x; guarda(m, 128, ORIG(T, 0x140e63730)(m, m + 4, m + 8, m + 12, m + 16, m + 20, m + 24, m + 28)); return 0; },
             LADO { (void)x; guarda(m, 128, d::polytope_integra_face(m, m + 4, m + 8, m + 12, m + 16, m + 20, m + 24, m + 28)); return 0; },
             FLOAT);
    }
    {
        // ctx @0 (matriz 0x40, tri ptr@0x80, poly ptr@0x88, raio@0x90), tri verts @64 (+0x70 = centro),
        // poly @128 (verts ptr@0x20, arestas ptr@0x38), verts @160, arestas @224, out @256, query @260, par @272
        typedef MS V (*T)(C, V, V, C);
        roda("e7c2f0_manifold_aresta", N, seed,
             GEN { fl(r, m, 0, 16, 2.0f); x.ptr(m, 32, 64); x.ptr(m, 34, 128); fl(r, m, 36, 4, 1.0f);
                   fl(r, m, 64, 32, 5.0f); x.ptr(m, 136, 160); x.ptr(m, 142, 224); fl(r, m, 160, 32, 5.0f);
                   u8* ar = reinterpret_cast<u8*>(m + 224);
                   for (int e = 0; e < 16; e++) {
                       ar[4 * e] = static_cast<u8>(e & 1 ? -1 : 1);
                       ar[4 * e + 1] = static_cast<u8>(r.n(8));
                   }
                   poe<i32>(m, 272, r.n(3)); poe<i32>(m, 273, r.n(16)); },
             LADO { (void)x; return off(ORIG(T, 0x140e7c2f0)(m, m + 256, m + 260, m + 272), m); },
             LADO { (void)x; return off(d::manifold_consulta_aresta(m, m + 256, m + 260, m + 272), m); }, FLOAT);
    }
    {
        // def @0 (v @4..24, flags @0x88..0x8a), poly @64
        typedef MS void (*T)(V, C);
        roda("e62370_polytope_monta_tri", N, seed,
             GEN { (void)x; fl(r, m, 4, 24, 5.0f);
                   u8* f = reinterpret_cast<u8*>(m) + 0x88;
                   for (int i = 0; i < 3; i++) f[i] = static_cast<u8>(r.n(3));
                   if (r.n(3) == 0) {  // vizinhos coplanares
                       for (int p = 0; p < 3; p++)
                           for (int c = 0; c < 4; c++)
                               m[16 + 4 * p + c] = m[4 + c] + m[8 + c] - m[12 + c] + (r.n(2) ? 0.0f : r.uni(-1e-5f, 1e-5f));
                   } },
             LADO { (void)x; ORIG(T, 0x140e62370)(m + 64, m); return 0; },
             LADO { (void)x; d::polytope_monta_tri(m + 64, m); return 0; }, FLOAT);
    }
    {
        // capsulas @0 e @16 (r@3, c1@4, c2@8), saidas @32 e @36
        typedef MS __m128 (*T)(V, V, C, C);
        roda("e59e90_closest_capsulas", N, seed,
             GEN { (void)x; fl(r, m, 0, 12, 4.0f); fl(r, m, 16, 12, 4.0f); m[3] = fv(r, 0, 2); m[19] = fv(r, 0, 2);
                   if (r.n(10) == 0) std::memcpy(m + 8, m + 4, 16);
                   if (r.n(10) == 0) std::memcpy(m + 24, m + 20, 16);
                   if (r.n(10) == 0) for (int c = 0; c < 4; c++) m[24 + c] = m[20 + c] + (m[8 + c] - m[4 + c]); },
             LADO { (void)x; guarda(m, 128, ORIG(T, 0x140e59e90)(m + 32, m + 36, m, m + 16)); return 0; },
             LADO { (void)x; guarda(m, 128, d::closest_capsula_capsula(m + 32, m + 36, m, m + 16)); return 0; }, FLOAT);
    }
}


void testes_bloco5(long N, u64 seed) {
    namespace d = d3priv::domino_c;
    using V = void*;
    using C = const void*;
    // joint @0 (0x2d8), data @200 (h; vel ptr@+0x48; inercia ptr@+0x50), step @240, vel @320, inercia @360
    auto g = GEN {
        fl(r, m, 0, 182, 2.0f);
        fl(r, m, 200, 4, 1.0f);
        x.ptr(m, 200 + 18, 320);
        x.ptr(m, 200 + 20, 360);
        m[240 + 32] = fv(r, 0, 2);
        m[240 + 33] = fv(r, 0, 2);
        poe<i32>(m, 240 + 46, r.n(4));
        poe<i32>(m, 240 + 47, r.n(4));
        fl(r, m, 320, 32, 3.0f);
        fl(r, m, 360, 64, 1.0f);
        m[0x170 / 4] = fv(r, -1, 4);
        m[0x288 / 4] = fv(r, -1, 4);
        poe<u32>(m, 0x2cc / 4, r.n(3) == 0 ? 0u : 1u);
        poe<u32>(m, 0x2d0 / 4, r.n(6));
        poe<u32>(m, 0x2d4 / 4, r.n(2) ? 3u : static_cast<u32>(r.n(5)));
        for (int k = 0x280 / 4; k < 0x288 / 4; k++) m[k] = fv(r, -2, 2);
    };
    typedef MS void (*T)(V, C, C);
    roda("e75080_joint_t6_velocidade", N, seed, g,
         LADO { (void)x; ORIG(T, 0x140e75080)(m, m + 200, m + 240); return 0; },
         LADO { (void)x; d::joint_t6_resolve_velocidade(m, m + 200, m + 240); return 0; }, FLOAT);
    roda("e73790_joint_t5_velocidade", N, seed, g,
         LADO { (void)x; ORIG(T, 0x140e73790)(m, m + 200, m + 240); return 0; },
         LADO { (void)x; d::joint_t5_resolve_velocidade(m, m + 200, m + 240); return 0; }, FLOAT);
}

void testes(long N, u64 seed) {
    testes_mat(N, seed);
    testes_forma(N, seed);
    testes_corpo(N, seed);
    testes_hull(N, seed);
    testes_bloco2(N, seed);
    testes_bloco3(N, seed);
    testes_bloco4(N, seed);
    testes_bloco5(N, seed);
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

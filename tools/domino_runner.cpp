// Phase 3 DOMINO (batches 1 and 2): differential of the pure Domino physics functions against the originals
// of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Adapted copy of utila_runner.
// Usage: domino_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N cases per function (default 300000) + N/2 extremes.
// Each case builds a single buffer (16-aligned), copies it to both sides and compares the WHOLE
// buffer and the return. NaN on both sides with different bits is only tolerated in FLOAT mode.
// Pointer returns become an offset inside the buffer; bool compares only AL.
#include "d3priv/domino.hpp"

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
    int p[24];  // words that contain a pointer (stored as a byte offset)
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

void testes(long N, u64 seed) {
    namespace d = d3priv::domino;
    using d::u16;
    using d::i32;
    using V = void*;
    using C = const void*;

    // ---------------------------------------------------------- batch 1
    {
        typedef MS void (*T)(V, u8);
        roda("e40bf0_body_set_awake", N, seed,
             GEN { bytes_rand(r, m, 0, 128); x.a = r.n(2); },
             LADO { ORIG(T, 0x140e40bf0)(m, static_cast<u8>(x.a)); return 0; },
             LADO { d::dmBody_SetAwake(m, static_cast<u8>(x.a)); return 0; }, ESTRITO);
    }
    // memory only: one pointer
#define SO_MEM(nome, va, fn, palavras)                                                          \
    {                                                                                           \
        typedef MS void (*T)(V);                                                                \
        roda(nome, N, seed, GEN { (void)x; bytes_rand(r, m, 0, palavras); },                    \
             LADO { (void)x; ORIG(T, va)(m); return 0; }, LADO { (void)x; d::fn(m); return 0; }, \
             ESTRITO);                                                                          \
    }
    SO_MEM("e44c30_ctor_vt_shape", 0x140e44c30, obj_ctor_vt_shape, 16)
    SO_MEM("e50360_hull_face_ctor", 0x140e50360, dmHullFace_ctor, 40)
    SO_MEM("e5e470_obj_zera", 0x140e5e470, obj_zera_5e470, 24)
    SO_MEM("e66260_mesh_dtor_base", 0x140e66260, dmMesh_dtor_base, 8)
    SO_MEM("e78c60_obj_ctor", 0x140e78c60, obj_ctor_78c60, 64)
    // return the pointer itself
#define RET_THIS(nome, va, fn, palavras, usado_)                                              \
    {                                                                                         \
        typedef MS V (*T)(V);                                                                 \
        roda(nome, N, seed, GEN { x.usado = usado_; bytes_rand(r, m, 0, palavras); },         \
             LADO { (void)x; return off(ORIG(T, va)(m), m); },                                \
             LADO { (void)x; return off(d::fn(m), m); }, ESTRITO);                            \
    }
    RET_THIS("e50f00_zera32", 0x140e50f00, zera32, 16, 64)
    RET_THIS("e4e990_hull_builder_ctor", 0x140e4e990, dmHullBuilder_ctor, 800, 1024)
    RET_THIS("e60a80_polytope_ctor", 0x140e60a80, dmPolytope_ctor, 32, 64)
    RET_THIS("e66200_heightfield_ctor", 0x140e66200, dmHeightField_ctor, 20, 64)
#define PRED16(nome, va, fn)                                                              \
    {                                                                                     \
        typedef MS u8 (*T)(u16, u16);                                                     \
        roda(nome, N, seed,                                                               \
             GEN { (void)m; x.a = static_cast<int>(r.w() & 0xffff);                       \
                   x.b = r.n(2) ? x.a : static_cast<int>(r.w() & 0xffff); },              \
             LADO { (void)m; return ORIG(T, va)(static_cast<u16>(x.a), static_cast<u16>(x.b)); }, \
             LADO { (void)m; return d::fn(static_cast<u16>(x.a), static_cast<u16>(x.b)); },       \
             ESTRITO);                                                                    \
    }
    PRED16("e44c40_u16_igual", 0x140e44c40, u16_igual)
    PRED16("e44c50_u16_diferente", 0x140e44c50, u16_diferente)
    // (this, out)
#define THIS_OUT(nome, va, fn, gera_)                                                          \
    {                                                                                          \
        typedef MS V (*T)(C, V);                                                               \
        roda(nome, N, seed, gera_,                                                             \
             LADO { return off(ORIG(T, va)(m, m + x.a), m); },                                 \
             LADO { return off(d::fn(m, m + x.a), m); }, FLOAT);                               \
    }
    auto g_out = GEN { fl(r, m, 0, 32, 100.0f); x.a = r.n(6) == 0 ? 4 * r.n(6) : 64; };
    THIS_OUT("e45410_vec_zero", 0x140e45410, dmShape_vec_zero, g_out)
    THIS_OUT("e4afd0_shape_centro", 0x140e4afd0, dmShape_centro, g_out)
    THIS_OUT("e62350_splat_50", 0x140e62350, polytope_splat_50, g_out)
    THIS_OUT("e62360_splat_4c", 0x140e62360, polytope_splat_4c, g_out)
    {
        typedef MS void (*T)(C, V);
        roda("e45440_massa_zero", N, seed, GEN { bytes_rand(r, m, 0, 96); x.a = r.n(6) == 0 ? 0 : 64; },
             LADO { ORIG(T, 0x140e45440)(m, m + x.a); return 0; },
             LADO { d::dmShape_massa_zero(m, m + x.a); return 0; }, ESTRITO);
    }
    {
        typedef MS V (*T)(C, V, V);
        roda("e45460_par_zero", N, seed,
             GEN { bytes_rand(r, m, 0, 64); x.a = 4 * r.n(8); x.b = 4 * r.n(8); },
             LADO { return off(ORIG(T, 0x140e45460)(m, m + x.a, m + x.b), m); },
             LADO { return off(d::dmShape_par_zero(m, m + x.a, m + x.b), m); }, ESTRITO);
    }
    // shapes: shape @0, xfA @32, xfB @64, output @128 (sometimes overlapping)
    auto g_shape = GEN {
        fl(r, m, 0, 16, 20.0f);
        fl(r, m, 32, 16, 2.0f);
        fl(r, m, 44, 4, 100.0f);
        fl(r, m, 64, 16, 2.0f);
        fl(r, m, 76, 4, 100.0f);
        m[3] = fv(r, 0, 5);
        const int k = r.n(8);
        x.a = k == 0 ? 4 : k == 1 ? 32 : k == 2 ? 64 : 128;
    };
#define AABB1(nome, va, fn)                                                                  \
    {                                                                                        \
        typedef MS V (*T)(C, V, C);                                                          \
        roda(nome, N, seed, g_shape,                                                         \
             LADO { return off(ORIG(T, va)(m, m + x.a, m + 32), m); },                       \
             LADO { return off(d::fn(m, m + x.a, m + 32), m); }, FLOAT);                     \
    }
#define AABB2(nome, va, fn)                                                                  \
    {                                                                                        \
        typedef MS V (*T)(C, V, C, C);                                                       \
        roda(nome, N, seed, g_shape,                                                         \
             LADO { return off(ORIG(T, va)(m, m + x.a, m + 32, m + 64), m); },               \
             LADO { return off(d::fn(m, m + x.a, m + 32, m + 64), m); }, FLOAT);             \
    }
    AABB1("e46ca0_tri_aabb", 0x140e46ca0, dmTriangle_ComputeAABB)
    AABB2("e46ec0_tri_aabb_varrida", 0x140e46ec0, dmTriangle_ComputeSweptAABB)
    AABB1("e582f0_capsule_aabb", 0x140e582f0, dmCapsule_ComputeAABB)
    AABB1("e58390_sphere_aabb", 0x140e58390, dmSphere_ComputeAABB)
    AABB2("e583e0_capsule_aabb_varrida", 0x140e583e0, dmCapsule_ComputeSweptAABB)
    AABB2("e58540_sphere_aabb_varrida", 0x140e58540, dmSphere_ComputeSweptAABB)
    {
        typedef MS u8 (*T)(C, C);
        roda("e4a790_filtro_bits", N, seed,
             GEN { (void)x; poe<u32>(m, 0, r.n(2) ? r.w() : r.w() & 0x00030003u);
                   poe<u32>(m, 4, r.n(2) ? r.w() : r.w() & 3u); },
             LADO { (void)x; return ORIG(T, 0x140e4a790)(m, m + 4); },
             LADO { (void)x; return d::filtro_bits(m, m + 4); }, ESTRITO);
        roda("e4c560_should_collide", N, seed,
             GEN { (void)x;
                   for (int k : {0, 4}) {
                       poe<u32>(m, k, r.n(2) ? r.w() : r.w() & 0x00030003u);
                       poe<i32>(m, k + 1, r.n(4) == 0 ? static_cast<i32>(r.w()) : r.n(5) - 2);
                   }
                   if (r.n(3) == 0) m[5] = m[1]; },
             LADO { (void)x; return ORIG(T, 0x140e4c560)(m, m + 4); },
             LADO { (void)x; return d::dmContactFilter_ShouldCollide(m, m + 4); }, ESTRITO);
        roda("e594e0_esfera_sobrepoe", N, seed,
             GEN { (void)x; fl(r, m, 0, 8, 5.0f); fl(r, m, 16, 8, 5.0f); m[3] = fv(r, 0, 5); m[19] = fv(r, 0, 5);
                   if (r.n(8) == 0) {  // exact tangents
                       for (int k = 4; k < 8; k++) m[16 + k] = m[k];
                       m[20] = m[4] + 3.0f; m[3] = 1.0f; m[19] = 2.0f;
                   } },
             LADO { (void)x; return ORIG(T, 0x140e594e0)(m, m + 16); },
             LADO { (void)x; return d::dmSphere_SobrepoeEsfera(m, m + 16); }, ESTRITO);
    }
    {
        typedef MS void (*T)(V, C);
        roda("e51d20_obj_init", N, seed,
             GEN { bytes_rand(r, m, 0, 80); x.a = r.n(6) == 0 ? 64 : 100; bytes_rand(r, m, 100, 4); },
             LADO { ORIG(T, 0x140e51d20)(m, m + x.a); return 0; },
             LADO { d::obj_init_51d20(m, m + x.a); return 0; }, ESTRITO);
    }
    {
        typedef MS u8 (*T)(C, C);
        roda("e51ef0_contem_ptr3", N, seed,
             GEN { bytes_rand(r, m, 0, 6); x.a = r.n(5);
                   x.i = x.a < 3 ? static_cast<i64>(pega<u64>(m, 2 * x.a))
                                 : static_cast<i64>(r.n(2) ? r.g() : pega<u64>(m, 2 * r.n(3)) ^ (1ull << r.n(64))); },
             LADO { return ORIG(T, 0x140e51ef0)(m, reinterpret_cast<C>(x.i)); },
             LADO { return d::contem_ptr3(m, reinterpret_cast<C>(x.i)); }, ESTRITO);
    }
    {
        typedef MS void (*TS)(V, float);
        typedef MS float (*TG)(C);
        typedef MS d::u32 (*TU)(C);
        typedef MS void (*TW)(V, d::u32);
        auto g = GEN { bytes_rand(r, m, 0, 8); x.f[0] = r.especial(); x.a = static_cast<int>(r.w()); };
        roda("e52fc0_set_f32", N, seed, g,
             LADO { ORIG(TS, 0x140e52fc0)(m, x.f[0]); return 0; },
             LADO { d::set_f32(m, x.f[0]); return 0; }, ESTRITO);
        roda("e52fd0_get_f32", N, seed, g,
             LADO { (void)x; return cru(ORIG(TG, 0x140e52fd0)(m)); },
             LADO { (void)x; return cru(d::get_f32(m)); }, ESTRITO, RF);
        roda("e53010_get_u32", N, seed, g,
             LADO { (void)x; return ORIG(TU, 0x140e53010)(m); },
             LADO { (void)x; return d::get_u32(m); }, ESTRITO);
        roda("e53020_set_u32", N, seed, g,
             LADO { ORIG(TW, 0x140e53020)(m, x.a); return 0; },
             LADO { d::set_u32(m, x.a); return 0; }, ESTRITO);
    }
    // tree @0: {nodes*, cap@8, ..., root@0x14}; 0x40 nodes @64
    auto g_arvore = GEN {
        const int n = 1 + r.n(24);
        x.ptr(m, 0, 64);
        poe<i32>(m, 2, r.n(10) == 0 ? r.n(3) - 1 : n);
        poe<i32>(m, 5, r.n(8) == 0 ? -1 : r.n(n));
        for (int k = 0; k < n; k++) {
            float* no = m + 64 + 16 * k;
            fl(r, no, 0, 4, 50.0f);
            for (int c = 0; c < 4; c++) no[4 + c] = no[c] + fv(r, 0, 20);
            poe<i32>(no, 13, r.n(4) == 0 ? -1 - r.n(2) : r.n(9));
        }
    };
    {
        typedef MS d::u32 (*T)(C);
        roda("e54400_arvore_altura", N, seed, g_arvore,
             LADO { (void)x; return ORIG(T, 0x140e54400)(m); },
             LADO { (void)x; return d::dmDynamicTree_GetHeight(m); }, ESTRITO);
        typedef MS float (*TF)(C);
        roda("e54230_arvore_area_ratio", N, seed, g_arvore,
             LADO { (void)x; return cru(ORIG(TF, 0x140e54230)(m)); },
             LADO { (void)x; return cru(d::dmDynamicTree_GetAreaRatio(m)); }, ESTRITO, RF);
    }
    {
        typedef MS void (*T)(V, C, C, float);
        roda("e582c0_capsule_set", N, seed,
             GEN { fl(r, m, 0, 48, 10.0f); x.f[0] = r.especial(); x.a = r.n(6) == 0 ? 4 : 16;
                   x.b = r.n(6) == 0 ? 4 : 32; },
             LADO { ORIG(T, 0x140e582c0)(m, m + x.a, m + x.b, x.f[0]); return 0; },
             LADO { d::dmCapsule_set(m, m + x.a, m + x.b, x.f[0]); return 0; }, FLOAT);
        typedef MS void (*TS)(V, C, float);
        roda("e582e0_sphere_set", N, seed,
             GEN { fl(r, m, 0, 32, 10.0f); x.f[0] = r.especial(); x.a = r.n(6) == 0 ? 0 : 16; },
             LADO { ORIG(TS, 0x140e582e0)(m, m + x.a, x.f[0]); return 0; },
             LADO { d::dmSphere_set(m, m + x.a, x.f[0]); return 0; }, FLOAT);
    }
    // (obj, def): obj @0, def @x.a (sometimes overlapping)
#define OBJ_DEF(nome, va, fn, defp)                                                    \
    {                                                                                  \
        typedef MS void (*T)(V, C);                                                    \
        roda(nome, N, seed,                                                            \
             GEN { x.usado = 1024; bytes_rand(r, m, 0, 192); bytes_rand(r, m, defp, 40); \
                   x.a = r.n(8) == 0 ? 0 : defp; },                                    \
             LADO { ORIG(T, va)(m, m + x.a); return 0; },                              \
             LADO { d::fn(m, m + x.a); return 0; }, FLOAT);                            \
    }
    OBJ_DEF("e69480_joint_cache_init", 0x140e69480, joint_cache_init_69480, 512)
    OBJ_DEF("e66300_heightfield_set", 0x140e66300, dmHeightField_SetDados, 512)
    OBJ_DEF("e6a170_joint_ctor", 0x140e6a170, joint_ctor_6a170, 512)
    OBJ_DEF("e6a7d0_joint_ctor", 0x140e6a7d0, joint_ctor_6a7d0, 512)
    OBJ_DEF("e6d740_joint_ctor", 0x140e6d740, joint_ctor_6d740, 512)
    OBJ_DEF("e73cd0_jointdef_init", 0x140e73cd0, jointdef_init_t_73cd0, 512)
    OBJ_DEF("e75520_joint_ctor", 0x140e75520, joint_ctor_75520, 512)
    {
        typedef MS void (*T)(V, i32, i32);
        roda("e785d0_flag_ou_menos1", N, seed,
             GEN { bytes_rand(r, m, 0, 8);
                   x.a = r.n(3) ? 3 : static_cast<int>(r.w()); x.b = r.n(3) ? 3 : r.n(7); },
             LADO { ORIG(T, 0x140e785d0)(m, x.a, x.b); return 0; },
             LADO { d::flag_ou_menos1_785d0(m, x.a, x.b); return 0; }, ESTRITO);
    }

    // ---------------------------------------------------------- batch 2
    {
        // world @0 (joints* @0x310), bodies a @256 and b @352, joints 0xd0 @512
        typedef MS u8 (*T)(C, C, C);
        roda("e41070_body_should_collide", N, seed,
             GEN {
                 x.usado = 1024;
                 bytes_rand(r, m, 256, 192);
                 x.ptr(m, 0x310 / 4, 512);
                 for (int c : {256, 352}) by(m + c)[4] = static_cast<u8>(r.n(3) ? r.n(2) * 8 : r.w());
                 const u32 id = r.w();
                 poe(m, 352, id);
                 const int nj = 8;
                 int ordem[8] = {0, 1, 2, 3, 4, 5, 6, 7};
                 for (int k = nj - 1; k > 0; k--) std::swap(ordem[k], ordem[r.n(k + 1)]);
                 const int len = r.n(nj + 1);
                 int lados[8];
                 for (int k = 0; k < nj; k++) {
                     lados[k] = r.n(2);
                     float* j = m + 512 + 52 * k;
                     poe<u32>(j, 40, r.n(4) == 0 ? id : r.w());
                     poe<u32>(j, 43, r.n(4) == 0 ? id : r.w());
                     by(j)[0xc2] = static_cast<u8>(r.n(3) == 0);
                 }
                 poe<i32>(m + 256, 0x15c / 4, len ? ordem[0] * 2 + lados[ordem[0]] : -1);
                 for (int k = 0; k < len; k++) {
                     const int j = ordem[k], prox = k + 1 < len ? ordem[k + 1] * 2 + lados[ordem[k + 1]] : -1;
                     poe<i32>(m + 512 + 52 * j, (0xa4 + 12 * lados[j]) / 4, prox);
                 }
             },
             LADO { (void)x; return ORIG(T, 0x140e41070)(m, m + 256, m + 352); },
             LADO { (void)x; return d::dmBody_ShouldCollide(m, m + 256, m + 352); }, ESTRITO);
    }
    {
        typedef MS void (*T)(V, V);
        roda("e46d70_body_estatisticas", N, seed,
             GEN {
                 x.usado = kMax;
                 fl(r, m, 0, 100, 10.0f);
                 const int nn = 1 + r.n(16);
                 x.ptr(m, 2, 1400);
                 poe<i32>(m, 4, nn);
                 poe<i32>(m, 7, r.n(8) == 0 ? -1 : r.n(nn));
                 for (int k = 0; k < nn; k++) {
                     float* no = m + 1400 + 16 * k;
                     fl(r, no, 0, 4, 50.0f);
                     for (int c = 0; c < 4; c++) no[4 + c] = no[c] + fv(r, 0, 20);
                     poe<i32>(no, 13, r.n(4) == 0 ? -1 : r.n(9));
                 }
                 const int n = r.n(9);
                 x.ptr(m, 0x250 / 4, 512);
                 poe<i32>(m, 0x260 / 4, r.n(10) == 0 ? -r.n(3) : n);
                 for (int k = 0; k < 8; k++) {
                     float* c = m + 512 + 104 * k;
                     poe<u32>(c, 0, r.n(4) == 0 ? (r.n(2) ? r.w() : 0u) : static_cast<u32>(k));
                     poe<u32>(c, 1, r.n(3) == 0 ? r.w() : static_cast<u32>(r.n(8)));
                     poe<u32>(c, 2, r.w());
                 }
                 x.a = r.n(6) == 0 ? 0x110 / 4 + 4 * r.n(3) : 1800;
             },
             LADO { ORIG(T, 0x140e46d70)(m, m + x.a); return 0; },
             LADO { d::dmBody_estatisticas(m, m + x.a); return 0; }, FLOAT);
    }
    {
        typedef MS void (*T)(V);
        roda("e47d90_limpa_indices_ilha", N, seed,
             GEN {
                 x.usado = kMax;
                 bytes_rand(r, m, 256, 900);
                 x.ptr(m, 0x250 / 4, 256);
                 poe<i32>(m, 0x260 / 4, r.n(6) - 1);
                 x.ptr(m, 0x2b0 / 4, 700);
                 poe<i32>(m, 0x2c0 / 4, r.n(8) - 1);
                 x.ptr(m, 0x310 / 4, 900);
                 poe<i32>(m, 0x320 / 4, r.n(6) - 1);
             },
             LADO { (void)x; ORIG(T, 0x140e47d90)(m); return 0; },
             LADO { (void)x; d::dmWorld_limpa_indices_ilha(m); return 0; }, ESTRITO);
    }
    {
        // joint @0, world @64, pools (same region) @512, bodies @1100, output @1500
        typedef MS __m128 (*T)(C, C);
        auto g = GEN {
            x.usado = kMax;
            poe<i32>(m, 0x94 / 4, r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(9));
            poe<i32>(m, 0x98 / 4, r.n(3));
            poe<i32>(m, 0xa0 / 4, r.n(3));
            poe<i32>(m, 0xac / 4, r.n(3));
            float* w = m + 64;
            x.ptr(m, 64 + 0x250 / 4, 1100);
            (void)w;
            for (int o = 0x330; o <= 0x3f0; o += 0x20) x.ptr(m, 64 + o / 4, 512);
            fl(r, m, 512, 560, 100.0f);
            fl(r, m, 1100, 312, 100.0f);
        };
#define DIST(nome, va, fn)                                                                   \
    roda(nome, N, seed, g,                                                                   \
         LADO { (void)x; _mm_store_ps(m + 1500, ORIG(T, va)(m, m + 64)); return 0; },        \
         LADO { (void)x; _mm_store_ps(m + 1500, d::fn(m, m + 64)); return 0; }, FLOAT);
        DIST("e4d8f0_junta_dist_ancora_a", 0x140e4d8f0, dmJoint_distancia_ancora_A)
        DIST("e4da20_junta_dist_ancora_b", 0x140e4da20, dmJoint_distancia_ancora_B)
    }
    {
        typedef MS void (*T)(V, i32);
        roda("e55300_unbuffer_move", N, seed,
             GEN {
                 x.ptr(m, 0x28 / 4, 64);
                 poe<i32>(m, 0x34 / 4, r.n(34) - 1);
                 x.a = r.n(8) - 1;
                 for (int k = 0; k < 32; k++) poe<i32>(m, 64 + k, r.n(8) - 1);
             },
             LADO { ORIG(T, 0x140e55300)(m, x.a); return 0; },
             LADO { d::dmBroadPhase_UnBufferMove(m, x.a); return 0; }, ESTRITO);
    }
    {
        // data @0 (v0,v1,v2,n, 3 edge normals, center), direction @64
        typedef MS u8 (*T)(C, C);
        roda("e60dd0_normal_valida", N, seed,
             GEN {
                 (void)x;
                 fl(r, m, 0, 32, 2.0f);
                 fl(r, m, 64, 4, 1.0f);
                 auto unit = [](float* v) {
                     const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
                     if (l > 0) for (int k = 0; k < 3; k++) v[k] /= l;
                 };
                 if (r.n(8) != 0) { unit(m + 12); unit(m + 64); }
                 if (r.n(3) == 0) {  // near the 5 degree threshold
                     for (int k = 0; k < 4; k++) m[64 + k] = m[12 + k] + r.uni(-0.12f, 0.12f);
                     unit(m + 64);
                 }
                 if (r.n(2)) for (int k = 0; k < 4; k++) m[28 + k] = (m[k] + m[4 + k] + m[8 + k]) / 3.0f;
                 if (r.n(10) == 0) for (int k = 0; k < 4; k++) m[64 + k] = -m[64 + k];
             },
             LADO { (void)x; return ORIG(T, 0x140e60dd0)(m, m + 64); },
             LADO { (void)x; return d::normal_valida_60dd0(m, m + 64); }, ESTRITO);
    }
    {
        typedef MS float (*T)(C);
        roda("e61640_raio_externo", N, seed,
             GEN {
                 x.ptr(m, 0x20 / 4, 64);
                 poe<i32>(m, 0x40 / 4, r.n(24) - 1);
                 fl(r, m, 64, 96, 100.0f);
             },
             LADO { (void)x; return cru(ORIG(T, 0x140e61640)(m)); },
             LADO { (void)x; return cru(d::dmPolytope_raio_externo(m)); }, ESTRITO, RF);
        roda("e617b0_raio_interno", N, seed,
             GEN {
                 fl(r, m, 4, 4, 10.0f);
                 x.ptr(m, 0x28 / 4, 64);
                 poe<i32>(m, 0x44 / 4, r.n(24) - 1);
                 fl(r, m, 64, 96, 10.0f);
             },
             LADO { (void)x; return cru(ORIG(T, 0x140e617b0)(m)); },
             LADO { (void)x; return cru(d::dmPolytope_raio_interno(m)); }, ESTRITO, RF);
    }
    {
        typedef MS i32 (*T)(C, i32, i32);
        roda("e62ba0_acha_aresta", N, seed,
             GEN {
                 x.usado = 1024;
                 x.ptr(m, 0x38 / 4, 300);
                 const int n = r.n(40);
                 poe<i32>(m, 0x48 / 4, r.n(10) == 0 ? -r.n(3) : n);
                 u8* e = by(m + 300);
                 for (int k = -8; k < 48; k++) {
                     e[4 * k] = static_cast<u8>(static_cast<std::int8_t>(r.n(9) - 4));
                     e[4 * k + 1] = static_cast<u8>(r.n(5));
                 }
                 x.a = r.n(12) == 0 ? static_cast<int>(r.w()) : r.n(5);
                 x.b = r.n(5);
             },
             LADO { return static_cast<u32>(ORIG(T, 0x140e62ba0)(m, x.a, x.b)); },
             LADO { return static_cast<u32>(d::dmPolytope_AchaAresta(m, x.a, x.b)); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(C, V, C);
        roda("e62ca0_suporte_eixos", N, seed,
             GEN {
                 fl(r, m, 0, 12, 1.0f);
                 fl(r, m, 48, 4, 1.0f);
                 if (r.n(8) == 0) for (int k = 0; k < 4; k++) m[4 + k] = m[k];  // tie
                 const int k = r.n(8);
                 x.a = k == 0 ? 48 : k == 1 ? 4 * r.n(3) : 32;
             },
             LADO { return static_cast<u32>(ORIG(T, 0x140e62ca0)(m, m + x.a, m + 48)); },
             LADO { return static_cast<u32>(d::suporte_eixos_62ca0(m, m + x.a, m + 48)); }, FLOAT);
    }
    {
        typedef MS void (*T)(V, C);
        roda("e68310_treemesh_scale", N, seed,
             GEN {
                 fl(r, m, 20, 8, 10.0f);
                 fl(r, m, 64, 4, 10.0f);
                 x.a = r.n(6) == 0 ? (r.n(2) ? 20 : 24) : 64;
             },
             LADO { ORIG(T, 0x140e68310)(m, m + x.a); return 0; },
             LADO { d::dmTreeMesh_Scale(m, m + x.a); return 0; }, FLOAT);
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

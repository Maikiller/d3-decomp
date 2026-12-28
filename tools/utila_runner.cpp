// Phase 3 SWEEP-1: differential of the 30 pure leaves of util_a against the originals
// of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: utila_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N cases per function (default 300000) + N/2 extremes.
// Each case builds a single buffer (inputs + outputs), copies it to both sides and
// compares the WHOLE buffer and the return. Internal pointers go in the buffer as
// a byte offset (Args::p list) and are replaced by the address only during the
// call. NaN on both sides with different bits is only tolerated where the output is
// float/double. Injected dependencies equal on both sides: host fmod and powf.
#include "d3priv/util_a.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <vector>

#define MS __attribute__((ms_abi))

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

MS double fmod_host(double a, double b) { return std::fmod(a, b); }
MS float powf_host(float a, float b) { return std::pow(a, b); }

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
        void* t = reinterpret_cast<void*>(&fmod_host);
        std::memcpy(base + 0xfc2320, &t, sizeof t);  // IAT crt-math!fmod
        t = reinterpret_cast<void*>(&powf_host);
        std::memcpy(base + 0xfc2350, &t, sizeof t);  // IAT crt-math!powf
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
// float within the domain; in the extremes swaps some for specials
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(5) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
void vec(Rng& r, float* m, int palavra, int np, float esc) {
    for (int k = 0; k < np; k++) m[palavra + k] = fv(r, -esc, esc);
    if (r.n(12) == 0) for (int k = 0; k < np; k++) m[palavra + k] = static_cast<float>(r.n(5) - 2);
}
int tam(Rng& r) { return r.n(8) == 0 ? r.n(400) : r.n(101); }
void estado_rng(Rng& r, float* m, int palavra) {
    poe(m, palavra, r.n(8) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
    poe(m, palavra + 1, r.n(8) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
double dv(Rng& r) {
    if (r.extremo && r.n(4) == 0) {
        static const u64 e[] = {0, 0x8000000000000000ull, 0x7ff0000000000000ull,
            0xfff0000000000000ull, 0x7ff8000000000000ull, 0x7ff0000000000001ull, 1,
            0x7fefffffffffffffull};
        const u64 u = r.n(2) ? e[r.n(8)] : r.g();
        double d;
        std::memcpy(&d, &u, 8);
        return d;
    }
    return r.n(3) == 0 ? static_cast<double>(r.n(20001) - 10000) : r.unid(-1e6, 1e6);
}
i64 i64v(Rng& r) {
    static const i64 lim[] = {0, 1000, 5000, 10000};
    switch (r.n(5)) {
        case 0: return lim[r.n(4)] + r.n(5) - 2;
        case 1: return static_cast<i64>(r.g());
        case 2: return r.n(2) ? INT64_MAX - r.n(3) : INT64_MIN + r.n(3);
        default: return r.n(30001) - 10000;
    }
}
u64 contagem(Rng& r) {
    switch (r.n(6)) {
        case 0: return 0;
        case 1: return 1;
        case 2: return r.g();  // includes bit 63
        case 3: return ~0ull - static_cast<u64>(r.n(3));
        default: return static_cast<u64>(r.n(100000));
    }
}

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))

void testes(long N, u64 seed) {
    using namespace d3priv;
    // ---- hash / RNG / codec ----
    {
        typedef MS u32 (*T)(const u8*);
        roda("hash_fnv1a_8", N, seed,
             [](Rng& r, float* m, Args& x) { bytes_rand(r, m, 0, 8); x.a = r.n(16); },
             [](float* m, const Args& x) -> u64 { return ORIG(T, 0x140590fc0)(em<u8>(m, 0) + x.a); },
             [](float* m, const Args& x) -> u64 { return hash_fnv1a_8(em<u8>(m, 0) + x.a); }, ESTRITO);
    }
    auto g_buf = [](Rng& r, float* m, Args& x) {
        bytes_rand(r, m, 16, 112);
        x.a = r.n(4);
        x.b = tam(r);
        x.i = r.n(4) == 0 ? 0 : static_cast<i64>(r.w());
        poe(m, 0, r.n(4) == 0 ? 0u : r.w());
        poe(m, 1, r.n(4) == 0 ? 0u : r.w());
    };
    {
        typedef MS u32 (*T)(const u8*, u32, u32);
        roda("hash_jenkins_lookup2", N, seed, g_buf,
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0x140115180)(em<u8>(m, 16) + x.a, x.b, static_cast<u32>(x.i)); },
             [](float* m, const Args& x) -> u64 {
                 return hash_jenkins_lookup2(em<u8>(m, 16) + x.a, x.b, static_cast<u32>(x.i)); },
             ESTRITO);
    }
    {
        typedef MS void (*T)(const void*, u64, u32*, u32*);
        auto g = [g_buf](Rng& r, float* m, Args& x) {
            g_buf(r, m, x);
            x.c = r.n(8) == 0 ? 0 : 1;  // pb == pc (overlapping)
        };
        roda("hash_lookup3_2", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 ORIG(T, 0x1401189e0)(em<u8>(m, 16) + x.a, x.b, em<u32>(m, 0), em<u32>(m, x.c));
                 return 0; },
             [](float* m, const Args& x) -> u64 {
                 hash_lookup3_2(em<u8>(m, 16) + x.a, x.b, em<u32>(m, 0), em<u32>(m, x.c));
                 return 0; },
             ESTRITO);
    }
    {
        typedef MS u32 (*T)(const void*, u64, u32);
        roda("hash_lookup3_le", N, seed, g_buf,
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0x140c06e10)(em<u8>(m, 16) + x.a, x.b, static_cast<u32>(x.i)); },
             [](float* m, const Args& x) -> u64 {
                 return hash_lookup3_le(em<u8>(m, 16) + x.a, x.b, static_cast<u32>(x.i)); },
             ESTRITO);
    }
    {
        typedef MS u32 (*T)(u32*);
        roda("mt19937_next", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 1280;
                 for (int k = 0; k < 1250; k += 2) poe<u64>(m, k, r.g());
                 static const u32 idx[] = {0, 1, 622, 623, 624, 625, 1246, 1247, 1248, 1249, ~0u};
                 poe<u32>(m, 0, r.n(3) == 0 ? static_cast<u32>(r.n(1249)) : idx[r.n(11)]);
                 if (r.n(2)) poe<u32>(m, 1249, ~0u);
             },
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1401c0120)(em<u32>(m, 0)); },
             [](float* m, const Args&) -> u64 { return mt19937_next(em<u32>(m, 0)); }, ESTRITO);
    }
    {
        typedef MS u64 (*T)(void*, const void*);
        auto g = [](Rng& r, float* m, Args&) { bytes_rand(r, m, 0, 16); };
        roda("hash_combina_chave", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1406bb140)(nullptr, m); },
             [](float* m, const Args&) -> u64 { return hash_combina_chave(m); }, ESTRITO);
        roda("hash_par_u64_u8", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x140c0ead0)(nullptr, m); },
             [](float* m, const Args&) -> u64 { return hash_par_u64_u8(m); }, ESTRITO);
    }
    {
        typedef MS u8 (*T)(char*, u64*, const u8*, u64);
        roda("base64_codifica", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 16, 40);
                 x.b = r.n(100);
                 x.a = r.n(4);
                 const u64 precisa = (static_cast<u64>(x.b) + 2) / 3 * 4;
                 u64 cap = r.n(2) ? precisa + static_cast<u64>(r.n(3)) : precisa + 100;
                 if (r.n(4) == 0) cap = precisa ? precisa - 1 - static_cast<u64>(r.n(2)) : 0;
                 if (r.extremo && r.n(4) == 0) cap = r.n(2) ? ~0ull : 0;
                 poe(m, 0, cap);
             },
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0x140a044b0)(em<char>(m, 200), em<u64>(m, 0), em<u8>(m, 16) + x.a, x.b); },
             [](float* m, const Args& x) -> u64 {
                 return base64_codifica(em<char>(m, 200), em<u64>(m, 0), em<u8>(m, 16) + x.a, x.b); },
             ESTRITO);
    }
    // ---- color / curve / number ----
    {
        typedef MS u32 (*T)(const u8*);
        roda("cor_premultiplica_rgba", N, seed,
             [](Rng& r, float* m, Args&) {
                 u32 v = r.w();
                 if (r.n(5) == 0) v |= 0xff000000u;
                 if (r.n(8) == 0) v &= 0x00ffffffu;
                 poe(m, 0, v);
             },
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1405d3c60)(em<u8>(m, 0)); },
             [](float* m, const Args&) -> u64 { return cor_premultiplica_rgba(em<u8>(m, 0)); }, ESTRITO);
    }
    {
        typedef MS u8* (*T)(u8*, double, double, double);
        roda("cor_hsv_para_rgb", N, seed,
             [](Rng& r, float*, Args& x) {
                 const double pi3 = 1.0471975803375244;
                 x.g[0] = r.n(3) == 0 ? pi3 * r.n(8) + r.unid(-1e-12, 1e-12) * r.n(2) : r.unid(-1, 7);
                 x.g[1] = r.n(6) == 0 ? r.n(2) : r.unid(0, 1);
                 x.g[2] = r.n(6) == 0 ? r.n(2) : r.unid(0, 1);
                 if (r.n(5) == 0) {  // sector boundaries: h6 = 0..6 exact and neighbors
                     x.g[0] = r.n(7) / 0.9549296319780342;  // exe constant (3 / pi as float)
                     const int passo = r.n(7) - 3;
                     for (int k = 0; k < std::abs(passo); k++)
                         x.g[0] = std::nextafter(x.g[0], passo < 0 ? -10.0 : 10.0);
                 }
                 if (r.extremo) x.g[r.n(3)] = dv(r);
             },
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0x14051ce40)(em<u8>(m, 0), x.g[0], x.g[1], x.g[2]) - em<u8>(m, 0) + 1; },
             [](float* m, const Args& x) -> u64 {
                 return cor_hsv_para_rgb(em<u8>(m, 0), x.g[0], x.g[1], x.g[2]) - em<u8>(m, 0) + 1; },
             ESTRITO);
    }
    {
        typedef MS float (*T)(const void*, u32*);
        roda("curva_amostra_aleatoria", N, seed,
             [](Rng& r, float* m, Args&) {
                 poe<i32>(m, 3, r.n(10) == 0 ? static_cast<i32>(r.w()) : r.n(11) - 1);
                 estado_rng(r, m, 8);
             },
             [](float* m, const Args&) -> u64 { return cru(ORIG(T, 0x14057dad0)(m, em<u32>(m, 8))); },
             [](float* m, const Args&) -> u64 { return cru(curva_amostra_aleatoria(m, em<u32>(m, 8))); },
             ESTRITO, RF);
    }
    {
        typedef MS float (*T)(u32*, float, float);
        auto g = [](Rng& r, float* m, Args& x) {
            estado_rng(r, m, 0);
            x.f[0] = fv(r, -100, 100);
            x.f[1] = r.n(8) == 0 ? (r.n(2) ? 0.0f : -0.0f) : fv(r, -100, 100);
        };
        roda("rng_base_mais_faixa", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 return cru(ORIG(T, 0x140394e30)(em<u32>(m, 0), x.f[0], x.f[1])); },
             [](float* m, const Args& x) -> u64 {
                 return cru(rng_base_mais_faixa(em<u32>(m, 0), x.f[0], x.f[1])); },
             ESTRITO, RF);
        auto g2 = [](Rng& r, float* m, Args& x) {
            estado_rng(r, m, 0);
            const float esc = r.n(8) == 0 ? 1e-6f : 50.0f;
            x.f[0] = fv(r, r.n(6) == 0 ? -esc : 0, esc);
            x.f[1] = r.n(8) == 0 ? 0.0f : fv(r, r.n(6) == 0 ? -esc : 0, esc);
        };
        roda("rng_raio_anel", N, seed, g2,
             [](float* m, const Args& x) -> u64 {
                 return cru(ORIG(T, 0x140888ce0)(em<u32>(m, 0), x.f[0], x.f[1])); },
             [](float* m, const Args& x) -> u64 {
                 return cru(rng_raio_anel(em<u32>(m, 0), x.f[0], x.f[1])); },
             ESTRITO, RF);
    }
    {
        typedef MS void (*T)(void*, float*, const void*, u32*);
        roda("rng_faixa_por_flag", N, seed,
             [](Rng& r, float* m, Args&) {
                 estado_rng(r, m, 0);
                 m[16 + 8] = fv(r, -100, 100);
                 m[16 + 10] = fv(r, -100, 100);
                 poe(m, 16 + 12, r.w());
             },
             [](float* m, const Args&) -> u64 {
                 ORIG(T, 0x1407321e0)(nullptr, m + 40, m + 16, em<u32>(m, 0)); return 0; },
             [](float* m, const Args&) -> u64 {
                 rng_faixa_por_flag(m + 40, m + 16, em<u32>(m, 0)); return 0; },
             FLOAT);
    }
    {
        typedef MS float (*T)(float, float);
        roda("fmod_positivo_float", N, seed,
             [](Rng& r, float*, Args& x) {
                 x.f[0] = fv(r, -1000, 1000);
                 x.f[1] = fv(r, r.n(4) == 0 ? -10 : 0, 10);
                 if (r.n(8) == 0) x.f[0] = x.f[1] * static_cast<float>(r.n(9) - 4);
                 if (r.n(16) == 0) x.f[0] = r.uni(-1e12f, 1e12f);
             },
             [](float*, const Args& x) -> u64 { return cru(ORIG(T, 0x1403d0d70)(x.f[0], x.f[1])); },
             [](float*, const Args& x) -> u64 { return cru(fmod_positivo_float(x.f[0], x.f[1])); },
             ESTRITO, RF);
    }
    {
        typedef MS u64 (*T)(float, const float*);
        roda("tempo_hmsc_para_unidades", N, seed,
             [](Rng& r, float* m, Args& x) {
                 m[0] = fv(r, -1, 100); m[1] = fv(r, -1, 60); m[2] = fv(r, -1, 60); m[3] = fv(r, -1, 100);
                 x.f[0] = fv(r, -10, 10000);
                 if (r.n(16) == 0) x.f[0] = r.uni(-1e18f, 1e18f);
             },
             [](float* m, const Args& x) -> u64 { return ORIG(T, 0x140251e50)(x.f[0], m); },
             [](float* m, const Args& x) -> u64 { return tempo_hmsc_para_unidades(x.f[0], m); }, ESTRITO);
    }
    {
        typedef MS float (*T)(float, const void*);
        roda("curva_atenuacao", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe<u32>(m, 0, r.n(16) == 0 ? r.w() : static_cast<u32>(r.n(5)));
                 m[1] = fv(r, -1, 4);
                 const float ini = fv(r, r.n(8) == 0 ? -10 : 0, 100);
                 const float fim = r.n(10) == 0 ? ini : ini + fv(r, r.n(8) == 0 ? -50 : 0, 200);
                 m[2] = ini;
                 m[3] = fim;
                 const int k = r.n(8);
                 x.f[0] = k == 0 ? ini : k == 1 ? fim : k == 2 ? fv(r, -200, 400)
                                                              : ini + (fim - ini) * r.uni(0, 1);
             },
             [](float* m, const Args& x) -> u64 { return cru(ORIG(T, 0x14059b8b0)(x.f[0], m)); },
             [](float* m, const Args& x) -> u64 { return cru(curva_atenuacao(x.f[0], m)); }, ESTRITO, RF);
    }
    {
        typedef MS void (*T)(const void*, i32, i32, float);
        roda("spline_catmull_rom", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int n = 1 + r.n(8);
                 poe<i32>(m, 1, n);
                 vec(r, m, 58, 6 * 14, 100.0f);  // points at [64), with slack before/after
                 x.a = r.n(4);                    // out_i
                 x.b = r.n(n + 3) - 1;            // seg in [-1, n+1]
                 x.ptr(m, 12, 64);
                 x.ptr(m, 10, r.n(5) == 0 ? 64 + 6 * r.n(n) - r.n(4) : 200);
                 x.f[0] = r.n(6) == 0 ? static_cast<float>(r.n(2)) : fv(r, -0.5f, 1.5f);
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1405d6eb0)(m, x.a, x.b, x.f[0]); return 0; },
             [](float* m, const Args& x) -> u64 { spline_catmull_rom(m, x.a, x.b, x.f[0]); return 0; },
             FLOAT);
    }
    // ---- geometry ----
    {
        typedef MS void (*T)(float*, const float*);
        roda("quat_de_vetor", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 3, 10.0f);
                 const int k = r.n(6);
                 if (k == 0) {  // around +-x (threshold 0.999)
                     m[0] = r.n(2) ? 1.0f : -1.0f;
                     m[1] = r.uni(-0.07f, 0.07f);
                     m[2] = r.n(3) == 0 ? 0.0f : r.uni(-0.07f, 0.07f);
                 } else if (k == 1) {  // length ~1e-6
                     for (int i = 0; i < 3; i++) m[i] = r.uni(-1.5e-6f, 1.5e-6f);
                 }
                 if (k == 2) {  // nx a few ulps from +-0.999
                     m[0] = (r.n(2) ? 1.0f : -1.0f) * 0.999f;
                     m[1] = std::sqrt(1.0f - 0.999f * 0.999f);
                     m[2] = 0.0f;
                     for (int i = r.n(24); i > 0; i--)
                         m[1] = std::nextafter(m[1], r.n(3) ? 1.0f : 0.0f);
                 }
                 x.a = r.n(5) == 0 ? r.n(3) : 16;  // overlapping output
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x14059d320)(m + x.a, m); return 0; },
             [](float* m, const Args& x) -> u64 { quat_de_vetor(m + x.a, m); return 0; }, FLOAT);
    }
    {
        typedef MS i32 (*T)(void*, const u64*, const float*, u64*, float*);
        roda("limita_alcance_2d", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const float raio = r.n(10) == 0 ? fv(r, -1e-6f, 2e-6f) : fv(r, 0, 20);
                 m[23] = raio;
                 m[32] = fv(r, 0, 1) * raio;
                 vec(r, m, 48, 3, 10.0f);  // center
                 vec(r, m, 52, 3, 10.0f);  // p
                 if (r.n(10) == 0) { m[52] = m[48]; m[53] = m[49]; }
                 bytes_rand(r, m, 56, 2);
                 x.a = r.n(10) == 0 ? 48 : 52;  // p on the center
             },
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0x140839af0)(m, em<u64>(m, 56), m + 48, em<u64>(m, 60), m + x.a); },
             [](float* m, const Args& x) -> u64 {
                 return limita_alcance_2d(m, em<u64>(m, 56), m + 48, em<u64>(m, 60), m + x.a); },
             FLOAT);
    }
    {
        typedef MS i32 (*T)(const float*, const float*, const float*, const float*, float*);
        roda("segmento_cruza_triangulo_2d", N, seed,
             [](Rng& r, float* m, Args&) {
                 if (r.n(4) == 0) {
                     vec(r, m, 0, 8, 10.0f);
                     return;
                 }
                 // two segments through a common point; half shifted so as not to cross
                 const float px = r.uni(-5, 5), py = r.uni(-5, 5);
                 const float ux = r.uni(-3, 3), uy = r.uni(-3, 3), vx = r.uni(-3, 3), vy = r.uni(-3, 3);
                 const float k1 = r.n(3) == 0 ? r.uni(-1, 1) : 1.0f, k2 = r.n(3) == 0 ? r.uni(-1, 1) : 1.0f;
                 const float v[8] = {px - ux, py - uy, px + ux * k1, py + uy * k1,
                                     px - vx, py - vy, px + vx * k2, py + vy * k2};
                 for (int i = 0; i < 8; i++) m[i] = v[i];
                 if (r.n(10) == 0) { m[2] = m[4]; m[3] = m[5]; }  // touching at the tip
                 if (r.extremo && r.n(2)) m[r.n(8)] = r.especial();
             },
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1408f4d50)(m, m + 2, m + 4, m + 6, m + 16); },
             [](float* m, const Args&) -> u64 { return segmento_cruza_triangulo_2d(m, m + 2, m + 4, m + 6, m + 16); },
             FLOAT);
    }
    {
        typedef MS float (*T)(const float*, const float*, const float*, const float*, const float*);
        roda("dist2_ponto_projetado", N, seed,
             [](Rng& r, float* m, Args&) {
                 vec(r, m, 0, 15, 10.0f);
                 if (r.n(8) == 0) m[2] = m[6] + (r.n(2) ? 0.0f : r.uni(-2e-6f, 2e-6f));
             },
             [](float* m, const Args&) -> u64 {
                 return cru(ORIG(T, 0x1401d24a0)(m, m + 4, m + 8, m + 12, m + 16)); },
             [](float* m, const Args&) -> u64 {
                 return cru(dist2_ponto_projetado(m, m + 4, m + 8, m + 12, m + 16)); },
             ESTRITO, RF);
    }
    {
        typedef MS void (*T)(float*, const float*, const float*);
        roda("rect_normaliza", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 4, 100.0f);
                 vec(r, m, 8, 4, 100.0f);
                 if (r.n(16) == 0) m[10] = m[8];
                 x.a = r.n(5) == 0 ? r.n(12) : 16;
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x140361070)(m + x.a, m, m + 8); return 0; },
             [](float* m, const Args& x) -> u64 { rect_normaliza(m + x.a, m, m + 8); return 0; }, FLOAT);
    }
    // large structs: only the fields read come from the buffer; the rest stays zeroed and is
    // checked at the end (the functions receive const).
    static std::vector<u8> grande_o(0x12200), grande_n(0x12200);
    auto carrega = [](std::vector<u8>& g, const float* m) {
        std::memcpy(&g[0xc70], m, 16);
        std::memcpy(&g[0xc80], m + 4, 16);
        std::memcpy(&g[0x120b8], m + 8, 32);
        std::memcpy(&g[0x12108], m + 16, 4);
    };
    static auto s_carrega = carrega;
    {
        typedef MS u8 (*T)(const void*, const float*);
        roda("rect_ou_circulo_contem", N, seed,
             [](Rng& r, float* m, Args&) {
                 const float x0 = fv(r, -10, 10), y0 = fv(r, -10, 10);
                 m[4] = x0; m[5] = y0;
                 m[6] = x0 + fv(r, 0, 10); m[7] = y0 + fv(r, 0, 10);
                 poe<u32>(m, 16, r.n(2) ? 0u : (r.n(2) ? 1u : r.w()));
                 const int k = r.n(8);
                 m[32] = k == 0 ? m[4] : k == 1 ? m[6] : x0 + (m[6] - x0) * r.uni(-0.2f, 1.2f);
                 m[33] = k == 2 ? m[5] : k == 3 ? m[7] : y0 + (m[7] - y0) * r.uni(-0.2f, 1.2f);
                 if (r.extremo && r.n(3) == 0) m[32 + r.n(2)] = r.especial();
             },
             [](float* m, const Args&) -> u64 {
                 s_carrega(grande_o, m); return ORIG(T, 0x1403616f0)(grande_o.data(), m + 32); },
             [](float* m, const Args&) -> u64 {
                 s_carrega(grande_n, m); return rect_ou_circulo_contem(grande_n.data(), m + 32); },
             ESTRITO);
    }
    {
        typedef MS void (*T)(const void*, const float*, float*);
        roda("mapa_transforma_ponto", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 4, 100.0f);
                 vec(r, m, 8, 8, 10.0f);
                 vec(r, m, 32, 2, 100.0f);
                 x.a = r.n(5) == 0 ? 31 + r.n(3) : 40;
             },
             [](float* m, const Args& x) -> u64 {
                 s_carrega(grande_o, m); ORIG(T, 0x1403628f0)(grande_o.data(), m + 32, m + x.a); return 0; },
             [](float* m, const Args& x) -> u64 {
                 s_carrega(grande_n, m); mapa_transforma_ponto(grande_n.data(), m + 32, m + x.a); return 0; },
             FLOAT);
    }
    if (grande_o != grande_n) { std::printf("  DIF structs grandes alteradas\n"); g_total_difs++; }
    {
        typedef MS void (*T)(float*, const void*);
        roda("aabb_centro_de_lista", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int n = r.n(8);  // 0 = empty list
                 if (n == 0) poe<u64>(m, 2, 0);
                 for (int k = 0; k < n; k++) {
                     const int no = 16 + 8 * k, item = 80 + 4 * k;
                     x.ptr(m, k == 0 ? 2 : 16 + 8 * (k - 1) + 4, no);
                     x.ptr(m, no, item);
                     vec(r, m, item + 1, 3, 100.0f);
                 }
                 if (n) poe<u64>(m, 16 + 8 * (n - 1) + 4, 0);
                 x.a = (n && r.n(6) == 0) ? 80 + r.n(4 * n) : 200;  // output over the items
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1404d58d0)(m + x.a, m); return 0; },
             [](float* m, const Args& x) -> u64 { aabb_centro_de_lista(m + x.a, m); return 0; }, FLOAT);
    }
    // ---- statistics ----
    {
        typedef MS void (*T)(void*, const double*);
        roda("media_movel_insere", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int cap = 1 + r.n(r.n(4) == 0 ? 40 : 12);
                 poe<i32>(m, 0, cap);
                 const int k = r.n(6);
                 poe<i32>(m, 1, k == 0 ? 0 : k == 1 ? INT32_MAX - 1 - r.n(5) : r.n(3 * cap + 1));
                 x.ptr(m, 2, 16);
                 const bool mist = r.n(2);
                 for (int i = 0; i < cap; i++) {
                     double d = dv(r);
                     if (mist) d = r.unid(-1, 1) * std::pow(10.0, r.n(17) - 8);  // order of the sum matters
                     poe(m, 16 + 2 * i, d);
                 }
                 poe(m, 100, dv(r));
                 x.a = r.n(8) == 0 ? 16 + 2 * r.n(cap) : r.n(16) == 0 ? 4 : 100;
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x140165a80)(m, em<double>(m, x.a)); return 0; },
             [](float* m, const Args& x) -> u64 { media_movel_insere(m, em<double>(m, x.a)); return 0; },
             DUPLO);
    }
    {
        typedef MS void (*T)(void*, const i64*);
        roda("media_incremental", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe(m, 0, dv(r));
                 u64 n = contagem(r);
                 poe(m, 2, n);
                 poe(m, 8, i64v(r));
                 x.a = r.n(10) == 0 ? (r.n(2) ? 0 : 2) : 8;
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x140a8ddf0)(m, em<i64>(m, x.a)); return 0; },
             [](float* m, const Args& x) -> u64 { media_incremental(m, em<i64>(m, x.a)); return 0; },
             DUPLO);
    }
    {
        typedef MS void (*T)(void*, i64, u32);
        roda("estatistica_acumula", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 31, 3);
                 poe(m, 56, r.n(4) == 0 ? 0ull : contagem(r));
                 poe(m, 58, dv(r));
                 poe(m, 60, dv(r));
                 poe(m, 62, dv(r));
                 x.i = i64v(r);
                 x.j = r.w();
             },
             [](float* m, const Args& x) -> u64 {
                 ORIG(T, 0x140abff70)(m, x.i, static_cast<u32>(x.j)); return 0; },
             [](float* m, const Args& x) -> u64 {
                 estatistica_acumula(m, x.i, static_cast<u32>(x.j)); return 0; },
             DUPLO);
    }
    {
        typedef MS double (*T)(const void*, const void*);
        roda("media_ponderada_taxa", N, seed,
             [](Rng& r, float* m, Args&) {
                 for (int k = 14; k <= 17; k++)
                     poe<u32>(m, k, r.n(8) == 0 ? 0u : r.n(3) == 0 ? r.w() : static_cast<u32>(r.n(1000)));
                 for (int k = 1; k <= 3; k++) poe(m, 32 + 2 * k, dv(r));
             },
             [](float* m, const Args&) -> u64 { return cru(ORIG(T, 0x140c076c0)(m, m + 32)); },
             [](float* m, const Args&) -> u64 { return cru(media_ponderada_taxa(m, m + 32)); },
             ESTRITO, RD);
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

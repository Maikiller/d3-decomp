// Phase 3 RND-2: differential of the pure render/util leaves against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: rndb_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N directed (~80%) + raw (~20%) cases per function (default 400000) + N/2 extremes.
//
// Each case builds a single buffer of 512 words (inputs + outputs), copies it to
// both sides and compares the WHOLE buffer and the return. A word that is NaN on
// both sides with different bits is only tolerated (nan_only) where the output is float;
// integer/byte outputs are compared bit for bit.
// Dependency injected equally on both sides: host tanf (written into the exe's IAT).
#include "d3priv/rnd_b.hpp"

#include <sys/mman.h>
#include <xmmintrin.h>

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

MS float tanf_host(float x) { return std::tan(x); }
float tanf_porte(float x) { return std::tan(x); }

struct Arena {
    char* base = nullptr;
    void* at(std::uint64_t va) const { return base + (va - 0x140000000ull); }
    bool carrega(const char* caminho) {
        std::ifstream f(caminho, std::ios::binary);
        std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
        if (d.size() < 0x40) return false;
        auto r = [&](std::size_t o) { std::uint32_t x; std::memcpy(&x, &d[o], 4); return x; };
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
        void* t = reinterpret_cast<void*>(&tanf_host);
        std::memcpy(base + 0xfc2360, &t, sizeof t);  // IAT api-ms-win-crt-math!tanf
        return mprotect(base, r(op + 56), PROT_READ | PROT_EXEC) == 0;
    }
};

Arena ar;

struct Rng {
    std::mt19937_64 g;
    bool extremo = false;
    explicit Rng(std::uint64_t s) : g(s) {}
    int n(int k) { return static_cast<int>(g() % static_cast<std::uint64_t>(k)); }
    float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
    float especial() {
        static const std::uint32_t esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000,
            0xff800000, 0x7fc00000, 0x7fc0dead, 0xffc00000, 0x7f800001, 0x7fabcdef, 1, 0x807fffff,
            0x800000, 0x7f7fffff, 0x34000000, 0x38d1b717, 0xb8d1b717, 0x358637bd, 0xb58637bd,
            0x2b8cbccc};
        const std::uint32_t u = (g() & 1) ? esp[g() % 21] : static_cast<std::uint32_t>(g());
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
    void estraga(float* p, int n_) {
        if (n(4) == 0) {
            for (int i = 0; i < n_; i++) p[i] = especial();
        } else {
            for (int k = 1 + n(3); k > 0; k--) p[n(n_)] = especial();
        }
    }
    void vec(float* p, int n_, float m) {
        for (int i = 0; i < n_; i++) p[i] = uni(-m, m);
    }
    void unit(float* p, int n_) {
        float s = 0;
        for (int i = 0; i < n_; i++) { p[i] = uni(-1, 1); s += p[i] * p[i]; }
        s = std::sqrt(s);
        for (int i = 0; i < n_; i++) p[i] /= s;
    }
    // factor around 1 (exact limit, neighbors and slack)
    float perto() {
        switch (n(5)) {
            case 0: return 1.0f;
            case 1: return std::nextafter(1.0f, 0.0f);
            case 2: return std::nextafter(1.0f, 2.0f);
            case 3: return uni(0.9999f, 1.0001f);
            default: return uni(0.3f, 1.8f);
        }
    }
};

constexpr int kMem = 512;
constexpr int A = 0, B = 32, C = 48, D = 56, OUT = 64, O2 = 100;

struct Args {
    int a, b, c, d;
    float f[8];
    std::uint64_t q[4];
};

enum Nan { ESTRITO, FLOAT, QUAD };

long g_total_difs = 0;
const char* g_filtro = nullptr;

template <class Gera, class Orig, class Nossa>
void roda(const char* nome, long N, std::uint64_t seed, Gera gera, Orig o, Nossa nv,
          Nan modo, bool ret_float = false) {
    if (g_filtro && !std::strstr(nome, g_filtro)) return;
    std::uint64_t h = seed;
    for (const char* c = nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    long casos = 0, difs = 0, nan_only = 0;
    alignas(16) static float base[kMem], mo[kMem], mn[kMem];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kMem; k++) base[k] = -7777.25f;
        const Args x = gera(rng, base);
        std::memcpy(mo, base, sizeof base);
        std::memcpy(mn, base, sizeof base);
        std::uintptr_t ro = o(mo, x), rn = nv(mn, x);
        const auto ini = reinterpret_cast<std::uintptr_t>(mo);
        if (ro >= ini && ro < ini + sizeof mo) {  // pointer return: compares offset
            ro -= ini;
            rn -= reinterpret_cast<std::uintptr_t>(mn);
        }
        bool dif = false, nan = false;
        if (ro != rn) {
            float fo, fn;
            const std::uint32_t uo = static_cast<std::uint32_t>(ro), un = static_cast<std::uint32_t>(rn);
            std::memcpy(&fo, &uo, 4);
            std::memcpy(&fn, &un, 4);
            if (ret_float && std::isnan(fo) && std::isnan(fn)) nan = true;
            else dif = true;
        }
        int onde = -1;
        if (std::memcmp(mo, mn, sizeof mo) != 0)
            for (int k = 0; k < kMem; k++) {
                if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
                bool pode = modo == FLOAT;
                if (modo == QUAD) {
                    // disjoint output (x.a == OUT): NaN only in the vertex floats. Overlapping
                    // the inputs: an already written NaN float is reread as an integer UV.
                    const int r = (k - x.a) % 11;
                    pode = x.a != OUT || (k >= x.a && k < x.a + 44 && (r <= 2 || r >= 9));
                }
                if (pode && std::isnan(mo[k]) && std::isnan(mn[k])) nan = true;
                else { dif = true; if (onde < 0) onde = k; }
            }
        casos++;
        if (dif) {
            if (difs < 5) {
                std::uint32_t wo = 0, wn = 0;
                if (onde >= 0) { std::memcpy(&wo, mo + onde, 4); std::memcpy(&wn, mn + onde, 4); }
                std::printf("  DIF %s caso=%ld ret=%llu/%llu mem[%d]=%08x/%08x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde, wo, wn);
            }
            difs++;
            g_total_difs++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-40s casos=%ld difs=%ld nan_only=%ld\n", nome, casos, difs, nan_only);
    std::fflush(stdout);
}

// ---- generators ----
bool bruto(Rng& r) { return r.n(5) == 0; }
void lixo(Rng& r, float* p, int n_) {
    if (r.n(2)) r.vec(p, n_, r.n(2) ? 2.0f : 1000.0f);
    else
        for (int i = 0; i < n_; i++) {
            const std::uint32_t u = static_cast<std::uint32_t>(r.g());
            std::memcpy(p + i, &u, 4);
        }
}
void suja(Rng& r, float* p, int n_) {
    if (bruto(r)) lixo(r, p, n_);
    if (r.extremo) r.estraga(p, n_);
}
float sinal(Rng& r) { return r.n(2) ? 1.0f : -1.0f; }
float perto_de(Rng& r, float k) {
    switch (r.n(5)) {
        case 0: return k;
        case 1: return std::nextafter(k, -1e30f);
        case 2: return std::nextafter(k, 1e30f);
        case 3: return k + r.uni(-1e-5f, 1e-5f);
        default: return k * r.uni(0.99f, 1.01f);
    }
}
float escalar(Rng& r, float v) {
    if (bruto(r)) lixo(r, &v, 1);
    if (r.extremo && r.n(2)) v = r.especial();
    return v;
}
// small integers: force ties and exact edges
float grade(Rng& r, int k) { return static_cast<float>(r.n(2 * k + 1) - k); }
void si(float* m, std::uint32_t v) { std::memcpy(m, &v, 4); }
std::uint32_t uesp(Rng& r) {
    switch (r.n(9)) {
        case 0: return 0x80000000u;
        case 1: return 0x7fffffffu;
        case 2: return 0xffffffffu;
        case 3: return 0;
        case 4: return 1;
        case 5: return static_cast<std::uint32_t>(r.n(16));
        default: return static_cast<std::uint32_t>(r.g());
    }
}
std::uint64_t u64esp(Rng& r) {
    const std::uint64_t v = r.g();
    switch (r.n(6)) {
        case 0: return v >> r.n(64);
        case 1: return (1ull << r.n(64)) - 1 + static_cast<std::uint64_t>(r.n(3));
        case 2: return ~0ull - r.n(3);
        case 3: return r.n(300);
        case 4: return 0x8000000000000000ull + r.n(3) - 1;
        default: return v;
    }
}
void bytes(Rng& r, float* m, int palavras) {
    for (int i = 0; i < palavras; i++) si(m + i, uesp(r));
}

// rectangle [mn,mx] at m[B], m[C]; half on an integer grid (exact edges)
bool ret2d(Rng& r, float* mn, float* mx) {
    const bool g = r.n(2);
    for (int i = 0; i < 2; i++) {
        mn[i] = g ? grade(r, 4) : r.uni(-10, 10);
        mx[i] = mn[i] + (g ? static_cast<float>(r.n(7)) : r.uni(0, 8));
        if (r.n(20) == 0) std::swap(mn[i], mx[i]);
    }
    return g;
}
void circulo(Rng& r, float* c, bool g) {
    c[0] = g ? grade(r, 8) : r.uni(-14, 14);
    c[1] = g ? grade(r, 8) : r.uni(-14, 14);
    c[2] = g ? static_cast<float>(r.n(6)) : r.uni(0, 6);
}

template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

using U = std::uintptr_t;
U bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}
U ptr(const void* p) { return reinterpret_cast<U>(p); }
std::uint64_t par(const float* p) {
    std::uint64_t q;
    std::memcpy(&q, p, 8);
    return q;
}
using I = std::int32_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

#define PA (m + x.a)
#define PB (m + x.b)
#define PC (m + x.c)
#define PD (m + x.d)
#define U8(p) reinterpret_cast<std::uint8_t*>(p)
#define U16(p) reinterpret_cast<std::uint16_t*>(p)
#define U32(p) reinterpret_cast<std::uint32_t*>(p)
#define IP(p) reinterpret_cast<std::int32_t*>(p)
#define OR [](float* m, const Args& x) -> U
#define NO [](float* m, const Args& x) -> U
#define GERA [](Rng& r, float* m) -> Args
// declares the original and runs
#define F(end, ...) static auto o = orig<__VA_ARGS__>(end)

void run(long N, std::uint64_t seed) {
    namespace d = d3priv;

    // ---- 2D ----
    {
        F(0x1408f4260, I(MS*)(float*, float*, float*));
        roda("8f4260 ret2d_borda_mais_proxima", N, seed,
             GERA {
                 const bool g = ret2d(r, m + B, m + C);
                 for (int i = 0; i < 2; i++) m[A + i] = g ? grade(r, 6) : r.uni(-12, 12);
                 suja(r, m + A, 2);
                 suja(r, m + B, 2);
                 suja(r, m + C, 2);
                 const int p = r.n(12) == 0 ? (r.n(2) ? B : C) + r.n(2) : A;
                 return Args{p, B, C, 0, {}, {}};
             },
             OR { return static_cast<u32>(o(PA, PB, PC)); },
             NO { return static_cast<u32>(d::ret2d_borda_mais_proxima(PA, PB, PC)); }, FLOAT);
    }
    {
        F(0x1408f4340, I(MS*)(float*, float*, float*, float*, float*));
        roda("8f4340 circulo_contra_ret2d", N, seed,
             GERA {
                 const bool g = ret2d(r, m + B, m + C);
                 circulo(r, m + A, g);
                 suja(r, m + A, 3);
                 suja(r, m + B, 2);
                 suja(r, m + C, 2);
                 const int perto = r.n(10) == 0 ? (r.n(2) ? A : B) + r.n(3) : OUT;
                 const int d2 = r.n(10) == 0 ? (r.n(2) ? A : C) + r.n(2) : O2;
                 return Args{A, B, C, d2, {}, {static_cast<u64>(perto)}};
             },
             OR { return static_cast<u32>(o(PA, PB, PC, PD, m + x.q[0])); },
             NO { return static_cast<u32>(d::circulo_contra_ret2d(PA, PB, PC, PD, m + x.q[0])); },
             FLOAT);
    }
    {
        F(0x1408e5b80, I(MS*)(float*, float*));
        roda("8e5b80 circulo_toca_ret_centrado", N, seed,
             GERA {
                 const bool g = r.n(2);
                 for (int i = 0; i < 2; i++)
                     m[B + i] = g ? static_cast<float>(r.n(6)) : r.uni(-1, 8);
                 circulo(r, m + A, g);
                 suja(r, m + A, 3);
                 suja(r, m + B, 2);
                 return Args{A, B, 0, 0, {}, {}};
             },
             OR { return static_cast<u32>(o(PA, PB)); },
             NO { return static_cast<u32>(d::circulo_toca_ret_centrado(PA, PB)); }, FLOAT);
    }
    {
        F(0x1408f4530, I(MS*)(float*, float*, float*, float*));
        roda("8f4530 raio_circulo_2d_t", N, seed,
             GERA {
                 float *p = m + A, *dir = m + B, *c = m + C;
                 circulo(r, c, r.n(3) == 0);
                 for (int i = 0; i < 2; i++) p[i] = r.uni(-20, 20);
                 if (r.n(3)) {  // aims near the circle (includes tangents)
                     const float a = r.uni(-3.15f, 3.15f);
                     const float k = r.n(3) == 0 ? perto_de(r, c[2]) : c[2] * r.uni(0, 1.3f);
                     const float dx = c[0] + k * std::cos(a) - p[0], dy = c[1] + k * std::sin(a) - p[1];
                     const float n = std::sqrt(dx * dx + dy * dy);
                     dir[0] = dx / n;
                     dir[1] = dy / n;
                 } else {
                     r.unit(dir, 2);
                 }
                 if (r.n(10) == 0) { p[0] = c[0]; p[1] = c[1] + grade(r, 3); }
                 suja(r, p, 2);
                 suja(r, dir, 2);
                 suja(r, c, 3);
                 return Args{A, B, C, r.n(10) == 0 ? C + r.n(3) : OUT, {}, {}};
             },
             OR { return static_cast<u32>(o(PA, PB, PC, PD)); },
             NO { return static_cast<u32>(d::raio_circulo_2d_t(PA, PB, PC, PD)); }, FLOAT);
    }
    {
        F(0x1408f5100, I(MS*)(float, float, float, float, float*, float*, I*, I));
        roda("8f5100 slab_1d", N, seed,
             GERA {
                 const bool g = r.n(2);
                 float o_ = g ? grade(r, 6) : r.uni(-20, 20);
                 float dd = g ? grade(r, 3) : r.uni(-2, 2);
                 float mn = g ? grade(r, 4) : r.uni(-10, 10);
                 float mx = mn + (g ? static_cast<float>(r.n(6)) : r.uni(-1, 8));
                 if (r.n(5) == 0) dd = sinal(r) * perto_de(r, 1e-6f);
                 m[A] = g ? grade(r, 6) : r.uni(-10, 10);      // tmin
                 m[A + 1] = g ? grade(r, 9) : r.uni(-10, 30);  // tmax
                 if (r.n(5) == 0) { m[A] = 0; m[A + 1] = 3.4028234663852886e+38f; }
                 si(m + A + 2, uesp(r));
                 suja(r, m + A, 2);
                 o_ = escalar(r, o_);
                 dd = escalar(r, dd);
                 mn = escalar(r, mn);
                 mx = escalar(r, mx);
                 const int tmax = r.n(12) == 0 ? A : A + 1;
                 const int face = r.n(12) == 0 ? A + r.n(2) : A + 2;
                 return Args{A, tmax, face, 0, {o_, dd, mn, mx}, {uesp(r)}};
             },
             OR { return static_cast<u32>(o(x.f[0], x.f[1], x.f[2], x.f[3], PA, PB, IP(PC),
                                            static_cast<I>(x.q[0]))); },
             NO { return static_cast<u32>(d::slab_1d(x.f[0], x.f[1], x.f[2], x.f[3], PA, PB, IP(PC),
                                                     static_cast<I>(x.q[0]))); },
             FLOAT);
    }
    {
        F(0x1408f43b0, I(MS*)(u64, u64, u64, u64, float*, float*));
        roda("8f43b0 raio_ret2d", N, seed,
             GERA {
                 float *p = m + A, *dir = m + A + 2, *mn = m + B, *mx = m + B + 2;
                 const bool g = ret2d(r, mn, mx);
                 for (int i = 0; i < 2; i++) p[i] = g ? grade(r, 8) : r.uni(-20, 20);
                 if (g) {
                     for (int i = 0; i < 2; i++) dir[i] = grade(r, 2);
                 } else if (r.n(3)) {  // aims inside/on the edge
                     for (int i = 0; i < 2; i++)
                         dir[i] = mn[i] + (mx[i] - mn[i]) * r.uni(-0.1f, 1.1f) - p[i];
                 } else {
                     r.unit(dir, 2);
                 }
                 if (r.n(8) == 0) dir[r.n(2)] = sinal(r) * perto_de(r, 1e-6f);
                 if (r.n(6) == 0)  // origin inside
                     for (int i = 0; i < 2; i++) p[i] = mn[i] + (mx[i] - mn[i]) * r.uni(0, 1);
                 suja(r, m + A, 4);
                 suja(r, m + B, 4);
                 const int t = r.n(12) == 0 ? OUT + r.n(2) : O2;
                 return Args{A, B, t, OUT, {}, {}};
             },
             OR { return static_cast<u32>(o(par(PA), par(PA + 2), par(PB), par(PB + 2), PC, PD)); },
             NO { return static_cast<u32>(d::raio_ret2d(PA, PA + 2, PB, PB + 2, PC, PD)); }, FLOAT);
    }

    // ---- distance / scalars ----
    static auto gvec = [](Rng& r, float* m) -> Args {
        r.vec(m + A, 3, r.n(2) ? 100.0f : 1e-3f);
        r.vec(m + B, 3, r.n(2) ? 100.0f : 1e-3f);
        if (r.n(10) == 0) std::memcpy(m + B, m + A, 12);
        if (r.n(20) == 0) r.vec(m + A, 3, 1e30f);
        suja(r, m + A, 3);
        suja(r, m + B, 3);
        return Args{A, B, 0, 0, {}, {}};
    };
    {
        F(0x140834d20, float(MS*)(float*, float*));
        roda("834d20 dist3", N, seed, gvec, OR { return bits(o(PA, PB)); },
             NO { return bits(d::dist3(PA, PB)); }, ESTRITO, true);
    }
    {
        F(0x140834d60, float(MS*)(float*, float*));
        roda("834d60 dist3_quadrada", N, seed, gvec, OR { return bits(o(PA, PB)); },
             NO { return bits(d::dist3_quadrada(PA, PB)); }, ESTRITO, true);
    }
    {
        F(0x140834e90, float(MS*)(float*, float*));
        roda("834e90 dist2d", N, seed, gvec, OR { return bits(o(PA, PB)); },
             NO { return bits(d::dist2d(PA, PB)); }, ESTRITO, true);
    }
    {
        F(0x1403cad80, float(MS*)(float, float*));
        roda("3cad80 rampa_lerp", N, seed,
             GERA {
                 const float ini = r.uni(-5, 5);
                 float dur = r.uni(-1, 10);
                 if (r.n(5) == 0) dur = perto_de(r, 1e-6f);
                 m[13] = ini;
                 m[14] = dur;
                 m[15] = r.uni(-100, 100);
                 m[16] = r.uni(-100, 100);
                 float t = ini + dur * r.uni(-0.3f, 1.3f);
                 if (r.n(8) == 0) t = r.n(2) ? 0.0f : -0.0f;
                 if (r.n(10) == 0) t = ini;
                 suja(r, m + 13, 4);
                 t = escalar(r, t);
                 return Args{0, 0, 0, 0, {t}, {}};
             },
             OR { return bits(o(x.f[0], PA)); }, NO { return bits(d::rampa_lerp(x.f[0], PA)); },
             ESTRITO, true);
    }
    {
        F(0x14059cc20, void(MS*)(float*, float*, float, float, float*));
        roda("59cc20 raio_envolvente_acumula", N, seed,
             GERA {
                 r.vec(m + A, 3, 50);
                 r.vec(m + B, 3, 50);
                 m[C] = r.uni(-10, 150);
                 float rr = r.uni(-5, 30), e = r.n(4) == 0 ? perto_de(r, 1.0f) : r.uni(-1, 4);
                 suja(r, m + A, 3);
                 suja(r, m + B, 3);
                 suja(r, m + C, 1);
                 rr = escalar(r, rr);
                 e = escalar(r, e);
                 const int mx = r.n(10) == 0 ? (r.n(2) ? A : B) + r.n(3) : C;
                 return Args{mx, A, B, 0, {rr, e}, {}};
             },
             OR { o(PA, PB, x.f[0], x.f[1], PC); return 0; },
             NO { d::raio_envolvente_acumula(PA, PB, x.f[0], x.f[1], PC); return 0; }, FLOAT);
    }
    static auto gmed = [](Rng& r, float* m) -> Args {
        float* med = m + A;
        float* f = m + B;
        const float mx = r.uni(0.1f, 10);
        med[0] = r.uni(-1, 12);
        med[1] = mx;
        med[2] = r.uni(-1, 1);
        si(med + 3, static_cast<u32>(r.n(5)));
        si(med + 4, r.n(3) == 0 ? uesp(r) : 0);
        f[0] = r.n(10) == 0 ? mx : r.uni(0.01f, 12);
        f[1] = r.n(6) == 0 ? perto_de(r, 1e-6f) : r.uni(-1, 8);
        f[2] = r.uni(-1, 1);
        r.vec(f + 3, 3, 100);
        if (r.n(4) == 0) med[0] = perto_de(r, mx - std::min(f[1], mx));
        if (r.n(8) == 0) med[0] = perto_de(r, std::min(f[0], mx));
        float a = r.uni(-3, 3), b = r.n(3) == 0 ? 0.0f : r.uni(-2, 2);
        suja(r, med, 3);
        suja(r, f, 6);
        a = escalar(r, a);
        b = escalar(r, b);
        const int pf = r.n(12) == 0 ? A + r.n(3) : B;
        return Args{A, pf, 0, 0, {a, b}, {}};
    };
    {
        F(0x140586b40, void(MS*)(float*, float*, float, float));
        roda("586b40 medidor_uv", N, seed, gmed, OR { o(PA, PB, x.f[0], x.f[1]); return 0; },
             NO { d::medidor_uv(PA, PB, x.f[0], x.f[1]); return 0; }, FLOAT);
    }
    {
        F(0x140586bf0, I(MS*)(float*, float*));
        roda("586bf0 medidor_visivel", N, seed, gmed,
             OR { return static_cast<u32>(o(PA, PB)); },
             NO { return static_cast<u32>(d::medidor_visivel(PA, PB)); }, ESTRITO);
    }
    {
        F(0x140376b40, float(MS*)(u32, float));
        roda("376b40 escala_ui", N, seed,
             GERA {
                 (void)m;
                 const u32 v = r.n(2) ? static_cast<u32>(r.n(8000)) : uesp(r);
                 float k = r.n(5) == 0 ? perto_de(r, -2.0f) : r.uni(-10, 10);
                 k = escalar(r, k);
                 return Args{0, 0, 0, 0, {k}, {v}};
             },
             OR { return bits(o(static_cast<u32>(x.q[0]), x.f[0])); },
             NO { return bits(d::escala_ui(static_cast<u32>(x.q[0]), x.f[0])); }, ESTRITO, true);
    }
    {
        F(0x1403b64b0, I(MS*)(float*));
        roda("3b64b0 acumula_satura", N, seed,
             GERA {
                 m[A] = r.uni(-1.5f, 1.5f);
                 m[A + 1] = r.n(3) == 0 ? sinal(r) * perto_de(r, 1e-6f) : r.uni(-1, 1);
                 if (r.n(6) == 0) m[A] = perto_de(r, 1.0f - m[A + 1]);
                 suja(r, m + A, 2);
                 return Args{A, 0, 0, 0, {}, {}};
             },
             OR { return static_cast<u32>(o(PA)); },
             NO { return static_cast<u32>(d::acumula_satura(PA)); }, FLOAT);
    }
    {
        F(0x1407ddf70, float(MS*)(float, I));
        roda("7ddf70 razao_com_tempo", N, seed,
             GERA {
                 (void)m;
                 float a = r.n(4) == 0 ? perto_de(r, sinal(r) * 1e-6f) : r.uni(-100, 1000);
                 const I n = r.n(3) == 0 ? static_cast<I>(uesp(r)) : r.n(200) - 20;
                 a = escalar(r, a);
                 return Args{0, 0, 0, 0, {a}, {static_cast<u32>(n)}};
             },
             OR { return bits(o(x.f[0], static_cast<I>(x.q[0]))); },
             NO { return bits(d::razao_com_tempo(x.f[0], static_cast<I>(x.q[0]))); }, ESTRITO, true);
    }
    {
        F(0x140d0d8e0, I(MS*)(I, float, float, float, float*, float));
        roda("d0d8e0 curva_de_queda", N, seed,
             GERA {
                 const I modo = r.n(8) == 0 ? static_cast<I>(uesp(r)) : r.n(6);
                 float mn = r.uni(0, 50), mx = mn + r.uni(-5, 200), dd = r.uni(-10, 300);
                 float k = r.n(3) == 0 ? 1.0f : r.uni(-0.5f, 3);
                 if (r.n(10) == 0) k = perto_de(r, r.n(2) ? 1.0f : 0.0f);
                 if (r.n(8) == 0) dd = perto_de(r, r.n(2) ? mn : mx);
                 if (r.n(20) == 0) mx = mn;
                 mn = escalar(r, mn);
                 mx = escalar(r, mx);
                 dd = escalar(r, dd);
                 k = escalar(r, k);
                 m[A] = r.uni(-1, 1);
                 const bool nulo = r.n(20) == 0;
                 return Args{A, 0, 0, 0, {dd, mn, mx, k}, {static_cast<u32>(modo), nulo}};
             },
             OR { return static_cast<u32>(o(static_cast<I>(x.q[0]), x.f[0], x.f[1], x.f[2],
                                            x.q[1] ? nullptr : PA, x.f[3])); },
             NO { return static_cast<u32>(d::curva_de_queda(static_cast<I>(x.q[0]), x.f[0], x.f[1],
                                                            x.f[2], x.q[1] ? nullptr : PA, x.f[3])); },
             FLOAT);
    }
    {
        F(0x140d1f830, void(MS*)(float*, I));
        roda("d1f830 interpolacao_prepara", N, seed,
             GERA {
                 r.vec(m + A, 23, 100);
                 suja(r, m + A, 23);
                 const I p = r.n(4) == 0 ? 0 : (r.n(5) == 0 ? static_cast<I>(uesp(r)) : 1 + r.n(300));
                 return Args{A, 0, 0, 0, {}, {static_cast<u32>(p)}};
             },
             OR { o(PA, static_cast<I>(x.q[0])); return 0; },
             NO { d::interpolacao_prepara(PA, static_cast<I>(x.q[0])); return 0; }, FLOAT);
    }
    {
        // vector goes in and out in xmm0: SysV __m128(__m128) matches the original
        using Fv = __m128 (*)(__m128);
        static auto o = orig<Fv>(0x140f43ec0);
        roda("f43ec0 floor_ps4", N, seed,
             GERA {
                 for (int i = 0; i < 4; i++) {
                     float v = r.uni(-100, 100);
                     if (r.n(4) == 0) v = grade(r, 100);
                     if (r.n(8) == 0) v = sinal(r) * perto_de(r, 8388608.0f);
                     if (r.n(8) == 0) v = r.uni(-1, 1);
                     if (r.n(10) == 0) v = r.especial();
                     m[A + i] = v;
                 }
                 suja(r, m + A, 4);
                 return Args{A, OUT, 0, 0, {}, {}};
             },
             OR { _mm_store_ps(PB, o(_mm_load_ps(PA))); return 0; },
             NO { _mm_store_ps(PB, d::floor_ps4(_mm_load_ps(PA))); return 0; }, FLOAT);
    }

    // ---- grid / rectangle / UI ----
    static auto ggrade = [](Rng& r, float* m) {
        float* g = m + A;
        r.vec(g + 4, 2, 1000);
        g[6] = g[4] + r.uni(1, 3000);
        g[7] = g[5] + r.uni(1, 3000);
        if (r.n(20) == 0) g[6] = g[4];
        si(g + 12, r.n(10) == 0 ? uesp(r) : 1 + r.n(512));
        si(g + 13, r.n(10) == 0 ? uesp(r) : 1 + r.n(512));
        suja(r, g + 4, 4);
    };
    {
        F(0x140362a30, void(MS*)(float*, float*, float*));
        roda("362a30 mundo_para_celula", N, seed,
             GERA {
                 ggrade(r, m);
                 r.vec(m + B, 2, 4000);
                 if (r.n(8) == 0) { m[B] = perto_de(r, m[A + 6]); m[B + 1] = perto_de(r, m[A + 5]); }
                 suja(r, m + B, 2);
                 const int out = r.n(6) == 0 ? (r.n(2) ? B : A + 4) + r.n(3) : OUT;
                 return Args{A, B, out, 0, {}, {}};
             },
             OR { o(PA, PB, PC); return 0; }, NO { d::mundo_para_celula(PA, PB, PC); return 0; },
             ESTRITO);
    }
    {
        F(0x140362ac0, void(MS*)(float*, float, float, float*));
        roda("362ac0 mundo_para_celula_f", N, seed,
             GERA {
                 ggrade(r, m);
                 float px = r.uni(-4000, 4000), py = r.uni(-4000, 4000);
                 px = escalar(r, px);
                 py = escalar(r, py);
                 const int out = r.n(6) == 0 ? A + 4 + r.n(9) : OUT;
                 return Args{A, out, 0, 0, {px, py}, {}};
             },
             OR { o(PA, x.f[0], x.f[1], PB); return 0; },
             NO { d::mundo_para_celula_f(PA, x.f[0], x.f[1], PB); return 0; }, FLOAT);
    }
    {
        F(0x1401e2c70, void(MS*)(float*, float, float, float, float, float*));
        roda("1e2c70 ret_de_pos_tamanho", N, seed,
             GERA {
                 Args x{OUT, A, 0, 0, {}, {}};
                 for (int i = 0; i < 4; i++) x.f[i] = escalar(r, r.uni(-2000, 2000));
                 r.vec(m + A, 2, 2000);
                 suja(r, m + A, 2);
                 if (r.n(8) == 0) x.a = A + r.n(2);
                 return x;
             },
             OR { o(PA, x.f[0], x.f[1], x.f[2], x.f[3], PB); return 0; },
             NO { d::ret_de_pos_tamanho(PA, x.f[0], x.f[1], x.f[2], x.f[3], PB); return 0; }, FLOAT);
    }
    {
        F(0x1401f06b0, void(MS*)(void*, float*, float*, float*, float*));
        roda("1f06b0 ret_soma_offset", N, seed,
             GERA {
                 r.vec(m, 12, 2000);
                 suja(r, m, 12);
                 return Args{0, 4, 8, r.n(4) == 0 ? r.n(12) : OUT, {}, {}};
             },
             OR { o(nullptr, PA, PB, PC, PD); return 0; },
             NO { d::ret_soma_offset(PA, PB, PC, PD); return 0; }, FLOAT);
    }
    {
        F(0x14037d050, void(MS*)(float*, float*, float*, float*, void*, std::uint8_t*, std::uint8_t*,
                                 float, float, I, I));
        // m: ret[0..5], uv1[8..15], uv2[16..23], cor1[24], cor2[25]
        roda("37d050 ui_monta_quad", N, seed,
             GERA {
                 r.vec(m, 6, 1000);
                 r.vec(m + 8, 16, 1);
                 bytes(r, m + 24, 2);
                 suja(r, m, 6);
                 suja(r, m + 8, 16);
                 if (bruto(r)) bytes(r, m + 8, 16);
                 float off = escalar(r, r.n(3) == 0 ? 0.0f : r.uni(-10, 10));
                 float z = escalar(r, r.uni(0, 1));
                 const I fx = r.n(8) == 0 ? static_cast<I>(uesp(r)) : r.n(2);
                 const I fy = r.n(8) == 0 ? fx : r.n(2);
                 const int out = r.n(10) == 0 ? r.n(30) : OUT;
                 return Args{out, 0, 0, 0, {off, z}, {static_cast<u32>(fx), static_cast<u32>(fy)}};
             },
             OR {
                 o(PA, m, m + 8, m + 16, nullptr, U8(m + 24), U8(m + 25), x.f[0], x.f[1],
                   static_cast<I>(x.q[0]), static_cast<I>(x.q[1]));
                 return 0;
             },
             NO {
                 d::ui_monta_quad(PA, m, m + 8, m + 16, U8(m + 24), U8(m + 25), x.f[0], x.f[1],
                                  static_cast<I>(x.q[0]), static_cast<I>(x.q[1]));
                 return 0;
             },
             QUAD);
    }

    // ---- vertices / matrix / camera ----
    {
        F(0x140584560, void(MS*)(float*, I, float*, float*, float*));
        // m: src[0..), idx[64..) stride 6 words, palette[144..224) (indices -1..3), dst[256..)
        roda("584560 skin_transforma_pontos", N, seed,
             GERA {
                 const I n = r.n(20) == 0 ? -r.n(5) : r.n(14);
                 r.vec(m, 39, 100);
                 for (int i = 0; i < 13; i++) si(m + 64 + 6 * i, static_cast<u32>(r.n(5) - 1));
                 r.vec(m + 144, 80, 5);
                 if (r.n(5) == 0) suja(r, m, 39);
                 if (r.n(5) == 0) suja(r, m + 144, 80);
                 if (r.extremo) r.estraga(m, 39);
                 const int dst = r.n(5) == 0 ? r.n(5) : 256;  // src == dst / overlapping
                 return Args{0, 64, 160, dst, {}, {static_cast<u32>(n)}};
             },
             OR { o(PA, static_cast<I>(x.q[0]), PB, PC, PD); return 0; },
             NO { d::skin_transforma_pontos(PA, static_cast<I>(x.q[0]), PB, PC, PD); return 0; },
             FLOAT);
    }
    {
        F(0x14018ca00, float*(MS*)(float*, float*));
        roda("18ca00 mat4_copia", N, seed,
             GERA {
                 bytes(r, m + 8, 16);
                 return Args{r.n(3) == 0 ? r.n(25) : OUT, 8, 0, 0, {}, {}};
             },
             OR { return ptr(o(PA, PB)); }, NO { return ptr(d::mat4_copia(PA, PB)); }, ESTRITO);
    }
    // cam[0..141), scale at 200, offset at 204
    static auto gcam = [](Rng& r, float* m, bool persp) -> Args {
        float p0 = persp ? r.uni(0.1f, 3.0f) : r.uni(0.1f, 2000.0f);
        float asp = r.uni(0.5f, 2.5f), zn = r.uni(0.1f, 10), zf = zn + r.uni(1, 10000);
        if (r.n(40) == 0) zf = zn;
        if (r.n(40) == 0) p0 = 0.0f;
        p0 = escalar(r, p0);
        asp = escalar(r, asp);
        zn = escalar(r, zn);
        zf = escalar(r, zf);
        float *esc = m + 200, *des = m + 204;
        for (int i = 0; i < 2; i++) esc[i] = r.n(3) == 0 ? 1.0f : r.uni(0.5f, 2);
        for (int i = 0; i < 2; i++) des[i] = r.n(2) ? (r.n(2) ? 0.0f : -0.0f) : r.uni(-1, 1);
        suja(r, esc, 2);
        suja(r, des, 2);
        u32 grade_ = r.n(3) == 0 ? 0 : (r.n(8) == 0 ? uesp(r) : 1 + r.n(16));
        si(m + 139, r.n(5) == 0 ? uesp(r) : static_cast<u32>(r.n(300)));
        si(m + 140, grade_);
        // scale/offset inside the camera itself (outputs overlapping)
        const int pe = r.n(20) == 0 ? (r.n(2) ? 32 : 100) + r.n(4) : 200;
        const int pd = r.n(20) == 0 ? (r.n(2) ? 100 : 116) + r.n(14) : 204;
        return Args{0, pe, pd, 0, {p0, asp, zn, zf}, {}};
    };
    {
        F(0x1404f93f0, void(MS*)(float*, float, float, float, float, float*, float*));
        roda("4f93f0 camera_monta_ortho", N, seed,
             [](Rng& r, float* m) { return gcam(r, m, false); },
             OR { o(PA, x.f[0], x.f[1], x.f[2], x.f[3], PB, PC); return 0; },
             NO { d::camera_monta_ortho(PA, x.f[0], x.f[1], x.f[2], x.f[3], PB, PC); return 0; },
             FLOAT);
    }
    {
        F(0x1404f9570, void(MS*)(float*, float, float, float, float, float*, float*));
        roda("4f9570 camera_monta_perspectiva", N, seed,
             [](Rng& r, float* m) { return gcam(r, m, true); },
             OR { o(PA, x.f[0], x.f[1], x.f[2], x.f[3], PB, PC); return 0; },
             NO {
                 d::camera_monta_perspectiva(PA, x.f[0], x.f[1], x.f[2], x.f[3], PB, PC, tanf_porte);
                 return 0;
             },
             FLOAT);
    }

    // ---- serialization / RNG / hash / text ----
    {
        F(0x140188d20, float(MS*)(float*));
        roda("188d20 variante_para_f32", N, seed,
             GERA {
                 const u64 v = u64esp(r);
                 std::memcpy(m + A, &v, 8);
                 if (r.n(3) == 0) m[A] = escalar(r, r.uni(-1e6f, 1e6f));
                 si(m + A + 8, r.n(10) == 0 ? uesp(r) : static_cast<u32>(r.n(6)));
                 return Args{A, 0, 0, 0, {}, {}};
             },
             OR { return bits(o(PA)); }, NO { return bits(d::variante_para_f32(PA)); }, ESTRITO, true);
    }
    {
        F(0x140189c10, u32(MS*)(u32*));
        roda("189c10 rng_mwc", N, seed,
             GERA {
                 bytes(r, m + A, 2);
                 return Args{A, 0, 0, 0, {}, {}};
             },
             OR { return o(U32(PA)); }, NO { return d::rng_mwc(U32(PA)); }, ESTRITO);
    }
    {
        F(0x140188b00, void(MS*)(float*, float*, u32*));
        roda("188b00 rng_faixa_f32", N, seed,
             GERA {
                 float* f = m + B;
                 r.vec(f + 8, 3, 1000);
                 suja(r, f + 8, 3);
                 si(f + 12, uesp(r));
                 bytes(r, m + C, 2);
                 const int st = r.n(12) == 0 ? B + 8 + r.n(2) : C;
                 const int out = r.n(12) == 0 ? st + r.n(2) : OUT;
                 return Args{out, B, st, 0, {}, {}};
             },
             OR { o(PA, PB, U32(PC)); return 0; },
             NO { d::rng_faixa_f32(PA, PB, U32(PC)); return 0; }, FLOAT);
    }
    {
        F(0x140175420, u32(MS*)(u32));
        roda("175420 fnv1a_u32", N, seed,
             GERA {
                 (void)m;
                 return Args{0, 0, 0, 0, {}, {uesp(r)}};
             },
             OR { return o(static_cast<u32>(x.q[0])); },
             NO { return d::fnv1a_u32(static_cast<u32>(x.q[0])); }, ESTRITO);
    }
    {
        F(0x140ac0140, u32(MS*)(u32*));
        roda("ac0140 hash_mistura_u32", N, seed,
             GERA {
                 si(m + A, uesp(r));
                 return Args{A, 0, 0, 0, {}, {}};
             },
             OR { return o(U32(PA)); }, NO { return d::hash_mistura_u32(U32(PA)); }, ESTRITO);
    }
    {
        F(0x140af8980, std::uint8_t*(MS*)(u64, std::uint8_t*));
        roda("af8980 varint_grava", N, seed,
             GERA {
                 (void)m;
                 const int off = r.n(8);
                 return Args{A, off, 0, 0, {}, {u64esp(r)}};
             },
             OR { return ptr(o(x.q[0], U8(PA) + x.b)); },
             NO { return ptr(d::varint_grava(x.q[0], U8(PA) + x.b)); }, ESTRITO);
    }
    {
        F(0x140bfd5f0, u64(MS*)(std::uint8_t*));
        // 64-bit return: stored in memory to compare it whole
        roda("bfd5f0 u64_be_le", N, seed,
             GERA {
                 bytes(r, m + A, 4);
                 return Args{A, r.n(8), OUT, 0, {}, {}};
             },
             OR { const u64 v = o(U8(PA) + x.b); std::memcpy(PC, &v, 8); return 0; },
             NO { const u64 v = d::u64_be_le(U8(PA) + x.b); std::memcpy(PC, &v, 8); return 0; },
             ESTRITO);
    }
    {
        F(0x140c1b830, I(MS*)(u32, std::uint16_t*, u32*));
        roda("c1b830 utf32_para_utf16", N, seed,
             GERA {
                 static const u32 lim[] = {0,      0x7f,    0xd7ff,  0xd800,   0xdbff,   0xdc00,
                                           0xdfff, 0xe000,  0xfdcf,  0xfdd0,   0xfdef,   0xfdf0,
                                           0xfffd, 0xfffe,  0xffff,  0x10000,  0x1fffe,  0x1ffff,
                                           0x20000, 0x10fffd, 0x10ffff, 0x110000, 0xffffffff};
                 u32 cp;
                 switch (r.n(5)) {
                     case 0: cp = lim[r.n(23)] + static_cast<u32>(r.n(3)) - 1; break;
                     case 1: cp = 0x10000 + static_cast<u32>(r.n(0x100000)); break;
                     case 2: cp = static_cast<u32>(r.n(0x10000)); break;
                     case 3: cp = static_cast<u32>(r.n(0x120000)); break;
                     default: cp = uesp(r);
                 }
                 u32 est = static_cast<u32>(r.g());
                 if (r.n(2)) est &= 0xccffffffu;
                 si(m + B, est);
                 return Args{A, B, 0, 0, {}, {cp}};
             },
             OR { return static_cast<u32>(o(static_cast<u32>(x.q[0]), U16(PA), U32(PB))); },
             NO { return static_cast<u32>(d::utf32_para_utf16(static_cast<u32>(x.q[0]), U16(PA), U32(PB))); },
             ESTRITO);
    }
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--so nome]\n", argv[0]);
        return 2;
    }
    long N = 400000;
    std::uint64_t seed = 1;
    for (int i = 2; i < argc; i++) {
        if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!std::strcmp(argv[i], "--so") && i + 1 < argc) g_filtro = argv[++i];
        else N = std::atol(argv[i]);
    }
    if (!ar.carrega(argv[1])) {
        std::fprintf(stderr, "falha ao mapear %s\n", argv[1]);
        return 2;
    }
    run(N, seed);
    std::printf("seed=%llu total de diferencas: %ld\n", (unsigned long long)seed, g_total_difs);
    return g_total_difs ? 1 : 0;
}

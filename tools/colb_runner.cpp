// Phase 3 COL-2: differential of the 26 collision/geometry/2D/grid functions against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: colb_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N directed (~80%) + raw (~20%) cases per function (default 400000) + N/2 extremes.
// Compile (from the root): g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno
//   -Iinclude tools/colb_runner.cpp src/portable/{col_b,col_a,mov_a,mov_b,math_anim}.cpp
//
// Each case builds a single float buffer (inputs + outputs), copies it to
// both sides and compares the WHOLE buffer and the return.
#include "d3priv/col_b.hpp"
#include "d3priv/mov_a.hpp"  // quat_rotaciona_vec3 (only in the generator)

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

namespace {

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

constexpr int kMem = 160;
constexpr int A = 0, B = 32, OUT = 64, O2 = 100, NUL = -1;

struct Args { int a, b, c, d, e; float f, g, h; };

float* P(float* m, int o) { return o < 0 ? nullptr : m + o; }

struct Stats {
    long casos = 0, difs = 0, nan_only = 0;
    long comuns = 0, acertos = 0, extremos = 0, acertos_ext = 0;
};

long g_total_difs = 0;
// integer outputs: bytes with a NaN pattern cannot become "nan_only"
bool g_inteiro = false;
const char* g_filtro = nullptr;

// gera(rng, mem) builds the case; o/nv call and return the return value; hit says whether the
// case "hit" (uses the original's output); tipo_hit 0 = no fraction.
template <class Gera, class Orig, class Nossa, class Hit>
void roda(const char* nome, long N, std::uint64_t seed, Gera gera, Orig o, Nossa nv, Hit hit,
          bool com_hit = true) {
    if (g_filtro && !std::strstr(nome, g_filtro)) return;
    std::uint64_t h = seed;
    for (const char* c = nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    Stats s;
    alignas(16) float base[kMem], mo[kMem], mn[kMem];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kMem; k++) base[k] = -7777.25f;
        const Args x = gera(rng, base);
        std::memcpy(mo, base, sizeof base);
        std::memcpy(mn, base, sizeof base);
        std::uintptr_t ro = o(mo, x), rn = nv(mn, x);
        const bool acertou = hit(mo, x, ro);
        const auto ini = reinterpret_cast<std::uintptr_t>(mo);
        if (ro >= ini && ro < ini + sizeof mo) {
            ro -= ini;
            rn -= reinterpret_cast<std::uintptr_t>(mn);
        }
        bool dif = ro != rn, nan = false;
        int onde = -1;
        for (int k = 0; k < kMem; k++) {
            if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
            if (!g_inteiro && std::isnan(mo[k]) && std::isnan(mn[k])) nan = true;
            else { dif = true; if (onde < 0) onde = k; }
        }
        s.casos++;
        if (dif) {
            if (s.difs < 5)
                std::printf("  DIF %s caso=%ld ret=%llu/%llu mem[%d]\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            s.difs++;
            g_total_difs++;
        } else if (nan) {
            s.nan_only++;
        }
        if (rng.extremo) { s.extremos++; s.acertos_ext += acertou; }
        else { s.comuns++; s.acertos += acertou; }
    }
    std::printf("%-32s casos=%ld difs=%ld nan_only=%ld", nome, s.casos, s.difs, s.nan_only);
    if (com_hit)
        std::printf(" acertos_comuns=%.1f%% acertos_extremos=%.1f%%",
                    100.0 * s.acertos / std::max(1L, s.comuns),
                    100.0 * s.acertos_ext / std::max(1L, s.extremos));
    std::printf("\n");
}

// Disjoint output in most; in ~12% overlapping the inputs.
int saida(Rng& r, int normal, int hi) { return r.n(8) == 0 ? r.n(hi + 1) : normal; }
int talvez_nulo(Rng& r, int o) { return r.n(8) == 0 ? NUL : o; }
bool bruto(Rng& r) { return r.n(5) == 0; }
void lixo(Rng& r, float* p, int n_) {
    if (r.n(2)) r.vec(p, n_, r.n(2) ? 2.0f : 1000.0f);
    else
        for (int i = 0; i < n_; i++) {
            const std::uint32_t u = static_cast<std::uint32_t>(r.g());
            std::memcpy(p + i, &u, 4);
        }
}
void fim(Rng& r, float* p, int n_) {
    if (r.extremo) r.estraga(p, n_);
}
float sinal(Rng& r) { return r.n(2) ? 1.0f : -1.0f; }
void si(float* m, std::int32_t v) { std::memcpy(m, &v, 4); }
std::int32_t li(const float* m) {
    std::int32_t v;
    std::memcpy(&v, m, 4);
    return v;
}

// ---- generators ----
void g_cilindro(Rng& r, float* c) {
    r.vec(c, 3, 50);
    c[3] = r.n(20) == 0 ? 0.0f : r.uni(0.1f, 15);
    c[4] = r.n(20) == 0 ? 0.0f : r.uni(0.1f, 8);
}

// ray[7] aimed at a point inside/near the cylinder
void g_raio_cil(Rng& r, float* raio, float* c) {
    g_cilindro(r, c);
    float u[2], alvo[3];
    r.unit(u, 2);
    const float k = c[4] * (r.n(5) == 0 ? r.perto() : r.uni(0, 1.6f));
    alvo[0] = c[0] + u[0] * k;
    alvo[1] = c[1] + u[1] * k;
    alvo[2] = c[2] + c[3] * r.uni(-0.4f, 1.4f);
    if (r.n(16) == 0) alvo[2] = c[2] + (r.n(2) ? c[3] : 0.0f);
    r.vec(raio, 3, 60);
    if (r.n(6) == 0) {  // origin inside
        raio[0] = c[0] + r.uni(-0.7f, 0.7f) * c[4];
        raio[1] = c[1] + r.uni(-0.7f, 0.7f) * c[4];
        raio[2] = c[2] + r.uni(-0.1f, 1.1f) * c[3];
    }
    if (r.n(10) == 0) { raio[0] = alvo[0]; raio[1] = alvo[1]; }  // vertical
    if (r.n(10) == 0) raio[2] = alvo[2];                          // horizontal
    float len = 0;
    for (int i = 0; i < 3; i++) { raio[3 + i] = alvo[i] - raio[i]; len += raio[3 + i] * raio[3 + i]; }
    len = std::sqrt(len);
    const float sg = r.n(8) == 0 ? -1.0f : 1.0f;
    if (len > 0 && r.n(10) != 0)
        for (int i = 0; i < 3; i++) raio[3 + i] *= sg / len;
    if (r.n(12) == 0) raio[3 + r.n(3)] = r.uni(-2e-6f, 2e-6f);
    raio[6] = len * (r.n(4) == 0 ? r.uni(0, 0.9f) : r.uni(0.9f, 2.0f));
}

void g_capsula(Rng& r, float* c) {
    r.vec(c, 6, 20);
    c[6] = r.n(20) == 0 ? 0.0f : r.uni(0.1f, 6);
    if (r.n(20) == 0) std::memcpy(c + 3, c, 12);
    else if (r.n(30) == 0)
        for (int i = 0; i < 3; i++) c[3 + i] = c[i] + r.uni(-1e-6f, 1e-6f);
}

void g_obb(Rng& r, float* o) {
    r.unit(o, 4);
    if (r.n(8) == 0) { o[0] = o[1] = o[2] = 0.0f; o[3] = 1.0f; }
    if (r.n(3) == 0) {  // yaw only
        const float a = r.uni(-3.2f, 3.2f);
        o[0] = o[1] = 0.0f;
        o[2] = std::sin(a);
        o[3] = std::cos(a);
    }
    if (r.n(20) == 0) r.vec(o, 4, 2);  // non-unit
    r.vec(o + 4, 3, 50);
    for (int i = 0; i < 3; i++) {
        o[7 + i] = r.uni(0.1f, 12);
        if (r.n(20) == 0) o[7 + i] = 0.0f;
        if (r.n(40) == 0) o[7 + i] = -o[7 + i];
    }
}

// point in local coordinates k*half taken to the world
void no_obb(Rng& r, const float* o, float* p, float alcance) {
    float loc[3], w[3];
    const bool dentro = r.n(2) == 0;
    for (int i = 0; i < 3; i++) {
        float k = dentro ? r.uni(-1, 1) : r.uni(-alcance, alcance);
        if (r.n(16) == 0) k = sinal(r);
        loc[i] = k * o[7 + i];
    }
    d3priv::quat_rotaciona_vec3(o, w, loc);
    for (int i = 0; i < 3; i++) p[i] = w[i] + o[4 + i];
}

void g_ret2d(Rng& r, float* q) {
    r.vec(q, 2, 50);
    q[2] = q[0] + r.uni(0, 30);
    q[3] = q[1] + r.uni(0, 30);
    if (r.n(12) == 0) q[2] = q[0];
    if (r.n(12) == 0) q[3] = q[1] + r.uni(-2e-6f, 2e-6f);
    if (r.n(12) == 0) { q[0] = r.uni(-1e-6f, 1e-6f); q[2] = r.uni(-2e-6f, 2e-6f); }
    if (r.n(30) == 0) std::swap(q[0], q[2]);
}

void g_tri(Rng& r, float* t) {
    r.vec(t, 9, r.n(8) == 0 ? 1e-3f : 30.0f);
    if (r.n(20) == 0) std::memcpy(t + 3 * r.n(3), t + 3 * r.n(3), 12);
    else if (r.n(20) == 0) {
        const float k = r.uni(-2, 2);
        for (int i = 0; i < 3; i++) t[6 + i] = t[i] + k * (t[3 + i] - t[i]);
    }
}

std::int32_t iesp(Rng& r) {
    switch (r.n(8)) {
        case 0: return INT32_MIN;
        case 1: return INT32_MAX;
        case 2: return -1;
        case 3: return 0;
        case 4: return 1;
        default: return static_cast<std::int32_t>(r.g());
    }
}

#define MS __attribute__((ms_abi))
template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

using U = std::uintptr_t;
U u32(int v) { return static_cast<std::uint32_t>(v); }
auto eh1 = [](float*, const Args&, U r) { return r == 1; };
auto nada = [](float*, const Args&, U) { return false; };

using I2 = int(MS*)(float*, float*);
using I3 = int(MS*)(float*, float*, float*);
using I4 = int(MS*)(float*, float*, float*, float*);
using V2 = void(MS*)(float*, float*);
using V3 = void(MS*)(float*, float*, float*);
using V4 = void(MS*)(float*, float*, float*, float*);
using F1 = float(MS*)(float*);

#define PA P(m, x.a)
#define PB P(m, x.b)
#define PC P(m, x.c)
#define PD P(m, x.d)
#define PE P(m, x.e)
#define IP(p) reinterpret_cast<std::int32_t*>(p)
#define OR [=](float* m, const Args& x) -> U
#define NO [](float* m, const Args& x) -> U

void run(long N, std::uint64_t seed) {
    namespace d = d3priv;

    {
        using Fn = int(MS*)(float, float, float, float*, float*);
        auto o = orig<Fn>(0x140eafeb0);
        roda("eafeb0 slab_eixo", N, seed,
             [](Rng& r, float* m) {
                 float e = r.uni(-60, 60), h = r.n(20) == 0 ? 0.0f : r.uni(0, 30);
                 float dd = r.uni(-1, 1);
                 if (r.n(6) == 0) dd = r.uni(-3e-6f, 3e-6f);
                 if (r.n(20) == 0) dd = 0.0f;
                 if (r.n(10) == 0) e = sinal(r) * h;
                 m[A] = r.n(2) ? -3.4028235e38f : r.uni(-20, 40);
                 m[B] = r.n(2) ? r.uni(0, 200) : r.uni(-5, 40);
                 if (bruto(r)) { lixo(r, m + A, 1); lixo(r, m + B, 1); }
                 if (r.extremo) {
                     if (r.n(2)) e = r.especial();
                     if (r.n(2)) dd = r.especial();
                     if (r.n(2)) h = r.especial();
                     fim(r, m + A, 1);
                     fim(r, m + B, 1);
                 }
                 return Args{A, r.n(16) == 0 ? A : B, 0, 0, 0, e, dd, h};
             },
             OR { return u32(o(x.f, x.g, x.h, PA, PB)); },
             NO { return u32(d::slab_eixo(x.f, x.g, x.h, PA, PB)); }, eh1);
    }
    {
        using Fn = int(MS*)(float*, float*, float*, float);
        auto o = orig<Fn>(0x140eaeec0);
        roda("eaeec0 raio_ret2d", N, seed,
             [](Rng& r, float* m) {
                 float *q = m + A, *rt = m + B;
                 g_ret2d(r, rt);
                 r.vec(q, 2, 60);
                 float alvo[2], len = 0;
                 for (int i = 0; i < 2; i++) {
                     const float c = (rt[i] + rt[2 + i]) * 0.5f, h = (rt[2 + i] - rt[i]) * 0.5f;
                     if (r.n(6) == 0) q[i] = c + r.uni(-1, 1) * h;
                     alvo[i] = c + (r.n(10) == 0 ? sinal(r) : r.uni(-1.5f, 1.5f)) * h;
                     if (r.n(12) == 0) q[i] = alvo[i];
                     q[2 + i] = alvo[i] - q[i];
                     len += q[2 + i] * q[2 + i];
                 }
                 len = std::sqrt(len);
                 const float sg = r.n(8) == 0 ? -1.0f : 1.0f;
                 if (len > 0)
                     for (int i = 0; i < 2; i++) q[2 + i] *= sg / len;
                 if (r.n(12) == 0) q[2 + r.n(2)] = r.uni(-2e-6f, 2e-6f);
                 float tmax = len * (r.n(4) == 0 ? r.uni(0, 0.9f) : r.uni(0.9f, 2.0f));
                 if (bruto(r)) lixo(r, q, 4);
                 fim(r, q, 4);
                 fim(r, rt, 4);
                 if (r.extremo && r.n(4) == 0) tmax = r.especial();
                 return Args{A, B, saida(r, OUT, 34), 0, 0, tmax, 0, 0};
             },
             OR { return u32(o(PA, PB, PC, x.f)); },
             NO { return u32(d::raio_ret2d(PA, PB, PC, x.f)); }, eh1);
    }
    auto g_rc = [](Rng& r, float* m) {
        g_raio_cil(r, m + A, m + B);
        if (bruto(r)) lixo(r, m + A, 7);
        fim(r, m + A, 7);
        fim(r, m + B, 5);
        return Args{A, B, saida(r, OUT, 36), 0, 0, 0, 0, 0};
    };
    {
        auto o = orig<I3>(0x140eaf0a0);
        roda("eaf0a0 raio_cilindro", N, seed, g_rc, OR { return u32(o(PA, PB, PC)); },
             NO { return u32(d::raio_cilindro(PA, PB, PC)); }, eh1);
    }
    {
        auto o = orig<I3>(0x140eaeba0);
        roda("eaeba0 raio_cilindro_limitado", N, seed, g_rc, OR { return u32(o(PA, PB, PC)); },
             NO { return u32(d::raio_cilindro_limitado(PA, PB, PC)); }, eh1);
    }
    {
        auto o = orig<I2>(0x140eae370);
        roda("eae370 capsula_toca_esfera", N, seed,
             [](Rng& r, float* m) {
                 float *c = m + A, *e = m + B;
                 g_capsula(r, c);
                 e[3] = r.uni(0, 5);
                 float u[3];
                 r.unit(u, 3);
                 const float s = r.uni(-0.6f, 1.6f);
                 const float k = (c[6] + e[3]) * (r.n(3) == 0 ? r.perto() : r.uni(0, 2.0f));
                 for (int i = 0; i < 3; i++) e[i] = c[i] + s * (c[3 + i] - c[i]) + u[i] * k;
                 if (bruto(r)) lixo(r, e, 4);
                 fim(r, c, 7);
                 fim(r, e, 4);
                 return Args{A, B, 0, 0, 0, 0, 0, 0};
             },
             OR { return u32(o(PA, PB)); }, NO { return u32(d::capsula_toca_esfera(PA, PB)); }, eh1);
    }
    {
        auto o = orig<I3>(0x140eae200);
        roda("eae200 capsula_toca_cilindro", N, seed,
             [](Rng& r, float* m) {
                 float *c = m + A, *q = m + B;
                 g_capsula(r, c);
                 g_cilindro(r, q);
                 const float s = r.uni(-0.3f, 1.3f);
                 float u[3];
                 r.unit(u, 3);
                 const float k = (c[6] + q[4]) * r.uni(0, 2.0f);
                 for (int i = 0; i < 3; i++) q[i] = c[i] + s * (c[3 + i] - c[i]) + u[i] * k;
                 q[2] -= q[3] * r.uni(0, 1);
                 if (bruto(r)) lixo(r, q, 5);
                 fim(r, c, 7);
                 fim(r, q, 5);
                 return Args{A, B, saida(r, OUT, 36), 0, 0, 0, 0, 0};
             },
             OR { return u32(o(PA, PB, PC)); },
             NO { return u32(d::capsula_toca_cilindro(PA, PB, PC)); }, eh1);
    }

    auto g_so_obb = [](Rng& r, float* m) {
        g_obb(r, m + A);
        if (bruto(r)) lixo(r, m + A, 10);
        fim(r, m + A, 10);
    };
    {
        auto o = orig<V4>(0x140eabe70);
        roda("eabe70 obb_eixos", N, seed,
             [=](Rng& r, float* m) {
                 g_so_obb(r, m);
                 return Args{A, saida(r, OUT, 12), saida(r, OUT + 4, 12), saida(r, OUT + 8, 12), 0, 0, 0, 0};
             },
             OR { o(PA, PB, PC, PD); return 0; }, NO { d::obb_eixos(PA, PB, PC, PD); return 0; },
             nada, false);
    }
    {
        auto o = orig<V2>(0x140eab670);
        roda("eab670 obb_cantos", N, seed,
             [=](Rng& r, float* m) {
                 g_so_obb(r, m);
                 return Args{A, r.n(4) == 0 ? r.n(14) : OUT, 0, 0, 0, 0, 0, 0};
             },
             OR { o(PA, PB); return 0; }, NO { d::obb_cantos(PA, PB); return 0; }, nada, false);
    }
    {
        auto o = orig<V3>(0x140eafc80);
        // hit = point inside (the closest is the point itself, with slack)
        roda("eafc80 ponto_mais_proximo_obb", N, seed,
             [](Rng& r, float* m) {
                 float *p = m + A, *ob = m + B;
                 g_obb(r, ob);
                 no_obb(r, ob, p, 2.5f);
                 if (bruto(r)) lixo(r, p, 3);
                 fim(r, p, 3);
                 fim(r, ob, 10);
                 const int out = r.n(8) == 0 ? (r.n(2) ? A : B + r.n(8)) : OUT;
                 return Args{A, B, out, 0, 0, 0, 0, 0};
             },
             OR { o(PA, PB, PC); return 0; },
             NO { d::ponto_mais_proximo_obb(PA, PB, PC); return 0; },
             [](float* m, const Args& x, U) {
                 float s = 0;
                 for (int i = 0; i < 3; i++) s += std::fabs(m[x.a + i] - m[x.c + i]);
                 return x.c == OUT && s < 1e-3f;
             });
    }
    {
        auto o = orig<I3>(0x140eafbe0);
        roda("eafbe0 esfera_toca_obb", N, seed,
             [](Rng& r, float* m) {
                 float *e = m + A, *ob = m + B;
                 g_obb(r, ob);
                 no_obb(r, ob, e, 2.0f);
                 float q[3];
                 d3priv::ponto_mais_proximo_obb(e, ob, q);
                 float s = 0;
                 for (int i = 0; i < 3; i++) s += (e[i] - q[i]) * (e[i] - q[i]);
                 s = std::sqrt(s);
                 e[3] = s > 1e-3f ? s * (r.n(2) ? r.perto() : r.uni(0, 2)) : r.uni(0, 2);
                 if (r.n(32) == 0) { std::memcpy(e, ob + 4, 12); e[3] = 0.0f; }
                 if (bruto(r)) lixo(r, e, 4);
                 fim(r, e, 4);
                 fim(r, ob, 10);
                 return Args{A, B, talvez_nulo(r, saida(r, OUT, 14)), 0, 0, 0, 0, 0};
             },
             OR { return u32(o(PA, PB, PC)); }, NO { return u32(d::esfera_toca_obb(PA, PB, PC)); },
             eh1);
    }
    {
        auto o = orig<I4>(0x140eae770);
        roda("eae770 raio_obb_2d", N, seed,
             [](Rng& r, float* m) {
                 float *q = m + A, *ob = m + B;
                 g_obb(r, ob);
                 if (r.n(4) != 0) {  // the math is 2D: yaw only in most
                     const float a = r.uni(-3.2f, 3.2f);
                     ob[0] = ob[1] = 0.0f;
                     ob[2] = std::sin(a * 0.5f);
                     ob[3] = std::cos(a * 0.5f);
                 }
                 float alvo[3];
                 no_obb(r, ob, alvo, 1.5f);
                 r.vec(q, 2, 60);
                 if (r.n(6) == 0) {
                     float in[3];
                     no_obb(r, ob, in, 0.9f);
                     q[0] = in[0];
                     q[1] = in[1];
                 }
                 q[2] = alvo[0] - q[0];
                 q[3] = alvo[1] - q[1];
                 const float len = std::sqrt(q[2] * q[2] + q[3] * q[3]);
                 const float sg = r.n(8) == 0 ? -1.0f : 1.0f;
                 if (len > 0) { q[2] *= sg / len; q[3] *= sg / len; }
                 if (r.n(16) == 0) q[2 + r.n(2)] = r.uni(-2e-6f, 2e-6f);
                 q[4] = len * (r.n(4) == 0 ? r.uni(0, 0.9f) : r.uni(0.9f, 2.0f));
                 if (bruto(r)) lixo(r, q, 5);
                 fim(r, q, 5);
                 fim(r, ob, 10);
                 return Args{A, B, saida(r, OUT, 14), talvez_nulo(r, saida(r, O2, 14)), 0, 0, 0, 0};
             },
             OR { return u32(o(PA, PB, PC, PD)); },
             NO { return u32(d::raio_obb_2d(PA, PB, PC, PD)); }, eh1);
    }
    {
        using Fn = void(MS*)(float*, float*, float, float);
        auto o = orig<Fn>(0x140eb4f30);
        roda("eb4f30 capsula_de_transform", N, seed,
             [](Rng& r, float* m) {
                 float* t = m + A;
                 r.unit(t, 4);
                 if (r.n(10) == 0) r.vec(t, 4, 2);
                 r.vec(t + 4, 3, 100);
                 float raio = r.uni(0, 10), h = r.uni(-10, 10);
                 if (bruto(r)) lixo(r, t, 7);
                 if (r.extremo) {
                     fim(r, t, 7);
                     if (r.n(3) == 0) raio = r.especial();
                     if (r.n(3) == 0) h = r.especial();
                 }
                 return Args{r.n(4) == 0 ? r.n(8) : OUT, A, 0, 0, 0, raio, h, 0};
             },
             OR { o(PA, PB, x.f, x.g); return 0; },
             NO { d::capsula_de_transform(PA, PB, x.f, x.g); return 0; }, nada, false);
    }
    {
        using Fn = void(MS*)(float*, float*, float*, float*, float*);
        auto o = orig<Fn>(0x140eb60b0);
        // hit = sum inside the range (did not fall into 1/3)
        roda("eb60b0 baricentricas_triangulo", N, seed,
             [](Rng& r, float* m) {
                 float *t = m + A, *p = m + B;
                 g_tri(r, t);
                 float u = r.uni(0, 1), v = r.uni(0, 1);
                 if (u + v > 1) { u = 1 - u; v = 1 - v; }
                 if (r.n(3) == 0) { u = r.uni(-0.5f, 1.5f); v = r.uni(-0.5f, 1.5f); }
                 if (r.n(12) == 0) { u = static_cast<float>(r.n(2)); v = 0; }
                 for (int i = 0; i < 3; i++)
                     p[i] = t[i] + u * (t[3 + i] - t[i]) + v * (t[6 + i] - t[i]);
                 if (r.n(4) == 0)
                     for (int i = 0; i < 3; i++) p[i] += r.uni(-3, 3);
                 if (bruto(r)) lixo(r, p, 3);
                 fim(r, t, 9);
                 fim(r, p, 3);
                 return Args{A, B, saida(r, OUT, 34), saida(r, OUT + 1, 34), saida(r, OUT + 2, 34), 0, 0, 0};
             },
             OR { o(PA, PB, PC, PD, PE); return 0; },
             NO { d::ponto_baricentricas_triangulo(PA, PB, PC, PD, PE); return 0; },
             [](float* m, const Args& x, U) {
                 std::uint32_t k;
                 std::memcpy(&k, m + x.c, 4);
                 return k != 0x3ea8f5c3u;
             });
    }
    {
        auto o = orig<F1>(0x140eb5ff0);
        roda("eb5ff0 area_triangulo", N, seed,
             [](Rng& r, float* m) {
                 g_tri(r, m + A);
                 if (bruto(r)) lixo(r, m + A, 9);
                 fim(r, m + A, 9);
                 return Args{A, OUT, 0, 0, 0, 0, 0, 0};
             },
             OR { const float v = o(PA); std::memcpy(PB, &v, 4); return 0; },
             NO { const float v = d::area_triangulo(PA); std::memcpy(PB, &v, 4); return 0; }, nada,
             false);
    }
    {
        auto o = orig<V2>(0x140eabf50);
        roda("eabf50 aabb_para_esfera", N, seed,
             [](Rng& r, float* m) {
                 r.vec(m + A, 3, 100);
                 for (int i = 0; i < 3; i++) m[A + 3 + i] = r.n(16) == 0 ? 0.0f : r.uni(-2, 30);
                 if (bruto(r)) lixo(r, m + A, 6);
                 fim(r, m + A, 6);
                 return Args{A, r.n(4) == 0 ? r.n(8) : OUT, 0, 0, 0, 0, 0, 0};
             },
             OR { o(PA, PB); return 0; }, NO { d::aabb_para_esfera(PA, PB); return 0; }, nada, false);
    }
    {
        using Fn = void(MS*)(float*, float*, float);
        auto o = orig<Fn>(0x140eabba0);
        // hit = the rectangle was moved
        roda("eabba0 ret2d_empurra", N, seed,
             [](Rng& r, float* m) {
                 float *q = m + A, *l = m + B;
                 g_ret2d(r, l);
                 float mg = r.n(4) == 0 ? 0.0f : r.uni(-2, 3);
                 for (int i = 0; i < 2; i++) {
                     const float larg = l[2 + i] - l[i];
                     const float w = larg * (r.n(4) == 0 ? r.uni(1, 2) : r.uni(0, 0.8f));
                     q[i] = r.n(2) ? l[i] + mg + r.uni(0, 1) * std::max(0.0f, larg - w - 2 * mg)
                                   : l[i] + r.uni(-1.5f, 1.5f) * larg;
                     if (r.n(12) == 0) q[i] = l[i] + mg;
                     q[2 + i] = q[i] + w;
                 }
                 if (bruto(r)) lixo(r, q, 4);
                 fim(r, q, 4);
                 fim(r, l, 4);
                 if (r.extremo && r.n(4) == 0) mg = r.especial();
                 return Args{A, r.n(8) == 0 ? r.n(5) : B, 0, 0, 0, mg, 0, 0};
             },
             OR { float a[4]; std::memcpy(a, PA, 16); o(PA, PB, x.f); return std::memcmp(a, PA, 16) != 0; },
             NO { float a[4]; std::memcpy(a, PA, 16); d::ret2d_empurra_para_dentro(PA, PB, x.f); return std::memcmp(a, PA, 16) != 0; },
             [](float*, const Args&, U r) { return r != 0; });
    }

    auto g_frac = [](Rng& r, float* m) {
        float *f = m + A, *b = m + B;
        for (int i = 0; i < 4; i++) f[i] = r.n(8) == 0 ? static_cast<float>(r.n(2)) : r.uni(-0.5f, 1.5f);
        g_ret2d(r, b);
        if (bruto(r)) lixo(r, r.n(2) ? f : b, 4);
        fim(r, f, 4);
        fim(r, b, 4);
        return Args{A, B, r.n(5) == 0 ? r.n(36) : OUT, 0, 0, 0, 0, 0};
    };
    {
        auto o = orig<V3>(0x140eabc50);
        roda("eabc50 ret2d_de_fracao", N, seed, g_frac, OR { o(PA, PB, PC); return 0; },
             NO { d::ret2d_de_fracao(PA, PB, PC); return 0; }, nada, false);
    }
    g_inteiro = true;
    {
        auto o = orig<V3>(0x140eabce0);
        roda("eabce0 ret2d_de_fracao_int", N, seed, g_frac, OR { o(PA, PB, PC); return 0; },
             NO { d::ret2d_de_fracao_int(PA, PB, IP(PC)); return 0; }, nada, false);
    }
    {
        auto o = orig<V3>(0x140eabdc0);
        roda("eabdc0 reti_de_fracao", N, seed,
             [](Rng& r, float* m) {
                 float *f = m + A, *b = m + B;
                 for (int i = 0; i < 4; i++) f[i] = r.n(8) == 0 ? static_cast<float>(r.n(2)) : r.uni(-0.5f, 1.5f);
                 const std::int32_t x0 = r.n(4000) - 2000, y0 = r.n(4000) - 2000;
                 si(b, x0);
                 si(b + 1, y0);
                 si(b + 2, x0 + (r.n(12) == 0 ? -r.n(50) : r.n(3000)));  // negative width
                 si(b + 3, y0 + (r.n(12) == 0 ? -r.n(50) : r.n(3000)));
                 if (bruto(r))
                     for (int i = 0; i < 4; i++) si(b + i, static_cast<std::int32_t>(r.g()));
                 if (r.extremo) {
                     for (int k = 1 + r.n(4); k > 0; k--) si(b + r.n(4), iesp(r));
                     fim(r, f, 4);
                 }
                 return Args{A, B, r.n(5) == 0 ? r.n(36) : OUT, 0, 0, 0, 0, 0};
             },
             OR { o(PA, PB, PC); return 0; },
             NO { d::reti_de_fracao(PA, IP(PB), IP(PC)); return 0; }, nada, false);
    }
    g_inteiro = false;  // float outputs from here on
    {
        auto o = orig<V3>(0x140eac110);
        roda("eac110 reti_para_fracao", N, seed,
             [](Rng& r, float* m) {
                 float *q = m + A, *b = m + B;
                 g_ret2d(r, b);
                 for (int i = 0; i < 4; i++) si(q + i, r.n(200) - 100);
                 if (bruto(r)) {
                     for (int i = 0; i < 4; i++) si(q + i, static_cast<std::int32_t>(r.g()));
                     if (r.n(2)) lixo(r, b, 4);
                 }
                 if (r.extremo) {
                     for (int k = r.n(3); k > 0; k--) si(q + r.n(4), iesp(r));
                     fim(r, b, 4);
                 }
                 return Args{A, B, r.n(5) == 0 ? r.n(36) : OUT, 0, 0, 0, 0, 0};
             },
             OR { o(PA, PB, PC); return 0; },
             NO { d::reti_para_fracao(IP(PA), PB, PC); return 0; }, nada, false);
    }
    {
        auto o = orig<V3>(0x140eac200);
        roda("eac200 ret2d_para_fracao", N, seed,
             [](Rng& r, float* m) {
                 g_ret2d(r, m + A);
                 g_ret2d(r, m + B);
                 if (bruto(r)) lixo(r, r.n(2) ? m + A : m + B, 4);
                 fim(r, m + A, 4);
                 fim(r, m + B, 4);
                 return Args{A, B, r.n(5) == 0 ? r.n(36) : OUT, 0, 0, 0, 0, 0};
             },
             OR { o(PA, PB, PC); return 0; },
             NO { d::ret2d_para_fracao(PA, PB, PC); return 0; }, nada, false);
    }
    auto g_r = [](Rng& r, float* m) {
        g_ret2d(r, m + A);
        if (bruto(r)) lixo(r, m + A, 4);
        fim(r, m + A, 4);
        return Args{A, OUT, 0, 0, 0, 0, 0, 0};
    };
    {
        auto o = orig<F1>(0x140eac2e0);
        roda("eac2e0 ret2d_largura", N, seed, g_r,
             OR { const float v = o(PA); std::memcpy(PB, &v, 4); return 0; },
             NO { const float v = d::ret2d_largura(PA); std::memcpy(PB, &v, 4); return 0; }, nada, false);
    }
    {
        auto o = orig<F1>(0x140eabfa0);
        roda("eabfa0 ret2d_altura", N, seed, g_r,
             OR { const float v = o(PA); std::memcpy(PB, &v, 4); return 0; },
             NO { const float v = d::ret2d_altura(PA); std::memcpy(PB, &v, 4); return 0; }, nada, false);
    }

    g_inteiro = true;
    {
        auto o = orig<I2>(0x140837a60);
        roda("837a60 grade_indice_celula", N, seed,
             [](Rng& r, float* m) {
                 float *g = m + A, *xy = m + B;
                 std::int32_t w = 1 + r.n(2000), h = 1 + r.n(2000);
                 if (r.n(20) == 0) w = r.n(3) - 1;
                 si(g, w);
                 si(g + 1, h);
                 xy[0] = r.uni(-0.2f, 1.4f) * w * 2.5f;
                 xy[1] = r.uni(-0.2f, 1.4f) * h * 2.5f;
                 if (r.n(12) == 0) xy[r.n(2)] = r.n(2) ? 0.0f : -0.0f;
                 if (r.n(12) == 0) xy[0] = static_cast<float>(w) * 2.5f;  // on the edge
                 if (bruto(r)) lixo(r, xy, 2);
                 if (r.extremo) {
                     fim(r, xy, 2);
                     if (r.n(3) == 0) si(g + r.n(2), iesp(r));
                 }
                 return Args{A, B, 0, 0, 0, 0, 0, 0};
             },
             OR { return u32(o(PA, PB)); },
             NO { return u32(d::grade_indice_celula(IP(PA), PB)); },
             [](float*, const Args&, U r) { return r != 0xffffffffu; });
    }
    {
        auto o = orig<V4>(0x1408cd940);
        // hit = valid x block (>= 0 in the idiv branch)
        roda("8cd940 grade_celula_bloco", N, seed,
             [](Rng& r, float* m) {
                 float *g = m + A, *xy = m + B;
                 si(g, 1 + r.n(64));
                 si(g + 1, 1 + r.n(64));
                 if (r.n(20) == 0) si(g + r.n(2), -(1 + r.n(64)));
                 si(g + 2, r.n(100) - 5);
                 si(g + 3, r.n(100) - 5);
                 si(g + 4, r.n(40) - 10);
                 si(g + 5, r.n(40) - 10);
                 xy[0] = r.uni(-300, 3000);
                 xy[1] = r.uni(-300, 3000);
                 if (r.n(12) == 0) xy[r.n(2)] = r.n(2) ? 0.0f : -0.0f;
                 if (bruto(r)) lixo(r, xy, 2);
                 if (r.extremo) {
                     fim(r, xy, 2);
                     for (int k = r.n(4); k > 0; k--) si(g + r.n(6), iesp(r));
                 }
                 // IDIV: divisor 0 kills the process (dividend is >= 0, no INT_MIN/-1)
                 for (int i = 0; i < 2; i++)
                     if (li(g + i) == 0) si(g + i, 7);
                 // ox never over g[1]: the write could zero the y divisor
                 int ox = r.n(5) == 0 ? r.n(36) : OUT;
                 if (ox == A + 1) ox = OUT;
                 const int oy = r.n(5) == 0 ? r.n(36) : OUT + 1;
                 return Args{A, B, ox, oy, 0, 0, 0, 0};
             },
             OR { o(PA, PB, PC, PD); return 0; },
             NO { d::grade_celula_bloco(IP(PA), PB, IP(PC), IP(PD)); return 0; },
             [](float* m, const Args& x, U) { return li(m + x.c) >= 0; });
    }
    g_inteiro = false;
    {
        // s at mem[0..40); head at mem[48]; 24 B nodes at mem[56..86); objects
        // from mem[90] on (float at obj+0x50). Pointers are stored as offsets
        // in the buffer and are relocated on each side before the call.
        using Fn = void(MS*)(char*, float);
        auto o = orig<Fn>(0x140eab0f0);
        static auto slots = [](float* m, int nos) {
            std::vector<int> s = {0x98 / 4, 48};
            for (int k = 0; k < nos; k++) {
                s.push_back(56 + 6 * k);
                s.push_back(56 + 6 * k + 4);
            }
            (void)m;
            return s;
        };
        static auto reloca = [](float* m, int nos, bool ida) {
            const auto base = reinterpret_cast<std::uint64_t>(m);
            for (int s : slots(m, nos)) {
                std::uint64_t v;
                std::memcpy(&v, m + s, 8);
                if (v == ~0ull && ida) v = 0;
                else if (v == 0 && !ida) v = ~0ull;
                else v = ida ? v + base : v - base;
                std::memcpy(m + s, &v, 8);
            }
        };
        roda("eab0f0 acumula_layout", N, seed,
             [](Rng& r, float* m) {
                 r.vec(m, 38, r.n(2) ? 10.0f : 1000.0f);
                 if (bruto(r)) lixo(r, m, 38);
                 const int nos = r.n(6);
                 auto pt = [&](int slot, std::int64_t alvo) {
                     const std::uint64_t v = alvo < 0 ? ~0ull : static_cast<std::uint64_t>(alvo) * 4;
                     std::memcpy(m + slot, &v, 8);
                 };
                 pt(0x98 / 4, 48);
                 pt(48, nos ? 56 : -1);
                 for (int k = 0; k < nos; k++) {
                     const int obj = r.n(10) == 0 ? 0 : 90 + r.n(40);  // 0: object = s itself
                     pt(56 + 6 * k, obj);
                     pt(56 + 6 * k + 4, k + 1 < nos ? 56 + 6 * (k + 1) : -1);
                 }
                 r.vec(m + 90, 70, 100);
                 float esc = r.uni(-2, 3);
                 if (r.extremo) {
                     fim(r, m, 38);
                     fim(r, m + 90, 70);
                     if (r.n(3) == 0) esc = r.especial();
                 }
                 return Args{0, nos, 0, 0, 0, esc, 0, 0};
             },
             OR {
                 reloca(m, x.b, true);
                 o(reinterpret_cast<char*>(m), x.f);
                 reloca(m, x.b, false);
                 return 0;
             },
             NO {
                 reloca(m, x.b, true);
                 d::acumula_layout(m, x.f);
                 reloca(m, x.b, false);
                 return 0;
             },
             nada, false);
    }
}

}  // namespace

int main(int argc, char** argv) {
    long N = 400000;
    std::uint64_t seed = 1;
    const char* exe = nullptr;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (std::strcmp(argv[i], "--so") == 0 && i + 1 < argc) g_filtro = argv[++i];
        else if (!exe) exe = argv[i];
        else N = std::atol(argv[i]);
    }
    if (!exe) { std::fprintf(stderr, "uso: colb_runner <exe> [N] [--seed S]\n"); return 2; }
    if (!ar.carrega(exe)) { std::fprintf(stderr, "falha ao mapear %s\n", exe); return 2; }
    std::printf("seed=%llu N=%ld (+%ld extremos)\n", (unsigned long long)seed, N, N / 2);
    run(N, seed);
    std::printf("TOTAL difs=%ld\n", g_total_difs);
    return g_total_difs ? 1 : 0;
}

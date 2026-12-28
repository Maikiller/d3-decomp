// Phase 3 COL-1: differential of the 21 collision/geometry functions against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: cola_runner <exe> [N] [--seed S]
//   N directed (~80%) + raw (~20%) cases per function (default 400000) + N/2 extremes.
// Compile (from the root): g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno
//   -Iinclude tools/cola_runner.cpp src/portable/{col_a,mov_b,math_anim}.cpp
//
// Each case builds a single float buffer (inputs + outputs), copies it to
// both sides and compares the WHOLE buffer and the return (pointer: offset).
#include "d3priv/col_a.hpp"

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

struct Args { int a, b, c, d, e; float f; };

float* P(float* m, int o) { return o < 0 ? nullptr : m + o; }

struct Stats {
    long casos = 0, difs = 0, nan_only = 0;
    long comuns = 0, acertos = 0, extremos = 0, acertos_ext = 0;
};

long g_total_difs = 0;

// gera(rng, mem) builds the case; o/nv call and return the return value; hit says whether the
// case "hit" (uses the original's output); tipo_hit 0 = no fraction.
template <class Gera, class Orig, class Nossa, class Hit>
void roda(const char* nome, long N, std::uint64_t seed, Gera gera, Orig o, Nossa nv, Hit hit,
          bool com_hit = true) {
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
            if (std::isnan(mo[k]) && std::isnan(mn[k])) nan = true;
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

void caixa(Rng& r, float* b, float m = 100.0f) {
    r.vec(b, 3, m);
    for (int i = 0; i < 3; i++) {
        b[3 + i] = r.uni(0, 20);
        if (r.n(20) == 0) b[3 + i] = 0.0f;
        if (r.n(40) == 0) b[3 + i] = -b[3 + i];
    }
}

// k per axis: half of the cases fully inside; includes exact +-1
void ponto_na_caixa(Rng& r, const float* b, float* p) {
    const bool dentro = r.n(2) == 0;
    for (int i = 0; i < 3; i++) {
        float k = dentro ? r.uni(-1, 1) : r.uni(-2, 2);
        if (r.n(12) == 0) k = r.n(2) ? 1.0f : -1.0f;
        p[i] = b[i] + k * b[3 + i];
    }
}

// Frustum = rotated box (outward normals). c, axes and extents returned.
struct Fr { float c[3], ax[3][3], e[3]; };
Fr frustum(Rng& r, float* fr) {
    Fr f;
    float q[4];
    r.unit(q, 4);
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float M[3][3] = {{1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y)},
                           {2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x)},
                           {2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y)}};
    std::memcpy(f.ax, M, sizeof M);
    if (r.n(6) == 0) {  // axis-aligned: normals with 0 and -0
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) f.ax[i][j] = i == j ? 1.0f : 0.0f;
    }
    r.vec(f.c, 3, 100);
    for (int i = 0; i < 3; i++) f.e[i] = r.uni(1, 50);
    int ordem[6] = {0, 1, 2, 3, 4, 5};
    std::shuffle(ordem, ordem + 6, r.g);
    for (int k = 0; k < 6; k++) {
        float* pl = fr + 4 * ordem[k];
        const int ax = k / 2;
        const float sg = (k & 1) ? 1.0f : -1.0f;
        float dot = 0;
        for (int i = 0; i < 3; i++) { pl[i] = sg * f.ax[ax][i]; dot += pl[i] * f.c[i]; }
        pl[3] = -dot - f.e[ax];
    }
    return f;
}
void ponto_no_frustum(Rng& r, const Fr& f, float* p) {
    const bool dentro = r.n(2) == 0;
    for (int i = 0; i < 3; i++) p[i] = f.c[i];
    for (int a = 0; a < 3; a++) {
        float k = dentro ? r.uni(-1, 1) : r.uni(-2, 2);
        if (r.n(20) == 0) k = r.n(2) ? 1.0f : -1.0f;
        for (int i = 0; i < 3; i++) p[i] += k * f.e[a] * f.ax[a][i];
    }
}

// Triangle + ray[7] aimed at a barycentric point (edges and eps included).
void raio_tri(Rng& r, float* raio, float* tri) {
    const float esc = r.n(2) ? 10.0f : 50.0f;
    r.vec(tri, 9, esc);
    r.vec(raio, 3, esc);
    r.vec(raio + 3, 3, esc);
    raio[6] = r.uni(0, 3);
    if (r.n(32) == 0) std::memcpy(tri + 6, tri + 3 * r.n(2), 12);  // degenerate
    if (bruto(r)) return;
    float u = r.uni(0, 1), v = r.uni(0, 1);
    if (u + v > 1) { u = 1 - u; v = 1 - v; }
    switch (r.n(12)) {
        case 0: u = r.uni(-3e-4f, 3e-4f); break;
        case 1: v = r.uni(-3e-4f, 3e-4f); break;
        case 2: v = 1 - u + r.uni(-3e-4f, 3e-4f); break;
        case 3: u = static_cast<float>(r.n(2)); v = 0; break;
        case 4: u = r.uni(-0.5f, 1.5f); v = r.uni(-0.5f, 1.5f); break;  // outside
        default: break;
    }
    float k = r.uni(0.1f, 3.0f);
    if (r.n(10) == 0) k = -k;  // triangle behind
    for (int i = 0; i < 3; i++) {
        const float p = tri[i] + u * (tri[3 + i] - tri[i]) + v * (tri[6 + i] - tri[i]);
        if (r.n(64) == 0) raio[i] = p;
        raio[3 + i] = (p - raio[i]) * k;
    }
    // orients towards the front face (det > 0) in most
    const float e1[3] = {tri[3] - tri[0], tri[4] - tri[1], tri[5] - tri[2]};
    const float e2[3] = {tri[6] - tri[0], tri[7] - tri[1], tri[8] - tri[2]};
    const float* d = raio + 3;
    const float det = (e2[2] * d[1] - e2[1] * d[2]) * e1[0] + (e2[0] * d[2] - e2[2] * d[0]) * e1[1] +
                      (e2[1] * d[0] - e2[0] * d[1]) * e1[2];
    if (det < 0 && r.n(5) != 0)
        for (int i = 0; i < 3; i++) std::swap(tri[3 + i], tri[6 + i]);
    const float t = 1.0f / k;
    switch (r.n(5)) {
        case 0: raio[6] = t + r.uni(-3e-4f, 3e-4f); break;
        case 1: raio[6] = t * r.uni(0.2f, 0.99f); break;
        default: raio[6] = std::fabs(t) * r.uni(1.01f, 4.0f); break;
    }
}

// ray (dim 2 or 3) aimed close to a sphere/circle; returns estimated t.
float raio_bola(Rng& r, float* raio, float* bola, int dim) {
    r.vec(bola, dim, 50);
    bola[dim] = r.uni(0, 10);
    const bool dentro = r.n(4) == 0;
    float alvo[3], u[3];
    r.unit(u, dim);
    const float o = bola[dim] * (dentro ? r.uni(0, 1.0f) : r.uni(1.0f, 8.0f));
    for (int i = 0; i < dim; i++) raio[i] = bola[i] + u[i] * o;
    r.unit(u, dim);
    const float k = bola[dim] * (r.n(6) == 0 ? r.perto() : r.uni(0, 1.2f));
    float len = 0;
    for (int i = 0; i < dim; i++) {
        alvo[i] = bola[i] + u[i] * k;
        raio[dim + i] = alvo[i] - raio[i];
        len += raio[dim + i] * raio[dim + i];
    }
    len = std::sqrt(len);
    const float sg = r.n(8) == 0 ? -1.0f : 1.0f;
    for (int i = 0; i < dim; i++) raio[dim + i] *= sg / len;
    if (r.n(10) == 0) raio[dim + r.n(dim)] = r.n(2) ? 0.0f : r.uni(-1e-7f, 1e-7f);
    if (r.n(64) == 0)
        for (int i = 0; i < dim; i++) raio[dim + i] = 0.0f;
    return len;
}

// ray[7] against box: origin inside in 1/4, dir components null/minimal
void raio_caixa(Rng& r, float* raio, float* b) {
    caixa(r, b, 50);
    const bool dentro = r.n(4) == 0;
    float alvo[3];
    for (int i = 0; i < 3; i++) {
        raio[i] = dentro ? b[i] + r.uni(-1, 1) * b[3 + i] : r.uni(-100, 100);
        alvo[i] = b[i] + (r.n(10) == 0 ? (r.n(2) ? 1.0f : -1.0f) : r.uni(-1.3f, 1.3f)) * b[3 + i];
        if (r.n(12) == 0) raio[i] = alvo[i];  // null dir on the axis
    }
    float len = 0;
    for (int i = 0; i < 3; i++) { raio[3 + i] = alvo[i] - raio[i]; len += raio[3 + i] * raio[3 + i]; }
    len = std::sqrt(len);
    const float sg = r.n(8) == 0 ? -1.0f : 1.0f;
    for (int i = 0; i < 3; i++) raio[3 + i] *= sg / len;
    if (r.n(12) == 0) raio[3 + r.n(3)] = r.uni(-2e-6f, 2e-6f);
    raio[6] = len * (r.n(4) == 0 ? r.uni(0, 0.7f) : r.uni(0.8f, 2.0f));
    if (r.n(40) == 0) raio[6] = -raio[6];
}

#define MS __attribute__((ms_abi))
using I2 = int(MS*)(float*, float*);
using I3 = int(MS*)(float*, float*, float*);
using I4 = int(MS*)(float*, float*, float*, float*);
using IF = int(MS*)(float*, float*, float*, float);
using V2 = void(MS*)(float*, float*);
using V3 = void(MS*)(float*, float*, float*);
using V4 = void(MS*)(float*, float*, float*, float*);
using R3 = float*(MS*)(float*, float*, float*);

template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

using U = std::uintptr_t;
U u32(int v) { return static_cast<std::uint32_t>(v); }
auto eh1 = [](float*, const Args&, U r) { return r == 1; };

// repeated signatures
template <class Gera, class F>
void roda2(const char* nome, long N, std::uint64_t seed, std::uint64_t va, F nossa, Gera g) {
    auto o = orig<I2>(va);
    roda(nome, N, seed, g,
         [=](float* m, const Args& x) { return u32(o(P(m, x.a), P(m, x.b))); },
         [=](float* m, const Args& x) { return u32(nossa(P(m, x.a), P(m, x.b))); }, eh1);
}
template <class Gera, class F>
void roda3(const char* nome, long N, std::uint64_t seed, std::uint64_t va, F nossa, Gera g) {
    auto o = orig<I3>(va);
    roda(nome, N, seed, g,
         [=](float* m, const Args& x) { return u32(o(P(m, x.a), P(m, x.b), P(m, x.c))); },
         [=](float* m, const Args& x) { return u32(nossa(P(m, x.a), P(m, x.b), P(m, x.c))); }, eh1);
}
template <class Gera, class F>
void roda4(const char* nome, long N, std::uint64_t seed, std::uint64_t va, F nossa, Gera g) {
    auto o = orig<I4>(va);
    roda(nome, N, seed, g,
         [=](float* m, const Args& x) { return u32(o(P(m, x.a), P(m, x.b), P(m, x.c), P(m, x.d))); },
         [=](float* m, const Args& x) {
             return u32(nossa(P(m, x.a), P(m, x.b), P(m, x.c), P(m, x.d)));
         },
         eh1);
}

void run(long N, std::uint64_t seed) {
    namespace d = d3priv;

    roda2("eae470 ponto_em_aabb", N, seed, 0x140eae470, d::ponto_em_aabb, [](Rng& r, float* m) {
        caixa(r, m + A);
        if (bruto(r)) lixo(r, m + B, 3);
        else ponto_na_caixa(r, m + A, m + B);
        fim(r, m + A, 6);
        fim(r, m + B, 3);
        return Args{A, B, 0, 0, 0, 0};
    });

    roda2("eae020 esfera_toca_aabb", N, seed, 0x140eae020, d::esfera_toca_aabb,
          [](Rng& r, float* m) {
              caixa(r, m + A);
              float* e = m + B;
              if (bruto(r)) lixo(r, e, 4);
              else {
                  ponto_na_caixa(r, m + A, e);
                  float acc = 0;
                  for (int i = 0; i < 3; i++) {
                      const float ov = std::fabs(e[i] - m[i]) - std::fabs(m[3 + i]);
                      if (ov > 0) acc += ov * ov;
                  }
                  e[3] = acc > 0 ? std::sqrt(acc) * r.perto() : r.uni(0, 5);
              }
              fim(r, m + A, 6);
              fim(r, e, 4);
              return Args{A, B, 0, 0, 0, 0};
          });

    roda2("eacc90 esfera_contem_esfera", N, seed, 0x140eacc90, d::esfera_contem_esfera,
          [](Rng& r, float* m) {
              float *a = m + A, *b = m + B;
              r.vec(a, 3, 100);
              a[3] = r.uni(0, 20);
              if (bruto(r)) lixo(r, b, 4);
              else {
                  b[3] = r.n(10) == 0 ? a[3] - r.uni(-2e-6f, 2e-6f) : r.uni(0, a[3] * 1.2f);
                  float u[3];
                  r.unit(u, 3);
                  const float k = (a[3] - b[3]) * (r.n(2) ? r.perto() : r.uni(0, 1));
                  for (int i = 0; i < 3; i++) b[i] = a[i] + u[i] * k;
              }
              fim(r, a, 4);
              fim(r, b, 4);
              return Args{A, B, 0, 0, 0, 0};
          });

    roda2("ead850 ponto_em_frustum", N, seed, 0x140ead850, d::ponto_em_frustum,
          [](Rng& r, float* m) {
              const Fr f = frustum(r, m + A);
              ponto_no_frustum(r, f, m + B);
              if (bruto(r)) lixo(r, r.n(2) ? m + B : m + A + 4 * r.n(6), 3);
              fim(r, m + A, 24);
              fim(r, m + B, 3);
              return Args{A, B, 0, 0, 0, 0};
          });

    roda2("eae620 esfera_em_frustum", N, seed, 0x140eae620, d::esfera_em_frustum,
          [](Rng& r, float* m) {
              const Fr f = frustum(r, m + A);
              ponto_no_frustum(r, f, m + B);
              m[B + 3] = r.n(8) == 0 ? 0.0f : r.uni(0, 20);
              if (bruto(r)) lixo(r, r.n(2) ? m + B : m + A + 4 * r.n(6), 4);
              fim(r, m + A, 24);
              fim(r, m + B, 4);
              return Args{A, B, 0, 0, 0, 0};
          });

    roda2("eae4f0 aabb_em_frustum", N, seed, 0x140eae4f0, d::aabb_em_frustum,
          [](Rng& r, float* m) {
              const Fr f = frustum(r, m + A);
              ponto_no_frustum(r, f, m + B);
              for (int i = 0; i < 3; i++) m[B + 3 + i] = r.n(16) == 0 ? 0.0f : r.uni(0, 15);
              if (bruto(r)) lixo(r, r.n(2) ? m + B : m + A + 4 * r.n(6), 4);
              fim(r, m + A, 24);
              fim(r, m + B, 6);
              return Args{A, B, 0, 0, 0, 0};
          });

    auto g_caixa_saida = [](Rng& r, float* m) {
        if (bruto(r)) lixo(r, m + A, 6);
        else caixa(r, m + A);
        fim(r, m + A, 6);
        return Args{A, saida(r, OUT, 8), saida(r, O2, 8), 0, 0, 0};
    };
    auto nada = [](float*, const Args&, U) { return false; };
    {
        auto o = orig<V3>(0x140eab4f0);
        roda("eab4f0 aabb_para_min_max", N, seed, g_caixa_saida,
             [=](float* m, const Args& x) { o(m + x.a, m + x.b, m + x.c); return U{0}; },
             [](float* m, const Args& x) {
                 d::aabb_para_min_max(m + x.a, m + x.b, m + x.c);
                 return U{0};
             },
             nada, false);
    }
    {
        auto o = orig<V2>(0x140eab5a0);
        roda("eab5a0 aabb_cantos", N, seed,
             [](Rng& r, float* m) {
                 if (bruto(r)) lixo(r, m + A, 6);
                 else caixa(r, m + A);
                 fim(r, m + A, 6);
                 return Args{A, r.n(4) == 0 ? r.n(12) : OUT, 0, 0, 0, 0};
             },
             [=](float* m, const Args& x) { o(m + x.a, m + x.b); return U{0}; },
             [](float* m, const Args& x) { d::aabb_cantos(m + x.a, m + x.b); return U{0}; }, nada,
             false);
    }

    roda3("eabfb0 ret2d_intersecta", N, seed, 0x140eabfb0, d::ret2d_intersecta,
          [](Rng& r, float* m) {
              float *a = m + A, *b = m + B;
              for (float* q : {a, b}) {
                  r.vec(q, 2, 20);
                  q[2] = q[0] + r.uni(0, 15);
                  q[3] = q[1] + r.uni(0, 15);
              }
              if (bruto(r)) lixo(r, b, 4);
              else if (r.n(2))
                  for (int i = 0; i < 2; i++) {  // overlapping (or touching)
                      b[i] = r.n(8) == 0 ? a[2 + i] : r.uni(a[i], a[2 + i]);
                      b[2 + i] = b[i] + r.uni(0, 15);
                  }
              fim(r, a, 4);
              fim(r, b, 4);
              return Args{A, B, talvez_nulo(r, saida(r, OUT, 34)), 0, 0, 0};
          });

    {
        auto o = orig<V4>(0x140eada30);
        roda("eada30 plano_de_3_pontos", N, seed,
             [](Rng& r, float* m) {
                 float* t = m + B;
                 r.vec(t, 9, r.n(2) ? 50.0f : 1e-3f);
                 if (bruto(r)) lixo(r, t, 9);
                 else if (r.n(20) == 0) std::memcpy(t + 3 * r.n(3), t + 3 * r.n(3), 12);
                 else if (r.n(20) == 0) {
                     const float k = r.uni(-2, 2);
                     for (int i = 0; i < 3; i++) t[6 + i] = t[i] + k * (t[3 + i] - t[i]);
                 }
                 fim(r, t, 9);
                 return Args{saida(r, OUT, 0) == OUT ? OUT : B + r.n(8), B, B + 3, B + 6, 0, 0};
             },
             [=](float* m, const Args& x) {
                 o(m + x.a, m + x.b, m + x.c, m + x.d);
                 return U{0};
             },
             [](float* m, const Args& x) {
                 d::plano_de_3_pontos(m + x.a, m + x.b, m + x.c, m + x.d);
                 return U{0};
             },
             nada, false);
    }

    roda4("eaf300 raio_plano", N, seed, 0x140eaf300, d::raio_plano, [](Rng& r, float* m) {
        float *q = m + A, *pl = m + B;
        r.unit(pl, 3);
        pl[3] = r.uni(-50, 50);
        r.vec(q, 3, 100);
        float alvo[3];
        r.vec(alvo, 3, 100);
        const float k = pl[0] * alvo[0] + pl[1] * alvo[1] + pl[2] * alvo[2] + pl[3];
        for (int i = 0; i < 3; i++) q[3 + i] = alvo[i] - k * pl[i] - q[i];
        if (r.n(2) == 0)
            for (int i = 0; i < 3; i++) q[3 + i] = -q[3 + i];  // points away
        if (r.n(10) == 0) q[3 + r.n(3)] = r.n(2) ? 0.0f : r.uni(-1e-7f, 1e-7f);
        if (r.n(32) == 0) q[3] = q[4] = q[5] = 0.0f;
        if (bruto(r)) lixo(r, q, 6);
        fim(r, q, 6);
        fim(r, pl, 4);
        return Args{A, B, saida(r, OUT, 34), saida(r, O2, 34), 0, 0};
    });

    roda3("eaf3a0 raio_esfera", N, seed, 0x140eaf3a0, d::raio_esfera, [](Rng& r, float* m) {
        raio_bola(r, m + A, m + B, 3);
        if (bruto(r)) lixo(r, m + A, 6);
        fim(r, m + A, 6);
        fim(r, m + B, 4);
        return Args{A, B, saida(r, OUT, 34), 0, 0, 0};
    });

    roda4("eaebe0 raio_esfera_limitado", N, seed, 0x140eaebe0, d::raio_esfera_limitado,
          [](Rng& r, float* m) {
              const float t = raio_bola(r, m + A, m + B, 3);
              m[A + 6] = t * (r.n(3) == 0 ? r.uni(0, 1) : r.uni(0.8f, 2.0f));
              if (bruto(r)) lixo(r, m + A, 7);
              fim(r, m + A, 7);
              fim(r, m + B, 4);
              return Args{A, B, saida(r, OUT, 34), talvez_nulo(r, saida(r, O2, 34)), 0, 0};
          });

    roda3("eaf980 raio_tri_uma_face", N, seed, 0x140eaf980, d::raio_triangulo_uma_face,
          [](Rng& r, float* m) {
              raio_tri(r, m + A, m + B);
              fim(r, m + A, 6);
              fim(r, m + B, 9);
              return Args{A, B, saida(r, OUT, 38), 0, 0, 0};
          });

    roda4("eaed80 raio_tri_uma_face_ponto", N, seed, 0x140eaed80, d::raio_triangulo_uma_face_ponto,
          [](Rng& r, float* m) {
              raio_tri(r, m + A, m + B);
              fim(r, m + A, 7);
              fim(r, m + B, 9);
              return Args{A, B, saida(r, OUT, 38), talvez_nulo(r, saida(r, O2, 38)), 0, 0};
          });

    roda4("eaf460 segmento_tri_uv", N, seed, 0x140eaf460, d::segmento_triangulo_uv,
          [](Rng& r, float* m) {
              raio_tri(r, m + A, m + B);
              fim(r, m + A, 6);
              fim(r, m + B, 9);
              return Args{A, B, saida(r, OUT, 38), saida(r, r.n(16) == 0 ? OUT : O2, 38), 0, 0};
          });

    {
        auto o = orig<IF>(0x140eaefc0);
        roda("eaefc0 raio_aabb", N, seed,
             [](Rng& r, float* m) {
                 raio_caixa(r, m + A, m + B);
                 if (bruto(r)) lixo(r, m + A, 6);
                 fim(r, m + A, 6);
                 fim(r, m + B, 6);
                 float tmax = m[A + 6];
                 if (r.extremo && r.n(4) == 0) tmax = r.especial();
                 return Args{A, B, saida(r, OUT, 36), 0, 0, tmax};
             },
             [=](float* m, const Args& x) { return u32(o(m + x.a, m + x.b, m + x.c, x.f)); },
             [](float* m, const Args& x) {
                 return u32(d::raio_aabb(m + x.a, m + x.b, m + x.c, x.f));
             },
             eh1);
    }

    roda3("eae9e0 segmento_aabb", N, seed, 0x140eae9e0, d::segmento_aabb, [](Rng& r, float* m) {
        raio_caixa(r, m + A, m + B);
        if (bruto(r)) lixo(r, m + A, 7);
        fim(r, m + A, 7);
        fim(r, m + B, 6);
        return Args{A, B, saida(r, OUT, 36), 0, 0, 0};
    });

    {
        auto o = orig<R3>(0x140eb4a90);
        // "hit" = point inside the capsule (projected onto the surface)
        roda("eb4a90 ponto_mais_proximo_capsula", N, seed,
             [](Rng& r, float* m) {
                 float *c = m + A, *p = m + B;
                 r.vec(c, 6, 20);
                 c[6] = r.uni(0.1f, 8);
                 if (r.n(20) == 0) std::memcpy(c + 3, c, 12);
                 else if (r.n(40) == 0)
                     for (int i = 0; i < 3; i++) c[3 + i] = c[i] + r.uni(-2e-6f, 2e-6f);
                 float s = r.uni(-0.5f, 1.5f);
                 if (r.n(16) == 0) s = r.n(2) ? 0.0f : 1.0f;
                 float u[3];
                 r.unit(u, 3);
                 const float k = r.n(32) == 0 ? 0.0f : c[6] * (r.n(3) == 0 ? r.perto() : r.uni(0, 1.5f));
                 for (int i = 0; i < 3; i++) p[i] = c[i] + s * (c[3 + i] - c[i]) + u[i] * k;
                 if (bruto(r)) lixo(r, p, 3);
                 fim(r, c, 7);
                 fim(r, p, 3);
                 return Args{A, saida(r, OUT, 34), B, 0, 0, 0};
             },
             [=](float* m, const Args& x) {
                 return reinterpret_cast<U>(o(m + x.a, m + x.b, m + x.c));
             },
             [](float* m, const Args& x) {
                 return reinterpret_cast<U>(d::ponto_mais_proximo_capsula(m + x.a, m + x.b, m + x.c));
             },
             // only valid with disjoint output
             [](float* m, const Args& x, U) {
                 return x.b == OUT && std::memcmp(m + x.b, m + x.c, 12) != 0;
             });
    }

    roda2("eae100 cilindro_toca_esfera", N, seed, 0x140eae100, d::cilindro_toca_esfera,
          [](Rng& r, float* m) {
              float *c = m + A, *e = m + B;
              r.vec(c, 3, 50);
              c[3] = r.uni(0, 10);
              c[4] = r.n(20) == 0 ? 0.0f : r.uni(0, 5);
              float u[2];
              r.unit(u, 2);
              const float rad = c[4] * (r.n(2) ? r.uni(0, 1) : r.uni(0, 2.5f));
              e[0] = c[0] + u[0] * rad;
              e[1] = c[1] + u[1] * rad;
              e[2] = c[2] + c[3] * r.uni(-0.6f, 1.6f);
              if (r.n(16) == 0) e[2] = c[2] + (r.n(2) ? c[3] : 0.0f);
              const float dr = std::max(0.0f, rad - c[4]);
              const float dz = std::max({0.0f, c[2] - e[2], e[2] - (c[2] + c[3])});
              const float dist = std::sqrt(dr * dr + dz * dz);
              e[3] = dist > 0 ? dist * r.perto() : r.uni(0, 3);
              if (r.n(64) == 0) { e[0] = c[0]; e[1] = c[1]; }
              if (bruto(r)) lixo(r, e, 4);
              fim(r, c, 5);
              fim(r, e, 4);
              return Args{A, B, 0, 0, 0, 0};
          });

    roda4("eae6a0 raio_circulo_2d_limitado", N, seed, 0x140eae6a0, d::raio_circulo_2d_limitado,
          [](Rng& r, float* m) {
              const float t = raio_bola(r, m + A, m + B, 2);
              m[A + 4] = t * (r.n(3) == 0 ? r.uni(0, 1) : r.uni(0.8f, 2.0f));
              if (bruto(r)) lixo(r, m + A, 5);
              fim(r, m + A, 5);
              fim(r, m + B, 3);
              return Args{A, B, saida(r, OUT, 34), talvez_nulo(r, saida(r, O2, 34)), 0, 0};
          });
}

}  // namespace

int main(int argc, char** argv) {
    long N = 400000;
    std::uint64_t seed = 1;
    const char* exe = nullptr;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!exe) exe = argv[i];
        else N = std::atol(argv[i]);
    }
    if (!exe) { std::fprintf(stderr, "uso: cola_runner <exe> [N] [--seed S]\n"); return 2; }
    if (!ar.carrega(exe)) { std::fprintf(stderr, "falha ao mapear %s\n", exe); return 2; }
    std::printf("seed=%llu N=%ld (+%ld extremos)\n", (unsigned long long)seed, N, N / 2);
    run(N, seed);
    std::printf("TOTAL difs=%ld\n", g_total_difs);
    return g_total_difs ? 1 : 0;
}

// Phase 3 MOV-B: differential of the 8 transform/matrix/intersection functions against
// the originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: movb_runner <exe> [N] [--seed S]
//   N common+directed cases per function (default 1000000) + N/2 extremes.
// Compile (from the root): g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno
//   -Iinclude tools/movb_runner.cpp src/portable/{mov_b,math_anim}.cpp
//
// Each case builds a single float buffer (inputs + outputs), copies it to
// both sides and compares the WHOLE buffer: catches a write out of place, an undue
// write on the error path and an order difference when there is overlap.
#include "d3priv/mov_b.hpp"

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
            0x800000, 0x7f7fffff, 0x34000000, 0x38d1b717, 0xb8d1b717, 0x358637bd, 0x47c35000,
            0xc7c35000};
        const std::uint32_t u = (g() & 1) ? esp[g() % 21] : static_cast<std::uint32_t>(g());
        float x;
        std::memcpy(&x, &u, 4);
        return x;
    }
    // "Partial" extremes: keeps the structured case and spoils some fields.
    void estraga(float* p, int n_) {
        if (g() & 1) {
            for (int i = 0; i < n_; i++) p[i] = especial();
        } else {
            for (int k = 1 + n(3); k > 0; k--) p[n(n_)] = especial();
        }
    }
    void vec(float* p, int n_, float m) {
        for (int i = 0; i < n_; i++) p[i] = uni(-m, m);
    }
    void quat(float* p) {
        float s = 0;
        for (int i = 0; i < 4; i++) { p[i] = uni(-1, 1); s += p[i] * p[i]; }
        s = std::sqrt(s);
        for (int i = 0; i < 4; i++) p[i] /= s;
    }
    void transform(float* t) {
        quat(t);
        vec(t + 4, 3, (g() & 1) ? 10.0f : 5000.0f);
        t[7] = uni(0.01f, 8.0f);
    }
    void mat4(float* m) {
        if (g() & 1) {  // rotation + translation
            float q[4];
            quat(q);
            const float x = q[0], y = q[1], z = q[2], h = q[3];
            const float M[16] = {1 - 2 * (y * y + z * z), 2 * (x * y + h * z), 2 * (x * z - h * y), 0,
                                 2 * (x * y - h * z), 1 - 2 * (x * x + z * z), 2 * (y * z + h * x), 0,
                                 2 * (x * z + h * y), 2 * (y * z - h * x), 1 - 2 * (x * x + y * y), 0,
                                 uni(-100, 100), uni(-100, 100), uni(-100, 100), 1};
            std::memcpy(m, M, sizeof M);
        } else {
            vec(m, 16, (g() & 1) ? 10.0f : 1e6f);
        }
    }
};

constexpr int kMem = 256;
constexpr int A = 0, B = 32, OUT = 64, T = 96, P = 112, CTX = 128;

struct Stats {
    long casos = 0, difs = 0, nan_only = 0;
    long comuns = 0, acertos_comuns = 0, extremos = 0, acertos_extremos = 0;
    long ramo[3] = {0, 0, 0};
};

long g_total_difs = 0;

void compara(Stats& s, const char* nome, long caso, const float* mo, const float* mn,
             std::uintptr_t ro, std::uintptr_t rn) {
    bool dif = ro != rn, nan = false;
    int onde = -1;
    for (int i = 0; i < kMem; i++) {
        if (std::memcmp(mo + i, mn + i, 4) == 0) continue;
        if (std::isnan(mo[i]) && std::isnan(mn[i])) nan = true;
        else { dif = true; if (onde < 0) onde = i; }
    }
    s.casos++;
    if (dif) {
        if (s.difs < 5)
            std::printf("  DIF %s caso=%ld ret=%llu/%llu mem[%d]\n", nome, caso,
                        (unsigned long long)ro, (unsigned long long)rn, onde);
        s.difs++;
        g_total_difs++;
    } else if (nan) {
        s.nan_only++;
    }
}

template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

// gera(rng, mem) builds the case and returns an argument selector (offsets).
struct Args { int a, b, out, t, p; float esc; };

template <class Gera, class Orig, class Nossa>
void roda(const char* nome, long N, Rng& rng, Gera gera, Orig o, Nossa nv, bool com_ret) {
    Stats s;
    alignas(16) float base[kMem], mo[kMem], mn[kMem];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kMem; k++) base[k] = -7777.25f;
        const Args x = gera(rng, base, s);
        std::memcpy(mo, base, sizeof base);
        std::memcpy(mn, base, sizeof base);
        const std::uintptr_t ro = o(mo, x);
        const std::uintptr_t rn = nv(mn, x);
        std::uintptr_t cro = ro, crn = rn;
        if (cro >= reinterpret_cast<std::uintptr_t>(mo) && cro < reinterpret_cast<std::uintptr_t>(mo + kMem)) {
            cro -= reinterpret_cast<std::uintptr_t>(mo);  // returned pointer: compares offset
            crn -= reinterpret_cast<std::uintptr_t>(mn);
        }
        compara(s, nome, i, mo, mn, cro, crn);
        if (com_ret) {
            if (rng.extremo) { s.extremos++; s.acertos_extremos += ro == 1; }
            else { s.comuns++; s.acertos_comuns += ro == 1; }
        }
    }
    std::printf("%-22s casos=%ld difs=%ld nan_only=%ld", nome, s.casos, s.difs, s.nan_only);
    if (com_ret)
        std::printf(" acertos_comuns=%.1f%% acertos_extremos=%.1f%%",
                    100.0 * s.acertos_comuns / std::max(1L, s.comuns),
                    100.0 * s.acertos_extremos / std::max(1L, s.extremos));
    if (s.ramo[0] + s.ramo[1] + s.ramo[2])
        std::printf(" ramos_comuns[s1,s2,une]=%ld,%ld,%ld", s.ramo[0], s.ramo[1], s.ramo[2]);
    std::printf("\n");
}

// Disjoint output in most; in ~12% overlapping the inputs.
int saida(Rng& r, int normal, int lo, int hi) {
    return r.n(8) == 0 ? lo + r.n(hi - lo + 1) : normal;
}

// Triangle + ray. In half of the cases the ray is directed at a point of the
// triangle (including edges/vertices and the eps neighborhood).
void raio_tri(Rng& r, float* raio, float* tri) {
    const float esc = (r.g() & 1) ? 10.0f : 500.0f;
    r.vec(tri, 9, esc);
    r.vec(raio, 3, esc);
    r.vec(raio + 3, 3, esc);
    raio[6] = r.uni(0, 3);
    if (r.g() & 1) return;
    float u = r.uni(0, 1), v = r.uni(0, 1);
    if (u + v > 1) { u = 1 - u; v = 1 - v; }
    switch (r.n(10)) {
        case 0: u = r.uni(-3e-4f, 3e-4f); break;             // u edge
        case 1: v = r.uni(-3e-4f, 3e-4f); break;             // v edge
        case 2: v = 1 - u + r.uni(-3e-4f, 3e-4f); break;     // u+v edge
        case 3: u = r.g() & 1; v = 0; break;                 // vertex
        default: break;
    }
    float k = r.uni(0.1f, 3.0f);
    if (r.n(8) == 0) k = -k;                                 // triangle behind
    for (int i = 0; i < 3; i++) {
        const float p = tri[i] + u * (tri[3 + i] - tri[i]) + v * (tri[6 + i] - tri[i]);
        if (r.n(64) == 0) raio[i] = p;                       // origin in the plane (t~0)
        raio[3 + i] = (p - raio[i]) * k;
    }
    const float t = 1.0f / k;
    switch (r.n(4)) {
        case 0: raio[6] = t + r.uni(-3e-4f, 3e-4f); break;   // limit of the maximum t
        case 1: raio[6] = t * r.uni(0.2f, 0.99f); break;     // too short
        default: raio[6] = std::fabs(t) * r.uni(1.01f, 4.0f); break;
    }
}

using F3 = std::uintptr_t(__attribute__((ms_abi))*)(float*, float*, float*);
using F4 = std::uintptr_t(__attribute__((ms_abi))*)(float*, float*, float*, float*);
using FI3 = int(__attribute__((ms_abi))*)(float*, float*, float*);
using FI4 = int(__attribute__((ms_abi))*)(float*, float*, float*, float*);
using FL = void(__attribute__((ms_abi))*)(float*, float*, float, float*);
using F2 = void(__attribute__((ms_abi))*)(float*, float*);

std::uintptr_t ptr(const float* p) { return reinterpret_cast<std::uintptr_t>(p); }

void run(long N, std::uint64_t seed) {
    Rng rng(seed);

    auto o_comp = orig<F3>(0x1404dcd10);
    roda("transform_compoe", N, rng,
         [](Rng& r, float* m, Stats&) {
             r.transform(m + A);
             r.transform(m + B);
             if (r.extremo) { r.estraga(m + A, 8); r.estraga(m + B, 8); }
             return Args{A, B, saida(r, OUT, 0, 40), 0, 0, 0};
         },
         [=](float* m, const Args& x) { return o_comp(m + x.a, m + x.out, m + x.b); },
         [](float* m, const Args& x) { return ptr(d3priv::transform_compoe(m + x.a, m + x.out, m + x.b)); },
         false);

    auto o_interp = orig<FL>(0x140eac880);
    roda("transform_interpola", N, rng,
         [](Rng& r, float* m, Stats&) {
             r.transform(m + A);
             r.transform(m + B);
             float t = r.n(8) == 0 ? (r.n(2) ? 1.0f : 0.0f) : r.uni(0, 1);
             if (r.extremo) {
                 r.estraga(m + A, 8);
                 r.estraga(m + B, 8);
                 if (r.n(4) == 0) t = r.especial();
             }
             return Args{A, B, saida(r, OUT, 0, 40), 0, 0, t};
         },
         [=](float* m, const Args& x) -> std::uintptr_t { o_interp(m + x.a, m + x.b, x.esc, m + x.out); return 0; },
         [](float* m, const Args& x) -> std::uintptr_t {
             d3priv::transform_interpola(m + x.a, m + x.b, x.esc, m + x.out);
             return 0;
         },
         false);

    auto o_m4 = orig<F2>(0x140eaca30);
    roda("transform_para_mat4", N, rng,
         [](Rng& r, float* m, Stats&) {
             r.transform(m + A);
             if (r.extremo) r.estraga(m + A, 8);
             return Args{A, 0, saida(r, OUT, 0, 12), 0, 0, 0};
         },
         [=](float* m, const Args& x) -> std::uintptr_t { o_m4(m + x.a, m + x.out); return 0; },
         [](float* m, const Args& x) -> std::uintptr_t {
             d3priv::transform_para_mat4(m + x.a, m + x.out);
             return 0;
         },
         false);

    auto o_mul = orig<F3>(0x14018cac0);
    roda("mat4_mul", N, rng,
         [](Rng& r, float* m, Stats&) {
             r.mat4(m + A);
             r.mat4(m + B);
             if (r.extremo) { r.estraga(m + A, 16); r.estraga(m + B, 16); }
             int o = saida(r, OUT, 0, 48);
             if (r.n(32) == 0) o = r.n(2) ? A : B;  // exact in-place
             return Args{A, B, o, 0, 0, 0};
         },
         [=](float* m, const Args& x) { return o_mul(m + x.a, m + x.out, m + x.b); },
         [](float* m, const Args& x) { return ptr(d3priv::mat4_mul(m + x.a, m + x.out, m + x.b)); },
         false);

    auto gera_tri = [](Rng& r, float* m, Stats&) {
        raio_tri(r, m + A, m + B);
        if (r.extremo) { r.estraga(m + A, 7); r.estraga(m + B, 9); }
        Args x{A, B, 0, saida(r, T, 0, 40), P, 0};
        if (r.n(8) == 0) x.p = r.n(41);
        if (r.n(4) == 0) x.p = -1;  // null point
        return x;
    };
    auto o_seg = orig<FI3>(0x140eaf6f0);
    roda("segmento_triangulo", N, rng, gera_tri,
         [=](float* m, const Args& x) -> std::uintptr_t { return static_cast<std::uint32_t>(o_seg(m + x.a, m + x.b, m + x.t)); },
         [](float* m, const Args& x) -> std::uintptr_t {
             return static_cast<std::uint32_t>(d3priv::segmento_triangulo(m + x.a, m + x.b, m + x.t));
         },
         true);

    auto o_raio = orig<FI4>(0x140eaece0);
    roda("raio_triangulo_ponto", N, rng, gera_tri,
         [=](float* m, const Args& x) -> std::uintptr_t {
             return static_cast<std::uint32_t>(o_raio(m + x.a, m + x.b, m + x.t, x.p < 0 ? nullptr : m + x.p));
         },
         [](float* m, const Args& x) -> std::uintptr_t {
             return static_cast<std::uint32_t>(
                 d3priv::raio_triangulo_ponto(m + x.a, m + x.b, m + x.t, x.p < 0 ? nullptr : m + x.p));
         },
         true);

    auto o_circ = orig<FI3>(0x140eaee20);
    roda("raio_circulo_2d", N, rng,
         [](Rng& r, float* m, Stats&) {
             float* ray = m + A;
             float* c = m + B;
             const float esc = (r.g() & 1) ? 10.0f : 500.0f;
             r.vec(ray, 2, esc);
             r.vec(ray + 2, 2, 1);
             r.vec(c, 2, esc);
             c[2] = r.uni(0, esc);
             if (r.g() & 1) {  // directed: aims at a point of the circle (or the tangent)
                 const float ang = r.uni(0, 6.2831853f);
                 float rho = c[2] * r.uni(0, 1);
                 if (r.n(8) == 0) rho = c[2] * r.uni(0.999999f, 1.000001f);
                 float dx = c[0] + rho * std::cos(ang) - ray[0];
                 float dy = c[1] + rho * std::sin(ang) - ray[1];
                 const float l = std::sqrt(dx * dx + dy * dy);
                 ray[2] = dx / l;
                 ray[3] = dy / l;
                 if (r.n(8) == 0) { ray[0] = c[0] + r.uni(-0.5f, 0.5f) * c[2]; ray[1] = c[1]; }  // inside
                 if (r.n(8) == 0) { ray[2] = -ray[2]; ray[3] = -ray[3]; }                      // facing away
             }
             if (r.extremo) { r.estraga(ray, 4); r.estraga(c, 3); }
             return Args{A, B, 0, saida(r, T, 0, 36), 0, 0};
         },
         [=](float* m, const Args& x) -> std::uintptr_t { return static_cast<std::uint32_t>(o_circ(m + x.a, m + x.b, m + x.t)); },
         [](float* m, const Args& x) -> std::uintptr_t {
             return static_cast<std::uint32_t>(d3priv::raio_circulo_2d(m + x.a, m + x.b, m + x.t));
         },
         true);

    auto o_esf = orig<FI4>(0x140eb3c10);
    roda("esfera_uniao", N, rng,
         [](Rng& r, float* m, Stats& s) {
             float* s1 = m + A;
             float* s2 = m + B;
             float* ctx = m + CTX;
             const int esc_i = r.n(3);
             const float esc = esc_i == 0 ? 10.0f : esc_i == 1 ? 500.0f : 120000.0f;
             r.vec(s1, 3, esc);
             r.vec(s2, 3, esc);
             s1[3] = r.uni(0, esc);
             s2[3] = r.uni(0, esc);
             switch (r.n(8)) {
                 case 0: std::memcpy(s2, s1, 12); break;  // same center
                 case 1:                                  // nearly equal centers (~1e-6)
                     for (int i = 0; i < 3; i++) { s1[i] = r.uni(-2e-6f, 2e-6f); s2[i] = r.uni(-2e-6f, 2e-6f); }
                     break;
                 case 2: s1[3] = s2[3] + r.uni(0, 4 * esc); break;  // s1 contains
                 case 3: s2[3] = s1[3] + r.uni(0, 4 * esc); break;  // s2 contains
                 default: break;
             }
             ctx[24] = r.n(4) == 0 ? 0.0f : r.uni(-1, 100);
             if (r.extremo) {
                 r.estraga(s1, 4);
                 r.estraga(s2, 4);
                 if (r.n(2)) ctx[24] = r.especial();
             } else {
                 const float dx = s2[0] - s1[0], dy = s2[1] - s1[1], dz = s2[2] - s1[2];
                 const float len = std::sqrt(dx * dx + dy * dy + dz * dz);
                 s.ramo[s1[3] > s2[3] + len ? 0 : s2[3] > s1[3] + len ? 1 : 2]++;
             }
             int o = saida(r, OUT, 0, 40);
             if (r.n(32) == 0) o = CTX + 18 + r.n(8);  // output over the margin
             return Args{A, B, o, CTX, 0, 0};
         },
         [=](float* m, const Args& x) -> std::uintptr_t {
             return static_cast<std::uint32_t>(o_esf(m + x.t, m + x.out, m + x.a, m + x.b));
         },
         [](float* m, const Args& x) -> std::uintptr_t {
             return static_cast<std::uint32_t>(d3priv::esfera_uniao(m + x.t, m + x.out, m + x.a, m + x.b));
         },
         true);
}

// ---- leaves over structs: single byte buffer, compared entirely ----
constexpr int kObj = 0x3200;
using Mem = std::uint8_t*;
struct ArgsO { int a, b, c; float esc; };

template <class T>
void poe(Mem m, int off, T v) { std::memcpy(m + off, &v, sizeof v); }

float flt(Rng& r, float a, float b) {
    return (r.extremo && r.n(2) == 0) ? r.especial() : r.uni(a, b);
}

template <class Gera, class Orig, class Nossa>
void roda_obj(const char* nome, long N, Rng& rng, Gera gera, Orig o, Nossa nv, bool com_ret) {
    alignas(16) static std::uint8_t base[kObj], mo[kObj], mn[kObj];
    for (int k = 0; k < kObj; k++) base[k] = static_cast<std::uint8_t>(rng.g());
    long casos = 0, difs = 0, um = 0;
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < 8; k++) poe(base, rng.n(kObj / 8) * 8, rng.g());  // renews the background
        const ArgsO x = gera(rng, base);
        std::memcpy(mo, base, sizeof base);
        std::memcpy(mn, base, sizeof base);
        const std::uint32_t ro = o(mo, x);
        const std::uint32_t rn = nv(mn, x);
        bool dif = ro != rn;
        if (std::memcmp(mo, mn, kObj) != 0) {
            for (int k = 0; k < kObj; k += 4) {
                float a, b;
                std::memcpy(&a, mo + k, 4);
                std::memcpy(&b, mn + k, 4);
                if (std::memcmp(mo + k, mn + k, 4) != 0 && !(std::isnan(a) && std::isnan(b))) dif = true;
            }
        }
        casos++;
        um += ro == 1;
        if (dif) {
            if (difs < 5) std::printf("  DIF %s caso=%ld ret=%u/%u\n", nome, i, ro, rn);
            difs++;
            g_total_difs++;
        }
    }
    std::printf("%-26s casos=%ld difs=%ld", nome, casos, difs);
    if (com_ret) std::printf(" ret1=%.1f%%", 100.0 * um / std::max(1L, casos));
    std::printf("\n");
}

void run_obj(long N, std::uint64_t seed) {
    Rng rng(seed ^ 0x0bu);

    auto o_flag = orig<void(__attribute__((ms_abi))*)(void*)>(0x1403aceb0);
    roda_obj("flag_liga_0x100000", N, rng,
             [](Rng& r, Mem m) {
                 const int a = r.n(64) * 4;
                 poe(m, a + 0x244, static_cast<std::uint32_t>(r.g()));
                 return ArgsO{a, 0, 0, 0};
             },
             [=](Mem m, const ArgsO& x) -> std::uint32_t { o_flag(m + x.a); return 0; },
             [](Mem m, const ArgsO& x) -> std::uint32_t { d3priv::flag_liga_0x100000(m + x.a); return 0; },
             false);

    auto gera_rag = [](Rng& r, Mem m) {
        const int a = r.n(16) * 4;
        for (int off : {0x308c, 0x3098, 0x309c, 0x30a0}) {
            std::uint32_t v = 0;
            if (r.n(6) == 0) v = r.n(2) ? 1u : static_cast<std::uint32_t>(r.g());
            poe(m, a + off, v);
        }
        const int k = r.n(6);
        float f = k == 0 ? 0.0f : k == 1 ? -0.0f : flt(r, -10, 10);
        if (k == 2) f = r.especial();
        poe(m, a + 0x3074, f);
        return ArgsO{a, 0, 0, 0};
    };
    using FIP = int(__attribute__((ms_abi))*)(const void*);
    auto o_pred = orig<FIP>(0x1405b1310);
    roda_obj("ragdoll_predicado_5b1310", N, rng, gera_rag,
             [=](Mem m, const ArgsO& x) { return static_cast<std::uint32_t>(o_pred(m + x.a)); },
             [](Mem m, const ArgsO& x) {
                 return static_cast<std::uint32_t>(d3priv::ragdoll_predicado_5b1310(m + x.a));
             },
             true);
    auto o_get = orig<FIP>(0x1405b1350);
    roda_obj("ragdoll_get_3098", N, rng, gera_rag,
             [=](Mem m, const ArgsO& x) { return static_cast<std::uint32_t>(o_get(m + x.a)); },
             [](Mem m, const ArgsO& x) {
                 return static_cast<std::uint32_t>(d3priv::ragdoll_get_3098(m + x.a));
             },
             true);

    auto o_clamp = orig<void(__attribute__((ms_abi))*)(void*, float)>(0x1405841a0);
    roda_obj("campo_set_clamp01", N, rng,
             [](Rng& r, Mem m) {
                 const int a = r.n(64) * 4;
                 poe(m, a + 0x24, flt(r, -1000, 1000));
                 float t = flt(r, -0.5f, 1.5f);
                 if (r.n(16) == 0) t = r.n(2) ? 1.0f : -0.0f;
                 return ArgsO{a, 0, 0, t};
             },
             [=](Mem m, const ArgsO& x) -> std::uint32_t { o_clamp(m + x.a, x.esc); return 0; },
             [](Mem m, const ArgsO& x) -> std::uint32_t {
                 d3priv::campo_set_clamp01(m + x.a, x.esc);
                 return 0;
             },
             false);

    using FQ = void(__attribute__((ms_abi))*)(const float*, const void*, void*);
    auto o_queda = orig<FQ>(0x1403aa3f0);
    roda_obj("aplica_queda_y", N, rng,
             [](Rng& r, Mem m) {
                 ArgsO x{0x10, 0x100, 0x300, 0};
                 if (r.n(8) == 0) x.c = x.b + 0xc4;             // alvo+0x18 == p+0xdc
                 if (r.n(8) == 0) x.a = x.c + 0x18;             // dt == alvo+0x18
                 float dt = flt(r, -0.01f, 0.1f);
                 if (r.n(8) == 0) dt = r.uni(0, 2e-6f);
                 poe(m, x.b + 0xdc, flt(r, -500, 500));
                 poe(m, x.c + 0x18, flt(r, -5000, 5000));
                 poe(m, x.a, dt);
                 return x;
             },
             [=](Mem m, const ArgsO& x) -> std::uint32_t {
                 o_queda(reinterpret_cast<const float*>(m + x.a), m + x.b, m + x.c);
                 return 0;
             },
             [](Mem m, const ArgsO& x) -> std::uint32_t {
                 d3priv::aplica_queda_y(reinterpret_cast<const float*>(m + x.a), m + x.b, m + x.c);
                 return 0;
             },
             false);

    using FF = int(__attribute__((ms_abi))*)(const void*, const void*);
    auto o_filtro = orig<FF>(0x1403c6060);
    roda_obj("filtro_evento_3c6060", N, rng,
             [](Rng& r, Mem m) {
                 const ArgsO x{0x10, 0x80, 0, 0};
                 const std::uint32_t id = static_cast<std::uint32_t>(r.g());
                 const std::uint32_t chave = static_cast<std::uint32_t>(r.g());
                 poe(m, x.a, id);
                 poe(m, x.b, r.n(8) == 0 ? id ^ (1u << r.n(32)) : id);
                 poe(m, x.a + 0x24, chave);
                 poe(m, x.b + 8, r.n(4) == 0 ? chave ^ (1u << r.n(32)) : chave);
                 const float ini = flt(r, -1, 10), dur = flt(r, -1, 10);
                 float t = flt(r, -2, 20);
                 switch (r.n(8)) {
                     case 0: t = ini; break;
                     case 1: t = ini + dur; break;
                     case 2: t = r.uni(0, 2e-6f); break;
                     default: break;
                 }
                 poe(m, x.a + 0x1c, ini);
                 poe(m, x.a + 0x20, dur);
                 poe(m, x.a + 0x28, static_cast<std::uint32_t>(r.g()));
                 poe(m, x.b + 4, t);
                 return x;
             },
             [=](Mem m, const ArgsO& x) { return static_cast<std::uint32_t>(o_filtro(m + x.a, m + x.b)); },
             [](Mem m, const ArgsO& x) {
                 return static_cast<std::uint32_t>(d3priv::filtro_evento_3c6060(m + x.a, m + x.b));
             },
             true);
}

}  // namespace

int main(int argc, char** argv) {
    long N = 1000000;
    std::uint64_t seed = 1;
    const char* exe = nullptr;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!exe) exe = argv[i];
        else N = std::atol(argv[i]);
    }
    if (!exe) { std::fprintf(stderr, "uso: movb_runner <exe> [N] [--seed S]\n"); return 2; }
    if (!ar.carrega(exe)) { std::fprintf(stderr, "falha ao mapear %s\n", exe); return 2; }
    std::printf("seed=%llu N=%ld (+%ld extremos)\n", (unsigned long long)seed, N, N / 2);
    run(N, seed);
    run_obj(N, seed);
    std::printf("TOTAL difs=%ld\n", g_total_difs);
    return g_total_difs ? 1 : 0;
}

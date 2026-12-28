// Phase 3 RND-1: differential of the 20 render/matrix/color/util functions against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: rnda_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N directed (~80%) + raw (~20%) cases per function (default 400000) + N/2 extremes.
//
// Each case builds a single buffer of 160 floats (inputs + outputs), copies it to
// both sides and compares the WHOLE buffer and the return. Float return/output that
// is NaN on both sides with different bits counts in nan_only.
// Injected dependencies equal on both sides: host tanf (written into the exe's
// IAT) and the static sincos of the original itself (0x140c71c40).
#include "d3priv/rnd_a.hpp"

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

constexpr int kMem = 160;
constexpr int A = 0, B = 32, C = 48, OUT = 64, O2 = 100;

struct Args {
    int a, b, c, d;
    float f[9];
    std::uint32_t u, v;
};

long g_total_difs = 0;
const char* g_filtro = nullptr;

template <class Gera, class Orig, class Nossa>
void roda(const char* nome, long N, std::uint64_t seed, Gera gera, Orig o, Nossa nv,
          bool ret_float = false) {
    if (g_filtro && !std::strstr(nome, g_filtro)) return;
    std::uint64_t h = seed;
    for (const char* c = nome; *c; c++) h = h * 1099511628211ull + static_cast<unsigned char>(*c);
    Rng rng(h);
    long casos = 0, difs = 0, nan_only = 0;
    alignas(16) float base[kMem], mo[kMem], mn[kMem];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < kMem; k++) base[k] = -7777.25f;
        const Args x = gera(rng, base);
        std::memcpy(mo, base, sizeof base);
        std::memcpy(mn, base, sizeof base);
        std::uintptr_t ro = o(mo, x), rn = nv(mn, x);
        const auto ini = reinterpret_cast<std::uintptr_t>(mo);
        if (ro >= ini && ro < ini + sizeof mo) {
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
        for (int k = 0; k < kMem; k++) {
            if (std::memcmp(mo + k, mn + k, 4) == 0) continue;
            if (std::isnan(mo[k]) && std::isnan(mn[k])) nan = true;
            else { dif = true; if (onde < 0) onde = k; }
        }
        casos++;
        if (dif) {
            if (difs < 5)
                std::printf("  DIF %s caso=%ld ret=%llu/%llu mem[%d]\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            difs++;
            g_total_difs++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-40s casos=%ld difs=%ld nan_only=%ld\n", nome, casos, difs, nan_only);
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
void fim(Rng& r, float* p, int n_) {
    if (r.extremo) r.estraga(p, n_);
}
// raw + extreme
void suja(Rng& r, float* p, int n_) {
    if (bruto(r)) lixo(r, p, n_);
    fim(r, p, n_);
}
float sinal(Rng& r) { return r.n(2) ? 1.0f : -1.0f; }
// scalar around a limit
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
void si(float* m, std::int32_t v) { std::memcpy(m, &v, 4); }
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
// output: disjoint in most; in ~12% overlapping the inputs [0, hi]
int saida(Rng& r, int hi) { return r.n(8) == 0 ? r.n(hi + 1) : OUT; }

// mat4 row-major, row-vector: rotation (unit quat) + translation
void rotmat4(Rng& r, float* m) {
    float q[4];
    r.unit(q, 4);
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float R[9] = {1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w),
                        2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w),
                        2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) m[4 * i + j] = R[3 * i + j];
        m[4 * i + 3] = 0.0f;
    }
    r.vec(m + 12, 3, 100);
    m[15] = 1.0f;
}
void mat_n(Rng& r, float* m, int lado) {
    const int n_ = lado * lado;
    switch (r.n(6)) {
        case 0:
            for (int i = 0; i < n_; i++) m[i] = (i % (lado + 1)) == 0 ? 1.0f : 0.0f;
            break;
        case 1: {  // singular: repeated row
            r.vec(m, n_, 10);
            const int i = r.n(lado), j = (i + 1) % lado;
            std::memcpy(m + lado * j, m + lado * i, 4 * lado);
            break;
        }
        case 2:
        case 3: {  // rotation
            float t[16];
            rotmat4(r, t);
            for (int i = 0; i < lado; i++) std::memcpy(m + lado * i, t + 4 * i, 4 * lado);
            break;
        }
        default: r.vec(m, n_, 10);
    }
    suja(r, m, n_);
}
void vec3q(Rng& r, float* p) {
    if (r.n(2)) r.unit(p, 3);
    else r.vec(p, 3, 100);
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

using ScFn = __m128(MS*)(float);
ScFn g_sc = nullptr;
void sincos_orig(float x, float* out) {
    const __m128 r = g_sc(x);
    alignas(16) float t[4];
    _mm_store_ps(t, r);
    out[0] = t[0];
    out[1] = t[1];
}

#define PA (m + x.a)
#define PB (m + x.b)
#define PC (m + x.c)
#define PD (m + x.d)
#define U8(p) reinterpret_cast<std::uint8_t*>(p)
#define IP(p) reinterpret_cast<std::int32_t*>(p)
#define OR [](float* m, const Args& x) -> U
#define NO [](float* m, const Args& x) -> U

void run(long N, std::uint64_t seed) {
    namespace d = d3priv;
    g_sc = orig<ScFn>(0x140c71c40);

    // ---- util ----
    {
        static auto o = orig<float(MS*)(float)>(0x14034aed0);
        roda("34aed0 remap_3_trechos", N, seed,
             [](Rng& r, float*) {
                 float v = r.n(3) == 0 ? perto_de(r, r.n(2) ? 0.5f : 0.9f) : r.uni(-1, 2);
                 return Args{0, 0, 0, 0, {escalar(r, v)}, 0, 0};
             },
             OR { return bits(o(x.f[0])); }, NO { return bits(d::remap_3_trechos(x.f[0])); }, true);
    }
    {
        static auto o = orig<std::uint8_t(MS*)(float, float, float, float*)>(0x14083a550);
        roda("83a550 lerp_inverso", N, seed,
             [](Rng& r, float*) {
                 float a = r.uni(-100, 100), b = r.uni(-100, 100);
                 if (r.n(5) == 0) { a = r.uni(-2, 2); b = a + r.uni(-3e-6f, 3e-6f); }
                 if (r.n(20) == 0) b = a;
                 if (r.n(10) == 0) { a = 0; b = perto_de(r, sinal(r) * 1e-6f); }
                 float t = r.uni(-120, 120);
                 if (r.n(8) == 0) t = a;
                 a = escalar(r, a);
                 b = escalar(r, b);
                 t = escalar(r, t);
                 return Args{OUT, 0, 0, 0, {a, b, t}, 0, 0};
             },
             OR { return o(x.f[0], x.f[1], x.f[2], PA); },
             NO { return d::lerp_inverso(x.f[0], x.f[1], x.f[2], PA); });
    }
    {
        static auto o = orig<float(MS*)(float, float)>(0x140276320);
        roda("276320 div_segura", N, seed,
             [](Rng& r, float*) {
                 float a = r.uni(-1000, 1000), b = r.uni(-10, 10);
                 if (r.n(4) == 0) b = perto_de(r, 1e-6f);
                 if (r.n(10) == 0) b = r.n(2) ? 0.0f : -0.0f;
                 if (r.n(6) == 0) a = r.n(3) == 0 ? 0.0f : perto_de(r, sinal(r) * 1e-6f);
                 a = escalar(r, a);
                 b = escalar(r, b);
                 return Args{0, 0, 0, 0, {a, b}, 0, 0};
             },
             OR { return bits(o(x.f[0], x.f[1])); }, NO { return bits(d::div_segura(x.f[0], x.f[1])); },
             true);
    }
    {
        static auto o = orig<float(MS*)(float, float)>(0x140e708d0);
        roda("e708d0 atan2_aprox", N, seed,
             [](Rng& r, float*) {
                 float y = r.uni(-100, 100), t = r.uni(-100, 100);  // 4 quadrants
                 if (r.n(8) == 0) y = r.n(2) ? 0.0f : -0.0f;        // axes
                 if (r.n(8) == 0) t = r.n(2) ? 0.0f : -0.0f;
                 if (r.n(5) == 0) t = sinal(r) * perto_de(r, std::fabs(y));
                 y = escalar(r, y);
                 t = escalar(r, t);
                 return Args{0, 0, 0, 0, {y, t}, 0, 0};
             },
             OR { return bits(o(x.f[0], x.f[1])); }, NO { return bits(d::atan2_aprox(x.f[0], x.f[1])); },
             true);
    }
    {
        static auto o = orig<void(MS*)(float*, float*, float*)>(0x1401d1950);
        roda("1d1950 raio_de_dois_pontos", N, seed,
             [](Rng& r, float* m) {
                 r.vec(m + A, 3, 100);
                 r.vec(m + B, 3, 100);
                 if (r.n(10) == 0) std::memcpy(m + B, m + A, 12);
                 else if (r.n(10) == 0)
                     for (int i = 0; i < 3; i++) m[B + i] = m[A + i] + r.uni(-2e-6f, 2e-6f);
                 if (r.n(10) == 0)
                     for (int i = 0; i < 3; i++) { m[A + i] = r.uni(-1e-6f, 1e-6f); m[B + i] = r.uni(-1e-6f, 1e-6f); }
                 suja(r, m + A, 3);
                 suja(r, m + B, 3);
                 return Args{saida(r, 36), A, B, 0, {}, 0, 0};
             },
             OR { o(PA, PB, PC); return 0; }, NO { d::raio_de_dois_pontos(PA, PB, PC); return 0; });
    }

    // ---- pack / color / uv / attenuation ----
    {
        static auto o = orig<std::uint8_t*(MS*)(std::uint8_t*, float*)>(0x1405a1ad0);
        roda("5a1ad0 vec4_snorm_para_u8x4", N, seed,
             [](Rng& r, float* m) {
                 for (int i = 0; i < 4; i++) {
                     float v = r.uni(-1.5f, 1.5f);
                     if (r.n(8) == 0) v = sinal(r) * (r.n(3) == 0 ? 0.0f : perto_de(r, 1.0f));
                     if (r.n(8) == 0) v = static_cast<float>(r.n(256)) / 127.99500274658203f - 1.0f;
                     if (r.n(30) == 0) v = r.especial();
                     m[A + i] = v;
                 }
                 suja(r, m + A, 4);
                 return Args{saida(r, 4), A, 0, 0, {}, 0, 0};
             },
             OR { return ptr(o(U8(PA), PB)); },
             NO { return ptr(d::vec4_snorm_para_u8x4(U8(PA), PB)); });
    }
    {
        static auto o = orig<std::int32_t(MS*)(std::uint8_t*)>(0x1404fd8b0);
        roda("4fd8b0 pesos_u8_indice_max", N, seed,
             [](Rng& r, float* m) {
                 std::uint8_t w[4];
                 for (int i = 0; i < 4; i++)
                     w[i] = static_cast<std::uint8_t>(r.n(4) == 0 ? (r.n(2) ? 0 : 255) : r.n(256));
                 if (r.n(4) == 0) w[r.n(4)] = w[r.n(4)];
                 if (r.n(10) == 0) w[1] = w[2] = w[3] = w[0];
                 std::memcpy(m + A, w, 4);
                 return Args{A, 0, 0, 0, {}, 0, 0};
             },
             OR { return static_cast<std::uint32_t>(o(U8(PA))); },
             NO { return static_cast<std::uint32_t>(d::pesos_u8_indice_max(U8(PA))); });
    }
    {
        static auto o =
            orig<void(MS*)(float*, std::uint32_t, std::uint32_t, std::int32_t*)>(0x140396900);
        roda("396900 uv_escala_offset_de_retangulo", N, seed,
             [](Rng& r, float* m) {
                 std::uint32_t l = 1 + r.n(8192), h = 1 + r.n(8192);
                 if (r.n(20) == 0) l = 0;
                 if (r.n(20) == 0) h = 0;
                 for (int i = 0; i < 4; i++) si(m + A + i, r.n(9000) - 400);
                 if (bruto(r)) {
                     l = static_cast<std::uint32_t>(r.g());
                     h = static_cast<std::uint32_t>(r.g());
                     for (int i = 0; i < 4; i++) si(m + A + i, static_cast<std::int32_t>(r.g()));
                 }
                 if (r.extremo) {
                     if (r.n(2)) l = static_cast<std::uint32_t>(iesp(r));
                     if (r.n(2)) h = static_cast<std::uint32_t>(iesp(r));
                     for (int k = 1 + r.n(3); k > 0; k--) si(m + A + r.n(4), iesp(r));
                 }
                 return Args{saida(r, 3), A, 0, 0, {}, l, h};
             },
             OR { o(PA, x.u, x.v, IP(PB)); return 0; },
             NO { d::uv_escala_offset_de_retangulo(PA, x.u, x.v, IP(PB)); return 0; });
    }
    // point at distance ~155/160 from the center
    static auto g_pc = [](Rng& r, float* p, float* c) {
        r.vec(c, 3, 500);
        float u[3];
        r.unit(u, 3);
        float dist;
        switch (r.n(5)) {
            case 0: dist = perto_de(r, 155.0f); break;
            case 1: dist = perto_de(r, 160.0f); break;
            case 2: dist = r.uni(155, 160); break;
            default: dist = r.uni(0, 320);
        }
        if (r.n(8) == 0) { u[0] = 1; u[1] = u[2] = 0; c[0] = 0; }
        for (int i = 0; i < 3; i++) p[i] = c[i] + u[i] * dist;
        suja(r, p, 3);
        suja(r, c, 3);
    };
    {
        static auto o = orig<float(MS*)(float*, float*)>(0x1405a0130);
        roda("5a0130 atenuacao_radial", N, seed,
             [](Rng& r, float* m) {
                 g_pc(r, m + A, m + B);
                 return Args{A, B, 0, 0, {}, 0, 0};
             },
             OR { return bits(o(PA, PB)); }, NO { return bits(d::atenuacao_radial(PA, PB)); }, true);
    }
    {
        static auto o = orig<std::uint8_t(MS*)(void*, float, float*, float*)>(0x14059fd00);
        roda("59fd00 fator_para_u8", N, seed,
             [](Rng& r, float* m) {
                 g_pc(r, m + A, m + B);
                 const int tipos[] = {0, 6, 7, 8, 9};
                 si(m + C + 1, r.n(16) == 0 ? iesp(r) : tipos[r.n(5)]);
                 float f = r.uni(-0.1f, 1.1f);
                 if (r.n(8) == 0) f = perto_de(r, r.n(2) ? 1e-6f : 0.999999f);
                 if (r.n(4) == 0)
                     f = (static_cast<float>(r.n(256)) + (r.n(2) ? 0.0f : 0.5f)) / 255.0f;
                 return Args{C, A, B, 0, {escalar(r, f)}, 0, 0};
             },
             OR { return o(PA, x.f[0], PB, PC); },
             NO { return d::fator_para_u8(PA, x.f[0], PB, PC); });
    }
    {
        static auto o = orig<std::int32_t(MS*)(float*, float*, float*)>(0x1404d0a50);
        roda("4d0a50 intensidade_direcional_u8", N, seed,
             [](Rng& r, float* m) {
                 r.vec(m + A, 3, 100);
                 vec3q(r, m + B);
                 r.vec(m + C, 3, 100);
                 if (r.n(4) == 0)  // aligned with dir (near 255)
                     for (int i = 0; i < 3; i++) m[C + i] = m[A + i] + m[B + i] * r.uni(-3, 3);
                 if (r.n(10) == 0) std::memcpy(m + C, m + A, 12);
                 else if (r.n(10) == 0)
                     for (int i = 0; i < 3; i++) { m[A + i] = r.uni(-1e-6f, 1e-6f); m[C + i] = r.uni(-1e-6f, 1e-6f); }
                 suja(r, m + A, 3);
                 suja(r, m + B, 3);
                 suja(r, m + C, 3);
                 return Args{A, B, C, 0, {}, 0, 0};
             },
             OR { return static_cast<std::uint32_t>(o(PA, PB, PC)); },
             NO { return static_cast<std::uint32_t>(d::intensidade_direcional_u8(PA, PB, PC)); });
    }

    // ---- matrices ----
    {
        static auto o = orig<float(MS*)(float, float, float, float, float, float, float, float, float)>(
            0x14018acb0);
        roda("18acb0 det3", N, seed,
             [](Rng& r, float* m) {
                 mat_n(r, m + A, 3);
                 Args x{0, 0, 0, 0, {}, 0, 0};
                 std::memcpy(x.f, m + A, 36);
                 return x;
             },
             OR { return bits(o(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4], x.f[5], x.f[6], x.f[7], x.f[8])); },
             NO { return bits(d::det3(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4], x.f[5], x.f[6], x.f[7], x.f[8])); },
             true);
    }
    {
        static auto o = orig<float(MS*)(float*)>(0x14018a990);
        roda("18a990 mat4_det", N, seed,
             [](Rng& r, float* m) {
                 mat_n(r, m + A, 4);
                 return Args{A, 0, 0, 0, {}, 0, 0};
             },
             OR { return bits(o(PA)); }, NO { return bits(d::mat4_det(PA)); }, true);
    }
    {
        static auto o = orig<void(MS*)(float*, float*)>(0x14018a420);
        roda("18a420 mat4_adjunta", N, seed,
             [](Rng& r, float* m) {
                 mat_n(r, m + A, 4);
                 return Args{A, saida(r, 16), 0, 0, {}, 0, 0};
             },
             OR { o(PA, PB); return 0; }, NO { d::mat4_adjunta(PA, PB); return 0; });
    }
    {
        static auto o = orig<float*(MS*)(float*, float*, float*)>(0x14018ad60);
        roda("18ad60 mat3_mul", N, seed,
             [](Rng& r, float* m) {
                 mat_n(r, m + A, 3);
                 mat_n(r, m + B, 3);
                 const int a = A, b = r.n(10) == 0 ? A : B;
                 const int out = r.n(5) == 0 ? (r.n(2) ? a : b) + r.n(9) : (r.n(8) == 0 ? r.n(41) : OUT);
                 return Args{a, out, b, 0, {}, 0, 0};
             },
             OR { return ptr(o(PA, PB, PC)); }, NO { return ptr(d::mat3_mul(PA, PB, PC)); });
    }
    {
        static auto o = orig<float*(MS*)(float*, float*)>(0x140e43340);
        roda("e43340 mat4_inversa_rigida", N, seed,
             [](Rng& r, float* m) {
                 if (r.n(8) == 0) r.vec(m + B, 16, 10);
                 else rotmat4(r, m + B);
                 suja(r, m + B, 16);
                 // out always aligned to 16 (mulps in the original); ~25% overlapping
                 const int out = r.n(4) == 0 ? 4 * r.n(13) : OUT;
                 return Args{out, B, 0, 0, {}, 0, 0};
             },
             OR { return ptr(o(PA, PB)); }, NO { return ptr(d::mat4_inversa_rigida(PA, PB)); });
    }

    // ---- projection / view / rotation ----
    static auto g_proj = [](Rng& r, float* m, bool persp) {
        float p0 = persp ? r.uni(0.1f, 3.0f) : r.uni(0.1f, 2000.0f);
        float asp = r.uni(0.5f, 2.5f), zn = r.uni(0.1f, 10), zf = zn + r.uni(1, 10000);
        if (r.n(40) == 0) zf = zn;
        if (r.n(40) == 0) p0 = 0.0f;
        std::int32_t lh = r.n(8) == 0 ? iesp(r) : r.n(2);
        p0 = escalar(r, p0);
        asp = escalar(r, asp);
        zn = escalar(r, zn);
        zf = escalar(r, zf);
        (void)m;
        return Args{r.n(2) ? OUT : O2, 0, 0, 0, {p0, asp, zn, zf}, static_cast<std::uint32_t>(lh), 0};
    };
    {
        static auto o = orig<void(MS*)(float*, float, float, float, float, std::int32_t)>(0x14018d160);
        roda("18d160 mat4_ortho", N, seed, [](Rng& r, float* m) { return g_proj(r, m, false); },
             OR { o(PA, x.f[0], x.f[1], x.f[2], x.f[3], static_cast<std::int32_t>(x.u)); return 0; },
             NO { d::mat4_ortho(PA, x.f[0], x.f[1], x.f[2], x.f[3], static_cast<std::int32_t>(x.u)); return 0; });
    }
    {
        static auto o = orig<void(MS*)(float*, float, float, float, float, std::int32_t)>(0x14018d1f0);
        roda("18d1f0 mat4_perspectiva", N, seed, [](Rng& r, float* m) { return g_proj(r, m, true); },
             OR { o(PA, x.f[0], x.f[1], x.f[2], x.f[3], static_cast<std::int32_t>(x.u)); return 0; },
             NO {
                 d::mat4_perspectiva(PA, x.f[0], x.f[1], x.f[2], x.f[3], static_cast<std::int32_t>(x.u),
                                     tanf_porte);
                 return 0;
             });
    }
    {
        static auto o =
            orig<void(MS*)(float*, float*, float*, float*, std::int32_t)>(0x14018d2b0);
        roda("18d2b0 mat4_look_at", N, seed,
             [](Rng& r, float* m) {
                 float *olho = m + A, *dir = m + A + 4, *cima = m + A + 8;
                 r.vec(olho, 3, 1000);
                 vec3q(r, dir);
                 vec3q(r, cima);
                 if (r.n(10) == 0) {  // parallel
                     const float k = r.uni(-2, 2);
                     for (int i = 0; i < 3; i++) cima[i] = dir[i] * k;
                 }
                 if (r.n(20) == 0) std::memset(dir, 0, 12);
                 else if (r.n(20) == 0) r.vec(dir, 3, 2e-6f);
                 if (r.n(20) == 0) std::memset(cima, 0, 12);
                 suja(r, olho, 3);
                 suja(r, dir, 3);
                 suja(r, cima, 3);
                 const std::int32_t lh = r.n(8) == 0 ? iesp(r) : r.n(2);
                 // output overlapping eye/dir/up in ~25%
                 const int out = r.n(4) == 0 ? r.n(12) : OUT;
                 return Args{out, A, A + 4, A + 8, {}, static_cast<std::uint32_t>(lh), 0};
             },
             OR { o(PA, PB, PC, PD, static_cast<std::int32_t>(x.u)); return 0; },
             NO { d::mat4_look_at(PA, PB, PC, PD, static_cast<std::int32_t>(x.u)); return 0; });
    }
    {
        static auto o = orig<void(MS*)(float*, float, float*)>(0x14018c940);
        roda("18c940 vec3_gira_eixo_angulo", N, seed,
             [](Rng& r, float* m) {
                 r.unit(m + A, 3);
                 r.vec(m + B, 3, 100);
                 float ang = r.uni(-12.566f, 12.566f);
                 if (r.n(6) == 0) ang = sinal(r) * perto_de(r, 0.000244140625f);
                 if (r.n(10) == 0) ang = r.uni(-3e-4f, 3e-4f);
                 if (r.n(20) == 0) ang = r.uni(-1e6f, 1e6f);
                 suja(r, m + A, 3);
                 suja(r, m + B, 3);
                 ang = escalar(r, ang);
                 return Args{A, r.n(8) == 0 ? r.n(4) : B, 0, 0, {ang}, 0, 0};
             },
             OR { o(PA, x.f[0], PB); return 0; },
             NO { d::vec3_gira_eixo_angulo(PA, x.f[0], PB, sincos_orig); return 0; });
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

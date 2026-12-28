// Phase 3 ANIM-3: differential of trig/conversion/vertex/spline against the originals of the
// exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: animc_runner <exe> [N] [--seed S]
//   N common cases per function (default 400000) + N/2 extremes.
//
// Both sides run on the same buffer (same pointers, including overlapping ones);
// the WHOLE buffer and the return (pointer, integer or float bits) are
// compared. NaN on both sides with different bits counts in nan_only.
#include "d3priv/anim_c.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <random>
#include <vector>

#define MS __attribute__((ms_abi))

namespace {

using namespace d3priv;
using std::int32_t;
using std::uint32_t;
using std::uint8_t;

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

float deu32(uint32_t u) { float x; std::memcpy(&x, &u, 4); return x; }
uint32_t bits(float x) { uint32_t u; std::memcpy(&u, &x, 4); return u; }

struct Rng {
    std::mt19937_64 g;
    bool extremo = false;
    explicit Rng(std::uint64_t s) : g(s) {}
    int n(int k) { return static_cast<int>(g() % static_cast<std::uint64_t>(k)); }
    uint32_t u32() { return static_cast<uint32_t>(g()); }
    float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
    float especial() {
        static const uint32_t esp[] = {0, 0x80000000, 0x3f800000, 0xbf800000, 0x7f800000,
            0xff800000, 0x7fc00000, 0x7fc0dead, 0xffc00000, 0x7f800001, 0x7fabcdef, 1, 0x807fffff,
            0x800000, 0x7f7fffff, 0xff7fffff, 0x358637bd, 0x3c888889, 0x3f000000, 0xbf000000,
            0x3effffff, 0x4afffffe, 0x4affffff, 0x4b000000, 0xcb000000, 0xcaffffff, 0x4b000001,
            0x4f000000, 0xcf000000, 0x4effffff, 0x5f000000, 0xdf000000, 0x3f7fffef, 0x3f7ffff0};
        constexpr int kN = sizeof esp / sizeof esp[0];
        return deu32((g() & 1) ? esp[g() % kN] : u32());
    }
};

constexpr int kMem = 256;  // floats
alignas(64) float W[kMem];

struct Caso {
    int p[5] = {0, 0, 0, 0, 0};  // offsets (in floats) in the buffer
    float f[5] = {0, 0, 0, 0, 0};
};

long g_total_difs = 0;
long g_n = 400000;

// Scalar with boundaries: in extreme mode, specials or neighbors (ulp) of a mark.
float escalar(Rng& r, float a, float b, std::initializer_list<float> marcos = {}) {
    if (marcos.size() && r.n(r.extremo ? 3 : 16) == 0) {
        const float m = marcos.begin()[r.n(static_cast<int>(marcos.size()))];
        return deu32(bits(m) + static_cast<uint32_t>(r.n(7) - 3));
    }
    if (r.extremo && r.n(2) == 0) return r.especial();
    return r.uni(a, b);
}

void estraga(Rng& r, float* p, int n) {
    if (!r.extremo) return;
    if (r.n(6) == 0) {
        for (int i = 0; i < n; i++) p[i] = r.especial();
    } else {
        for (int k = r.n(4); k > 0; k--) p[r.n(n)] = r.especial();
    }
}

void preenche(Rng& r, float* p, int n, float a, float b) {
    for (int i = 0; i < n; i++) p[i] = r.uni(a, b);
    estraga(r, p, n);
}

void bytes_aleatorios(Rng& r, float* p, int n) {
    for (int i = 0; i < n; i++) p[i] = deu32(r.u32());
}

// eh_float: return is float (NaN x NaN with different bits goes to nan_only).
template <class Gera, class Orig, class Nossa>
void roda(const char* nome, Rng& rng, bool eh_float, Gera gera, Orig o, Nossa nv) {
    long casos = 0, difs = 0, nan_only = 0;
    static float base[kMem], mo[kMem];
    for (long i = 0; i < g_n + g_n / 2; i++) {
        rng.extremo = i >= g_n;
        // random background: flags one write too many or too few
        for (int k = 0; k < kMem; k++) base[k] = rng.uni(-100, 100);
        const Caso x = gera(rng, base);
        std::memcpy(W, base, sizeof W);
        const std::uint64_t ro = o(x);
        std::memcpy(mo, W, sizeof W);
        std::memcpy(W, base, sizeof W);
        const std::uint64_t rn = nv(x);

        bool dif = false, nan = false;
        int onde = -1;
        if (ro != rn) {
            if (eh_float && std::isnan(deu32(static_cast<uint32_t>(ro))) &&
                std::isnan(deu32(static_cast<uint32_t>(rn))))
                nan = true;
            else { dif = true; onde = -2; }
        }
        for (int k = 0; k < kMem; k++) {
            if (bits(mo[k]) == bits(W[k])) continue;
            if (std::isnan(mo[k]) && std::isnan(W[k])) nan = true;
            else { dif = true; onde = k; }
        }
        casos++;
        if (dif) {
            if (difs < 5)
                std::printf("  DIF %s caso=%ld off=%d ret=%llx/%llx f=%08x %08x %08x %08x %08x p=%d %d %d %d %d\n",
                            nome, i, onde, static_cast<unsigned long long>(ro),
                            static_cast<unsigned long long>(rn), bits(x.f[0]), bits(x.f[1]),
                            bits(x.f[2]), bits(x.f[3]), bits(x.f[4]), x.p[0], x.p[1], x.p[2],
                            x.p[3], x.p[4]);
            difs++;
            g_total_difs++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-30s casos=%ld difs=%ld nan_only=%ld\n", nome, casos, difs, nan_only);
}

template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

std::uint64_t ptr(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }
std::uint64_t rf(float x) { return bits(x); }
std::uint64_t ri(int32_t x) { return static_cast<uint32_t>(x); }

float* F(int off) { return W + off; }
uint8_t* B(int off, int desl = 0) { return reinterpret_cast<uint8_t*>(W + off) + desl; }

// ---- generators ----

// output over the input (exact or shifted) in part of the cases
int saida(Rng& r, int longe, int entrada, int n) {
    switch (r.n(6)) {
        case 0: return entrada;
        case 1: return entrada + r.n(2 * n + 1) - n;
        default: return longe;
    }
}

constexpr float kPiF = 3.14159274f, kDoisPiF = 6.28318548f;

void uianim_gera(Rng& r, float* m, Caso& x) {
    constexpr int CUR = 0, NOS = 16, CHV = 80, SAI = 160, kMax = 8;
    const int n = 1 + r.n(kMax);
    int ordem[kMax];
    for (int i = 0; i < kMax; i++) ordem[i] = i;
    std::shuffle(ordem, ordem + kMax, r.g);  // nodes out of order in memory

    float tempos[kMax];
    const float amp = r.n(2) ? 1.0f : 1000.0f;
    for (int i = 0; i < n; i++) tempos[i] = r.n(5) == 0 ? static_cast<float>(r.n(4)) : r.uni(0, amp);
    if (r.n(10) != 0) std::sort(tempos, tempos + n);
    estraga(r, tempos, n);

    auto no = [&](int i) { return reinterpret_cast<UiNo*>(m + NOS) + ordem[i]; };
    auto no_w = [&](int i) { return reinterpret_cast<const UiNo*>(W + NOS) + ordem[i]; };
    auto chave_w = [&](int i) { return reinterpret_cast<const UiChave*>(W + CHV) + ordem[i]; };
    for (int i = 0; i < n; i++) {
        float* k = m + CHV + 4 * ordem[i];
        k[0] = tempos[i];
        k[1] = deu32(r.n(8) == 0 ? r.u32() : static_cast<uint32_t>(r.n(5)));
        preenche(r, k + 2, 2, -100, 100);
        UiNo nn{chave_w(i), i ? no_w(i - 1) : nullptr, i + 1 < n ? no_w(i + 1) : nullptr};
        std::memcpy(static_cast<void*>(no(i)), &nn, sizeof nn);
    }
    UiCurva c{r.u32(), no_w(0), no_w(n - 1), r.n(16) == 0 ? 0 : n};
    std::memcpy(m + CUR, &c, sizeof c);

    const float a = tempos[r.n(n)], b = tempos[r.n(n)];
    switch (r.n(8)) {
        case 0: x.f[0] = a; break;
        case 1: x.f[0] = deu32(bits(a) + static_cast<uint32_t>(r.n(33) - 16)); break;
        case 2: x.f[0] = r.uni(-amp, 2 * amp); break;
        case 3: x.f[0] = r.extremo ? r.especial() : a; break;
        default: x.f[0] = a + (b - a) * r.uni(0, 1); break;
    }
    x.p[0] = CUR;
    x.p[1] = r.n(5) == 0 ? CHV + r.n(4 * kMax - 1) : SAI;  // out over the keys
}

void run(std::uint64_t seed) {
    Rng rng(seed);

    // ---- f32 (f32) ----
    auto unario = [&](const char* nome, std::uint64_t va, float (*nv)(float) noexcept) {
        auto o = orig<float(MS*)(float)>(va);
        roda(nome, rng, true,
             [](Rng& r, float*) {
                 Caso x;
                 x.f[0] = r.n(8) == 0 ? r.uni(-4, 4)
                                      : escalar(r, -1, 1, {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, 1e-7f});
                 return x;
             },
             [=](const Caso& x) { return rf(o(x.f[0])); },
             [=](const Caso& x) { return rf(nv(x.f[0])); });
    };
    unario("acos_aprox_0_1", 0x14017d990, acos_aprox_0_1);
    unario("acos_aprox", 0x14017d510, acos_aprox);
    unario("asin_aprox_0_2pi", 0x14017d550, asin_aprox_0_2pi);

    {
        auto o = orig<float(MS*)(float, float)>(0x14018c450);
        roda("angulo_distancia", rng, true,
             [](Rng& r, float*) {
                 Caso x;
                 const float m = r.n(4) == 0 ? 200.0f : 7.0f;
                 x.f[0] = escalar(r, -m, m, {0.0f, kPiF, -kPiF, kDoisPiF, -kDoisPiF});
                 x.f[1] = r.n(6) == 0
                              ? x.f[0] + static_cast<float>(r.n(33) - 16) * kPiF
                              : escalar(r, -m, m, {0.0f, kPiF, -kPiF, kDoisPiF, -kDoisPiF});
                 return x;
             },
             [=](const Caso& x) { return rf(o(x.f[0], x.f[1])); },
             [=](const Caso& x) { return rf(angulo_distancia(x.f[0], x.f[1])); });
    }
    {
        auto o = orig<int32_t(MS*)(const int32_t*, const int32_t*, float)>(0x1401e7250);
        auto I = [](int off) { return reinterpret_cast<const int32_t*>(W + off); };
        roda("lerp_i32", rng, false,
             [](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = 8;
                 x.p[1] = r.n(16) == 0 ? 8 : 9;
                 const int modo = r.n(4);
                 for (int i = 8; i < 10; i++) {
                     const uint32_t v = modo == 0   ? r.u32()
                                        : modo == 1 ? static_cast<uint32_t>(r.n(17) - 8)
                                        : modo == 2 ? static_cast<uint32_t>(r.n(33000000) - 16500000)
                                                    : static_cast<uint32_t>(r.n(2001) - 1000);
                     m[i] = deu32(v);
                 }
                 x.f[0] = r.n(4) == 0 ? static_cast<float>(r.n(9) - 4) * 0.5f
                                      : escalar(r, -2, 3, {0.0f, -0.0f, 0.5f, -0.5f, 1.0f});
                 return x;
             },
             [=](const Caso& x) { return ri(o(I(x.p[0]), I(x.p[1]), x.f[0])); },
             [=](const Caso& x) { return ri(lerp_i32(I(x.p[0]), I(x.p[1]), x.f[0])); });
    }
    {
        auto o = orig<float(MS*)(float, float, float, float, float)>(0x1404d2b60);
        roda("resolve_quadratica", rng, true,
             [](Rng& r, float*) {
                 Caso x;
                 for (int i = 0; i < 4; i++) x.f[i] = escalar(r, -10, 10, {0.0f, 1.0f});
                 x.f[4] = r.n(3) == 0 ? escalar(r, -1e-5f, 1e-5f, {0.0f, 1e-6f})
                                      : escalar(r, -10, 10, {0.0f, 1e-6f, 1.0f});
                 return x;
             },
             [=](const Caso& x) { return rf(o(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4])); },
             [](const Caso& x) { return rf(resolve_quadratica(x.f[0], x.f[1], x.f[2], x.f[3], x.f[4])); });
    }

    // ---- float -> i32 fields ----
    constexpr int OBJ = 32, V = 64;
    auto valor = [](Rng& r) {
        switch (r.n(4)) {
            case 0: return escalar(r, -3e7f, 3e7f, {21474836.0f, -21474836.0f});
            case 1: return escalar(r, -3e6f, 3e6f, {2147483.5f, -2147483.5f});
            default: return escalar(r, -1000, 1000, {0.0f, -0.0f});
        }
    };
    {
        auto o = orig<void(MS*)(void*, float)>(0x14039bd50);
        roda("tempo_para_i32_x100", rng, false,
             [=](Rng& r, float*) { Caso x; x.p[0] = OBJ; x.f[0] = valor(r); return x; },
             [=](const Caso& x) -> std::uint64_t { o(F(x.p[0]), x.f[0]); return 0; },
             [](const Caso& x) -> std::uint64_t { tempo_para_i32_x100(F(x.p[0]), x.f[0]); return 0; });
    }
    auto vec_i32 = [&](const char* nome, std::uint64_t va,
                       void (*nv)(void*, const float*) noexcept, int n) {
        auto o = orig<void(MS*)(void*, const float*)>(va);
        roda(nome, rng, false,
             [=](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = OBJ;
                 // in part of the cases the vector falls over the object fields (and the flag at +8)
                 x.p[1] = r.n(4) == 0 ? OBJ + r.n(12) : V;
                 for (int i = 0; i < n; i++) m[x.p[1] + i] = valor(r);
                 m[OBJ + 2] = deu32(r.u32());
                 return x;
             },
             [=](const Caso& x) -> std::uint64_t { o(F(x.p[0]), F(x.p[1])); return 0; },
             [=](const Caso& x) -> std::uint64_t { nv(F(x.p[0]), F(x.p[1])); return 0; });
    };
    vec_i32("vec4_para_i32_x1000", 0x14039bd80, vec4_para_i32_x1000, 4);
    vec_i32("vec2_para_i32_x1000", 0x14039be20, vec2_para_i32_x1000, 2);

    // ---- color / vertex ----
    constexpr int E = 32, S = 64;
    {
        auto o = orig<void(MS*)(uint8_t*, const float*)>(0x1403a3410);
        roda("cor_f32_para_rgba8", rng, false,
             [](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = E;
                 x.p[1] = r.n(4) == 0 ? E + r.n(5) - 1 : S;
                 x.p[2] = r.n(4);  // output misalignment
                 for (int i = 0; i < 4; i++)
                     m[E + i] = r.n(4) == 0
                                    ? (static_cast<float>(r.n(256)) + 0.5f) / 255.0f
                                    : escalar(r, -0.2f, 1.2f, {0.0f, -0.0f, 1.0f});
                 return x;
             },
             [=](const Caso& x) -> std::uint64_t { o(B(x.p[1], x.p[2]), F(x.p[0])); return 0; },
             [](const Caso& x) -> std::uint64_t { cor_f32_para_rgba8(B(x.p[1], x.p[2]), F(x.p[0])); return 0; });
    }
    auto decod = [&](const char* nome, std::uint64_t va,
                     float* (*nv)(float*, const uint8_t*) noexcept) {
        auto o = orig<float*(MS*)(float*, const uint8_t*)>(va);
        roda(nome, rng, false,
             [](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = E;
                 x.p[1] = saida(r, S, E, 3);
                 x.p[2] = r.n(4);  // input misalignment
                 bytes_aleatorios(r, m + E, 2);
                 return x;
             },
             [=](const Caso& x) { return ptr(o(F(x.p[1]), B(x.p[0], x.p[2]))); },
             [=](const Caso& x) { return ptr(nv(F(x.p[1]), B(x.p[0], x.p[2]))); });
    };
    decod("decod_normal_u8x3", 0x1401a9020, decod_normal_u8x3);
    decod("decod_uv_u16x2_64", 0x1401a9090, decod_uv_u16x2_64);
    decod("decod_uv_u16x2_4", 0x1401a9100, decod_uv_u16x2_4);

    auto codif = [&](const char* nome, std::uint64_t va,
                     uint32_t* (*nv)(uint32_t*, const float*) noexcept, float amp,
                     float passo) {
        auto o = orig<uint32_t*(MS*)(uint32_t*, const float*)>(va);
        roda(nome, rng, false,
             [=](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = E;
                 x.p[1] = saida(r, S, E, 3);
                 for (int i = 0; i < 3; i++)
                     m[E + i] = r.n(4) == 0
                                    ? static_cast<float>(r.n(2001) - 1000) * passo
                                    : escalar(r, -amp, amp, {0.0f, -1.0f, 1.0f, -64.0f, 63.99f});
                 return x;
             },
             [=](const Caso& x) { return ptr(o(reinterpret_cast<uint32_t*>(F(x.p[1])), F(x.p[0]))); },
             [=](const Caso& x) { return ptr(nv(reinterpret_cast<uint32_t*>(F(x.p[1])), F(x.p[0]))); });
    };
    codif("codif_uv_u16x2", 0x1401a9170, codif_uv_u16x2, 70.0f, 1.0f / 512.0f);
    codif("codif_normal_u8x3", 0x1401a91e0, codif_normal_u8x3, 1.2f, 1.0f / 256.0f);

    // ---- geometry ----
    {
        auto o = orig<void(MS*)(const float*, const float*, const float*, const float*, float,
                                float*)>(0x140eb52c0);
        roda("catmull_rom_vec3", rng, false,
             [](Rng& r, float* m) {
                 Caso x;
                 const float amp = r.n(2) ? 1.0f : 5000.0f;
                 for (int i = 0; i < 4; i++) {
                     x.p[i] = 32 + 8 * i;
                     preenche(r, m + x.p[i], 3, -amp, amp);
                 }
                 if (r.n(8) == 0) x.p[r.n(4)] = x.p[r.n(4)];
                 x.p[4] = saida(r, 96, x.p[r.n(4)], 3);
                 x.f[0] = escalar(r, -0.5f, 1.5f, {0.0f, 1.0f, 0.5f});
                 return x;
             },
             [=](const Caso& x) -> std::uint64_t {
                 o(F(x.p[0]), F(x.p[1]), F(x.p[2]), F(x.p[3]), x.f[0], F(x.p[4]));
                 return 0;
             },
             [](const Caso& x) -> std::uint64_t {
                 catmull_rom_vec3(F(x.p[0]), F(x.p[1]), F(x.p[2]), F(x.p[3]), x.f[0], F(x.p[4]));
                 return 0;
             });
    }
    // seg/ray: origin[3], direction[3], length
    auto reta = [](Rng& r, float* s) {
        const float amp = r.n(2) ? 1.0f : 5000.0f;
        preenche(r, s, 3, -amp, amp);
        preenche(r, s + 3, 3, -1, 1);
        if (r.n(12) == 0) s[3] = s[4] = s[5] = 0;
        if (r.n(12) == 0)
            for (int i = 3; i < 6; i++) s[i] = r.uni(-2e-6f, 2e-6f);
        s[6] = r.n(12) == 0 ? 0.0f : escalar(r, -10, amp, {1.0f});
    };
    {
        auto o = orig<float(MS*)(const float*, const float*, float*)>(0x140eb5130);
        roda("ponto_mais_proximo_segmento", rng, true,
             [=](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = 32;
                 x.p[1] = 48;
                 reta(r, m + 32);
                 preenche(r, m + 48, 3, -5000, 5000);
                 if (r.n(3) == 0)  // point next to the segment
                     for (int i = 0; i < 3; i++)
                         m[48 + i] = m[32 + i] + m[35 + i] * m[38] * r.uni(-0.5f, 1.5f);
                 x.p[2] = saida(r, 64, r.n(2) ? x.p[0] : x.p[1], 5);
                 return x;
             },
             [=](const Caso& x) { return rf(o(F(x.p[0]), F(x.p[1]), F(x.p[2]))); },
             [](const Caso& x) { return rf(ponto_mais_proximo_segmento(F(x.p[0]), F(x.p[1]), F(x.p[2]))); });
    }
    {
        auto o = orig<float*(MS*)(const float*, float*)>(0x140eb5220);
        roda("raio_ponto", rng, false,
             [=](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = 32;
                 reta(r, m + 32);
                 x.p[1] = saida(r, 64, x.p[0], 6);
                 return x;
             },
             [=](const Caso& x) { return ptr(o(F(x.p[0]), F(x.p[1]))); },
             [](const Caso& x) { return ptr(raio_ponto(F(x.p[0]), F(x.p[1]))); });
    }
    {
        auto o = orig<int32_t(MS*)(const UiCurva*, float, float*)>(0x1401e88e0);
        auto C = [](int off) { return reinterpret_cast<const UiCurva*>(W + off); };
        roda("uianim_curva_avalia_vec2", rng, false,
             [](Rng& r, float* m) { Caso x; uianim_gera(r, m, x); return x; },
             [=](const Caso& x) { return ri(o(C(x.p[0]), x.f[0], F(x.p[1]))); },
             [=](const Caso& x) { return ri(uianim_curva_avalia_vec2(C(x.p[0]), x.f[0], F(x.p[1]))); });
    }
    {
        auto o = orig<float*(MS*)(const float*, float*, const float*)>(0x140eade80);
        roda("vec3_reflete_plano", rng, false,
             [](Rng& r, float* m) {
                 Caso x;
                 x.p[0] = 32;
                 x.p[1] = 48;
                 const float amp = r.n(2) ? 1.0f : 5000.0f;
                 preenche(r, m + x.p[0], 4, -amp, amp);
                 preenche(r, m + x.p[1], 3, -amp, amp);
                 x.p[2] = saida(r, 64, r.n(2) ? x.p[0] : x.p[1], 4);
                 return x;
             },
             [=](const Caso& x) { return ptr(o(F(x.p[0]), F(x.p[2]), F(x.p[1]))); },
             [](const Caso& x) { return ptr(vec3_reflete_plano(F(x.p[0]), F(x.p[2]), F(x.p[1]))); });
    }
}

}  // namespace

int main(int argc, char** argv) {
    std::uint64_t seed = 1;
    const char* exe = nullptr;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--seed") == 0 && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!exe) exe = argv[i];
        else g_n = std::atol(argv[i]);
    }
    if (!exe || !ar.carrega(exe)) {
        std::fprintf(stderr, "uso: animc_runner <exe> [N] [--seed S] (falha ao carregar o exe)\n");
        return 2;
    }
    run(seed);
    std::printf("seed=%llu total_difs=%ld\n", static_cast<unsigned long long>(seed), g_total_difs);
    return g_total_difs == 0 ? 0 : 1;
}

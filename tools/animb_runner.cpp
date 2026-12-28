// Phase 3 ANIM-2: differential of pose_lerp/transform_aplica against the originals of the
// exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: animb_runner <exe> [N] [--seed S]
//   N common cases per function (default 400000) + N/2 extremes.
//
// Both sides run on the same buffer (same pointers, including overlapping ones);
// the WHOLE buffer and the return pointer are compared.
#include "d3priv/anim_b.hpp"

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

constexpr int kMem = 640;  // floats
// margin of 97 floats before A: out = a - k stays inside the buffer
constexpr int A = 128, B = 320, OUT = 480;

alignas(64) float W[kMem];


struct Caso { int a = A, b = B, out = OUT; float t = 0; };

long g_total_difs = 0;
long g_n = 400000;

// Overlaps out/b with a in part of the cases. n = floats of the structure.
void sobrepoe(Rng& r, Caso& x, int n) {
    if (r.n(16) == 0) x.b = x.a + (r.n(3) == 0 ? r.n(9) - 4 : 0);
    switch (r.n(12)) {
        case 0: x.out = x.a; break;
        case 1: x.out = x.b; break;
        case 2: x.out = x.a + r.n(17) - 8; break;
        case 3: x.out = x.b + r.n(17) - 8; break;
        case 4: x.out = x.a + (r.n(2) ? 1 : -1) * r.n(n); break;
        default: break;
    }
}

float peso(Rng& r) {
    if (r.extremo && r.n(3) == 0) return r.especial();
    switch (r.n(8)) {
        case 0: return 0.0f;
        case 1: return 1.0f;
        case 2: return r.uni(-2, 3);
        default: return r.uni(0, 1);
    }
}

void estraga(Rng& r, float* p, int n) {
    if (r.n(4) == 0) {
        for (int i = 0; i < n; i++) p[i] = r.especial();
    } else {
        for (int k = 1 + r.n(4); k > 0; k--) p[r.n(n)] = r.especial();
    }
}

void transform(Rng& r, float* t) {
    float s = 0;
    for (int i = 0; i < 4; i++) { t[i] = r.uni(-1, 1); s += t[i] * t[i]; }
    s = std::sqrt(s);
    for (int i = 0; i < 4; i++) t[i] /= s;
    const float m = r.n(2) ? 10.0f : 5000.0f;
    for (int i = 4; i < 7; i++) t[i] = r.uni(-m, m);
    t[7] = r.uni(0.01f, 8.0f);
}

Caso gera_pose(Rng& r, float* m, int n) {
    Caso x;
    const float esc = r.n(2) ? 1.0f : 1000.0f;
    for (int i = 0; i < n; i++) {
        m[A + i] = r.uni(-esc, esc);
        m[B + i] = r.uni(-esc, esc);
    }
    if (r.extremo) { estraga(r, m + A, n); estraga(r, m + B, n); }
    x.t = peso(r);
    sobrepoe(r, x, n);
    return x;
}

// in: transform (or point, in the first 3 floats, if ponto).
Caso gera_tf(Rng& r, float* m, bool ponto) {
    Caso x;
    transform(r, m + A);
    transform(r, m + B);
    if (ponto) for (int i = 0; i < 3; i++) m[B + i] = r.uni(-100, 100);
    if (r.extremo) { estraga(r, m + A, 8); estraga(r, m + B, 8); }
    x.t = peso(r);
    sobrepoe(r, x, 8);
    return x;
}

template <class Gera, class Orig, class Nossa>
void roda(const char* nome, Rng& rng, Gera gera, Orig o, Nossa nv) {
    long casos = 0, difs = 0, nan_only = 0;
    static float base[kMem], mo[kMem];
    for (long i = 0; i < g_n + g_n / 2; i++) {
        rng.extremo = i >= g_n;
        // random background: flags one write too many or too few
        for (int k = 0; k < kMem; k++) base[k] = rng.uni(-100, 100);
        const Caso x = gera(rng, base);
        std::memcpy(W, base, sizeof W);
        const std::uintptr_t ro = o(x);
        std::memcpy(mo, W, sizeof W);
        std::memcpy(W, base, sizeof W);
        const std::uintptr_t rn = nv(x);

        bool dif = ro != rn, nan = false;
        int onde = dif ? -2 : -1;
        for (int k = 0; k < kMem; k++) {
            if (bits(mo[k]) == bits(W[k])) continue;
            if (std::isnan(mo[k]) && std::isnan(W[k])) nan = true;
            else { dif = true; onde = k; }
        }
        casos++;
        if (dif) {
            if (difs < 5)
                std::printf("  DIF %s caso=%ld a=%d b=%d out=%d t=%08x off=%d\n", nome, i, x.a, x.b,
                            x.out, bits(x.t), onde);
            difs++;
            g_total_difs++;
        } else if (nan) {
            nan_only++;
        }
    }
    std::printf("%-32s casos=%ld difs=%ld nan_only=%ld\n", nome, casos, difs, nan_only);
}

template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

using FnLerp = void(MS*)(const float*, const float*, float, float*);
using FnAplica = float*(MS*)(const float*, float*, const float*);

using Lerp = void (*)(const float*, const float*, float, float*) noexcept;
using Aplica = float* (*)(const float*, float*, const float*) noexcept;

std::uintptr_t ptr(const float* p) { return reinterpret_cast<std::uintptr_t>(p); }

void run(std::uint64_t seed) {
    Rng rng(seed);

    auto lerp = [&](const char* nome, std::uint64_t va, Lerp nv, auto gera) {
        auto o = orig<FnLerp>(va);
        roda(nome, rng, gera,
             [=](const Caso& x) -> std::uintptr_t { o(W + x.a, W + x.b, x.t, W + x.out); return 0; },
             [=](const Caso& x) -> std::uintptr_t { nv(W + x.a, W + x.b, x.t, W + x.out); return 0; });
    };
    auto pose = [](int n) { return [=](Rng& r, float* m) { return gera_pose(r, m, n); }; };
    lerp("pose_lerp_a", 0x1403a1c40, pose_lerp_a, pose(kPoseA));
    lerp("pose_lerp_b", 0x1403a1e30, pose_lerp_b, pose(kPoseB));
    lerp("pose_lerp_c", 0x1404d2140, pose_lerp_c, pose(kPoseC));
    lerp("transform_interpola_sem_escala", 0x140eac920, transform_interpola_sem_escala,
         [](Rng& r, float* m) { return gera_tf(r, m, false); });

    auto aplica = [&](const char* nome, std::uint64_t va, Aplica nv, bool ponto) {
        auto o = orig<FnAplica>(va);
        roda(nome, rng, [=](Rng& r, float* m) { return gera_tf(r, m, ponto); },
             [=](const Caso& x) { return ptr(o(W + x.a, W + x.out, W + x.b)); },
             [=](const Caso& x) { return ptr(nv(W + x.a, W + x.out, W + x.b)); });
    };
    aplica("transform_aplica_a", 0x1404a6e20, transform_aplica_a, false);
    aplica("transform_aplica_b", 0x1404ad7a0, transform_aplica_b, false);
    aplica("transform_aplica_ponto", 0x1404bf380, transform_aplica_ponto, true);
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
        std::fprintf(stderr, "uso: animb_runner <exe> [N] [--seed S] (falha ao carregar o exe)\n");
        return 2;
    }
    run(seed);
    std::printf("seed=%llu total_difs=%ld\n", static_cast<unsigned long long>(seed), g_total_difs);
    return g_total_difs == 0 ? 0 : 1;
}

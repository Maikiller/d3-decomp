// Phase 3 ANIM-1: differential of the 22 curve/color/time leaves against the originals
// of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: anima_runner <exe> [N] [--seed S]
//   N common+directed cases per function (default 400000) + N/2 extremes.
// Compile (from the root): g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno
//   -Iinclude tools/anima_runner.cpp src/portable/anim_a.cpp
//
// Each case builds a single buffer (Curva, keys, Cache, Tempo, outputs). Both
// sides run AT THE SAME address (the Curva holds a pointer) and the WHOLE buffer is
// compared, together with the return.
#include "d3priv/anim_a.hpp"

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

constexpr int kMem = 1024;
// offsets in the buffer
constexpr int CUR = 0, CACHE = 64, TEMPO = 96, O1 = 128, O2 = 160, FRAC = 192, VA = 224, VB = 256;
constexpr int KEYS = 512;  // 128-byte margin before (key -1)

alignas(64) uint8_t W[kMem];

void poe(uint8_t* m, int off, float x) { std::memcpy(m + off, &x, 4); }
void poei(uint8_t* m, int off, int32_t x) { std::memcpy(m + off, &x, 4); }
float lef(const uint8_t* m, int off) { float x; std::memcpy(&x, m + off, 4); return x; }

enum class Val { F32, COR, I32 };

struct Caso {
    float t = 0, frac = 0, k = 0;
    int a = 0, b = 0, c = 0, d = 0;  // offsets (cases without curve)
    uint32_t u = 0;
};

// Builds the Curva with n keys of sorted times and picks a t.
int curva(Rng& r, uint8_t* m, int stride, Val tipo, Caso& x, int nmin) {
    int n = r.n(16) == 0 ? 0 : 1 + r.n(16);
    if (n < nmin) n = nmin;
    float tempos[18];
    const float esc = r.n(4) == 0 ? 1000.0f : 1.0f;
    float acc = r.n(3) == 0 ? 0.0f : r.uni(-0.2f, 0.3f) * esc;
    tempos[0] = acc - r.uni(0, 0.2f) * esc;  // key -1
    for (int i = 0; i <= n; i++) {
        tempos[i + 1] = acc;
        if (r.n(10) != 0) acc += r.uni(0, 0.25f) * esc;  // sometimes equal time
    }
    auto valor = [&](int off) {
        if (tipo == Val::F32) poe(m, off, r.uni(-100, 100));
        else if (tipo == Val::COR) poei(m, off, static_cast<int32_t>(r.u32()));
        else {
            const int e = r.n(4);
            poei(m, off, e == 0 ? static_cast<int32_t>(r.u32())
                                : e == 1 ? r.n(2000001) - 1000000 : r.n(1001) - 500);
        }
    };
    for (int i = -1; i <= n; i++) {
        const int base = KEYS + i * stride;
        for (int o = 0; o < stride - 4; o += 4) valor(base + o);
        poe(m, base + stride - 4, tempos[i + 1]);
    }
    Curva cv{};
    cv.n = n;
    cv.inicio_laco = r.uni(0, 1);
    cv.fim_laco = r.uni(0, 1);
    cv.chaves = W + KEYS;
    std::memcpy(m + CUR, &cv, sizeof cv);

    const float ini = tempos[1], fim = tempos[std::max(n, 1)];
    switch (r.n(10)) {
        case 0: x.t = ini - r.uni(0, 1) * esc; break;                  // before (-1)
        case 1: x.t = fim + r.uni(0, 1) * esc; break;                  // after
        case 2: x.t = tempos[1 + r.n(std::max(n, 1))]; break;          // on top of a key
        case 3: x.t = std::nextafter(tempos[1 + r.n(std::max(n, 1))], r.n(2) ? 1e30f : -1e30f); break;
        default: x.t = r.uni(ini, std::max(ini, fim) + 1e-3f); break;
    }
    x.frac = r.n(8) == 0 ? static_cast<float>(r.n(2)) : r.uni(0, 1);
    for (int i = 0; i < 3; i++) poe(m, FRAC + 4 * i, r.n(8) == 0 ? static_cast<float>(r.n(2)) : r.uni(0, 1));

    if (r.extremo) {
        if (r.n(2)) x.t = r.especial();
        if (r.n(2)) x.frac = r.especial();
        if (r.n(2)) poe(m, FRAC + 4 * r.n(3), r.especial());
        const int palavras = (n + 2) * stride / 4;
        for (int q = r.n(6); q > 0; q--)
            poe(m, KEYS - stride + 4 * r.n(palavras), r.especial());
    }

    CacheCurva h;
    h.idx = r.n(n + 1) - 1;  // [-1, n-1]
    h.t = r.n(4) == 0 ? x.t : (h.idx >= 0 ? tempos[h.idx + 1] : ini - 0.1f * esc);
    if (r.n(4) == 0) h.t = r.uni(ini - 0.5f * esc, fim + 0.5f * esc);
    if (r.extremo && r.n(4) == 0) h.t = r.especial();
    std::memcpy(m + CACHE, &h, sizeof h);
    return n;
}

struct Stats { long casos = 0, difs = 0, nan_only = 0; };
long g_total_difs = 0;
long g_n = 400000;

// nan_ok: outputs/return are float; different NaN contents count separately.
template <class Gera, class Orig, class Nossa>
void roda(const char* nome, Rng& rng, bool nan_ok, Gera gera, Orig o, Nossa nv) {
    Stats s;
    static uint8_t base[kMem], mo[kMem];
    for (long i = 0; i < g_n + g_n / 2; i++) {
        rng.extremo = i >= g_n;
        for (int k = 0; k < kMem; k += 4) poei(base, k, static_cast<int32_t>(rng.u32()));
        const Caso x = gera(rng, base);
        std::memcpy(W, base, kMem);
        const uint32_t ro = o(x);
        std::memcpy(mo, W, kMem);
        std::memcpy(W, base, kMem);
        const uint32_t rn = nv(x);

        bool dif = false, nan = false;
        int onde = -1;
        auto difere = [&](uint32_t a, uint32_t b, int pos) {
            if (a == b) return;
            if (nan_ok && std::isnan(deu32(a)) && std::isnan(deu32(b))) nan = true;
            else { dif = true; onde = pos; }
        };
        difere(ro, rn, -2);
        for (int k = 0; k < kMem; k += 4) {
            uint32_t a, b;
            std::memcpy(&a, mo + k, 4);
            std::memcpy(&b, W + k, 4);
            difere(a, b, k);
        }
        s.casos++;
        if (dif) {
            if (s.difs < 5)
                std::printf("  DIF %s caso=%ld t=%08x frac=%08x ret=%08x/%08x off=%d\n", nome, i,
                            bits(x.t), bits(x.frac), ro, rn, onde);
            s.difs++;
            g_total_difs++;
        } else if (nan) {
            s.nan_only++;
        }
    }
    std::printf("%-26s casos=%ld difs=%ld nan_only=%ld\n", nome, s.casos, s.difs, s.nan_only);
}

template <class Fn>
Fn orig(std::uint64_t va) { return reinterpret_cast<Fn>(ar.at(va)); }

const Curva* C() { return reinterpret_cast<const Curva*>(W + CUR); }
CacheCurva* H() { return reinterpret_cast<CacheCurva*>(W + CACHE); }
float* F(int off) { return reinterpret_cast<float*>(W + off); }
int32_t* I(int off) { return reinterpret_cast<int32_t*>(W + off); }
uint8_t* B(int off) { return W + off; }
uint32_t U(int32_t v) { return static_cast<uint32_t>(v); }

using FnRound = int32_t(MS*)(float);
using FnEsc = void(MS*)(float, void*);
using FnAcha = int32_t(MS*)(const void*, float);
using FnAchaC = int32_t(MS*)(const void*, float, void*);
using FnPar = void(MS*)(const void*, float, void*, void*);
using FnFaixa = void(MS*)(const void*, float, float, void*);
using FnAval = void(MS*)(const void*, float, void*);
using FnAvalC = void(MS*)(const void*, float, void*, void*);
using FnVec = void(MS*)(const float*, const float*, const float*, float*);
using FnFVec = void(MS*)(const void*, const float*, float, float*);
using FnLim = void(MS*)(const void*, float*, float*);
using FnTempo = float(MS*)(const void*, const void*);
using FnEnv = int32_t(MS*)(const void*, uint32_t, float*);

float escalar(Rng& r) {
    if (r.extremo) return r.especial();
    switch (r.n(8)) {
        case 0: return static_cast<float>(r.n(33) - 16) + 0.5f;  // middles
        case 1: return std::nextafter(static_cast<float>(r.n(33) - 16) + 0.5f, r.n(2) ? 1e30f : -1e30f);
        case 2: return r.uni(8388000.0f, 8389000.0f) * (r.n(2) ? 1.0f : -1.0f);  // 2^23
        case 3: return r.uni(-3e9f, 3e9f);
        case 4: return r.uni(-4, 4);
        default: return r.uni(-1000, 1000);
    }
}

void gera_curva_acha(Rng& r, uint8_t* m, int stride, Caso& x) {
    const int n = curva(r, m, stride, Val::F32, x, 0);
    if (n == 0 && r.n(2)) poei(m, CUR, -r.n(5));  // n <= 0 reads no keys
}

void run(std::uint64_t seed) {
    Rng rng(seed);

    {
        auto o = orig<FnRound>(0x1401c4820);
        roda("round_f32_i32", rng, false,
             [](Rng& r, uint8_t*) { Caso x; x.t = escalar(r); return x; },
             [=](const Caso& x) { return U(o(x.t)); },
             [](const Caso& x) { return U(round_f32_i32(x.t)); });
    }
    {
        auto o = orig<FnEsc>(0x14057d6c0);
        roda("i32_escala", rng, false,
             [](Rng& r, uint8_t* m) {
                 Caso x;
                 x.k = r.extremo ? r.especial() : r.uni(-4, 4);
                 if (r.n(2)) poei(m, O1, r.n(200001) - 100000);
                 return x;
             },
             [=](const Caso& x) -> uint32_t { o(x.k, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { i32_escala(x.k, I(O1)); return 0; });
    }
    {
        auto o = orig<FnEsc>(0x14057d700);
        roda("cor_escala", rng, false,
             [](Rng& r, uint8_t*) {
                 Caso x;
                 x.k = r.extremo ? r.especial() : r.n(4) == 0 ? 0.5f : r.uni(-1, 3);
                 return x;
             },
             [=](const Caso& x) -> uint32_t { o(x.k, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { cor_escala(x.k, B(O1)); return 0; });
    }

    auto acha = [&](const char* nome, std::uint64_t va, int stride,
                    int32_t (*nv)(const Curva*, float) noexcept) {
        auto o = orig<FnAcha>(va);
        roda(nome, rng, false,
             [=](Rng& r, uint8_t* m) { Caso x; gera_curva_acha(r, m, stride, x); return x; },
             [=](const Caso& x) { return U(o(C(), x.t)); },
             [=](const Caso& x) { return U(nv(C(), x.t)); });
    };
    acha("curva_acha_chave_8", 0x14057da40, 8, curva_acha_chave_8);
    acha("curva_acha_chave_12", 0x14057d9e0, 12, curva_acha_chave_12);
    acha("curva_acha_chave_28", 0x14057da10, 28, curva_acha_chave_28);
    {
        auto o = orig<FnAchaC>(0x14057da70);
        roda("curva_acha_chave_8_cache", rng, false,
             [](Rng& r, uint8_t* m) { Caso x; curva(r, m, 8, Val::F32, x, 0); return x; },
             [=](const Caso& x) { return U(o(C(), x.t, H())); },
             [](const Caso& x) { return U(curva_acha_chave_8_cache(C(), x.t, H())); });
    }

    auto gera = [](int stride, Val tipo, int nmin = 0) {
        return [=](Rng& r, uint8_t* m) { Caso x; curva(r, m, stride, tipo, x, nmin); return x; };
    };
    {
        auto o = orig<FnPar>(0x14057dda0);
        roda("curva_avalia_par", rng, true, gera(12, Val::F32),
             [=](const Caso& x) -> uint32_t { o(C(), x.t, B(O1), B(O2)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_par(C(), x.t, F(O1), F(O2)); return 0; });
    }
    {
        auto o = orig<FnFaixa>(0x14057df60);
        roda("curva_avalia_faixa_f32", rng, true, gera(12, Val::F32),
             [=](const Caso& x) -> uint32_t { o(C(), x.frac, x.t, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_faixa_f32(C(), x.frac, x.t, F(O1)); return 0; });
    }
    {
        auto o = orig<FnFaixa>(0x14057de60);
        roda("curva_avalia_faixa_i32", rng, false, gera(12, Val::I32),
             [=](const Caso& x) -> uint32_t { o(C(), x.frac, x.t, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_faixa_i32(C(), x.frac, x.t, I(O1)); return 0; });
    }
    {
        auto o = orig<FnFaixa>(0x14057e020);
        roda("curva_avalia_faixa_cor", rng, false, gera(12, Val::COR),
             [=](const Caso& x) -> uint32_t { o(C(), x.frac, x.t, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_faixa_cor(C(), x.frac, x.t, B(O1)); return 0; });
    }
    {
        auto o = orig<FnAval>(0x14057e260);
        roda("curva_avalia_f32", rng, true, gera(8, Val::F32),
             [=](const Caso& x) -> uint32_t { o(C(), x.t, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_f32(C(), x.t, F(O1)); return 0; });
    }
    {
        auto o = orig<FnAvalC>(0x14057e2f0);
        roda("curva_avalia_f32_cache", rng, true, gera(8, Val::F32),
             [=](const Caso& x) -> uint32_t { o(C(), x.t, B(O1), H()); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_f32_cache(C(), x.t, F(O1), H()); return 0; });
    }
    {
        auto o = orig<FnAval>(0x14057e380);
        roda("curva_avalia_cor", rng, false, gera(8, Val::COR),
             [=](const Caso& x) -> uint32_t { o(C(), x.t, B(O1)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_cor(C(), x.t, B(O1)); return 0; });
    }
    {
        auto o = orig<FnAvalC>(0x14057e470);
        roda("curva_avalia_cor_cache", rng, false, gera(8, Val::COR),
             [=](const Caso& x) -> uint32_t { o(C(), x.t, B(O1), H()); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_cor_cache(C(), x.t, B(O1), H()); return 0; });
    }
    {
        auto o = orig<FnVec>(0x14057f8d0);
        roda("vec3_lerp_por_eixo", rng, true,
             [](Rng& r, uint8_t* m) {
                 Caso x;
                 for (int off : {VA, VB, FRAC})
                     for (int i = -2; i < 6; i++)
                         poe(m, off + 4 * i, r.extremo && r.n(2) ? r.especial() : r.uni(-100, 100));
                 x.a = VA;
                 x.b = VB;
                 x.c = FRAC;
                 x.d = O1;
                 if (r.n(4) == 0) x.d = (r.n(2) ? VA : VB) + 4 * (r.n(3) == 0 ? r.n(5) - 2 : 0);  // alias
                 if (r.n(16) == 0) x.d = FRAC + 4 * (r.n(5) - 2);
                 if (r.n(16) == 0) x.b = x.a;
                 return x;
             },
             [=](const Caso& x) -> uint32_t { o(F(x.a), F(x.b), F(x.c), F(x.d)); return 0; },
             [](const Caso& x) -> uint32_t { vec3_lerp_por_eixo(F(x.a), F(x.b), F(x.c), F(x.d)); return 0; });
    }
    {
        auto o = orig<FnFVec>(0x14057e570);
        roda("curva_avalia_faixa_vec3", rng, true, gera(28, Val::F32),
             [=](const Caso& x) -> uint32_t { o(C(), F(FRAC), x.t, F(O1)); return 0; },
             [](const Caso& x) -> uint32_t { curva_avalia_faixa_vec3(C(), F(FRAC), x.t, F(O1)); return 0; });
    }
    {
        auto o = orig<FnLim>(0x14057f450);
        roda("curva_vec3_limites", rng, true, gera(28, Val::F32, 1),
             [=](const Caso&) -> uint32_t { o(C(), F(O1), F(O2)); return 0; },
             [](const Caso&) -> uint32_t { curva_vec3_limites(C(), F(O1), F(O2)); return 0; });
    }

    // c->inicio_laco/fim_laco: normal interval, degenerate or "no loop".
    auto gera_laco = [](Rng& r, uint8_t* m, float& ini, float& fim) {
        ini = r.uni(0, 1);
        fim = r.uni(ini, 1);
        switch (r.n(8)) {
            case 0: fim = ini; break;
            case 1: fim = r.uni(0, 1); break;
            case 2: ini = 0; fim = 1.0f; break;  // no loop
            case 3: ini = r.n(2) ? 0.0f : deu32(0x358637bc + r.n(3)); fim = deu32(0x3f7fffee + r.n(3)); break;
            default: break;
        }
        if (r.extremo) {
            if (r.n(3) == 0) ini = r.especial();
            if (r.n(3) == 0) fim = r.especial();
        }
        poe(m, CUR + 4, ini);
        poe(m, CUR + 8, fim);
    };
    {
        auto o = orig<FnTempo>(0x14057f650);
        roda("curva_tempo_ciclo", rng, true,
             [=](Rng& r, uint8_t* m) {
                 float ini, fim;
                 gera_laco(r, m, ini, fim);
                 TempoCurva tp{};
                 for (;;) {
                     tp.modo = r.n(3);
                     tp.periodo = r.n(8) == 0 ? 0 : 1 + r.n(600);
                     tp.t = r.n(2001) - 200;
                     if (r.extremo) {
                         if (r.n(2)) tp.periodo = static_cast<int32_t>(r.u32()) >> r.n(32);
                         if (r.n(2)) tp.t = r.n(4) == 0 ? INT32_MIN + r.n(3) : static_cast<int32_t>(r.u32()) >> r.n(32);
                     }
                     // avoids the only pair that crashes IDIV: INT_MIN / -1
                     const float p = static_cast<float>(tp.periodo);
                     auto tr = [](float v) {
                         return v >= -2147483648.0f && v < 2147483648.0f ? static_cast<int32_t>(v) : INT32_MIN;
                     };
                     const uint32_t com = U(tr(p * ini));
                     if (U(tr(p * fim)) - com == 0xffffffffu && U(tp.t) - com == 0x80000000u) continue;
                     break;
                 }
                 std::memcpy(m + TEMPO, &tp, sizeof tp);
                 return Caso{};
             },
             [=](const Caso&) { return bits(o(C(), W + TEMPO)); },
             [](const Caso&) { return bits(curva_tempo_ciclo(C(), reinterpret_cast<const TempoCurva*>(W + TEMPO))); });
    }
    {
        auto o = orig<FnTempo>(0x14057f770);
        roda("curva_tempo_ciclo_suave", rng, true,
             [=](Rng& r, uint8_t* m) {
                 float ini, fim;
                 gera_laco(r, m, ini, fim);
                 TempoCurvaF tp{};
                 tp.modo = r.n(3);
                 tp.periodo = r.n(8) == 0 ? (r.n(2) ? 0.0f : deu32(0x3c888888 + r.n(3)))
                                          : r.uni(0.01f, 10.0f);
                 tp.t = r.uni(-2, 30);
                 if (r.n(8) == 0) tp.t = tp.periodo * fim;  // loop edge
                 if (r.extremo) {
                     if (r.n(2)) tp.periodo = r.especial();
                     if (r.n(2)) tp.t = r.especial();
                 }
                 std::memcpy(m + TEMPO, &tp, sizeof tp);
                 return Caso{};
             },
             [=](const Caso&) { return bits(o(C(), W + TEMPO)); },
             [](const Caso&) { return bits(curva_tempo_ciclo_suave(C(), reinterpret_cast<const TempoCurvaF*>(W + TEMPO))); });
    }
    {
        auto o = orig<FnTempo>(0x14057f750);
        roda("curva_fase_mistura", rng, true,
             [=](Rng& r, uint8_t* m) {
                 float ini, fim;
                 gera_laco(r, m, ini, fim);
                 poe(m, TEMPO + 0x10, r.extremo ? r.especial() : r.uni(-1, 2));
                 return Caso{};
             },
             [=](const Caso&) { return bits(o(C(), W + TEMPO)); },
             [](const Caso&) { return bits(curva_fase_mistura(C(), reinterpret_cast<const TempoCurva*>(W + TEMPO))); });
    }
    {
        auto o = orig<FnEnv>(0x1401e2a10);
        roda("envelope_fase", rng, true,
             [](Rng& r, uint8_t* m) {
                 Caso x;
                 uint32_t v[3];
                 for (auto& a : v) a = r.extremo ? r.u32() >> r.n(32) : static_cast<uint32_t>(r.n(1000));
                 if (r.n(4) != 0) std::sort(v, v + 3);  // 1/4 out of order
                 if (r.n(8) == 0) v[r.n(2)] = v[2];
                 std::memcpy(m + VA, v, sizeof v);
                 x.u = r.extremo ? r.u32() >> r.n(32) : static_cast<uint32_t>(r.n(1200));
                 if (r.n(4) == 0) x.u = v[r.n(3)] + static_cast<uint32_t>(r.n(3) - 1);
                 return x;
             },
             [=](const Caso& x) { return U(o(W + VA, x.u, F(O1))); },
             [](const Caso& x) {
                 return U(envelope_fase(reinterpret_cast<const uint32_t*>(W + VA), x.u, F(O1)));
             });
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
        std::fprintf(stderr, "uso: anima_runner <exe> [N] [--seed S] (falha ao carregar o exe)\n");
        return 2;
    }
    run(seed);
    std::printf("seed=%llu total_difs=%ld\n", static_cast<unsigned long long>(seed), g_total_difs);
    return g_total_difs == 0 ? 0 : 1;
}

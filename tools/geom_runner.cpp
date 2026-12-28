// Frente geom: diferencial das puras de 0x8e0000-0x8fffff contra as originais do exe
// mapeado em 0x140000000 (ms_abi + mmap). Copia adaptada de tools/utila_runner.cpp.
// Uso: geom_runner <exe> [N] [--seed S] [--so <trecho-do-nome>]
#include "d3priv/geom.hpp"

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
    int p[24];  // palavras que contem ponteiro (guardado como deslocamento em bytes)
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

// ---- geradores ----
void bytes_rand(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, r.n(16) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
// float no dominio; nos extremos troca alguns por especiais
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
        case 2: return r.g();  // inclui o bit 63
        case 3: return ~0ull - static_cast<u64>(r.n(3));
        default: return static_cast<u64>(r.n(100000));
    }
}

// ---- geradores da frente geom ----
u32 poucos(Rng& r) {
    static const u32 v[] = {0, 1, 2, 3, 6, 7, 255, 256, 0x23, 0x80, 0xffffffffu};
    return r.n(4) == 0 ? r.w() : v[r.n(11)];
}
void lixo(Rng& r, float* m, Args& x, int palavras) {
    x.usado = palavras;
    for (int k = 0; k < palavras; k++) poe(m, k, r.w());
}
// struct de variante (0x28 bytes) em palavra p
void variante(Rng& r, float* m, int p) {
    for (int k = 0; k < 16; k++) poe(m, p + k, r.w());
    u64 q = (static_cast<u64>(r.n(4)) << 56) | (r.n(2) ? 0ull : (r.g() & 0x00ffffffffffffffull));
    if (r.n(5) == 0) q = r.g();
    if (r.n(6) == 0) q = 0;
    poe(m, p + 6, q);                                   // +0x18
    if (r.n(3) == 0) poe(m, p + 6, poucos(r));          // +0x18 u32
    if (r.n(3) == 0) poe(m, p + 7, r.n(2) ? static_cast<u32>(r.n(4) << 24) : poucos(r));  // +0x1c
    poe(m, p + 8, poucos(r));                           // +0x20
    poe(m, p + 9, r.n(3) == 0 ? r.w() : (r.n(2) ? 0u : poucos(r)));      // +0x24
}
// retangulo + varredura: circ@0 delta@4 dir@8 mn@12 mx@16 t@20 out@24
void cena2d(Rng& r, float* m, Args& x) {
    const float x0 = fv(r, -10, 10), y0 = fv(r, -10, 10);
    const float wx = fv(r, 0, r.n(4) == 0 ? 2.0f : 20.0f), wy = fv(r, 0, r.n(4) == 0 ? 2.0f : 20.0f);
    m[12] = x0; m[13] = y0; m[16] = x0 + wx; m[17] = y0 + wy;
    const float raio = fv(r, 0, r.n(4) == 0 ? 8.0f : 3.0f);
    float cx = x0 + wx * r.uni(-1, 2), cy = y0 + wy * r.uni(-1, 2);
    if (r.n(4) == 0) { cx = x0 + r.uni(-4, 4); cy = y0 + r.uni(-4, 4); }
    const float tx = x0 + wx * r.uni(-0.3f, 1.3f), ty = y0 + wy * r.uni(-0.3f, 1.3f);
    const float k = r.uni(0.2f, 2.5f);
    float dx = (tx - cx) * k, dy = (ty - cy) * k;
    if (r.n(10) == 0) dx = 0.0f;
    if (r.n(10) == 0) dy = 0.0f;
    if (r.extremo && r.n(6) == 0) { dx = r.especial(); }
    m[0] = cx; m[1] = cy; m[2] = raio; m[4] = dx; m[5] = dy;
    const float len = std::sqrt(dx * dx + dy * dy);
    m[8] = len > 0 ? dx / len : 0.0f;
    m[9] = len > 0 ? dy / len : 0.0f;
    x.f[0] = r.n(10) == 0 ? fv(r, -1e-6f, 2e-6f) : (r.n(5) == 0 ? fv(r, 0, 30) : len);
    if (r.n(8) == 0) {  // inteiros: chegada exata na borda (t == 1) e empates
        for (int k : {0, 1, 2, 4, 5, 12, 13, 16, 17}) m[k] = std::nearbyint(m[k]);
        if (r.n(2)) m[4] = (r.n(2) ? m[12] - m[2] : m[16] + m[2]) - m[0];
        else m[5] = (r.n(2) ? m[13] - m[2] : m[17] + m[2]) - m[1];
        if (r.n(2)) m[2] = 0.0f;
    }
    static const u32 masc[] = {0, 0xf000, 0x1000, 0x2000, 0x4000, 0x8000, 0x3000, 0xc000};
    x.a = static_cast<int>(r.n(2) ? masc[r.n(8)] : (r.w() & 0xffff));
}

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define W(k) (m + (k))

// void f(void*) sobre lixo aleatorio
#define ZERA(NOME, VA, PAL)                                                                  \
    roda(#NOME, N, seed, [](Rng& r, float* m, Args& x) { lixo(r, m, x, PAL); },              \
         [](float* m, const Args&) -> u64 { typedef MS void (*T)(void*);                     \
             ORIG(T, VA)(m); return 0; },                                                    \
         [](float* m, const Args&) -> u64 { NOME(m); return 0; }, ESTRITO)
// void* f(void*): devolve o proprio ponteiro
#define CTOR(NOME, VA, PAL)                                                                  \
    roda(#NOME, N, seed, [](Rng& r, float* m, Args& x) { lixo(r, m, x, PAL); },              \
         [](float* m, const Args&) -> u64 { typedef MS char* (*T)(void*);                    \
             return ORIG(T, VA)(m) - reinterpret_cast<char*>(m) + 1; },                      \
         [](float* m, const Args&) -> u64 {                                                  \
             return static_cast<char*>(NOME(m)) - reinterpret_cast<char*>(m) + 1; }, ESTRITO)
// u8 f(const void* src, void* dst)
#define VAR2(NOME, VA)                                                                       \
    roda(#NOME, N, seed,                                                                     \
         [](Rng& r, float* m, Args& x) { x.usado = 48; variante(r, m, 0); variante(r, m, 16); \
             x.a = r.n(6) == 0 ? 0 : 16; },                                                  \
         [](float* m, const Args& x) -> u64 { typedef MS u8 (*T)(const void*, void*);        \
             return ORIG(T, VA)(m, W(x.a)); },                                               \
         [](float* m, const Args& x) -> u64 { return NOME(m, W(x.a)); }, ESTRITO)
// u8 f(const void*)
#define VAR1(NOME, APELIDO, VA)                                                              \
    roda(APELIDO, N, seed, [](Rng& r, float* m, Args& x) { x.usado = 16; variante(r, m, 0); }, \
         [](float* m, const Args&) -> u64 { typedef MS u8 (*T)(const void*);                 \
             return ORIG(T, VA)(m); },                                                       \
         [](float* m, const Args&) -> u64 { return NOME(m); }, ESTRITO)
// u8 f(const void*, u64* out), v pode ser nulo
#define CAMPO(NOME, VA)                                                                      \
    roda(#NOME, N, seed,                                                                     \
         [](Rng& r, float* m, Args& x) { x.usado = 32; variante(r, m, 0);                    \
             for (int k = 16; k < 32; k++) poe(m, k, r.w());                                 \
             poe(m, 4, r.n(2) ? r.w() : poucos(r)); x.a = r.n(16) == 0;                      \
             x.b = r.n(6) == 0 ? 6 : 24; },                                                  \
         [](float* m, const Args& x) -> u64 { typedef MS u8 (*T)(const void*, void*);        \
             return ORIG(T, VA)(x.a ? nullptr : m, W(x.b)); },                               \
         [](float* m, const Args& x) -> u64 {                                                \
             return NOME(x.a ? nullptr : m, reinterpret_cast<std::uint64_t*>(W(x.b))); }, ESTRITO)

void testes(long N, u64 seed) {
    using namespace d3priv;
    using F = float;
    // ---- geometria ----
    {
        typedef MS i32 (*T)(const void*, void*, void*, const void*, const void*, const F*, F,
                            const F*, i32, const F*, i32, F, F, F*);
        // A@0 B@8 pos@24 w@28 v@32 out@36 obj@64
        roda("circulo_contra_caixa_orientada", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 280;
                 float* o = m + 64;
                 const float ang = r.uni(-3.2f, 3.2f);
                 float q[4] = {0, 0, std::sin(ang / 2), std::cos(ang / 2)};
                 if (r.n(5) == 0) for (int i = 0; i < 4; i++) q[i] = fv(r, -1, 1);
                 const float tx = fv(r, -20, 20), ty = fv(r, -20, 20), tz = fv(r, -2, 2);
                 const float ex = fv(r, 0.1f, 5), ey = fv(r, 0.1f, 5);
                 for (int i = 0; i < 4; i++) o[0x2e0 / 4 + i] = q[i];
                 o[0x2f0 / 4] = tx; o[0x2f4 / 4] = ty; o[0x2f8 / 4] = tz;
                 o[0x2fc / 4] = ex; o[0x300 / 4] = ey;
                 const float raio = fv(r, 0, 2);
                 const float c = std::cos(ang), s = std::sin(ang);
                 auto mundo = [&](float* p) {
                     float lx = (ex + raio) * r.uni(-2.5f, 2.5f), ly = (ey + raio) * r.uni(-2.5f, 2.5f);
                     if (r.n(3) == 0) lx *= 0.3f;
                     if (r.n(3) == 0) ly *= 0.3f;
                     p[0] = c * lx - s * ly + tx;
                     p[1] = s * lx + c * ly + ty;
                 };
                 mundo(m + 24); m[26] = fv(r, -2, 2);
                 mundo(m + 28);
                 if (r.n(3) == 0) { m[28] = m[24] + r.uni(-1, 1); m[29] = m[25] + r.uni(-1, 1); }
                 mundo(o + 0xd8 / 4);
                 if (r.n(10) == 0) { o[0xd8 / 4] = m[24]; o[0xdc / 4] = m[25]; }
                 o[0xe0 / 4] = fv(r, -2, 2);
                 m[2] = fv(r, 0, 1.5f);
                 if (r.n(8) == 0) m[2] = 1.0f;
                 m[9] = fv(r, -1, 10);                        // B+4
                 vec(r, m, 8 + 11, 2, 1.0f);                  // B+0x2c
                 m[8 + 13] = r.n(3) == 0 ? 0.0f : fv(r, -1, 1);  // B+0x34
                 vec(r, m, 32, 2, 3.0f);
                 if (r.n(10) == 0) { m[32] = fv(r, -1e-6f, 1e-6f); m[33] = fv(r, -1e-6f, 1e-6f); }
                 if (r.n(2)) { m[32] = -m[19] * r.uni(0, 3) + r.uni(-0.3f, 0.3f);
                               m[33] = -m[20] * r.uni(0, 3) + r.uni(-0.3f, 0.3f); }
                 vec(r, m, 36, 2, 3.0f);
                 if (r.n(10) == 0) m[36] = m[37] = 0.0f;
                 x.f[0] = raio;
                 x.f[1] = fv(r, 0, 2);
                 x.f[2] = r.n(12) == 0 ? 0.0f : fv(r, -1, 10);
                 x.a = r.n(2); x.b = r.n(2);
             },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0x1408e4a80)(m, nullptr, nullptr, W(64), W(8), W(24), x.f[0],
                     W(28), x.a, W(32), x.b, x.f[1], x.f[2], W(36))); },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(circulo_contra_caixa_orientada(m, W(64), W(8), W(24), x.f[0], W(28),
                     x.a, W(32), x.b, x.f[1], x.f[2], W(36))); },
             FLOAT);
    }
    {
        typedef MS i32 (*T)(const void*, const void*, const F*, F, i32, u32, i32, F, const F*, F*);
        // A@0 B@8 pos@28 v@32 out@36
        roda("desliza_contra_plano_2d", N, seed,
             [](Rng& r, float* m, Args& x) {
                 m[2] = r.n(8) == 0 ? 1.0f : fv(r, 0, 1.5f);
                 m[9] = fv(r, -1, 10);
                 vec(r, m, 8 + 8, 2, 10.0f);                  // B+0x20
                 vec(r, m, 8 + 11, 2, 1.0f);                  // B+0x2c
                 if (r.n(3)) { const float a = r.uni(-3.2f, 3.2f); m[19] = std::cos(a); m[20] = std::sin(a); }
                 m[21] = r.n(3) == 0 ? 0.0f : fv(r, -1, 1);
                 const float raio = fv(r, 0, 2), k = fv(r, -1, 4);
                 m[28] = m[16] + m[19] * k + r.uni(-1, 1);
                 m[29] = m[17] + m[20] * k + r.uni(-1, 1);
                 vec(r, m, 32, 2, 5.0f);
                 if (r.n(2)) { m[32] = -m[19] * r.uni(0, 3) + r.uni(-0.3f, 0.3f);
                               m[33] = -m[20] * r.uni(0, 3) + r.uni(-0.3f, 0.3f); }
                 if (r.n(10) == 0) m[32] = m[33] = 0.0f;
                 vec(r, m, 36, 2, 3.0f);
                 x.f[0] = raio;
                 x.f[1] = r.n(12) == 0 ? 0.0f : fv(r, -1, 10);
                 x.a = r.n(2); x.b = r.n(2);
                 x.c = static_cast<int>(r.n(8) == 0 ? (r.n(2) ? 0u : r.w()) : static_cast<u32>(1 + r.n(16)));
             },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0x1408e5890)(m, W(8), W(28), x.f[0], x.a,
                     static_cast<u32>(x.c), x.b, x.f[1], W(32), W(36))); },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(desliza_contra_plano_2d(m, W(8), W(28), x.f[0], x.a,
                     static_cast<u32>(x.c), x.b, x.f[1], W(32), W(36))); },
             FLOAT);
    }
    {
        typedef MS void (*T)(void*);
        roda("angulo_oscila", N, seed,
             [](Rng& r, float* m, Args&) {
                 estado_rng(r, m, 1);
                 m[3] = fv(r, -7, 7);
                 if (r.n(5) == 0) m[3] = r.uni(-200, 200);
                 poe<u32>(m, 10, r.n(3) == 0 ? r.w() : static_cast<u32>(r.n(16)));
             },
             [](float* m, const Args&) -> u64 { ORIG(T, 0x1408e72f0)(m); return 0; },
             [](float* m, const Args&) -> u64 { angulo_oscila(m); return 0; }, FLOAT);
    }
    {
        typedef MS i32 (*T)(const F*, const F*, F, const F*, const F*, const F*, std::uint16_t, F*, F*);
        roda("circulo_varre_ret2d", N, seed, cena2d,
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0x1408f47c0)(m, W(4), x.f[0], W(8), W(12), W(16),
                     static_cast<std::uint16_t>(x.a), W(20), W(24))); },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(circulo_varre_ret2d(m, W(4), x.f[0], W(8), W(12), W(16),
                     static_cast<std::uint16_t>(x.a), W(20), W(24))); },
             FLOAT);
    }
    {
        typedef MS i32 (*T)(const F*, const F*, const F*, const F*, F*, F*);
        roda("segmento_ret2d", N, seed, cena2d,
             [](float* m, const Args&) -> u64 {
                 return static_cast<u32>(ORIG(T, 0x1408f4e80)(m, W(4), W(12), W(16), W(20), W(24))); },
             [](float* m, const Args&) -> u64 {
                 return static_cast<u32>(segmento_ret2d(m, W(4), W(12), W(16), W(20), W(24))); },
             FLOAT);
    }
    {
        typedef MS i32 (*T)(const F*, const F*, const F*, const F*, std::uint16_t, F*, F*);
        roda("segmento_ret2d_lados", N, seed, cena2d,
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0x1408f4ed0)(m, W(4), W(12), W(16),
                     static_cast<std::uint16_t>(x.a), W(20), W(24))); },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(segmento_ret2d_lados(m, W(4), W(12), W(16),
                     static_cast<std::uint16_t>(x.a), W(20), W(24))); },
             FLOAT);
    }
    {
        typedef MS void (*T)(F*, const F*);
        roda("obb_aabb", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 4, 1.0f);
                 vec(r, m, 4, 3, 50.0f);
                 vec(r, m, 7, 3, 10.0f);
                 x.a = r.n(6) == 0 ? r.n(10) : 16;
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0x1408f6ef0)(W(x.a), m); return 0; },
             [](float* m, const Args& x) -> u64 { obb_aabb(W(x.a), m); return 0; }, FLOAT);
    }
    // ---- conteineres ----
    {
        // c@0 (+0x108 n, +0x120 slots) it@100 (+0 idx, +8 cur) slots@128
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 320;
            for (int k = 0; k < 320; k++) poe(m, k, r.w());
            const int n = r.n(9);
            poe<std::uint16_t>(m, 66, r.n(10) == 0 ? 0xffff : static_cast<std::uint16_t>(n));
            x.ptr(m, 72, 128);
            for (int k = 0; k < 16; k++)
                poe<i32>(m, 128 + 10 * k, r.n(2) ? -1 : static_cast<i32>(r.n(5)));
            const int i = r.n(11);
            poe<std::uint16_t>(m, 100, r.n(3) == 0 ? 0xffff : static_cast<std::uint16_t>(i));
            x.ptr(m, 102, 128 + 10 * i);
        };
        typedef MS char* (*T)(const void*, void*, void*);
        typedef MS char* (*T2)(const void*, void*);
        auto rel = [](const void* p, float* m) -> u64 {
            return p ? static_cast<u64>(static_cast<const char*>(p) - reinterpret_cast<char*>(m)) : 0;
        };
        static auto s_rel = rel;
        roda("slots_proximo", N, seed, g,
             [](float* m, const Args&) -> u64 { return s_rel(ORIG(T, 0x1408e2ad0)(m, W(100), W(102)), m); },
             [](float* m, const Args&) -> u64 {
                 return s_rel(slots_proximo(m, reinterpret_cast<std::uint16_t*>(W(100)),
                                            reinterpret_cast<std::uint8_t**>(W(102))), m); }, ESTRITO);
        roda("slots_proximo_it", N, seed, g,
             [](float* m, const Args&) -> u64 { return s_rel(ORIG(T2, 0x1408e2b30)(m, W(100)), m); },
             [](float* m, const Args&) -> u64 { return s_rel(slots_proximo_it(m, W(100)), m); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(i32, const void*);
        roda("arvore_tem_chave", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 480;
                 for (int k = 0; k < 480; k++) poe<u32>(m, k, 0);
                 const int nf = r.n(4);
                 for (int f = 0; f < nf; f++) {
                     const int no = 16 + 96 * f;
                     x.ptr(m, f == 0 ? 6 : 16 + 96 * (f - 1) + 0x170 / 4, no);
                     const int nl = r.n(4);
                     for (int k = 0; k < nl; k++) {
                         const int e = 320 + 8 * (4 * f + k);
                         x.ptr(m, k == 0 ? no + 0x118 / 4 : e - 8 + 4, e);
                         poe<i32>(m, e, r.n(12));
                     }
                 }
                 x.a = r.n(12);
             },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(ORIG(T, 0x1408e30e0)(x.a, m)); },
             [](float* m, const Args& x) -> u64 { return static_cast<u32>(arvore_tem_chave(x.a, m)); },
             ESTRITO);
    }
    // ---- zeradores / campos ----
    ZERA(zera_8e1120, 0x1408e1120, 32);
    ZERA(zera_8e1130, 0x1408e1130, 64);
    ZERA(marca_bit1_8e7ad0, 0x1408e7ad0, 16);
    ZERA(zera_8ed860, 0x1408ed860, 24);
    ZERA(zera_8ed880, 0x1408ed880, 32);
    ZERA(zera_8ed8a0, 0x1408ed8a0, 24);
    ZERA(zera_8ed8c0, 0x1408ed8c0, 32);
    ZERA(zera_8f2f50, 0x1408f2f50, 24);
    ZERA(zera_8f2f70, 0x1408f2f70, 24);
    ZERA(inicia_8f51a0, 0x1408f51a0, 16);
    ZERA(inicia_8f6670, 0x1408f6670, 24);
    roda("texto_fixo_inicia", N, seed,
         [](Rng& r, float* m, Args& x) { lixo(r, m, x, 280); x.p[x.np++] = 2; },
         [](float* m, const Args&) -> u64 { typedef MS char* (*T)(void*);
             return ORIG(T, 0x1408f39f0)(m) - reinterpret_cast<char*>(m) + 1; },
         [](float* m, const Args&) -> u64 {
             return static_cast<char*>(texto_fixo_inicia(m)) - reinterpret_cast<char*>(m) + 1; },
         ESTRITO);
    roda("grava_u32_indireto", N, seed,
         [](Rng& r, float* m, Args& x) { lixo(r, m, x, 32); x.ptr(m, 4, 8 + r.n(20)); x.i = r.w(); },
         [](float* m, const Args& x) -> u64 { typedef MS void (*T)(void*, u32);
             ORIG(T, 0x1408f3cd0)(m, static_cast<u32>(x.i)); return 0; },
         [](float* m, const Args& x) -> u64 { grava_u32_indireto(m, static_cast<u32>(x.i)); return 0; },
         ESTRITO);
    {
        auto g = [](Rng& r, float* m, Args& x) { lixo(r, m, x, 32); };
        typedef MS u64 (*T)(const void*);
        typedef MS u32 (*U)(const void*);
        typedef MS u8 (*B)(const void*);
        roda("le_u64_60", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1408f3ce0)(m); },
             [](float* m, const Args&) -> u64 { return le_u64_60(m); }, ESTRITO);
        roda("constante_250", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(U, 0x1408f3cf0)(m); },
             [](float*, const Args&) -> u64 { return constante_250(); }, ESTRITO);
        roda("le_u64_30", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x1408f3d00)(m); },
             [](float* m, const Args&) -> u64 { return le_u64_30(m); }, ESTRITO);
        roda("tem_bits_23", N, seed,
             [](Rng& r, float* m, Args& x) { lixo(r, m, x, 8);
                 if (r.n(2)) poe<u32>(m, 4, (r.w() & ~0xffu) | static_cast<u32>(r.n(2) ? 0x23 : r.n(64))); },
             [](float* m, const Args&) -> u64 { return ORIG(B, 0x1408f5800)(m); },
             [](float* m, const Args&) -> u64 { return tem_bits_23(m); }, ESTRITO);
    }
    {
        auto g = [](Rng& r, float* m, Args& x) { lixo(r, m, x, 16); x.a = static_cast<int>(r.w());
                                                 x.b = static_cast<int>(r.w()); x.i = static_cast<i64>(r.g()); };
        roda("inicia_8f6bf0", N, seed, g,
             [](float* m, const Args& x) -> u64 { typedef MS char* (*T)(void*, u32, u32, u64);
                 return ORIG(T, 0x1408f6bf0)(m, x.a, x.b, x.i) - reinterpret_cast<char*>(m) + 1; },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<char*>(inicia_8f6bf0(m, x.a, x.b, x.i)) - reinterpret_cast<char*>(m) + 1; },
             ESTRITO);
    }
    CTOR(inicia_8f6c10, 0x1408f6c10, 16);
    roda("copia_vec3_raio30", N, seed,
         [](Rng& r, float* m, Args& x) { lixo(r, m, x, 32); x.a = r.n(4) == 0 ? r.n(10) : 16; },
         [](float* m, const Args& x) -> u64 { typedef MS void (*T)(void*, void*, const void*, void*);
             ORIG(T, 0x1408f6e30)(nullptr, nullptr, m, W(x.a)); return 0; },
         [](float* m, const Args& x) -> u64 { copia_vec3_raio30(m, W(x.a)); return 0; }, ESTRITO);
    // ---- construtores ----
    CTOR(constroi_8e8cd0, 0x1408e8cd0, 48);
    CTOR(constroi_8e8da0, 0x1408e8da0, 32);
    CTOR(constroi_8e8e00, 0x1408e8e00, 24);
    CTOR(constroi_8e8e50, 0x1408e8e50, 40);
    CTOR(constroi_8e8eb0, 0x1408e8eb0, 32);
    CTOR(constroi_8e8f10, 0x1408e8f10, 40);
    CTOR(constroi_8ee440, 0x1408ee440, 16);
    CTOR(constroi_8ee490, 0x1408ee490, 24);
    CTOR(constroi_8ef7a0, 0x1408ef7a0, 32);
    CTOR(constroi_8ef7f0, 0x1408ef7f0, 24);
    CTOR(constroi_8ef840, 0x1408ef840, 24);
    CTOR(constroi_8ef890, 0x1408ef890, 24);
    CTOR(constroi_8f52c0, 0x1408f52c0, 24);
    CTOR(constroi_8f5320, 0x1408f5320, 24);
    roda("constroi_8fd4a0", N, seed,
         [](Rng& r, float* m, Args& x) { lixo(r, m, x, 16); x.a = r.n(2) ? r.n(8) : static_cast<int>(r.w()); },
         [](float* m, const Args& x) -> u64 { typedef MS char* (*T)(void*, i32);
             return ORIG(T, 0x1408fd4a0)(m, x.a) - reinterpret_cast<char*>(m) + 1; },
         [](float* m, const Args& x) -> u64 {
             return static_cast<char*>(constroi_8fd4a0(m, x.a)) - reinterpret_cast<char*>(m) + 1; },
         ESTRITO);
    // ---- variante ----
    roda("variante_grava", N, seed,
         [](Rng& r, float* m, Args& x) { x.usado = 16; variante(r, m, 0);
             x.a = static_cast<int>(poucos(r)); x.i = static_cast<i64>(r.g()); x.j = static_cast<i64>(r.g()); },
         [](float* m, const Args& x) -> u64 { typedef MS void (*T)(i32, u64, u64, void*);
             ORIG(T, 0x1408fd280)(x.a, x.i, x.j, m); return 0; },
         [](float* m, const Args& x) -> u64 { variante_grava(x.a, x.i, x.j, m); return 0; }, ESTRITO);
    VAR2(variante_para_tipo1, 0x1408fd2b0);
    VAR2(variante_le_tipo1, 0x1408fd2d0);
    VAR2(variante_para_tipo2, 0x1408fd500);
    VAR2(variante_le_tipo2, 0x1408fd540);
    VAR2(variante_le_tipo2_64, 0x1408fd5b0);
    roda("variante_tipo", N, seed, [](Rng& r, float* m, Args& x) { x.usado = 16; variante(r, m, 0); },
         [](float* m, const Args&) -> u64 { typedef MS u32 (*T)(const void*); return ORIG(T, 0x1408fd620)(m); },
         [](float* m, const Args&) -> u64 { return variante_tipo(m); }, ESTRITO);
    VAR1(variante_vazia, "variante_vazia", 0x1408fd630);
    VAR1(variante_vazia, "variante_vazia_thunk", 0x1408fd670);
    VAR1(ref32_valida, "ref32_valida", 0x1408fd6d0);
    VAR1(ref32_valida, "ref32_valida_thunk", 0x1408fd730);
    VAR1(ref64_valida, "ref64_valida", 0x1408fd6f0);
    CAMPO(campo18_se_bit1, 0x1408fe3e0);
    CAMPO(campo18_se_tipo2, 0x1408fe400);
    CAMPO(campo48_se_bit7, 0x1408fe680);
    CAMPO(campo18_se_tipo6, 0x1408fe6a0);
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

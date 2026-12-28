// nav_a front: differential of the pure functions 0x830000-0x85ffff against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Infra copied from utila_runner.
// Usage: nav_a_runner <exe> [N] [--seed S] [--so <name-fragment>]
//   N cases per function (default 300000) + N/2 extremes.
// Dependencies injected into the IAT: host memset and memcmp (used by the originals).
#include "d3priv/nav_a.hpp"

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

MS void* memset_host(void* p, int c, std::size_t n) { return std::memset(p, c, n); }
MS int memcmp_host(const void* a, const void* b, std::size_t n) { return std::memcmp(a, b, n); }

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
        void* t = reinterpret_cast<void*>(&memset_host);
        std::memcpy(base + 0xfc1e28, &t, sizeof t);  // IAT vcruntime!memset
        t = reinterpret_cast<void*>(&memcmp_host);
        std::memcpy(base + 0xfc1e30, &t, sizeof t);  // IAT vcruntime!memcmp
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
u32 borda(Rng& r) {  // u32 with many small values / limits
    switch (r.n(6)) {
        case 0: return static_cast<u32>(r.n(64));
        case 1: return ~0u - static_cast<u32>(r.n(4));
        case 2: return 0x80000000u + static_cast<u32>(r.n(5)) - 2;
        case 3: return 0;
        default: return r.w();
    }
}
u64 borda64(Rng& r) {
    switch (r.n(5)) {
        case 0: return static_cast<u64>(r.n(100));
        case 1: return ~0ull - static_cast<u64>(r.n(4));
        case 2: return (static_cast<u64>(r.n(4)) << 56) | (static_cast<u64>(borda(r)) << 32) | borda(r);
        default: return r.g();
    }
}
void lixo(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, borda(r));
}
u64 desloc(const void* p, const float* m) {
    return p ? static_cast<u64>(static_cast<const char*>(p) - reinterpret_cast<const char*>(m)) + 1 : 0;
}

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define OR [](float* m, const Args& x) -> u64
#define GEN [](Rng& r, float* m, Args& x)
// void(void*) function that only touches the pointed memory (rcx = buffer)
#define TESTA_INIT(nome, va, fn, gen)                                                            \
    roda(nome, N, seed, gen,                                                                     \
         OR { (void)x; typedef MS void (*T)(void*); ORIG(T, va)(m); return 0; },                 \
         OR { (void)x; fn(m); return 0; }, ESTRITO)

void testes(long N, u64 seed) {
    using namespace d3priv;
    auto g_lixo = GEN { (void)x; lixo(r, m, 0, 128); };

    // ---- containers / slots ----
    {
        typedef MS i32 (*T)(const void*, u32);
        roda("830990 vetor_u32_contem", N, seed,
             GEN {
                 const int n = r.n(3) == 0 ? 0 : r.n(12);
                 x.ptr(m, 2, 32);
                 poe<u64>(m, 4, static_cast<u64>(n));
                 for (int k = 0; k < 16; k++) poe<u32>(m, 32 + k, static_cast<u32>(r.n(16)));
                 x.a = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(16);
             },
             OR { return static_cast<u32>(ORIG(T, 0x140830990)(m, x.a)); },
             OR { return static_cast<u32>(vetor_u32_contem(m, x.a)); }, ESTRITO);
    }
    TESTA_INIT("831ea0 slot20_reinicia", 0x140831ea0, slot20_reinicia, g_lixo);
    auto g_slot = GEN {
        (void)x;
        lixo(r, m, 0, 128);
        for (int k = 0; k < 96; k++)
            if (r.n(3) == 0) poe(m, k, ~0u);
    };
    TESTA_INIT("8314b0 slot58_reinicia", 0x1408314b0, slot58_reinicia, g_slot);
    TESTA_INIT("831580 slot58_inicia", 0x140831580, slot58_inicia, g_slot);
    TESTA_INIT("831db0 slots20_x4_reinicia", 0x140831db0, slots20_x4_reinicia, g_lixo);
    TESTA_INIT("831e00 slots58_x4_reinicia", 0x140831e00, slots58_x4_reinicia, g_slot);
    {
        typedef MS void* (*T)(void*);
        auto g = GEN {
            lixo(r, m, 0, 64);
            x.ptr(m, 6, 8);  // qword +0x18 receives an internal pointer
        };
        roda("8321b0 lista_inicia_48", N, seed, g,
             OR { (void)x; return desloc(ORIG(T, 0x1408321b0)(m), m); },
             OR { (void)x; return desloc(lista_inicia_48(m), m); }, ESTRITO);
        roda("832210 lista_inicia_28", N, seed, g,
             OR { (void)x; return desloc(ORIG(T, 0x140832210)(m), m); },
             OR { (void)x; return desloc(lista_inicia_28(m), m); }, ESTRITO);
        roda("83aed0 cinco_alocadores_inicia", N, seed, g_lixo,
             OR { (void)x; return desloc(ORIG(T, 0x14083aed0)(m), m); },
             OR { (void)x; return desloc(cinco_alocadores_inicia(m), m); }, ESTRITO);
        roda("83ae40 objeto_c4180_inicia", N, seed, g_lixo,
             OR { (void)x; return desloc(ORIG(T, 0x14083ae40)(m), m); },
             OR { (void)x; return desloc(objeto_c4180_inicia(m), m); }, ESTRITO);
        roda("834ec0 trio_inicia", N, seed, g_lixo,
             OR { (void)x; return desloc(ORIG(T, 0x140834ec0)(m), m); },
             OR { (void)x; return desloc(trio_inicia(m), m); }, ESTRITO);
    }
    {
        typedef MS void (*T)(void*, void*);
        roda("83d520 bloco28_inicia", N, seed, g_lixo,
             OR { (void)x; ORIG(T, 0x14083d520)(nullptr, m); return 0; },
             OR { (void)x; bloco28_inicia(m); return 0; }, ESTRITO);
        roda("83d680 blocoC8_inicia", N, seed, g_lixo,
             OR { (void)x; ORIG(T, 0x14083d680)(nullptr, m); return 0; },
             OR { (void)x; blocoC8_inicia(m); return 0; }, ESTRITO);
        roda("834bf0 bloco1e0_inicia", N, seed, GEN { (void)x; lixo(r, m, 0, 128); },
             OR { (void)x; ORIG(T, 0x140834bf0)(nullptr, m); return 0; },
             OR { (void)x; bloco1e0_inicia(m); return 0; }, ESTRITO);
    }
    TESTA_INIT("838f20 bloco88_inicia", 0x140838f20, bloco88_inicia, g_lixo);
    {
        typedef MS void* (*T)(void*, const void*);
        roda("83b5d0 copia_registro_dc", N, seed,
             GEN {
                 lixo(r, m, 0, 200);
                 x.a = r.n(4) == 0 ? r.n(60) : 100;  // source overlapping or not
                 x.b = r.n(4) == 0 ? r.n(60) : 0;
             },
             OR { return desloc(ORIG(T, 0x14083b5d0)(m + x.b, m + x.a), m); },
             OR { return desloc(copia_registro_dc(m + x.b, m + x.a), m); }, ESTRITO);
    }
    {
        typedef MS void (*T)(void*, u64);
        roda("834300 lista_grava_dono", N, seed,
             GEN {
                 lixo(r, m, 0, 160);
                 const int n = 1 + r.n(6);
                 for (int k = 0; k < n; k++) x.ptr(m, 8 + 20 * k + 16, 8 + 20 * ((k + 1) % n));
                 x.ptr(m, 0, 8);
                 x.ptr(m, 2, 8 + 20 * r.n(n));
                 x.i = static_cast<i64>(r.g());
             },
             OR { ORIG(T, 0x140834300)(m, static_cast<u64>(x.i)); return 0; },
             OR { lista_grava_dono(m, static_cast<u64>(x.i)); return 0; }, ESTRITO);
    }
    {
        typedef MS const u8* (*T)(const u8*, const u8*, const void*);
        roda("83fdd0 acha_por_nome", N, seed,
             GEN {
                 // items at [0,60) (10 words), key at 80, texts at 128
                 lixo(r, m, 0, 128);
                 for (int k = 0; k < 96; k++)
                     reinterpret_cast<char*>(m + 128)[k] = static_cast<char>(r.n(3) ? 'a' : 'a' + r.n(2));
                 auto texto = [&](int palavra) {
                     x.ptr(m, palavra, 128);
                     poe<u64>(m, palavra, 128 * 4 + static_cast<u64>(r.n(4)));
                     u64 len = static_cast<u64>(r.n(5));
                     if (r.extremo && r.n(8) == 0) len = 8 + static_cast<u64>(r.n(8));
                     poe<u64>(m, palavra + 2, len);
                 };
                 for (int k = 0; k < 6; k++) texto(10 * k);
                 texto(80);
                 x.a = r.n(7);
             },
             OR { return desloc(ORIG(T, 0x14083fdd0)(em<u8>(m, 0), em<u8>(m, 10 * x.a), m + 80), m); },
             OR { return desloc(acha_por_nome(em<u8>(m, 0), em<u8>(m, 10 * x.a), m + 80), m); },
             ESTRITO);
    }
    {
        typedef MS const void* (*T)(const void*, u64, i32);
        roda("842080 acha_por_chave_e_id", N, seed,
             GEN {
                 lixo(r, m, 0, 256);
                 const int n = r.n(7);
                 x.ptr(m, 6, 16);                              // obj+0x18: array
                 poe<i32>(m, 8, r.n(10) == 0 ? -r.n(5) : n);   // obj+0x20
                 for (int k = 0; k < 6; k++) {
                     const int item = 64 + 16 * k;
                     x.ptr(m, 16 + 2 * k, item);
                     poe<u64>(m, item + 6, static_cast<u64>(r.n(3)));
                     poe<i32>(m, item + 12, r.n(3));
                 }
                 x.i = r.n(3);
                 x.a = r.n(3);
             },
             OR { return desloc(ORIG(T, 0x140842080)(m, x.i, x.a), m); },
             OR { return desloc(acha_por_chave_e_id(m, x.i, x.a), m); }, ESTRITO);
    }
    {
        typedef MS u8 (*T)(const i32*, const i32*, const u32*);
        roda("83f920 todos_bits_ligados", N, seed,
             GEN {
                 for (int k = 0; k < 8; k++) poe<i32>(m, k, r.n(256));
                 for (int k = 0; k < 8; k++) poe<u32>(m, 16 + k, r.n(3) ? ~0u : (r.n(2) ? r.w() : r.w() | r.w() | r.w()));
                 x.a = r.n(9);
             },
             OR { return ORIG(T, 0x14083f920)(em<i32>(m, 0), em<i32>(m, x.a), em<u32>(m, 16)); },
             OR { return todos_bits_ligados(em<i32>(m, 0), em<i32>(m, x.a), em<u32>(m, 16)); }, ESTRITO);
    }
    // ---- grid / geometry ----
    {
        typedef MS i32 (*T)(const i32*, i32, i32);
        roda("837ae0 grade_indice", N, seed,
             GEN {
                 const int w = r.n(20), h = r.n(20);
                 poe<i32>(m, 0, r.n(10) == 0 ? static_cast<i32>(r.w()) : w);
                 poe<i32>(m, 1, r.n(10) == 0 ? static_cast<i32>(r.w()) : h);
                 x.a = r.n(10) == 0 ? static_cast<int>(borda(r)) : r.n(w + 4) - 2;
                 x.b = r.n(10) == 0 ? static_cast<int>(borda(r)) : r.n(h + 4) - 2;
             },
             OR { return static_cast<u32>(ORIG(T, 0x140837ae0)(em<i32>(m, 0), x.a, x.b)); },
             OR { return static_cast<u32>(grade_indice(em<i32>(m, 0), x.a, x.b)); }, ESTRITO);
    }
    {
        typedef MS void (*T)(const i32*, i32, i32*, i32*);
        roda("8384c0 divide_por", N, seed,
             GEN {
                 i32 d = static_cast<i32>(borda(r));
                 if (d == 0 || d == -1) d = 7;
                 poe<i32>(m, 0, d);
                 x.a = static_cast<i32>(borda(r));
                 // overlap remainder == divisor only when the remainder does not become 0/-1
                 const bool sob = r.n(8) == 0 && x.a % d != 0 && x.a % d != -1;
                 x.b = sob ? 0 : 4;
                 x.c = r.n(6) == 0 ? x.b : 8;
             },
             OR { ORIG(T, 0x1408384c0)(em<i32>(m, 0), x.a, em<i32>(m, x.b), em<i32>(m, x.c)); return 0; },
             OR { divide_por(em<i32>(m, 0), x.a, em<i32>(m, x.b), em<i32>(m, x.c)); return 0; }, ESTRITO);
    }
    {
        typedef MS void (*T)(const float*, float*);
        roda("8393e0 celula_ret", N, seed,
             GEN { vec(r, m, 0, 8, 100.0f); x.a = r.n(4) == 0 ? r.n(3) : 16; },
             OR { ORIG(T, 0x1408393e0)(m, m + x.a); return 0; },
             OR { celula_ret(m, m + x.a); return 0; }, FLOAT);
    }
    auto g_cel = GEN {
        (void)x;
        vec(r, m, 0, 3, 100.0f);
        auto coord = [&](float o) {
            static const float d[] = {0.0f, -0.01f, 2.5f, 2.51f};
            float v;
            const int k = r.n(6);
            if (k < 4) {
                v = o + d[k];
                for (int i = r.n(4); i > 0; i--) v = std::nextafter(v, r.n(2) ? 1e9f : -1e9f);
            } else v = k == 4 ? o + r.uni(-1.0f, 4.0f) : fv(r, -100, 100);
            if (r.extremo && r.n(5) == 0) v = r.especial();
            return v;
        };
        m[16] = coord(m[0]);
        m[17] = coord(m[1]);
        m[18] = fv(r, -100, 100);
    };
    {
        typedef MS i32 (*T)(const float*, const float*);
        roda("839360 celula_contem", N, seed, g_cel,
             OR { (void)x; return static_cast<u32>(ORIG(T, 0x140839360)(m, m + 16)); },
             OR { (void)x; return static_cast<u32>(celula_contem(m, m + 16)); }, ESTRITO);
    }
    {
        typedef MS void (*T)(const float*, float*);
        roda("839a80 celula_prende", N, seed, g_cel,
             OR { (void)x; ORIG(T, 0x140839a80)(m, m + 16); return 0; },
             OR { (void)x; celula_prende(m, m + 16); return 0; }, FLOAT);
    }
    {
        typedef MS i32 (*T)(const float*, const float*, float*, float*);
        roda("8399b0 raio_quad", N, seed,
             GEN {
                 // quadrilateral near the plane z=0; ray coming from above
                 static const float q[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
                 for (int k = 0; k < 4; k++) {
                     m[3 * k] = q[k][0] * r.uni(0.2f, 3.0f) + r.uni(-0.5f, 0.5f);
                     m[3 * k + 1] = q[k][1] * r.uni(0.2f, 3.0f) + r.uni(-0.5f, 0.5f);
                     m[3 * k + 2] = r.uni(-0.5f, 0.5f);
                 }
                 m[16] = r.uni(-2, 2); m[17] = r.uni(-2, 2); m[18] = r.uni(0.5f, 5.0f);
                 m[19] = r.uni(-0.5f, 0.5f); m[20] = r.uni(-0.5f, 0.5f); m[21] = -r.uni(0.1f, 2.0f);
                 m[22] = r.n(3) == 0 ? r.uni(0, 3) : r.uni(3, 30);
                 if (r.n(8) == 0) vec(r, m, 16, 7, 5.0f);
                 if (r.extremo && r.n(3) == 0) m[r.n(2) ? r.n(12) : 16 + r.n(7)] = r.especial();
                 x.a = r.n(5) == 0 ? 0 : 1;  // null point
             },
             OR { return static_cast<u32>(ORIG(T, 0x1408399b0)(m, m + 16, m + 32, x.a ? m + 36 : nullptr)); },
             OR { return static_cast<u32>(raio_quad(m, m + 16, m + 32, x.a ? m + 36 : nullptr)); }, FLOAT);
    }
    {
        typedef MS u8 (*T)(float, float);
        roda("839990 difere_mais_de_8", N, seed,
             GEN {
                 (void)m;
                 x.f[0] = fv(r, -100, 100);
                 x.f[1] = r.n(2) ? fv(r, -100, 100) : x.f[0] + (r.n(2) ? 8.0f : -8.0f);
                 if (r.n(3) == 0) x.f[1] = std::nextafter(x.f[1], r.n(2) ? 1e9f : -1e9f);
             },
             OR { (void)m; return ORIG(T, 0x140839990)(x.f[0], x.f[1]); },
             OR { (void)m; return difere_mais_de_8(x.f[0], x.f[1]); }, ESTRITO);
    }
    {
        typedef MS void (*T)(const float*, const float*, float*);
        roda("834dd0 vec3_sub", N, seed,
             GEN { vec(r, m, 0, 12, 100.0f); x.a = r.n(3) == 0 ? r.n(8) : 16; },
             OR { ORIG(T, 0x140834dd0)(m, m + 4, m + x.a); return 0; },
             OR { vec3_sub(m, m + 4, m + x.a); return 0; }, FLOAT);
    }
    // ---- predicates / codes ----
    {
        typedef MS i32 (*T)(const u8*, const u8*);
        roda("8378b0 pode_interagir", N, seed,
             GEN {
                 (void)x;
                 poe<u32>(m, 0, r.n(4) == 0 ? 0u : r.w() & (r.n(2) ? ~0u : 0x10bu));
                 poe<u32>(m, 2, r.w());
                 u8* a = em<u8>(m, 0);
                 u8* b = em<u8>(m, 8);
                 poe<u32>(m, 11, r.n(2) ? r.w() : 1u << r.n(32));
                 a[4] = static_cast<u8>(r.n(8) == 0 ? r.n(256) : r.n(26));
                 b[4] = static_cast<u8>(r.n(8) == 0 ? r.n(256) : r.n(26));
                 b[5] = static_cast<u8>(r.n(5) == 0 ? 0 : r.n(3));
             },
             OR { (void)x; return static_cast<u32>(ORIG(T, 0x1408378b0)(em<u8>(m, 0), em<u8>(m, 8))); },
             OR { (void)x; return static_cast<u32>(pode_interagir(em<u8>(m, 0), em<u8>(m, 8))); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(i32, i32);
        auto g = GEN {
            (void)m;
            x.a = r.n(8) == 0 ? static_cast<int>(borda(r)) : r.n(28) - 2;
            x.b = r.n(8) == 0 ? static_cast<int>(borda(r)) : r.n(28) - 2;
        };
        roda("7cf2f0 relacao_tipos", N, seed, g,
             OR { (void)m; return static_cast<u32>(ORIG(T, 0x1407cf2f0)(x.a, x.b)); },
             OR { (void)m; return static_cast<u32>(relacao_tipos(x.a, x.b)); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const u8*);
        roda("837b80 codigo_de_flags", N, seed,
             GEN {
                 (void)x;
                 static const u32 bits[] = {0, 8, 0x80, 0x400, 0x800, 2, 4};
                 auto fl = [&] { return r.n(3) == 0 ? r.w() : bits[r.n(7)] | (r.n(3) ? 0 : bits[r.n(7)]); };
                 poe<u32>(m, 0x2d8 / 4, fl());
                 poe<u32>(m, 0x2cc / 4, fl());
             },
             OR { (void)x; return static_cast<u32>(ORIG(T, 0x140837b80)(em<u8>(m, 0))); },
             OR { (void)x; return static_cast<u32>(codigo_de_flags(em<u8>(m, 0))); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const i32*);
        roda("838760 i32_negativo", N, seed, GEN { (void)x; lixo(r, m, 0, 1); },
             OR { (void)x; return static_cast<u32>(ORIG(T, 0x140838760)(em<i32>(m, 0))); },
             OR { (void)x; return static_cast<u32>(i32_negativo(em<i32>(m, 0))); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const i32*, const i32*);
        roda("8389d0 par_id_igual", N, seed,
             GEN {
                 (void)x;
                 for (int k = 0; k < 2; k++) poe<i32>(m, k, r.n(3) - 1);
                 for (int k = 0; k < 2; k++) poe<i32>(m, 4 + k, r.n(3) ? pega<i32>(m, k) : r.n(3) - 1);
             },
             OR { (void)x; return static_cast<u32>(ORIG(T, 0x1408389d0)(em<i32>(m, 0), em<i32>(m, 4))); },
             OR { (void)x; return static_cast<u32>(par_id_igual(em<i32>(m, 0), em<i32>(m, 4))); }, ESTRITO);
    }
    auto g_u32 = GEN { (void)m; x.a = static_cast<int>(r.n(2) ? static_cast<u32>(r.n(80) - 8) : borda(r)); };
    {
        typedef MS u32 (*T)(u32);
        roda("838f10 bits_3_4", N, seed, g_u32,
             OR { (void)m; return ORIG(T, 0x140838f10)(x.a); },
             OR { (void)m; return bits_3_4(x.a); }, ESTRITO);
    }
    {
        typedef MS u32 (*T)(const u8*, i32);
        roda("83e580 campo_por_indice", N, seed,
             GEN {
                 lixo(r, m, 0, 16);
                 x.a = r.n(8) == 0 ? static_cast<int>(borda(r)) : r.n(9) - 2;
             },
             OR { return ORIG(T, 0x14083e580)(em<u8>(m, 0), x.a); },
             OR { return campo_por_indice(em<u8>(m, 0), x.a); }, ESTRITO);
    }
#define TESTA_I(nome, va, R, fn)                                                                 \
    {                                                                                            \
        typedef MS R (*T)(u32);                                                                  \
        roda(nome, N, seed, g_u32, OR { (void)m; return static_cast<u32>(ORIG(T, va)(x.a)); },   \
             OR { (void)m; return static_cast<u32>(fn(x.a)); }, ESTRITO);                        \
    }
    TESTA_I("8417f0 tipo_1a_1d", 0x1408417f0, i32, tipo_1a_1d)
    TESTA_I("841920 menor_que_30", 0x140841920, i32, menor_que_30)
    TESTA_I("840cd0 categoria_tipo", 0x140840cd0, i32, categoria_tipo)
    TESTA_I("841f70 em_1_4_5_8_9", 0x140841f70, u8, em_1_4_5_8_9)
    TESTA_I("84cb80 em_0_1_2_3", 0x14084cb80, u8, em_0_1_2_3)
    {
        typedef MS u8 (*T)(u64);
        roda("841f40 id_valido", N, seed,
             GEN { (void)m; x.i = static_cast<i64>(r.n(3) ? static_cast<u64>(r.n(100)) : borda64(r)); },
             OR { (void)m; return ORIG(T, 0x140841f40)(x.i); },
             OR { (void)m; return id_valido(x.i); }, ESTRITO);
    }
    auto g_chave = GEN {
        (void)x;
        for (int k = 0; k < 4; k++) poe<u32>(m, k, r.n(3) ? static_cast<u32>(r.n(3)) : r.w());
        for (int k = 0; k < 4; k++) poe<u32>(m, 8 + k, r.n(4) ? pega<u32>(m, k) : static_cast<u32>(r.n(3)));
    };
    {
        typedef MS u8 (*T)(const void*, const void*);
        roda("841e80 chave12_igual", N, seed, g_chave,
             OR { (void)x; return ORIG(T, 0x140841e80)(m, m + 8); },
             OR { (void)x; return chave12_igual(m, m + 8); }, ESTRITO);
        roda("841ea0 chave16_igual", N, seed, g_chave,
             OR { (void)x; return ORIG(T, 0x140841ea0)(m, m + 8); },
             OR { (void)x; return chave16_igual(m, m + 8); }, ESTRITO);
    }
    {
        typedef MS u8 (*T)(void*, const void*, const void*);
        roda("841ec0 ordem_prioridade", N, seed,
             GEN {
                 (void)x;
                 lixo(r, m, 0, 32);
                 for (int b : {0, 16})
                     for (int o : {8, 10})
                         poe<u64>(m, b + o, r.n(3) ? static_cast<u64>(r.n(3)) : borda64(r));
             },
             OR { (void)x; return ORIG(T, 0x140841ec0)(nullptr, m, m + 16); },
             OR { (void)x; return ordem_prioridade(m, m + 16); }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const void*, const void*);
        roda("834e00 campo_c_igual", N, seed,
             GEN { (void)x; poe<u32>(m, 3, static_cast<u32>(r.n(3))); poe<u32>(m, 11, static_cast<u32>(r.n(3))); },
             OR { (void)x; return static_cast<u32>(ORIG(T, 0x140834e00)(m, m + 8)); },
             OR { (void)x; return static_cast<u32>(campo_c_igual(m, m + 8)); }, ESTRITO);
    }
    // ---- hash / key ----
    {
        typedef MS u32 (*T)(const void*);
        auto g = GEN { (void)x; lixo(r, m, 0, 4); };
        roda("841e40 hash_chave_16", N, seed, g,
             OR { (void)x; return ORIG(T, 0x140841e40)(m); },
             OR { (void)x; return hash_chave_16(m); }, ESTRITO);
    }
    auto g_k = GEN { (void)m; x.i = static_cast<i64>(borda64(r)); };
#define TESTA_K(nome, va, R, fn)                                                                 \
    {                                                                                            \
        typedef MS R (*T)(u64);                                                                  \
        roda(nome, N, seed, g_k, OR { (void)m; return ORIG(T, va)(x.i); },                       \
             OR { (void)m; return fn(x.i); }, ESTRITO);                                          \
    }
    TESTA_K("841ee0 chave_alta", 0x140841ee0, u32, chave_alta)
    TESTA_K("841ef0 chave_nao", 0x140841ef0, u64, chave_nao)
    TESTA_K("841f00 chave_byte_topo", 0x140841f00, u32, chave_byte_topo)
    TESTA_K("841f10 chave_idade_us", 0x140841f10, u64, chave_idade_us)
    {
        typedef MS u64 (*T)(u32, i32, u32);
        roda("841f90 chave_monta", N, seed,
             GEN {
                 (void)m;
                 x.a = static_cast<int>(r.n(2) ? static_cast<u32>(r.n(600)) : borda(r));
                 x.b = static_cast<int>(r.n(2) ? static_cast<u32>(0xffffff + r.n(9) - 4) : borda(r));
                 x.c = static_cast<int>(borda(r));
             },
             OR { (void)m; return ORIG(T, 0x140841f90)(x.a, x.b, x.c); },
             OR { (void)m; return chave_monta(x.a, x.b, x.c); }, ESTRITO);
    }
    // ---- accessors ----
    auto g_elem = GEN {
        lixo(r, m, 0, 64);
        vec(r, m, 16, 32, 100.0f);
        x.ptr(m, 8, 24);  // obj+0x20
        x.a = r.n(12) - 4;
    };
    {
        typedef MS const u8* (*T)(const u8*, i32);
        roda("8389f0 elemento_8", N, seed, g_elem,
             OR { return desloc(ORIG(T, 0x1408389f0)(em<u8>(m, 0), x.a), m); },
             OR { return desloc(elemento_8(em<u8>(m, 0), x.a), m); }, ESTRITO);
    }
    {
        typedef MS float (*T)(const u8*, i32);
        roda("8396a0 elemento_8_float", N, seed, g_elem,
             OR { return cru(ORIG(T, 0x1408396a0)(em<u8>(m, 0), x.a)); },
             OR { return cru(elemento_8_float(em<u8>(m, 0), x.a)); }, ESTRITO, RF);
    }
    {
        typedef MS u64 (*T)(const u8*, i32);
        roda("83a880 ponteiro_por_tipo", N, seed,
             GEN { lixo(r, m, 0, 16); x.a = r.n(8) == 0 ? static_cast<int>(borda(r)) : r.n(5) - 1; },
             OR { return ORIG(T, 0x14083a880)(em<u8>(m, 0), x.a); },
             OR { return ponteiro_por_tipo(em<u8>(m, 0), x.a); }, ESTRITO);
    }
    {
        typedef MS i64 (*T)(const i64*, const i64*);
        roda("83eef0 distancia_64", N, seed,
             GEN { (void)x; poe<u64>(m, 0, borda64(r)); poe<u64>(m, 2, borda64(r)); },
             OR { (void)x; return ORIG(T, 0x14083eef0)(em<i64>(m, 0), em<i64>(m, 2)); },
             OR { (void)x; return distancia_64(em<i64>(m, 0), em<i64>(m, 2)); }, ESTRITO);
        typedef MS i64 (*V)(i64, i64);
        roda("83f080 distancia_64v", N, seed,
             GEN { (void)m; x.i = static_cast<i64>(borda64(r)); x.j = static_cast<i64>(borda64(r)); },
             OR { (void)m; return ORIG(V, 0x14083f080)(x.i, x.j); },
             OR { (void)m; return distancia_64v(x.i, x.j); }, ESTRITO);
    }
    {
        typedef MS u64* (*T)(u64*, i32);
        roda("840bd0 tabela_ponteiros", N, seed,
             GEN { lixo(r, m, 0, 16); x.a = r.n(8) == 0 ? static_cast<int>(borda(r)) : r.n(12) - 2; },
             OR { return desloc(ORIG(T, 0x140840bd0)(em<u64>(m, 0), x.a), m); },
             OR { return desloc(tabela_ponteiros(em<u64>(m, 0), x.a), m); }, ESTRITO);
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

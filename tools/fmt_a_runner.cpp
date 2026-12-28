// fmt_a front: differential of the pure functions of 0xc00000-0xc2ffff against the originals of the
// exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Adapted copy of
// tools/utila_runner.cpp.
// Usage: fmt_a_runner <exe> [N] [--seed S] [--so <name-fragment>]
#include "d3priv/fmt_a.hpp"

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
static const u32 hi[] = {0, 0x80000000u, 0x000fffffu, 0x00100000u, 0x7ff00000u, 0xfff00000u,
                                          0x7ff80000u, 0xfff80000u, 0x7ff40000u, 0x7ff00001u, 0x3ff00000u};
                 static const u32 lo[] = {0, 1, 0xffffffffu};
static const char* parte[] = {"", ".", "..", "a", "bc", "C:", "c:", "Z:", "...", ".x", "..y", "def"};
u8* B(float* m, int off) { return reinterpret_cast<u8*>(m) + off; }
const char* C(float* m, int off) { return reinterpret_cast<const char*>(m) + off; }
u64 off_de(const float* m, const void* p) { return static_cast<u64>(static_cast<const u8*>(p) - reinterpret_cast<const u8*>(m)); }
template <class T>
void pb(float* m, int off, T v) { std::memcpy(B(m, off), &v, sizeof v); }
template <class T>
T lb(float* m, int off) { T v; std::memcpy(&v, B(m, off), sizeof v); return v; }
void ptrb(float* m, Args& x, int off, int alvo) {  // offsets in bytes (multiples of 4)
    pb<u64>(m, off, static_cast<u64>(alvo));
    x.p[x.np++] = off / 4;
}
void lixo(Rng& r, float* m, int off, int n) {
    for (int k = 0; k < n; k++) B(m, off)[k] = static_cast<u8>(r.g());
}
u8 de_alfabeto(Rng& r, const char* alfa, int extra) {
    if (r.n(extra) == 0) return static_cast<u8>(r.g());
    return static_cast<u8>(alfa[r.n(static_cast<int>(std::strlen(alfa)))]);
}
// terminated string; may contain a nul in the middle by chance
void texto(Rng& r, float* m, int off, int n, const char* alfa, int extra = 24) {
    for (int k = 0; k < n; k++) {
        u8 c = de_alfabeto(r, alfa, extra);
        if (!c) c = 'a';
        B(m, off)[k] = c;
    }
    B(m, off)[n] = 0;
}
u64 u64v(Rng& r) {
    switch (r.n(5)) {
        case 0: return static_cast<u64>(r.n(100));
        case 1: return ~0ull - static_cast<u64>(r.n(4));
        case 2: return 1ull << r.n(64);
        default: return r.g();
    }
}
u32 num_decimal(Rng& r) {
    static const u32 p[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    switch (r.n(4)) {
        case 0: return p[r.n(10)] + static_cast<u32>(r.n(5)) - 2;
        case 1: return r.w();
        case 2: return static_cast<u32>(r.n(1000));
        default: return r.w() >> r.n(32);
    }
}
u64 cap_de(Rng& r, int k) {
    if (r.n(6) == 0) return r.n(2) ? ~0ull : 1000;
    return static_cast<u64>(r.n(k));
}

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define RODA(nome, gera, corpo_o, corpo_n)                                              \
    roda(nome, N, seed, gera, [](float* m, const Args& x) -> u64 { (void)m; (void)x; corpo_o }, \
         [](float* m, const Args& x) -> u64 { (void)m; (void)x; corpo_n }, ESTRITO)

void testes_hash(long N, u64 seed) {
    using namespace d3priv;
    {
        typedef MS void (*T)(u32*, const u32*, u64);
        RODA("murmur3_32_corpo",
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 0, 256);
                 x.a = r.n(40);
                 x.b = r.n(4) == 0 ? 16 + 4 * r.n(x.a + 1) : 0;  // h inside the blocks
             },
             ORIG(T, 0x140c1e790)(em<u32>(m, x.b / 4), em<u32>(m, 4), x.a); return 0;,
             murmur3_32_corpo(em<u32>(m, x.b / 4), em<u32>(m, 4), x.a); return 0;);
    }
    {
        typedef MS void (*T)(u32*, const u8*, u64);
        RODA("murmur3_32_cauda",
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 0, 96);
                 x.a = 16 + r.n(8);
                 x.i = static_cast<i64>(u64v(r));
                 x.b = r.n(8) == 0 ? 16 : 0;
             },
             ORIG(T, 0x140c1e800)(em<u32>(m, x.b / 4), B(m, x.a), x.i); return 0;,
             murmur3_32_cauda(em<u32>(m, x.b / 4), B(m, x.a), x.i); return 0;);
    }
    {
        typedef MS u32 (*T)(u32, u32);
        RODA("murmur3_fmix32",
             [](Rng& r, float*, Args& x) { x.a = static_cast<int>(u64v(r)); x.b = static_cast<int>(u64v(r)); },
             return ORIG(T, 0x140c1e7d0)(x.a, x.b);,
             return murmur3_fmix32(x.a, x.b););
    }
    {
        typedef MS u32 (*T)(const void*, u64, u32);
        RODA("murmur3_32",
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 0, 512);
                 x.a = r.n(4);
                 x.b = r.n(8) == 0 ? r.n(400) : r.n(40);
                 x.c = r.n(4) == 0 ? 0 : static_cast<int>(r.w());
             },
             return ORIG(T, 0x140c1e850)(B(m, x.a), x.b, x.c);,
             return murmur3_32(B(m, x.a), x.b, x.c););
    }
    {
        typedef MS void (*T)(u64*, u64, u64, u64);
        RODA("murmur3_128_final",
             [](Rng& r, float* m, Args&) {
                 for (int k = 0; k < 3; k++) pb<u64>(m, 32 + 8 * k, u64v(r));
             },
             ORIG(T, 0x140c15a20)(em<u64>(m, 0), lb<u64>(m, 32), lb<u64>(m, 40), lb<u64>(m, 48)); return 0;,
             murmur3_128_final(em<u64>(m, 0), lb<u64>(m, 32), lb<u64>(m, 40), lb<u64>(m, 48)); return 0;);
    }
}

void testes_numero(long N, u64 seed) {
    using namespace d3priv;
    auto gn = [](Rng& r, float*, Args& x) {
        x.a = static_cast<int>(num_decimal(r));
        if (r.n(2)) x.a = static_cast<int>(0u - static_cast<u32>(x.a));
        if (r.n(32) == 0) x.a = INT32_MIN + r.n(3);
        x.i = static_cast<i64>(cap_de(r, 14));
    };
    {
        typedef MS u32 (*T)(char*, u64, u32);
        RODA("u32_para_texto", gn,
             return ORIG(T, 0x140c1e290)(reinterpret_cast<char*>(B(m, 16)), x.i, x.a);,
             return u32_para_texto(reinterpret_cast<char*>(B(m, 16)), x.i, x.a););
    }
    {
        typedef MS u8 (*T)(u64, u32);
        RODA("multiplo_de_pow5",
             [](Rng& r, float*, Args& x) {
                 u64 v = u64v(r);
                 const int k = r.n(28);
                 if (r.n(2)) {
                     v = 1 + static_cast<u64>(r.n(20));
                     for (int i = 0; i < k; i++)
                         if (v <= ~0ull / 5) v *= 5;
                 }
                 if (!v) v = 5;  // v == 0 does not terminate in the original
                 x.i = static_cast<i64>(v);
                 x.a = r.n(8) == 0 ? static_cast<int>(r.w()) : k + r.n(5) - 2;
             },
             return ORIG(T, 0x140c23d40)(x.i, x.a);,
             return multiplo_de_pow5(x.i, x.a););
    }
    // parse: text at [64), output at 0, overflow at 16
    auto gp = [](Rng& r, float* m, Args& x) {
        x.a = r.n(48);
        texto(r, m, 64, x.a, "01234567890123456789 \t\n+-.ax9999999", 40);
        int i = 0;
        if (r.n(2)) {  // spaces, sign, zeros, number near the limit
            while (i < 4 && r.n(2)) B(m, 64)[i++] = " \t\r\v"[r.n(4)];
            if (r.n(2)) B(m, 64)[i++] = r.n(2) ? '+' : '-';
            static const char* lim[] = {"0", "00", "255", "256", "260", "127", "4294967295", "4294967296",
                "18446744073709551615", "18446744073709551616", "99999999999999999999", "25", "300"};
            const char* s = lim[r.n(13)];
            while (*s) B(m, 64)[i++] = static_cast<u8>(*s++);
            if (x.a < i) x.a = i + r.n(3);
        }
        x.b = r.n(64) == 0 ? 0 : x.a;
    };
#define PARSE(nome, TIPO, va, fn)                                                                    \
    {                                                                                                \
        typedef MS u64 (*T)(const u8*, u64, TIPO*, u8*);                                             \
        RODA(nome, gp, return ORIG(T, va)(B(m, 64), x.b, reinterpret_cast<TIPO*>(B(m, 0)), B(m, 16));, \
             return fn(B(m, 64), x.b, reinterpret_cast<TIPO*>(B(m, 0)), B(m, 16)););                 \
    }
    PARSE("texto_para_u8_digitos", u8, 0x140c1fa00, texto_para_u8_digitos)
    PARSE("texto_para_u32_digitos", u32, 0x140c1fa70, texto_para_u32_digitos)
    PARSE("texto_para_u64_digitos", u64, 0x140c1fad0, texto_para_u64_digitos)
    PARSE("texto_para_u8", u8, 0x140c1f710, texto_para_u8)
    PARSE("texto_para_u32", u32, 0x140c1f7f0, texto_para_u32)
    PARSE("texto_para_u64", u64, 0x140c1f8f0, texto_para_u64)
#undef PARSE
    {
        typedef MS u64 (*T)(u8*, u64, const u8*, u64);
        auto g = [](Rng& r, float* m, Args& x) {
            const int n = r.n(48);
            texto(r, m, 256, n + 4, "0123456789abcdefABCDEF%%%%%%gGzZ /:@`", 60);
            if (r.n(3) == 0 && n) B(m, 256)[r.n(n)] = 0;
            x.b = n;
            x.i = static_cast<i64>(cap_de(r, 30));
            x.a = r.n(8) == 0 ? 256 : 16;  // in place
            x.c = r.n(20) == 0;
        };
        RODA("hex_decodifica", g,
             return ORIG(T, 0x140c1d790)(B(m, x.a), x.i, x.c ? nullptr : B(m, 256), x.b);,
             return hex_decodifica(B(m, x.a), x.i, x.c ? nullptr : B(m, 256), x.b););
        RODA("percent_decodifica", g,
             return ORIG(T, 0x140c20990)(B(m, x.a), x.i, B(m, 256), x.b);,
             return percent_decodifica(B(m, x.a), x.i, B(m, 256), x.b););
    }
}

u8 byte_utf8(Rng& r) {
    static const u8 b[] = {0, 0x41, 0x7f, 0x80, 0x8f, 0x90, 0x9f, 0xa0, 0xbf, 0xc0, 0xc1, 0xc2, 0xdf,
                           0xe0, 0xed, 0xee, 0xef, 0xf0, 0xf4, 0xf5, 0xff, 0xb7, 0xbe};
    switch (r.n(4)) {
        case 0: return b[r.n(23)];
        case 1: return static_cast<u8>(0x80 + r.n(64));
        default: return static_cast<u8>(r.g());
    }
}
u32 estado_utf8(Rng& r) {
    static const u32 low[] = {0, 1, 2, 4, 0xd, 0xf, 0x3f, 0xfff, 0xffff, 0xfdd, 0x10ff, 0x3ffff, 0x10000, 0x10ffff,
        0xfdcf, 0xfdd0, 0xfdef, 0xfdf0, 0xfffd, 0xfffe, 0x1ffff, 0x110000};
    u32 s = r.n(2) ? low[r.n(22)] : r.w() & 0xffffff;
    s |= static_cast<u32>(r.n(256)) << 24;
    if (r.n(2)) s &= 0xfcffffffu;
    if (r.n(4) == 0) s &= 0x00ffffffu;
    return s;
}

void testes_utf8(long N, u64 seed) {
    using namespace d3priv;
    auto g = [](Rng& r, float* m, Args& x) {
        x.a = byte_utf8(r);
        poe<u32>(m, 0, estado_utf8(r));
        x.b = static_cast<int>(r.n(2) ? r.n(0x11ffff) : r.w());
        static const int cps[] = {0xd7ff, 0xd800, 0xdfff, 0xe000, 0xfdcf, 0xfdd0, 0xfdef, 0xfdf0, 0xfffd, 0xfffe,
            0xffff, 0x10000, 0x1fffe, 0x10ffff, 0x110000};
        if (r.n(4) == 0) x.b = cps[r.n(15)];
    };
#define BOOLEST(nome, va, fn)                                                                       \
    {                                                                                               \
        typedef MS u8 (*T)(u8, u32*);                                                               \
        RODA(nome, g, return ORIG(T, va)(x.a, em<u32>(m, 0));, return fn(x.a, em<u32>(m, 0)););     \
    }
    BOOLEST("utf8_byte_inicial", 0x140c1b550, utf8_byte_inicial)
    BOOLEST("utf8_byte_continua", 0x140c1b600, utf8_byte_continua)
    BOOLEST("utf8_valida_segundo", 0x140c1b640, utf8_valida_segundo)
#undef BOOLEST
    {
        typedef MS u32 (*T)(u8, u32*, u32*);
        RODA("utf8_passo", g,
             return ORIG(T, 0x140c1b710)(x.a, em<u32>(m, 2), em<u32>(m, 0));,
             return utf8_passo(x.a, em<u32>(m, 2), em<u32>(m, 0)););
    }
    {
        typedef MS u32 (*T)(u8, std::uint16_t*, u32*);
        // whole sequence: 16 input bytes through the same state
        auto gs = [](Rng& r, float* m, Args& x) {
            poe<u32>(m, 0, r.n(3) == 0 ? estado_utf8(r) : 0u);
            u8* s = B(m, 256);
            int i = 0;
            while (i < 16) {
                const int k = r.n(5);
                if (k == 4) { s[i++] = byte_utf8(r); continue; }
                static const u32 cps[] = {0x7f, 0x80, 0x7ff, 0x800, 0xd7ff, 0xd800, 0xfdd0, 0xfffe, 0x10000, 0x10ffff};
                u32 cp = r.n(3) == 0 ? cps[r.n(10)] : static_cast<u32>(r.n(0x110000)) >> r.n(14);
                u8 e[4];
                int n;
                if (cp < 0x80) { e[0] = cp; n = 1; }
                else if (cp < 0x800) { e[0] = 0xc0 | (cp >> 6); e[1] = 0x80 | (cp & 63); n = 2; }
                else if (cp < 0x10000) { e[0] = 0xe0 | (cp >> 12); e[1] = 0x80 | ((cp >> 6) & 63); e[2] = 0x80 | (cp & 63); n = 3; }
                else { e[0] = 0xf0 | (cp >> 18); e[1] = 0x80 | ((cp >> 12) & 63); e[2] = 0x80 | ((cp >> 6) & 63); e[3] = 0x80 | (cp & 63); n = 4; }
                for (int j = 0; j < n && i < 16; j++) s[i++] = e[j];
            }
            x.a = r.n(17);
        };
        RODA("utf8_para_utf16", gs,
             u64 h = 0;
             for (int i = 0; i < x.a; i++) {
                 const u32 q = ORIG(T, 0x140c1b6b0)(B(m, 256)[i], em<std::uint16_t>(m, 8 + i), em<u32>(m, 0));
                 h = h * 5 + q;
             }
             return h;,
             u64 h = 0;
             for (int i = 0; i < x.a; i++) {
                 const u32 q = utf8_para_utf16(B(m, 256)[i], em<std::uint16_t>(m, 8 + i), em<u32>(m, 0));
                 h = h * 5 + q;
             }
             return h;);
    }
    {
        typedef MS u32 (*T)(const u8*, i32);
        RODA("utf8_inicio_do_char",
             [](Rng& r, float* m, Args& x) {
                 for (int k = 0; k < 96; k++) B(m, 16)[k] = byte_utf8(r);
                 B(m, 16)[0] = 'a';
                 x.a = r.n(17);             // base
                 x.b = r.n(64) - x.a;       // index (may be negative)
                 if (x.a + x.b < 0) x.b = -x.a;
             },
             return ORIG(T, 0x140c246f0)(B(m, 16 + x.a), x.b);,
             return utf8_inicio_do_char(B(m, 16 + x.a), x.b););
    }
}

void testes_caminho(long N, u64 seed) {
    using namespace d3priv;
    auto g = [](Rng& r, float* m, Args&) {
        lixo(r, m, 64, 64);
        texto(r, m, 64, r.n(4) == 0 ? r.n(40) : r.n(10), "././/\\\\::abAZ.", 40);
    };
    {
        typedef MS u8 (*T)(const char*);
        RODA("nome_e_ponto",
             [](Rng& r, float* m, Args&) { texto(r, m, 64, r.n(5), "...../a", 30); lixo(r, m, 72, 4); },
             return ORIG(T, 0x140c16c30)(C(m, 64));,
             return nome_e_ponto(C(m, 64)););
        RODA("caminho_absoluto", g, return ORIG(T, 0x140c17770)(C(m, 64));,
             return caminho_absoluto(C(m, 64)););
    }
    {
        typedef MS const char* (*T)(const char*);
        RODA("caminho_ultimo_componente", g, return off_de(m, ORIG(T, 0x140c176d0)(C(m, 64)));,
             return off_de(m, caminho_ultimo_componente(C(m, 64))););
        RODA("caminho_ponto_extensao", g, return off_de(m, ORIG(T, 0x140c17720)(C(m, 64)));,
             return off_de(m, caminho_ponto_extensao(C(m, 64))););
    }
    {
        typedef MS void (*T)(char*, u64, const char*);
        RODA("caminho_normaliza",
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 512, 256);
                 u8* s = B(m, 1024);
                 int i = 0;
                 if (r.n(5) == 0) {
                     texto(r, m, 1024, r.n(24), "./\\:aB", 30);
                 } else {
                     const int np = r.n(9);
                     for (int k = 0; k < np; k++) {
                         const char* p = parte[r.n(12)];
                         while (*p) s[i++] = static_cast<u8>(*p++);
                         if (k + 1 < np || r.n(3) == 0) s[i++] = r.n(4) == 0 ? '\\' : '/';
                         if (r.n(6) == 0) s[i++] = '/';
                     }
                     s[i] = 0;
                 }
                 x.a = r.n(8) == 0 ? 1024 : 512;  // in place
                 x.b = r.n(3) == 0 ? 1 + r.n(12) : 200;
             },
             ORIG(T, 0x140c177d0)(reinterpret_cast<char*>(B(m, x.a)), x.b, C(m, 1024)); return 0;,
             caminho_normaliza(reinterpret_cast<char*>(B(m, x.a)), x.b, C(m, 1024)); return 0;);
    }
}

void testes_url(long N, u64 seed) {
    using namespace d3priv;
    auto gc = [](Rng& r, float*, Args& x) { x.a = r.n(256); };
#define CLASSE(nome, va, fn)                                                   \
    {                                                                          \
        typedef MS u8 (*T)(u8);                                                \
        RODA(nome, gc, return ORIG(T, va)(x.a);, return fn(x.a););             \
    }
    CLASSE("url_char_base64", 0x140c20820, url_char_base64)
    CLASSE("url_char_nao_reservado", 0x140c20870, url_char_nao_reservado)
    CLASSE("url_char_subdelim", 0x140c20850, url_char_subdelim)
    CLASSE("url_char_pchar", 0x140c207f0, url_char_pchar)
#undef CLASSE
    auto gv = [](Rng& r, float* m, Args& x) {
        x.a = r.n(3) == 0 ? r.n(40) : r.n(8);
        texto(r, m, 64, x.a + 4, "abczABZ019%%%%%/:@ !$&'()*+,;=-._~", r.n(2) ? 200 : 12);
    };
#define VALIDA(nome, va, fn)                                                            \
    {                                                                                   \
        typedef MS u8 (*T)(const u8*, u64);                                             \
        RODA(nome, gv, return ORIG(T, va)(B(m, 64), x.a);, return fn(B(m, 64), x.a);); \
    }
    VALIDA("url_valida_caminho", 0x140c1fb70, url_valida_caminho)
    VALIDA("url_valida_userinfo", 0x140c1fc10, url_valida_userinfo)
    VALIDA("url_valida_reg_name", 0x140c1fcb0, url_valida_reg_name)
    VALIDA("url_valida_pchar_esp", 0x140c1fd40, url_valida_pchar_esp)
#undef VALIDA
    {
        typedef MS u8 (*T)(const void*, const char*, FatiaTexto*);
        auto g = [](Rng& r, float* m, Args& x) {
            if (r.n(30) == 0) pb<u64>(m, 0x28, 0);
            else ptrb(m, x, 0x28, 256);
            texto(r, m, 256, r.n(3) == 0 ? r.n(48) : r.n(14), "aab==&&&xy", 60);
            texto(r, m, 512, r.n(4), "aabxy=&", 60);
        };
        // the output pointer becomes an offset to compare the two buffers
#define QUERY(f)                                                                        \
        const u8 q = f(m, C(m, 512), reinterpret_cast<FatiaTexto*>(B(m, 768)));         \
        const u64 p = lb<u64>(m, 768);                                                  \
        if (p) pb<u64>(m, 768, p - reinterpret_cast<u64>(m));                           \
        return q;
        RODA("query_busca_param", g, QUERY(ORIG(T, 0x140c206c0)), QUERY(query_busca_param));
#undef QUERY
    }
}

// writer: struct at 0, buffer at 256, source at 1024
void g_escritor(Rng& r, float* m, Args& x, bool buf_nulo, bool cur_valido) {
    lixo(r, m, 128, 512);
    lixo(r, m, 1024, 128);
    const u64 cap = static_cast<u64>(r.n(40));
    int usado = r.n(3) == 0 ? static_cast<int>(cap) + r.n(5) - 2 : r.n(static_cast<int>(cap) + 1);
    if (usado < 0) usado = 0;
    const bool largo = r.n(2);
    if (buf_nulo && r.n(16) == 0) pb<u64>(m, 8, 0);
    else ptrb(m, x, 8, 256);
    ptrb(m, x, 16, 256 + (cur_valido ? (usado * (largo ? 2 : 1)) : usado));
    pb<u64>(m, 24, r.n(20) == 0 && !cur_valido ? ~0ull : cap);
    pb<u64>(m, 32, r.n(2) ? cap + static_cast<u64>(r.n(5)) - 2 : u64v(r));
    x.a = r.n(48);
    x.b = static_cast<int>(r.w());
}

void testes_escritor(long N, u64 seed) {
    using namespace d3priv;
    auto g = [](Rng& r, float* m, Args& x) { g_escritor(r, m, x, true, false); };
    auto gt = [](Rng& r, float* m, Args& x) { g_escritor(r, m, x, false, true); };
    {
        typedef MS void (*T)(void*, u8, u64);
        RODA("escritor_enche", g, ORIG(T, 0x140c1a980)(m, x.b, x.a); return 0;,
             escritor_enche(m, x.b, x.a); return 0;);
        RODA("escritor_enche_sem_total", g, ORIG(T, 0x140c1aa20)(m, x.b, x.a); return 0;,
             escritor_enche_sem_total(m, x.b, x.a); return 0;);
    }
    {
        typedef MS void (*T)(void*, const u8*, u64);
        RODA("escritor_copia", g, ORIG(T, 0x140c1a9d0)(m, B(m, 1024), x.a); return 0;,
             escritor_copia(m, B(m, 1024), x.a); return 0;);
        RODA("escritor_copia_sem_total", g, ORIG(T, 0x140c1aa60)(m, B(m, 1024), x.a); return 0;,
             escritor_copia_sem_total(m, B(m, 1024), x.a); return 0;);
    }
    {
        typedef MS void (*T)(void*, const std::uint16_t*, u64);
        RODA("escritor_copia_w", g, ORIG(T, 0x140c1aaa0)(m, em<std::uint16_t>(m, 256), x.a); return 0;,
             escritor_copia_w(m, em<std::uint16_t>(m, 256), x.a); return 0;);
    }
    {
        typedef MS void (*T)(void*, std::uint16_t, u64);
        RODA("escritor_enche_w", g, ORIG(T, 0x140c1aae0)(m, x.b, x.a); return 0;,
             escritor_enche_w(m, x.b, x.a); return 0;);
    }
    {
        typedef MS u32 (*T)(void*);
        RODA("escritor_termina_total", gt, return ORIG(T, 0x140c1ab20)(m);,
             return escritor_termina_total(m););
    }
    {
        typedef MS u64 (*T)(void*);
        RODA("escritor_termina", gt, return ORIG(T, 0x140c1ab50)(m);, return escritor_termina(m););
        RODA("escritor_termina_w", gt, return ORIG(T, 0x140c1ab80)(m);, return escritor_termina_w(m););
    }
    {
        typedef MS u32 (*T)(char*, u64, const char*);
        RODA("texto_copia_um_char",
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 0, 64);
                 x.i = static_cast<i64>(cap_de(r, 4));
                 x.a = r.n(4) == 0 ? r.n(3) : 32;  // overlapping source
             },
             return ORIG(T, 0x140c21ca0)(reinterpret_cast<char*>(B(m, 0)), x.i, C(m, x.a));,
             return texto_copia_um_char(reinterpret_cast<char*>(B(m, 0)), x.i, C(m, x.a)););
    }
}

// list at 0 (0x328 bytes), 64-byte nodes from 1024
constexpr int kNo = 1024;
void g_nos(Rng& r, float* m, int n) {
    const bool sem_pos = r.n(2);
    for (int k = 0; k < n; k++) {
        const int no = kNo + 64 * k;
        lixo(r, m, no, 64);
        pb<i32>(m, no, r.n(2) ? -2 : r.n(20) - 3);
        pb<i32>(m, no + 4, r.n(2) ? -2 : r.n(20) - 3);
        B(m, no)[8] = r.n(5) == 0 ? '%' : 'd';
        B(m, no)[0x38] = sem_pos ? 0xff : static_cast<u8>(r.n(3) == 0 ? r.n(10) - 2 : k + r.n(3) - 1);
        if (r.n(16) == 0) B(m, no)[0x38] = static_cast<u8>(r.g());
        pb<u64>(m, no + 0x18, 0);
        pb<u64>(m, no + 0x20, 0);
    }
}

void testes_fmt(long N, u64 seed) {
    using namespace d3priv;
    {
        typedef MS void (*T)(i32, u64, u64*);
        RODA("fmt_arg_estende",
             [](Rng& r, float*, Args& x) {
                 x.a = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(20) - 2;
                 x.i = static_cast<i64>(u64v(r));
             },
             ORIG(T, 0x140c1ac80)(x.a, x.i, em<u64>(m, 0)); return 0;,
             fmt_arg_estende(x.a, x.i, em<u64>(m, 0)); return 0;);
    }
    {
        typedef MS u8 (*T)(void*);
        RODA("fmt_args_numera",
             [](Rng& r, float* m, Args& x) {
                 const int n = r.n(7);
                 g_nos(r, m, n);
                 if (n) ptrb(m, x, 0x300, kNo);
                 else pb<u64>(m, 0x300, 0);
                 for (int k = 0; k + 1 < n; k++) ptrb(m, x, kNo + 64 * k + 0x18, kNo + 64 * (k + 1));
                 x.usado = 512;
             },
             return ORIG(T, 0x140c1ac00)(m);, return fmt_args_numera(m););
    }
    {
        typedef MS u8 (*T)(void*, void*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.a = 1 + r.n(7);
            g_nos(r, m, x.a);
            for (int o = 0x300; o < 0x320; o += 8) pb<u64>(m, o, 0);
            pb<u32>(m, 0x324, r.n(2) ? 0u : r.w());
        };
        // inserts the nodes one by one and replaces the pointers with offsets at the end
#define INSERE(f)                                                                      \
        u64 h = 0;                                                                     \
        for (int k = 0; k < x.a; k++) h = h * 3 + (f(m, B(m, kNo + 64 * k)) ? 1 : 2);  \
        auto rel = [m](int o) {                                                        \
            const u64 p = lb<u64>(m, o);                                               \
            if (p) pb<u64>(m, o, p - reinterpret_cast<u64>(m));                        \
        };                                                                             \
        for (int o = 0x300; o < 0x320; o += 8) rel(o);                                 \
        for (int k = 0; k < x.a; k++) { rel(kNo + 64 * k + 0x18); rel(kNo + 64 * k + 0x20); } \
        return h;
        RODA("fmt_args_insere", g, INSERE(ORIG(T, 0x140c1a820)), INSERE(fmt_args_insere));
#undef INSERE
    }
}

int perto(Rng& r) {
    static const int v[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0x11, 0x17, 0x70, 0xb7, 0xe8, 0xe9, 0xff,
                            0x2726, 0x273c, 0x273f, 0x277d, 0x2af9, 0x2afa, 0x2afb};
    switch (r.n(4)) {
        case 0: return v[r.n(24)] + r.n(3) - 1;
        case 1: return r.n(300);
        case 2: return static_cast<int>(r.w());
        default: return v[r.n(24)];
    }
}

void testes_mapas(long N, u64 seed) {
    using namespace d3priv;
    {
        typedef MS u32 (*T)(double);
        RODA("double_classifica",
             [](Rng& r, float*, Args& x) {
                 u64 b = (static_cast<u64>(r.n(5) == 0 ? r.w() : hi[r.n(11)]) << 32) | (r.n(4) == 0 ? r.w() : lo[r.n(3)]);
                 if (r.n(4) == 0) b = r.g();
                 std::memcpy(&x.g[0], &b, 8);
             },
             return ORIG(T, 0x140c235e0)(x.g[0]);, return static_cast<u32>(double_classifica(x.g[0])););
    }
    auto g = [](Rng& r, float*, Args& x) { x.a = perto(r); };
#define MAPA(nome, va, fn, R)                                                                      \
    {                                                                                              \
        typedef MS R (*T)(u32);                                                                    \
        RODA(nome, g, return static_cast<u32>(ORIG(T, va)(x.a));, return static_cast<u32>(static_cast<R>(fn(x.a)));); \
    }
    MAPA("erro_win32_para_codigo", 0x140c162f0, erro_win32_para_codigo, u32)
    MAPA("codigo_para_grupo", 0x140c0f070, codigo_para_grupo, u8)
    MAPA("codigo_para_erro_win32", 0x140c1b400, codigo_para_erro_win32, u32)
    MAPA("flags_remapeia", 0x140c21030, flags_remapeia, u32)
    MAPA("proto_para_enum", 0x140c20e40, proto_para_enum, u32)
    MAPA("tipo_socket_para_enum", 0x140c20e80, tipo_socket_para_enum, u32)
    MAPA("familia_para_enum", 0x140c20d20, familia_para_enum, u32)
#undef MAPA
    {
        typedef MS u8 (*T)(i32, i32*);
        RODA("erro_socket_para_codigo", g, return ORIG(T, 0x140c20c20)(x.a, em<i32>(m, 0));,
             return erro_socket_para_codigo(x.a, em<i32>(m, 0)););
    }
}

void testes(long N, u64 seed) {
    testes_hash(N, seed);
    testes_numero(N, seed);
    testes_utf8(N, seed);
    testes_caminho(N, seed);
    testes_url(N, seed);
    testes_escritor(N, seed);
    testes_fmt(N, seed);
    testes_mapas(N, seed);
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

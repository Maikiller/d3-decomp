// mini front: differential of the pure functions of 0x140360000-0x14036ffff against the exe originals
// mapped at 0x140000000 (ms_abi + mmap, Linux x86-64). Adapted copy of utila_runner.cpp.
// Usage: mini_runner <exe> [N] [--seed S] [--so <fragment>] [--mutantes]
#include "d3priv/mini.hpp"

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
bool g_mutantes = false;
long g_vivos = 0;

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
long roda1(const char* nome, long N, u64 seed, Gera gera, Orig o, Nossa nv, Nan modo, Ret rm = INT) {
    if (g_filtro && !std::strstr(nome, g_filtro)) return -1;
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
            if (difs < 4 && !g_mutantes) {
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
    return difs;
}

// runs the impl; with --mutantes swaps in the mutant, which MUST diverge
template <class Gera, class Orig, class Nossa, class Mut>
void roda(const char* nome, long N, u64 seed, Gera gera, Orig o, Nossa nv, Mut mut, Nan modo,
          Ret rm = INT) {
    if (!g_mutantes) {
        roda1(nome, N, seed, gera, o, nv, modo, rm);
        return;
    }
    const long antes = g_total_difs;
    const long d = roda1(nome, N, seed, gera, o, mut, modo, rm);
    g_total_difs = antes;
    if (d == 0) g_vivos++;
    if (d >= 0) std::printf("  mutante %s: %s\n", nome, d ? "acusado" : "SOBREVIVEU");
}

// ---- generators ----
void sujo(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, r.n(16) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
u32 pequeno(Rng& r) { return r.n(4) == 0 ? r.w() : static_cast<u32>(r.n(8)) - 1u; }

// float within the domain; in the extremes swaps some for specials
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(5) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))

// word = offset in bytes / 4
constexpr int w(int off) { return off / 4; }

// grid: struct at word 0, cells at word 64
void grade(Rng& r, float* m, Args& x, int nx, int ny) {
    u8* cel = reinterpret_cast<u8*>(m + 64);
    const int modo = r.n(4);
    for (int k = 0; k < 1024; k++)
        cel[k] = modo == 0 ? 0xff : modo == 1 ? 0 : r.n(3) == 0 ? 0xff : r.n(3) == 0 ? 0 : static_cast<u8>(r.g());
    x.ptr(m, w(0x28), 64);
    poe<i32>(m, w(0x30), nx);
    poe<i32>(m, w(0x34), ny);
}

void testes(long N, u64 seed) {
    using namespace d3priv;
    {
        typedef MS float (*T)(const void*);
        roda("361110 grade_fracao_ff", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const int nx = r.n(16) == 0 ? -r.n(5) : r.n(20);
                 const int ny = r.n(16) == 0 ? -r.n(5) : r.n(20);
                 grade(r, m, x, nx, ny);
             },
             [](float* m, const Args&) -> u64 { return cru(ORIG(T, 0x140361110)(m)); },
             [](float* m, const Args&) -> u64 { return cru(grade_fracao_ff(m)); },
             [](float* m, const Args&) -> u64 {  // counts != 0 instead of == 0xff
                 const int n = pega<i32>(m, w(0x30)), l = pega<i32>(m, w(0x34));
                 int c = 0;
                 for (int k = 0; n > 0 && k < n * l; k++) c += reinterpret_cast<u8*>(m + 64)[k] != 0;
                 return cru(static_cast<float>(c) / (static_cast<float>(l) * static_cast<float>(n)));
             },
             ESTRITO, RF);
    }
    {
        typedef MS i32 (*T)(const float*, const void*);
        auto g = [](Rng& r, float* m, Args& x) {
            const int nx = r.n(16) == 0 ? -r.n(3) : 1 + r.n(30);
            const int ny = r.n(16) == 0 ? -r.n(3) : 1 + r.n(30);
            grade(r, m, x, nx, ny);
            if (r.n(10) == 0) { x.np = 0; poe<u64>(m, w(0x28), 0); }
            float* mn = m + w(0x10);
            mn[0] = fv(r, -100, 100); mn[1] = fv(r, -100, 100);
            mn[2] = r.n(20) == 0 ? mn[0] : mn[0] + r.uni(1, 500);
            mn[3] = r.n(20) == 0 ? mn[1] : mn[1] + r.uni(1, 500);
            float* p = m + 400;
            p[0] = mn[0] + (mn[2] - mn[0]) * r.uni(-0.2f, 1.2f);
            p[1] = mn[1] + (mn[3] - mn[1]) * r.uni(-0.2f, 1.2f);
            if (r.n(8) == 0) p[r.n(2)] = mn[r.n(4)];
            if (r.extremo && r.n(3) == 0) p[r.n(2)] = r.especial();
            x.a = r.n(16) == 0;  // null g
        };
        roda("3617e0 grade_celula_marcada", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0x1403617e0)(m + 400, x.a ? nullptr : m)); },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(grade_celula_marcada(m + 400, x.a ? nullptr : m)); },
             [](float* m, const Args& x) -> u64 {  // no cells -> 0
                 if (!x.a && !pega<u64>(m, w(0x28))) return 0;
                 return static_cast<u32>(grade_celula_marcada(m + 400, x.a ? nullptr : m)); },
             ESTRITO);
    }
    {
        typedef MS void (*T)(void*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.usado = 900;
            sujo(r, m, w(0xc80), 16);
        };
        roda("361ad0 mapa_zera_c90", N, seed, g,
             [](float* m, const Args&) -> u64 { ORIG(T, 0x140361ad0)(m); return 0; },
             [](float* m, const Args&) -> u64 { mapa_zera_c90(m); return 0; },
             [](float* m, const Args&) -> u64 { poe<u64>(m, w(0xc90), 0); return 0; }, ESTRITO);
        roda("361af0 mapa_reinicia_cac", N, seed, g,
             [](float* m, const Args&) -> u64 { ORIG(T, 0x140361af0)(m); return 0; },
             [](float* m, const Args&) -> u64 { mapa_reinicia_cac(m); return 0; },
             [](float* m, const Args&) -> u64 { poe<u32>(m, w(0xcac), 0); return 0; }, ESTRITO);
    }
    {
        typedef MS i32 (*T)(const void*, const void*);
        roda("361b70 mapa_objeto_aceito", N, seed,
             [](Rng& r, float* m, Args&) {
                 sujo(r, m, 0, 128);
                 sujo(r, m, 128, 160);
                 const int k = r.n(4);
                 poe<u32>(m, w(0x1b8), k == 0 ? r.w() : k == 1 ? ~0u : static_cast<u32>(r.n(90)));
             },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T, 0x140361b70)(m, m + 128)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(mapa_objeto_aceito(m, m + 128)); },
             [](float* m, const Args&) -> u64 {  // forgets type 0x46
                 if (pega<u32>(m, w(0x1b8)) == 0x46) {
                     u32 v = pega<u32>(m, w(0x1b8));
                     poe<u32>(m, w(0x1b8), 0u);
                     const u32 res = static_cast<u32>(mapa_objeto_aceito(m, m + 128));
                     poe(m, w(0x1b8), v);
                     return res;
                 }
                 return static_cast<u32>(mapa_objeto_aceito(m, m + 128)); },
             ESTRITO);
    }
    {
        typedef MS void* (*T)(void*);
        // self-pointers: the generator declares them in Args::p so they turn back into offsets
        auto g = [](Rng& r, float* m, Args& x) {
            sujo(r, m, 0, 100);
            x.ptr(m, w(0x38), r.n(96));
            x.ptr(m, w(0xa0), r.n(96));
            x.ptr(m, w(0x128), r.n(96));
        };
        roda("363860 mapa_estado_constroi", N, seed, g,
             [](float* m, const Args&) -> u64 { return ORIG(T, 0x140363860)(m) == m; },
             [](float* m, const Args&) -> u64 { return mapa_estado_constroi(m) == m; },
             [](float* m, const Args&) -> u64 {
                 const u32 antes = pega<u32>(m, w(0x70));
                 const u64 res = mapa_estado_constroi(m) == m;
                 poe(m, w(0x70), antes);  // "forgets" one write
                 return res; },
             ESTRITO);
    }
    {
        // 0x50-byte nodes from word 32 on
        typedef MS void* (*T)(const void*, u32);
        auto g = [](Rng& r, float* m, Args& x) {
            sujo(r, m, 0, 256);
            const int n = r.n(9);
            poe<u64>(m, w(0x10), 0);
            for (int k = 0; k < n; k++) {
                const int no = 32 + 20 * k;
                x.ptr(m, k == 0 ? w(0x10) : 32 + 20 * (k - 1) + w(0x48), no);
                poe<u32>(m, no + w(8), pequeno(r));
                poe<u64>(m, no + w(0x48), 0);
            }
            x.i = n && r.n(2) ? pega<u32>(m, 32 + 20 * r.n(n) + w(8)) : pequeno(r);
        };
        auto desl = [](const float* m, const void* p) -> u64 {
            return p ? static_cast<u64>(static_cast<const char*>(p) - reinterpret_cast<const char*>(m)) : 0;
        };
        static auto s_desl = desl;
        roda("3646e0 lista_busca_por_id", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 return s_desl(m, ORIG(T, 0x1403646e0)(m, static_cast<u32>(x.i))); },
             [](float* m, const Args& x) -> u64 {
                 return s_desl(m, lista_busca_por_id(m, static_cast<u32>(x.i))); },
             [](float* m, const Args& x) -> u64 {  // compares only 16 bits of the id
                 for (char* n = reinterpret_cast<char*>(pega<u64>(m, w(0x10))); n;) {
                     u32 id; u64 prox;
                     std::memcpy(&id, n + 8, 4);
                     std::memcpy(&prox, n + 0x48, 8);
                     if (static_cast<std::uint16_t>(id) == static_cast<std::uint16_t>(x.i)) return s_desl(m, n);
                     n = reinterpret_cast<char*>(prox);
                 }
                 return 0; },
             ESTRITO);
    }
    {
        typedef MS void (*T1)(void*, u32, u32);
        typedef MS void (*T2)(void*, u32);
        auto g = [](Rng& r, float* m, Args& x) {
            sujo(r, m, 0, 40);
            x.i = r.w();
            x.j = r.w();
        };
        roda("364bf0 marcador_modo1", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 ORIG(T1, 0x140364bf0)(m, static_cast<u32>(x.i), static_cast<u32>(x.j)); return 0; },
             [](float* m, const Args& x) -> u64 {
                 marcador_modo1(m, static_cast<u32>(x.i), static_cast<u32>(x.j)); return 0; },
             [](float* m, const Args& x) -> u64 {  // a/b swapped
                 marcador_modo1(m, static_cast<u32>(x.j), static_cast<u32>(x.i)); return 0; },
             ESTRITO);
        roda("364c00 marcador_modo2", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 ORIG(T2, 0x140364c00)(m, static_cast<u32>(x.i)); return 0; },
             [](float* m, const Args& x) -> u64 { marcador_modo2(m, static_cast<u32>(x.i)); return 0; },
             [](float* m, const Args& x) -> u64 {  // also writes +0x60
                 marcador_modo1(m, static_cast<u32>(x.i), static_cast<u32>(x.i));
                 poe<u32>(m, w(0x3c), 2u); return 0; },
             ESTRITO);
    }
    {
        // c[0..), nodes (word 32, stride 20), groups (128, stride 96), heads (700, stride 2),
        // items (800, stride 420)
        typedef MS i32 (*T)(const void*);
        roda("364c10 lista_tem_item_valido", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 800 + 420 * 2;
                 const int nn = r.n(4);
                 poe<u64>(m, w(0x10), 0);
                 int ng = 0, ni = 0;
                 for (int k = 0; k < nn; k++) {
                     const int no = 32 + 20 * k;
                     x.ptr(m, k == 0 ? w(0x10) : no - 20 + w(0x48), no);
                     poe<u64>(m, no + w(0x10), 0);
                     poe<u64>(m, no + w(0x48), 0);
                     int elo = no + w(0x10);
                     for (int q = r.n(3); q > 0 && ng < 5; q--, ng++) {
                         const int grupo = 128 + 96 * ng, cab = 700 + 2 * ng;
                         x.ptr(m, elo, grupo);
                         x.ptr(m, grupo + w(0x160), cab);
                         poe<u64>(m, grupo + w(0x178), 0);
                         elo = grupo + w(0x178);
                         poe<u64>(m, cab, 0);
                         if (ni < 2 && r.n(2)) {
                             const int it = 800 + 420 * ni++;
                             x.ptr(m, cab, it);
                             poe<u32>(m, it + w(0x30), r.n(3) ? ~0u : pequeno(r));
                             poe<u64>(m, it + w(0x688), 0);
                             if (ni < 2 && r.n(2)) {
                                 const int it2 = 800 + 420 * ni++;
                                 x.ptr(m, it + w(0x688), it2);
                                 poe<u32>(m, it2 + w(0x30), r.n(2) ? ~0u : r.w());
                                 poe<u64>(m, it2 + w(0x688), 0);
                             }
                         }
                     }
                 }
             },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T, 0x140364c10)(m)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(lista_tem_item_valido(m)); },
             [](float* m, const Args&) -> u64 {  // looks only at the 1st node
                 const u64 n = pega<u64>(m, w(0x10));
                 if (!n) return 0;
                 char* no = reinterpret_cast<char*>(n);
                 u64 prox, zero = 0;
                 std::memcpy(&prox, no + 0x48, 8);
                 std::memcpy(no + 0x48, &zero, 8);
                 const u32 res = static_cast<u32>(lista_tem_item_valido(m));
                 std::memcpy(no + 0x48, &prox, 8);
                 return res; },
             ESTRITO);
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
        else if (!std::strcmp(argv[i], "--mutantes")) g_mutantes = true;
        else if (!exe) exe = argv[i];
        else N = std::strtol(argv[i], nullptr, 0);
    }
    if (!exe || N <= 0) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--so nome] [--mutantes]\n", argv[0]);
        return 2;
    }
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "nao consegui ler/mapear %s em 0x140000000\n", exe);
        return 2;
    }
    testes(N, seed);
    if (g_mutantes) {
        std::printf("MUTANTES sobreviventes=%ld\n", g_vivos);
        return g_vivos ? 1 : 0;
    }
    std::printf("TOTAL difs=%ld seed=%llu N=%ld\n", g_total_difs, (unsigned long long)seed, N);
    return g_total_difs ? 1 : 0;
}

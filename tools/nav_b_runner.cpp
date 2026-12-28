// Frente nav_b: diferencial das puras 0x860000-0x8affff contra o exe mapeado em
// 0x140000000 (ms_abi + mmap, Linux x86-64). Adaptado de tools/utila_runner.cpp.
// Uso: nav_b_runner <exe> [N] [--seed S] [--so trecho]
// Ponteiros vao no buffer como deslocamento (~0 = nulo), lista Args::p.
#include "d3priv/nav_b.hpp"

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
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

MS void* memset_host(void* d, int c, std::size_t n) { return std::memset(d, c, n); }
MS void* memmove_host(void* d, const void* s, std::size_t n) { return std::memmove(d, s, n); }

struct Arena {
    char* base = nullptr;
    void* at(u64 va) const { return base + (va - 0x140000000ull); }
    // thunk "jmp qword ptr [rip+d]" -> RVA do slot da IAT
    u32 iat_de(u32 rva) const {
        i32 d;
        std::memcpy(&d, base + rva + 2, 4);
        return rva + 6 + static_cast<u32>(d);
    }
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
        std::memcpy(base + iat_de(0xc74392), &t, sizeof t);
        t = reinterpret_cast<void*>(&memmove_host);
        std::memcpy(base + iat_de(0xc7437a), &t, sizeof t);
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

constexpr int kMax = 4096;

float f_de(u32 u) {
    float f;
    std::memcpy(&f, &u, 4);
    return f;
}

struct Args {
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    i64 i = 0, j = 0;
    float f[4] = {};
    double g[3] = {};
    int np = 0;
    int p[512];  // palavras que contem ponteiro (guardado como deslocamento em bytes)
    int usado = 512;
    void ptr(float* m, int palavra, int alvo_palavra) {
        poe<u64>(m, palavra, static_cast<u64>(alvo_palavra) * 4);
        p[np++] = palavra;
    }
    void nulo(float* m, int palavra) {
        poe<u64>(m, palavra, ~0ull);
        p[np++] = palavra;
    }
};

enum Nan { ESTRITO, FLOAT, DUPLO };
enum Ret { INT, RF, RD };

long g_total_difs = 0;
const char* g_filtro = nullptr;

void para_endereco(float* m, const Args& x, bool ida) {
    const u64 base = reinterpret_cast<u64>(m);
    for (int k = 0; k < x.np; k++) {
        u64 v = pega<u64>(m, x.p[k]);
        if (ida) v = v == ~0ull ? 0 : v + base;
        else if (v == 0) v = ~0ull;
        else if (v - base < kMax * 4) v -= base;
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
u32 rnd32(Rng& r) { return r.n(8) == 0 ? (r.n(2) ? 0u : ~0u) : r.w(); }
void lixo(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, rnd32(r));
}
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(6) == 0) return r.especial();
    if (r.n(32) == 0) return 0.0f;
    if (r.n(6) == 0) return static_cast<float>(r.n(9) - 4) * 2.5f;
    return r.uni(a, b);
}
// finito sempre: usado onde NaN/inf fariam o original rodar "para sempre"
float ff(Rng& r, float a, float b) {
    if (r.n(5) == 0) return static_cast<float>(r.n(static_cast<int>((b - a) / 2.5f) + 1)) * 2.5f + a;
    if (r.n(12) == 0) {  // vizinho de uma fronteira de celula
        u32 u = static_cast<u32>(0x40200000u * 1u) + static_cast<u32>(r.n(5) - 2);
        return f_de(u);
    }
    return r.uni(a, b);
}
#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define AMBOS(corpo_o, corpo_n)                               \
    [](float* m, const Args& x) -> u64 { (void)x; corpo_o; }, \
    [](float* m, const Args& x) -> u64 { (void)x; corpo_n; }

u8* B(float* m, int palavra) { return reinterpret_cast<u8*>(m + palavra); }
u64 rel(const void* p, const void* base) {
    return p ? static_cast<u64>(static_cast<const u8*>(p) - static_cast<const u8*>(base)) : ~0ull;
}

void testes(long N, u64 seed) {
    using namespace d3priv;
    // ---- lista de ids ----
    {
        typedef MS void (*T)(void*);
        roda("lista_ids_reinicia", N, seed,
             [](Rng& r, float* m, Args& x) { x.usado = 1200; lixo(r, m, 0, 1200); },
             AMBOS(ORIG(T, 0x140860590)(m); return 0, lista_ids_reinicia(m); return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(void*, const void*);
        roda("lista_ids_preenche", N / 4, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 1600;
                 lixo(r, m, 0, 1600);
                 const int n = r.n(6) == 0 ? 0 : r.n(21);
                 x.ptr(m, 1200 + 6, 1220);
                 poe<i32>(m, 1208, n);
                 for (int k = 0; k < 20; k++) {
                     x.ptr(m, 1220 + 2 * k, 1300 + 12 * k);
                     poe<u32>(m, 1300 + 12 * k + 4, r.w());
                 }
             },
             AMBOS(ORIG(T, 0x140860520)(m, m + 1200); return 0,
                   lista_ids_preenche(m, m + 1200); return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(void*);
        roda("campos_zera_8", N, seed,
             [](Rng& r, float* m, Args& x) { x.usado = 64; lixo(r, m, 0, 64); },
             AMBOS(ORIG(T, 0x14086a3d0)(m); return 0, campos_zera_8(m); return 0), ESTRITO);
    }
    // ---- hash / mapas / busca ----
    {
        typedef MS u32 (*T)(i32, const char*);
        auto g = [](Rng& r, float* m, Args& x) {
            u8* s = B(m, 0);
            for (int k = 0; k < 2048; k++) s[k] = r.n(24) == 0 ? 0 : static_cast<u8>(1 + r.n(255));
            s[2047] = 0;
            x.a = r.n(10) == 0 ? -1 : r.n(8);
            x.b = 512;
        };
        roda("hash_nome_54", N / 2, seed, g,
             AMBOS(return ORIG(T, 0x14087d340)(x.a, reinterpret_cast<char*>(m) + x.b),
                   return hash_nome_54(x.a, reinterpret_cast<char*>(m) + x.b)), ESTRITO);
        roda("hash_nome_94", N / 2, seed, g,
             AMBOS(return ORIG(T, 0x14087d3c0)(x.a, reinterpret_cast<char*>(m) + x.b),
                   return hash_nome_94(x.a, reinterpret_cast<char*>(m) + x.b)), ESTRITO);
    }
    {
        typedef MS u32 (*T)(u32, const void*);
        roda("mapa_u32_busca", N, seed,
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 0, 256);
                 const u32 mask = static_cast<u32>((1 << r.n(4)) - 1);
                 poe<u32>(m, 0, mask);
                 x.ptr(m, 4, 16);  // baldes
                 u32 chave[12];
                 int cabeca[8];
                 for (int k = 0; k < 8; k++) cabeca[k] = -1;
                 for (int k = 0; k < 12; k++) {
                     chave[k] = r.n(3) == 0 ? static_cast<u32>(r.n(4)) : r.w();
                     u32 h = 0x811c9dc5u;
                     for (int s = 0; s < 32; s += 8) h = (h ^ ((chave[k] >> s) & 0xff)) * 0x1000193u;
                     const int b = static_cast<int>(h & mask);
                     const int no = 64 + 6 * k;
                     if (cabeca[b] < 0) x.nulo(m, no);
                     else x.ptr(m, no, cabeca[b]);
                     poe(m, no + 2, chave[k]);
                     cabeca[b] = no;
                 }
                 for (int k = 0; k < 8; k++) {
                     if (cabeca[k] < 0) x.nulo(m, 16 + 2 * k);
                     else x.ptr(m, 16 + 2 * k, cabeca[k]);
                 }
                 x.a = static_cast<int>(r.n(3) == 0 ? r.w() : chave[r.n(12)]);
             },
             AMBOS(return ORIG(T, 0x14087d400)(static_cast<u32>(x.a), m),
                   return mapa_u32_busca(static_cast<u32>(x.a), m)), ESTRITO);
    }
    {
        typedef MS u32 (*T)(const void*, i32);
        auto g = [](int n_pal, int arr_pal, int passo) {
            return [=](Rng& r, float* m, Args& x) {
                x.usado = 1200;
                lixo(r, m, 0, 1200);
                const int n = r.n(8) == 0 ? -r.n(3) : r.n(12);
                poe<i32>(m, n_pal, n);
                x.ptr(m, arr_pal, 100);
                for (int k = 0; k < 12; k++) poe<i32>(m, 100 + 4 + passo * k, r.n(12) - 3);
                x.a = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(14) - 4;
            };
        };
        roda("indice_por_id_18", N, seed, g(5, 24, 6),
             AMBOS(return ORIG(T, 0x14087db80)(m, x.a),
                   return static_cast<u32>(indice_por_id_18(m, x.a))), ESTRITO);
        roda("contem_id_18", N, seed, g(5, 24, 6),
             AMBOS(return ORIG(T, 0x14087e6b0)(m, x.a),
                   return static_cast<u32>(contem_id_18(m, x.a))), ESTRITO);
        roda("indice_por_id_b0", N, seed, g(4, 20, 44),
             AMBOS(return ORIG(T, 0x14087e750)(m, x.a),
                   return static_cast<u32>(indice_por_id_b0(m, x.a))), ESTRITO);
    }
    {
        typedef MS u32 (*T)(u32);
        auto g = [](Rng& r, float*, Args& x) { x.a = static_cast<int>(r.n(4) == 0 ? r.w() : r.n(20) - 3); };
        roda("mapeia_6a8", N, seed, g,
             AMBOS(return ORIG(T, 0x14087f040)(x.a), return static_cast<u32>(mapeia_6a8(x.a))), ESTRITO);
        roda("mapeia_codigo_14", N, seed, g,
             AMBOS(return ORIG(T, 0x14087f170)(x.a), return mapeia_codigo_14(x.a)), ESTRITO);
    }
    // ---- inicializadores ----
    {
        typedef MS void (*T)(void*, void*);
        auto g = [](int pal) {
            return [=](Rng& r, float* m, Args& x) { x.usado = pal; lixo(r, m, 0, pal); };
        };
#define INI(nome, va, pal, nv)                                                                  \
    roda(nome, pal > 100 ? N / 4 : N, seed, g(pal),                                             \
         AMBOS(ORIG(T, va)(nullptr, m); return 0, nv(m); return 0), ESTRITO)
        INI("inicia_bloco_1060", 0x14087d4f0, 1060, inicia_bloco_1060);
        INI("inicia_bloco_120", 0x14087db50, 80, inicia_bloco_120);
        INI("inicia_bloco_548", 0x14087e9b0, 348, inicia_bloco_548);
        INI("inicia_bloco_20a", 0x1408825e0, 16, inicia_bloco_20a);
        INI("inicia_bloco_74", 0x140882e90, 40, inicia_bloco_74);
        INI("inicia_bloco_20b", 0x140888260, 16, inicia_bloco_20b);
        INI("inicia_bloco_38", 0x140888c40, 20, inicia_bloco_38);
#undef INI
    }
    {
        typedef MS void (*T)(void*, void*);
        roda("zera_campo_190", N / 2, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 700;
                 lixo(r, m, 0, 700);
                 poe<i32>(m, 8, r.n(8) == 0 ? -r.n(3) : r.n(7));
                 x.ptr(m, 10, 32);
             },
             AMBOS(ORIG(T, 0x140888c70)(nullptr, m); return 0, zera_campo_190(m); return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(void*);
        roda("inicia_registro_90", N, seed,
             [](Rng& r, float* m, Args& x) { x.usado = 48; lixo(r, m, 0, 48); },
             AMBOS(ORIG(T, 0x14089a000)(m); return 0, inicia_registro_90(m); return 0), ESTRITO);
    }
    // ---- vetores de 0x78 ----
    {
        typedef MS void (*T)(void*, void*);
        roda("zera_elementos_78", N / 2, seed,
             [](Rng& r, float* m, Args& x) { x.usado = 270; lixo(r, m, 0, 270); x.a = r.n(9); },
             AMBOS(ORIG(T, 0x1408867a0)(m + 4, m + 4 + 30 * x.a); return 0,
                   zera_elementos_78(m + 4, m + 4 + 30 * x.a); return 0), ESTRITO);
    }
    {
        typedef MS void* (*T)(const void*, const void*, void*);
        roda("copia_elementos_78", N / 2, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 600;
                 lixo(r, m, 0, 600);
                 x.a = r.n(7);
                 x.b = r.n(3) == 0 ? r.n(100) : 300;  // destino (as vezes sobreposto)
                 x.c = r.n(4) == 0 ? r.n(30) : 0;     // fim nao multiplo
             },
             AMBOS(return rel(ORIG(T, 0x1408867f0)(m + 8, m + 8 + 30 * x.a + x.c, m + x.b), m),
                   return rel(copia_elementos_78(m + 8, m + 8 + 30 * x.a + x.c, m + x.b), m)),
             ESTRITO);
    }
    {
        typedef MS void* (*T)(void*, const void*, const void*, void*);
        roda("coleta_campo_68", N / 2, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 400;
                 lixo(r, m, 0, 400);
                 x.a = r.n(8);
                 for (int k = 0; k < 8; k++)
                     if (r.n(2)) poe<u32>(m, 8 + 30 * k + 18, 0);
                 x.ptr(m, 300, 320);  // *pit
                 x.nulo(m, 302);      // out
             },
             AMBOS(return rel(ORIG(T, 0x140886970)(m + 302, m + 8, m + 8 + 30 * x.a, m + 300), m),
                   return rel(coleta_campo_68(m + 302, m + 8, m + 8 + 30 * x.a,
                                              reinterpret_cast<std::uint64_t**>(m + 300)), m)),
             ESTRITO);
    }
    // ---- tabelas fixas ----
    auto chave_de = [](u64 va, int n, int passo) {
        return [=](Rng& r, float*, Args& x) {
            u32 k;
            std::memcpy(&k, static_cast<const u8*>(ar.at(va)) + r.n(n) * passo + (passo == 8 ? r.n(2) * 4 : 0), 4);
            if (r.n(3) == 0) k = r.n(2) ? r.w() : k + static_cast<u32>(r.n(5) - 2);
            x.a = static_cast<int>(k);
        };
    };
#define TAB(va) static_cast<const u8*>(ar.at(va))
    {
        typedef MS const u8* (*T)(i32);
        roda("tabela_busca_34", N, seed, chave_de(0x1410cf2d0, 19, 0x34),
             AMBOS(return rel(ORIG(T, 0x140888120)(x.a), TAB(0x1410cf1e0)),
                   return rel(tabela_busca_34(x.a, TAB(0x1410cf2d0)), TAB(0x1410cf1e0))), ESTRITO);
        roda("tabela_busca_28", N, seed, chave_de(0x1410cf1e0, 6, 0x28),
             AMBOS(return rel(ORIG(T, 0x140888150)(x.a), TAB(0x1410cf1e0)),
                   return rel(tabela_busca_28(x.a, TAB(0x1410cf1e0)), TAB(0x1410cf1e0))), ESTRITO);
    }
    {
        typedef MS u32 (*T)(u32);
        roda("tabela_par_contem", N, seed, chave_de(0x1410d6e80, 19, 8),
             AMBOS(return ORIG(T, 0x1408891b0)(x.a),
                   return static_cast<u32>(tabela_par_contem(x.a, TAB(0x1410d6e80)))), ESTRITO);
    }
    {
        typedef MS void (*T)(i32, i32*);
        roda("tabela_40_campo_3c", N, seed, chave_de(0x1410cfd30, 453, 0x40),
             AMBOS(ORIG(T, 0x1408891e0)(x.a, em<i32>(m, 4)); return 0,
                   tabela_40_campo_3c(x.a, em<i32>(m, 4), TAB(0x1410cfd30)); return 0), ESTRITO);
    }
    {
        typedef MS u64 (*T)(i32);
        roda("tabela_40_campo_18", N, seed, chave_de(0x1410cfd30, 453, 0x40),
             AMBOS(return ORIG(T, 0x140889280)(x.a),
                   return tabela_40_campo_18(x.a, TAB(0x1410cfd30), 0x1410d6f18ull)), ESTRITO);
    }
    {
        typedef MS void (*T)(i32, i32*, i32*);
        roda("tabela_40_par_34", N, seed, chave_de(0x1410cfd30, 453, 0x40),
             AMBOS(ORIG(T, 0x1408892b0)(x.a, em<i32>(m, 4), em<i32>(m, 5)); return 0,
                   tabela_40_par_34(x.a, em<i32>(m, 4), em<i32>(m, 5), TAB(0x1410cfd30)); return 0),
             ESTRITO);
    }
#undef TAB
    {
        typedef MS u32 (*T)(const void*, u32*);
        roda("sorteio_ponderado", N / 2, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 1600;
                 lixo(r, m, 0, 32);
                 const int n = r.n(10) == 0 ? -r.n(2) : r.n(15);
                 poe<i32>(m, 8, n);
                 x.ptr(m, 10, 32);
                 const int modo = r.n(4);
                 for (int k = 0; k < 14; k++)
                     poe<u32>(m, 32 + 102 * k + 25,
                              modo == 0 ? r.w() : modo == 1 ? (r.n(3) ? 0u : 1u) : modo == 2 ? 16u
                                                                  : static_cast<u32>(r.n(100)));
                 lixo(r, m, 24, 2);
             },
             AMBOS(return ORIG(T, 0x1408885f0)(m, em<u32>(m, 24)),
                   return static_cast<u32>(sorteio_ponderado(m, em<u32>(m, 24)))), ESTRITO);
    }
    // ---- regioes ----
    auto g_reg = [](Rng& r, float* m, Args& x) {
        x.usado = 400;
        const int n = r.n(9);
        poe<u32>(m, 30, static_cast<u32>(n));
        for (int k = 0; k < 8; k++) {
            const int reg = 64 + 16 * k;
            x.ptr(m, 32 + 2 * k, reg);
            for (int c = 0; c < 2; c++) {
                float lo = fv(r, -10, 10), hi = fv(r, -10, 10);
                if (lo > hi && r.n(8)) std::swap(lo, hi);
                m[reg + 6 + c] = lo;
                m[reg + 8 + c] = hi;
            }
        }
        for (int c = 0; c < 6; c++)
            m[300 + c] = r.n(4) == 0 ? m[64 + 16 * r.n(8) + 6 + r.n(4)] : fv(r, -10, 10);
        if (r.n(2)) { m[302] = m[300]; m[303] = m[301]; }
        for (int k = 0; k < 8; k++) x.nulo(m, 340 + 2 * k);
    };
    {
        typedef MS const void* (*T)(const void*, const float*);
        roda("regiao_no_ponto", N, seed, g_reg,
             AMBOS(return rel(ORIG(T, 0x14089fbc0)(m, m + 300), m),
                   return rel(regiao_no_ponto(m, m + 300), m)), ESTRITO);
    }
    {
        typedef MS u32 (*T)(const void*, const float*, const float*, const void**);
        roda("regioes_que_contem", N, seed, g_reg,
             AMBOS(return ORIG(T, 0x14089fc00)(m, m + 300, m + 302, em<const void*>(m, 340)),
                   return regioes_que_contem(m, m + 300, m + 302, em<const void*>(m, 340))), ESTRITO);
    }
    // ---- arvore: 6 nos de 48 palavras; +0x70 pai, +0x78 n, +0x80 filhos[8] ----
    auto g_arv = [](Rng& r, float* m, Args& x) {
        x.usado = 6 * 48;
        lixo(r, m, 0, 6 * 48);
        int pai[6], filhos[6][8], nf[6] = {};
        pai[0] = -1;
        for (int k = 1; k < 6; k++) {
            pai[k] = r.n(4) == 0 ? -1 : (r.n(2) ? 0 : r.n(k));
            if (pai[k] >= 0) filhos[pai[k]][nf[pai[k]]++] = k;
        }
        for (int k = 0; k < 6; k++) {
            if (pai[k] < 0) x.nulo(m, 48 * k + 28);
            else x.ptr(m, 48 * k + 28, 48 * pai[k]);
            poe<u32>(m, 48 * k + 30, static_cast<u32>(nf[k]));
            for (int j = 0; j < 8; j++) {
                if (j < nf[k]) x.ptr(m, 48 * k + 32 + 2 * j, 48 * filhos[k][j]);
                else x.nulo(m, 48 * k + 32 + 2 * j);
            }
        }
        x.a = r.n(6);
        x.b = r.n(4) == 0 ? -1 : r.n(6);
        if (r.n(8) == 0) x.b = pai[x.a];
    };
    {
        typedef MS void (*T)(void*, void*);
        roda("no_muda_pai", N, seed, g_arv,
             AMBOS(ORIG(T, 0x1408a0b50)(m + 48 * x.a, x.b < 0 ? nullptr : m + 48 * x.b); return 0,
                   no_muda_pai(m + 48 * x.a, x.b < 0 ? nullptr : m + 48 * x.b); return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(void*);
        roda("no_desmonta", N, seed, g_arv,
             AMBOS(ORIG(T, 0x14089fa40)(m + 48 * x.a); return 0,
                   no_desmonta(m + 48 * x.a); return 0), ESTRITO);
    }
    // ---- navegacao ----
    {
        typedef MS u32 (*T)(const void*, const u32*, u32, u32, const float*, float*, u32*, float*);
        roda("caixa_mais_proxima", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 960;
                 lixo(r, m, 0, 960);
                 x.ptr(m, 22, 32);  // obj+0x58
                 x.ptr(m, 34, 64);  // +8
                 const int nw = r.n(8) == 0 ? 0 : 1 + r.n(3);
                 u32 pop = 0;
                 for (int w = 0; w < 3; w++) {
                     u32 b = r.w() & r.w() & r.w();
                     if (r.n(4) == 0) b &= r.w() & r.w();
                     poe(m, 900 + w, b);
                     if (w < nw) pop += static_cast<u32>(__builtin_popcount(b));
                 }
                 for (int k = 0; k < 96; k++) {
                     const int e = 64 + 8 * k;
                     for (int c = 0; c < 3; c++) {
                         float lo = fv(r, -20, 20), hi = lo + fv(r, 0, 12);
                         m[e + c] = lo;
                         m[e + 3 + c] = hi;
                     }
                 }
                 m[910] = fv(r, -20, 20);
                 m[911] = fv(r, -20, 20);
                 m[912] = fv(r, 0, 25);
                 x.a = nw;
                 x.b = static_cast<int>(r.n(5) == 0 ? static_cast<u32>(r.n(40)) : pop);
             },
             AMBOS(return ORIG(T, 0x1408a0c00)(m, em<u32>(m, 900), x.a, x.b, m + 910, m + 920,
                                              em<u32>(m, 924), m + 928),
                   return static_cast<u32>(caixa_mais_proxima(m, em<u32>(m, 900), x.a, x.b, m + 910,
                                                              m + 920, em<u32>(m, 924), m + 928))),
             FLOAT);
    }
    // grade: obj+0x58 -> g (palavra 32); celulas em 100 (6 bytes), triangulos em 600, bitmap 900
    auto g_grade = [](Rng& r, float* m, Args& x) {
        x.usado = 960;
        lixo(r, m, 0, 960);
        x.ptr(m, 22, 32);
        const int w = 1 + r.n(8), h = 1 + r.n(8);
        m[32 + 13] = r.n(3) == 0 ? 0.4f : fv(r, 0.1f, 2.0f);
        poe<i32>(m, 32 + 15, w);
        poe<i32>(m, 32 + 16, h);
        x.ptr(m, 32 + 18, 100);
        x.ptr(m, 32 + 24, 600);
        const u16 bits = static_cast<u16>(r.n(2) ? 0x27 : 0xffff);
        for (int k = 0; k < 64; k++) {
            std::uint16_t c[3] = {static_cast<std::uint16_t>(r.w() & bits),
                                  static_cast<std::uint16_t>(r.n(6)),
                                  static_cast<std::uint16_t>(r.n(250))};
            std::memcpy(B(m, 100) + 6 * k, c, 6);
        }
        for (int k = 0; k < 256; k++) {
            std::uint16_t t[2] = {static_cast<std::uint16_t>(r.w() & bits),
                                  static_cast<std::uint16_t>(r.n(512))};
            std::memcpy(B(m, 600) + 4 * k, t, 4);
        }
        for (int k = 0; k < 4; k++) m[870 + k] = fv(r, -10, 30);
        x.a = static_cast<int>(r.w() & (r.n(2) ? 7 : 0xffff));  // inclui
        x.b = static_cast<int>(r.w() & (r.n(2) ? 7 : 0xffff));  // exclui
        x.c = r.n(2) ? 0x10 : static_cast<int>(r.w() & ~0x10u);
        x.d = r.n(64);
    };
    {
        typedef MS void (*T)(const void*, const void*, std::uint16_t, std::uint16_t, u32, u32*, i32*,
                             i32*);
        roda("celula_marca_triangulos", N, seed, g_grade,
             AMBOS(ORIG(T, 0x1408a3ae0)(m + 32, B(m, 100) + 6 * x.d, x.a, x.b, x.c, em<u32>(m, 900),
                                        em<i32>(m, 920), em<i32>(m, 921));
                   return 0,
                   celula_marca_triangulos(m + 32, B(m, 100) + 6 * x.d, x.a, x.b, x.c,
                                           em<u32>(m, 900), em<i32>(m, 920), em<i32>(m, 921));
                   return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(const void*, const float*, const float*, std::uint16_t, std::uint16_t,
                             u32, u32*, i32*, i32*);
        roda("grade_coleta_triangulos", N / 4, seed, g_grade,
             AMBOS(ORIG(T, 0x1408a1100)(m, m + 870, m + 872, x.a, x.b, x.c, em<u32>(m, 900),
                                        em<i32>(m, 920), em<i32>(m, 921));
                   return 0,
                   grade_coleta_triangulos(m, m + 870, m + 872, x.a, x.b, x.c, em<u32>(m, 900),
                                           em<i32>(m, 920), em<i32>(m, 921));
                   return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(void*, const u64*, const u32*);
        roda("busca_inicia_no", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 64;
                 lixo(r, m, 0, 64);
                 x.a = r.n(4) == 0 ? r.n(12) : 32;
                 x.b = r.n(4) == 0 ? r.n(12) : 40;
             },
             AMBOS(ORIG(T, 0x1408a4160)(m, em<u64>(m, x.a & ~1), em<u32>(m, x.b)); return 0,
                   busca_inicia_no(m, em<u64>(m, x.a & ~1), em<u32>(m, x.b)); return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(void*, const u32*);
        roda("busca_inicia_vazio", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 64;
                 lixo(r, m, 0, 64);
                 x.a = r.n(4) == 0 ? r.n(12) : 32;
             },
             AMBOS(ORIG(T, 0x1408a43b0)(m, em<u32>(m, x.a)); return 0,
                   busca_inicia_vazio(m, em<u32>(m, x.a)); return 0), ESTRITO);
    }
    {
        typedef MS float (*T)(const void*, i32, i32);
        roda("altura_celula", N, seed,
             [](Rng& r, float* m, Args& x) {
                 lixo(r, m, 0, 512);
                 const int w = 1 + r.n(12), h = 1 + r.n(12);
                 poe<i32>(m, 0, w);
                 poe<i32>(m, 1, h);
                 x.ptr(m, 8, 64);
                 for (int k = 0; k < 144; k++) m[64 + 2 * k] = fv(r, -50, 50);
                 x.a = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(20) - 4;
                 x.b = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(20) - 4;
             },
             AMBOS(return cru(ORIG(T, 0x1408a4360)(m, x.a, x.b)),
                   return cru(altura_celula(m, x.a, x.b))), ESTRITO, RF);
    }
    // mapa+0x60 -> hm (palavra 40): +0x40 w, +0x44 h, +0x60 celulas {altura, flags} (palavra 100)
    {
        typedef MS u32 (*T)(const float*, const float*, const void*, std::uint16_t, std::uint16_t,
                            u32, float*);
        roda("raio_terreno", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 440;
                 lixo(r, m, 0, 440);
                 x.ptr(m, 24, 40);
                 const int w = 1 + r.n(12), h = 1 + r.n(12);
                 poe<i32>(m, 40 + 16, w);
                 poe<i32>(m, 40 + 17, h);
                 x.ptr(m, 40 + 24, 100);
                 const float base = r.uni(-3, 3), var = r.n(3) == 0 ? 0.0f : r.uni(0, 6);
                 const int p20 = r.n(3) == 0 ? 2 : 24;
                 for (int k = 0; k < 144; k++) {
                     m[100 + 2 * k] = base + (var > 0 ? r.uni(-var, var) : 0.0f);
                     if (r.extremo && r.n(40) == 0) m[100 + 2 * k] = r.especial();
                     u32 f = r.w() & 0xffffffdfu;
                     if (r.n(p20) == 0) f |= 0x20;
                     poe(m, 101 + 2 * k, f);
                 }
                 const float lx = 2.5f * static_cast<float>(w), ly = 2.5f * static_cast<float>(h);
                 m[400] = ff(r, -5, lx + 5);
                 m[401] = ff(r, -5, ly + 5);
                 m[404] = ff(r, -5, lx + 5);
                 m[405] = ff(r, -5, ly + 5);
                 if (r.n(3) == 0) {  // segmento curto (dentro de 1-2 celulas)
                     m[404] = m[400] + r.uni(-3, 3);
                     m[405] = m[401] + r.uni(-3, 3);
                 }
                 if (r.n(10) == 0) m[404] = m[400];
                 if (r.n(10) == 0) m[405] = m[401];
                 if (r.n(20) == 0) m[404] = std::nextafter(m[400], r.n(2) ? 1e9f : -1e9f);  // nunca NaN
                 m[402] = base + r.uni(-8, 8);
                 m[406] = r.n(5) == 0 ? m[402] : base + r.uni(-8, 8);
                 if (r.extremo && r.n(10) == 0) m[r.n(2) ? 402 : 406] = r.especial();
                 x.a = static_cast<int>(r.n(2) ? 0xffffu : r.w() & 0xffffu);
                 x.b = static_cast<int>(r.n(2) ? 0u : r.w() & r.w() & 0xffffu);
                 x.c = r.n(2) ? 0 : static_cast<int>(r.n(2) ? 1u : r.w());
             },
             AMBOS(return ORIG(T, 0x1408a43f0)(m + 400, m + 404, m, x.a, x.b, x.c, m + 420),
                   return static_cast<u32>(raio_terreno(m + 400, m + 404, m, x.a, x.b, x.c,
                                                        m + 420))), FLOAT);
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

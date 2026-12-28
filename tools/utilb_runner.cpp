// Fase 3 SWEEP-2: diferencial das 33 folhas puras de util_b contra as originais
// do exe mapeado em 0x140000000 (ms_abi + mmap, Linux x86-64).
// Uso: utilb_runner <exe> [N] [--seed S] [--so <trecho-do-nome>]
//   N casos por funcao (padrao 300000) + N/2 extremos.
// Mesma infraestrutura do utila_runner: buffer unico (entradas + saidas) para os
// dois lados, comparacao do buffer INTEIRO e do retorno, ponteiros internos como
// deslocamento em bytes (Args::p). Dependencia injetada igual nos dois: cosf do host.
#include "d3priv/util_b.hpp"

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

MS float cosf_host(float a) { return std::cos(a); }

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
        void* t = reinterpret_cast<void*>(&cosf_host);
        std::memcpy(base + 0xfc22d8, &t, sizeof t);  // IAT crt-math!cosf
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

constexpr int kMax = 8192;

struct Args {
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    i64 i = 0, j = 0;
    float f[4] = {};
    double g[3] = {};
    int np = 0;
    int p[96];  // palavras que contem ponteiro (guardado como deslocamento em bytes)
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
    int sujo = kMax;
    alignas(16) static float base[kMax], mo[kMax], mn[kMax];
    for (long i = 0; i < N + N / 2; i++) {
        rng.extremo = i >= N;
        for (int k = 0; k < sujo; k++) base[k] = -7777.25f;
        Args x;
        gera(rng, base, x);
        sujo = x.usado;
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
float fv(Rng& r, float a, float b) {
    if (r.extremo && r.n(8) == 0) return r.especial();
    if (r.n(64) == 0) return 0.0f;
    return r.uni(a, b);
}
void vec(Rng& r, float* m, int palavra, int np, float esc) {
    for (int k = 0; k < np; k++) m[palavra + k] = fv(r, -esc, esc);
    if (r.n(12) == 0)
        for (int k = 0; k < np; k++) m[palavra + k] = static_cast<float>(r.n(3) - 1);
}
// base + perturbacao em varias escalas (coincidente, abaixo/acima de 1e-6 e 1e-4)
float perto(Rng& r, float base) {
    static const float e[] = {0.0f, 3e-7f, 2e-6f, 5e-5f, 3e-4f, 0.05f, 1.0f, 20.0f};
    return base + e[r.n(8)] * static_cast<float>(r.n(3) - 1);
}
void bytes_rand(Rng& r, float* m, int palavra, int np) {
    for (int k = 0; k < np; k++) poe(m, palavra + k, r.n(8) == 0 ? (r.n(2) ? 0u : ~0u) : r.w());
}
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
    if (r.n(8) == 0) return 0.0;
    return r.n(3) == 0 ? static_cast<double>(r.n(2001) - 1000) : r.unid(-1e6, 1e6);
}
i64 tempo_us(Rng& r) {
    switch (r.n(5)) {
        case 0: return r.n(5) - 2;
        case 1: return static_cast<i64>(r.g());
        case 2: return r.n(2) ? INT64_MAX - r.n(3) : INT64_MIN + r.n(3);
        default: return r.n(5000001);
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

#define ORIG(T, va) reinterpret_cast<T>(ar.at(va))
#define AMBOS(corpo_o, corpo_n)                                \
    [](float* m, const Args& x) -> u64 { (void)x; corpo_o; },  \
    [](float* m, const Args& x) -> u64 { (void)x; corpo_n; }

// vertices do pano (0x1404d1660): n em +0x14, a[3]/b[3] em +0xc7c + 32k
void g_pano(Rng& r, float* m, Args& x, bool area) {
    x.usado = 5920;
    const int n = area ? 2 + r.n(12) : r.n(14) - 1;
    poe<i32>(m, 5, n);
    const float cx = r.uni(-50, 50), cy = r.uni(-50, 50), cz = r.uni(-50, 50);
    const int modo = r.n(4);
    for (int k = -1; k < 16; k++) {
        const int w = 799 + 8 * k;
        for (int c = 0; c < 6; c++) {
            const float base = c % 3 == 0 ? cx : c % 3 == 1 ? cy : cz;
            float v = modo == 0 ? fv(r, -50, 50) : modo == 1 ? base : perto(r, base);
            if (modo == 1 && r.n(6) == 0) v = perto(r, base);
            if (r.extremo && r.n(40) == 0) v = r.especial();
            m[w + c] = v;
        }
    }
    vec(r, m, 5908, 3, 1);
    x.a = n <= 0 ? 0 : r.n(3) == 0 ? 0 : r.n(n + 1);
}

// vertice da fita: 21 palavras
void g_verts(Rng& r, float* m, int base, int nv, float esc) {
    for (int i = 0; i < nv; i++) {
        float* v = m + base + 21 * i;
        for (int k = 0; k < 21; k++) v[k] = fv(r, -1, 1);
        vec(r, v, 0, 3, esc);
        vec(r, v, 9, 3, esc);
        v[12] = fv(r, 0, 1);
        poe<i32>(v, 13, r.n(nv));
    }
}
// segmentos (0x1c): a, b, raio
void g_segs(Rng& r, float* m, int base, int ns) {
    for (int k = 0; k < ns; k++) {
        float* s = m + base + 7 * k;
        vec(r, s, 0, 3, 3);
        vec(r, s, 3, 3, 3);
        if (r.n(6) == 0)
            for (int c = 0; c < 3; c++) s[3 + c] = perto(r, s[c]);
        s[6] = fv(r, -0.5f, 4);
    }
}
void g_elos(Rng& r, float* m, int base, int n, int nv) {
    for (int k = 0; k < n; k++) {
        float* e = m + base + 6 * k;
        const int ia = r.n(nv);
        poe<i32>(e, 0, ia);  // ponta repetida (0/0 com w=0) so de vez em quando
        poe<i32>(e, 1, r.n(12) == 0 ? ia : (ia + 1 + r.n(nv - 1)) % nv);
        e[2] = r.n(4) == 0 ? 0.0f : fv(r, 0, 20);
        e[3] = fv(r, 0, 1);
        e[4] = fv(r, 0, 1);
        e[5] = fv(r, 0, 1);
    }
}

// arvore da curva de animacao (0x140586c70)
void g_arvore(Rng& r, float* m, Args& x) {
    x.usado = 800;
    x.ptr(m, 8, 600);    // p+0x20: folhas (36 bytes)
    x.ptr(m, 14, 80);    // p+0x38: nos (0x12c)
    x.ptr(m, 22, 540);   // ctx+0x18
    x.ptr(m, 26, 660);   // ctx+0x28
    x.ptr(m, 30, 720);   // ctx+0x38
    for (int k = 32; k < 70; k++) m[k] = fv(r, -1, 3);
    const int nn = 1 + r.n(6), nf = 1 + r.n(6);
    for (int k = 0; k < nn; k++) {
        float* no = m + 80 + 75 * k;
        const u32 tipo = r.n(24) == 0 ? static_cast<u32>(r.n(2) ? 4 : r.n(2) ? 0 : 8) :
                         static_cast<u32>(1 + r.n(7));
        poe<u32>(no, 0, tipo);
        const int ch = tipo == 6 ? 3 + r.n(6) : 2 + r.n(7);
        poe<u32>(no, 1, static_cast<u32>(ch));
        for (int c = 0; c < 16; c++) {
            const bool folha = k + 1 >= nn || r.n(2) == 0;
            poe<u32>(no, 2 + c, folha ? (0x80000000u | static_cast<u32>(r.n(nf)))
                                      : static_cast<u32>(k + 1 + r.n(nn - k - 1)));
        }
        poe<i32>(no, 18, r.n(3) == 0 ? 17 : r.n(17));
        float val = r.uni(-0.5f, 0.5f);
        for (int i = 0; i < 17; i++) {
            val += r.n(5) == 0 ? 0.0f : r.uni(0, 0.6f);
            const int sel = r.n(3) == 0 ? r.n(17) : 17;
            poe<i32>(no, 19 + 3 * i, sel);
            no[21 + 3 * i] = r.n(12) == 0 ? fv(r, -1, 3) : val;
        }
        poe<u32>(no, 73, r.n(3) == 0 ? static_cast<u32>(r.n(4)) : ~0u);
        // n pequeno (1: <=1; 6: <=2): a busca so para na chave sentinela (+inf)
        if ((tipo == 1 || tipo == 6) && r.n(12) == 0) {
            poe<u32>(no, 1, static_cast<u32>(tipo == 1 ? r.n(2) : 1 + r.n(2)));
            poe<i32>(no, 19 + 3 * 8, 17);
            poe<u32>(no, 21 + 3 * 8, 0x7f800000u);
        }
    }
    for (int k = 0; k < 6; k++) {
        float* e = m + 540 + 7 * k;
        // v = valor de uma chave (exata/quase) para acertar as fronteiras
        const float* no = m + 80 + 75 * (k < nn ? k : 0);
        const int i = r.n(8);
        e[2] = r.n(3) == 0 ? perto(r, no[21 + 3 * i]) : fv(r, -0.2f, 3);
        poe<u32>(e, 5, static_cast<u32>(r.n(4)));
        poe<u32>(e, 6, static_cast<u32>(r.n(4)));
    }
    // no tipo 3, ctx+0x18+8 tambem e a fracao; metade em [0,1]
    for (int k = 0; k < nf; k++) poe<i32>(m + 600 + 9 * k, 5, r.n(4) == 0 ? -1 : r.n(4));
    for (int k = 660; k < 760; k++) m[k] = fv(r, -2, 2);
    x.a = r.n(16) == 0 ? static_cast<int>(0x80000000u | static_cast<u32>(r.n(nf))) : 0;
    x.b = r.n(3) == 0 ? -1 : r.n(4);
    x.f[0] = fv(r, -1, 2);
    x.f[1] = fv(r, 0, 2);
}

// trilhas da curva (0x140587500)
void g_trilhas(Rng& r, float* m, Args& x) {
    x.usado = 420;
    x.ptr(m, 100, 120);  // tr+0xa0
    x.ptr(m, 104, 140);  // tr+0xb0
    x.ptr(m, 108, 160);  // tr+0xc0
    const int j = r.n(2);
    int quadro[9];
    int nk = 2 + r.n(7);
    quadro[0] = r.n(20) - 5;
    for (int i = 1; i < 9; i++) quadro[i] = quadro[i - 1] + (r.n(10) == 0 ? 0 : 1 + r.n(9));
    const int frame = quadro[0] - 3 + r.n(quadro[nk - 1] - quadro[0] + 8);
    const int base[3] = {200, 300, 370}, passo[3] = {4, 3, 2};
    for (int t = 0; t < 3; t++) {
        const int ent = 120 + 20 * t + 6 * j;
        poe<i32>(m, ent, nk);
        x.ptr(m, ent + 4, base[t]);
        for (int i = 0; i < 9; i++) {
            const int w = base[t] + passo[t] * i;
            poe<i32>(m, w, quadro[i]);
            if (t == 0) vec(r, m, w + 1, 3, 100);
            if (t == 2) m[w + 1] = fv(r, -1, 150);
            if (t == 1) {
                const bool zero = r.n(30) == 0;
                for (int c = 0; c < 2; c++) poe<u32>(m, w + 1 + c, zero ? 0u : r.w());
            }
        }
    }
    float* c = m + 16;
    for (int k = 0; k < 31; k++) c[k] = fv(r, -2, 2);
    static const int off[3][5] = {{0, 4, 2, 3, 1}, {11, 15, 13, 14, 12}, {24, 28, 26, 27, 25}};
    for (int t = 0; t < 3; t++) {
        poe<i32>(c, off[t][0], r.n(nk + 3));
        if (r.n(3) == 0) poe<u32>(c, off[t][1], 0);
        const int a = frame - 3 + r.n(5);
        poe<i32>(c, off[t][2], a);
        poe<i32>(c, off[t][3], a + r.n(8));
        c[off[t][4]] = fv(r, -5, 40);
    }
    x.a = j;
    x.b = frame;
    x.f[0] = static_cast<float>(frame) + (r.n(3) == 0 ? 0.0f : fv(r, -2, 2));
}

void testes(long N, u64 seed) {
    using namespace d3priv;
    // ---- texto / bits ----
    {
        typedef MS i64 (*T)(char*, u64, i32);
        roda("i32_para_texto", N, seed,
             [](Rng& r, float*, Args& x) {
                 static const u32 p10[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000,
                                           100000000, 1000000000};
                 u32 v = r.n(2) ? r.w() % (p10[r.n(10)] * (r.n(2) ? 1u : 4u) + 1)
                                : p10[r.n(10)] + static_cast<u32>(r.n(5) - 2);
                 if (r.n(8) == 0) v = r.w();
                 if (r.n(3) == 0) v = 0u - v;
                 if (r.n(40) == 0) v = r.n(2) ? 0x80000000u : 0x7fffffffu;
                 x.j = static_cast<i32>(v);
                 x.i = r.n(10) == 0 ? -1 : r.n(14);
             },
             AMBOS(return ORIG(T, 0x140c1daa0)(em<char>(m, 4), x.i, x.j),
                   return i32_para_texto(em<char>(m, 4), x.i, x.j)), ESTRITO);
    }
    {
        typedef MS u8 (*T)(void*, u32, u32, const u8*);
        roda("bits_copia_para_buffer", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 16, 300);
                 x.ptr(m, 0, 16);
                 x.a = r.n(600);
                 x.b = r.n(8) == 0 ? r.n(8) : r.n(300);
                 const u32 soma = x.a + x.b;
                 poe<u32>(m, 2, r.n(5) == 0 ? soma - 1 : r.n(3) == 0 ? soma : soma + r.n(1000));
                 x.c = r.n(8) == 0 ? 64 + r.n(200) : 800 + r.n(4);  // src (bytes); as vezes sobre o dst
             },
             AMBOS(return ORIG(T, 0x14015ec80)(m, x.a, x.b, em<u8>(m, 0) + x.c),
                   return bits_copia_para_buffer(m, x.a, x.b, em<u8>(m, 0) + x.c)), ESTRITO);
    }
    // ---- pano ----
    {
        typedef MS i32 (*T)(void*, i32, float*);
        roda("pano_normal_de_vertice", N, seed,
             [](Rng& r, float* m, Args& x) { g_pano(r, m, x, false); },
             AMBOS(return static_cast<u32>(ORIG(T, 0x1404d1660)(m, x.a, m + 16)),
                   return static_cast<u32>(pano_normal_de_vertice(m, x.a, m + 16))), FLOAT);
    }
    {
        typedef MS void (*T)(void*, i32, float*);
        roda("pano_area_normal", N, seed,
             [](Rng& r, float* m, Args& x) { g_pano(r, m, x, true); },
             AMBOS(ORIG(T, 0x1404d19e0)(m, x.a, m + 16); return 0,
                   pano_area_normal(m, x.a, m + 16); return 0), FLOAT);
    }
    {
        typedef MS float (*T)(void*);
        roda("pano_resolve_restricoes", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 400;
                 const int n = r.n(9) - 1, np = 1 + r.n(8);
                 x.ptr(m, 12, 32);
                 poe<i32>(m, 14, n);
                 const float cx = r.uni(-5, 5), cy = r.uni(-5, 5), cz = r.uni(-5, 5);
                 const bool junto = r.n(3) == 0;
                 for (int k = 0; k < np; k++) {
                     float* a = m + 200 + 12 * k;
                     for (int c = 0; c < 12; c++) a[c] = fv(r, -5, 5);
                     a[0] = r.n(4) == 0 ? (r.n(2) ? 0.0f : 3e-7f) : fv(r, 0, 2);
                     if (junto) {
                         a[1] = perto(r, cx);
                         a[2] = r.n(2) ? cy : perto(r, cy);
                         a[3] = r.n(2) ? cz : perto(r, cz);
                     }
                     if (r.n(5) == 0) a[7] = a[8] = a[9] = 0.0f;
                 }
                 for (int k = 0; k < 9; k++) {
                     float* par = m + 32 + 6 * k;
                     x.ptr(m, 32 + 6 * k, 200 + 12 * r.n(np));
                     x.ptr(m, 34 + 6 * k, 200 + 12 * r.n(np));
                     par[4] = r.n(5) == 0 ? (r.n(2) ? 0.0f : 3e-7f) : fv(r, -1, 8);
                 }
             },
             AMBOS(return cru(ORIG(T, 0x1404d5600)(m)), return cru(pano_resolve_restricoes(m))),
             FLOAT, RF);
    }
    // ---- transform ----
    {
        typedef MS float* (*T)(const float*, float*);
        auto g = [](Rng& r, float* m, Args& x) {
            vec(r, m, 0, 4, 1);
            vec(r, m, 4, 3, 100);
            m[7] = r.n(16) == 0 ? 0.0f : fv(r, -4, 4);
            static const int alvo[] = {16, 16, 16, 16, 0, 1, 2, 4};
            x.a = alvo[r.n(8)];
        };
        roda("transform_inverte", N, seed, g,
             AMBOS(return ORIG(T, 0x140837390)(m, m + x.a) - m,
                   return transform_inverte(m, m + x.a) - m), FLOAT);
        roda("transform_inverte_escala", N, seed, g,
             AMBOS(return ORIG(T, 0x1403aacb0)(m, m + x.a) - m,
                   return transform_inverte_escala(m, m + x.a) - m), FLOAT);
    }
    {
        auto g = [](Rng& r, float* m, Args& x) {
            bytes_rand(r, m, 25, 4);
            vec(r, m, 64 + 1, 3, 100);
            vec(r, m, 64 + 106, 3, 10);
            vec(r, m, 200, 3, 100);
            vec(r, m, 204, 3, 100);
            vec(r, m, 208, 4, 1);
            x.a = r.n(10) == 0 ? 65 + r.n(3) : 200;  // "de" sobre a posicao
            x.b = r.n(10) == 0 ? 65 + r.n(3) : 204;
        };
        typedef MS void (*T)(const void*, void*, const float*, const float*);
        roda("transform_desloca", N, seed, g,
             AMBOS(ORIG(T, 0x1403d66c0)(m, m + 64, m + x.a, m + x.b); return 0,
                   transform_desloca(m, m + 64, m + x.a, m + x.b); return 0), FLOAT);
        typedef MS void (*U)(const void*, void*, const float*, const float*, const float*);
        roda("transform_aplica", N, seed, g,
             AMBOS(ORIG(U, 0x1403d6730)(m, m + 64, m + x.a, m + x.b, m + 208); return 0,
                   transform_aplica(m, m + 64, m + x.a, m + x.b, m + 208); return 0), FLOAT);
    }
    // ---- geometria ----
    {
        typedef MS void (*T)(void*);
        roda("segmento_prepara", N, seed,
             [](Rng& r, float* m, Args&) {
                 vec(r, m, 4, 3, 20);
                 vec(r, m, 7, 3, 20);
                 vec(r, m, 23, 3, 20);
                 if (r.n(5) == 0) for (int c = 0; c < 3; c++) m[7 + c] = perto(r, m[4 + c]);
                 if (r.n(5) == 0) for (int c = 0; c < 3; c++) m[23 + c] = perto(r, m[4 + c]);
                 if (r.n(10) == 0) for (int c = 0; c < 3; c++) m[23 + c] = m[7 + c];
             },
             AMBOS(ORIG(T, 0x1408e6f00)(m); return 0, segmento_prepara(m); return 0), FLOAT);
    }
    {
        typedef MS i32 (*T)(void*, const float*, const float*, const void*, float*);
        roda("raio_cruza_plano_eixo", N, seed,
             [](Rng& r, float* m, Args&) {
                 vec(r, m, 0, 4, 10);
                 vec(r, m, 8, 4, 10);
                 const u32 e = static_cast<u32>(r.n(4));
                 poe<u32>(m, 16, e | (r.w() << 16));
                 m[17] = fv(r, -10, 10);
                 m[18] = fv(r, -20, 5);
                 m[19] = fv(r, -5, 20);
                 if (e != 2 && r.n(6) == 0) m[8 + e] = perto(r, m[e]);
                 vec(r, m, 32, 4, 20);
                 if (r.n(5) == 0) m[32 + (e ^ 1)] = m[18] + 0.1f * static_cast<float>(r.n(3) - 1);
             },
             AMBOS(return static_cast<u32>(ORIG(T, 0x1407cfd30)(nullptr, m, m + 8, m + 16, m + 32)),
                   return static_cast<u32>(raio_cruza_plano_eixo(m, m + 8, m + 16, m + 32))), FLOAT);
    }
    {
        typedef MS i32 (*T)(void*, const float*, const float*, float, const void*);
        roda("alcance_predicado", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 2, 20);
                 for (int c = 0; c < 2; c++) m[4 + c] = m[c] + fv(r, -25, 25);
                 float* o = m + 16;
                 o[184] = m[0] + fv(r, -30, 30);
                 o[185] = m[1] + fv(r, -30, 30);
                 o[188] = r.n(8) == 0 ? 11.0f : fv(r, 0, 60);
                 x.f[0] = fv(r, -10, 30);
                 if (r.n(10) == 0) { m[4] = m[0] + 30.0f; m[5] = m[1]; }
                 if (r.n(10) == 0) { o[184] = m[0] + o[188] + x.f[0]; o[185] = m[1]; }
             },
             AMBOS(return static_cast<u32>(ORIG(T, 0x1407e5600)(nullptr, m, m + 4, x.f[0], m + 16)),
                   return static_cast<u32>(alcance_predicado(m, m + 4, x.f[0], m + 16))), ESTRITO);
    }
    {
        typedef MS i32 (*T)(const void*, const void*);
        roda("no_vizinho_no_raio", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.ptr(m, 0, 40);
                 for (int k = 11; k <= 12; k++) poe<u32>(m, k, static_cast<u32>(r.n(3)));
                 poe<u32>(m, 20, static_cast<u32>(r.n(3)));
                 poe<u32>(m, 21, static_cast<u32>(r.n(3)));
                 m[10] = fv(r, -1, 200);
                 vec(r, m, 13, 2, 10);
                 vec(r, m, 22, 2, 10);
                 m[51] = r.n(8) == 0 ? (r.n(2) ? 1e-6f : 0.0f) : fv(r, -1, 4);
                 if (r.n(10) == 0) { m[13] = m[22] + 3; m[14] = m[23] + 4; m[10] = 25; }
             },
             AMBOS(return static_cast<u32>(ORIG(T, 0x1407d03c0)(m, m + 20)),
                   return static_cast<u32>(no_vizinho_no_raio(m, m + 20))), ESTRITO);
    }
    {
        typedef MS i32 (*T)(const float*, const float*, const float*, const float*, const float*,
                            float*, float*);
        roda("triangulo_interseccao", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 8, 3, 10);
                 vec(r, m, 12, 3, 10);
                 vec(r, m, 16, 3, 10);
                 vec(r, m, 0, 3, 10);
                 vec(r, m, 4, 3, 10);
                 const int k = r.n(8);
                 if (k < 3) {  // segmento atravessa o triangulo
                     for (int c = 0; c < 3; c++) {
                         const float g = (m[8 + c] + m[12 + c] + m[16 + c]) / 3.0f;
                         const float d = r.uni(-3, 3);
                         m[c] = g + d;
                         m[4 + c] = g - d;
                     }
                 } else if (k == 3) {  // degenerado / quase
                     for (int c = 0; c < 3; c++) m[16 + c] = perto(r, m[12 + c]);
                 } else if (k == 4) {  // tudo no plano z=0
                     m[10] = m[14] = m[18] = 0;
                     m[2] = perto(r, 0);
                     m[6] = perto(r, 0);
                 }
                 if (k == 5) {  // |normal| na fronteira de 1e-6
                     for (int c = 8; c < 19; c++) m[c] = 0;
                     m[13] = 1.0f;
                     u32 u = 0x358637bdu + static_cast<u32>(r.n(9) - 4);
                     poe(m, 18, u);
                 }
                 x.a = r.n(10) == 0 ? 0 : 24;  // saida sobre p0
             },
             AMBOS(return static_cast<u32>(ORIG(T, 0x1408a3bb0)(m, m + 4, m + 8, m + 12, m + 16,
                                                                m + 20, m + x.a)),
                   return static_cast<u32>(triangulo_interseccao(m, m + 4, m + 8, m + 12, m + 16,
                                                                 m + 20, m + x.a))), FLOAT);
    }
    // ---- numero / tempo / rng ----
    {
        typedef MS double (*T)(double, double, const void*);
        roda("fracao_de_pontuacao", N, seed,
             [](Rng& r, float* m, Args& x) {
                 for (int k : {4, 10, 12, 14, 16}) poe(m, k, dv(r));
                 x.g[0] = dv(r);
                 x.g[1] = dv(r);
                 if (r.n(5) == 0) poe(m, 4, x.g[1] * 1000000.0);
             },
             AMBOS(return cru(ORIG(T, 0x140166060)(x.g[0], x.g[1], m)),
                   return cru(fracao_de_pontuacao(x.g[0], x.g[1], m))), ESTRITO, RD);
    }
    {
        typedef MS void (*T)(void*, u64);
        roda("media_incremental_u64", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe(m, 52, contagem(r));
                 poe(m, 54, dv(r));
                 x.i = static_cast<i64>(contagem(r));
             },
             AMBOS(ORIG(T, 0x140abfea0)(m, x.i); return 0,
                   media_incremental_u64(m, x.i); return 0), DUPLO);
    }
    {
        typedef MS void (*T)(void*, u32);
        roda("oscilacao_cos", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe<u32>(m, 1, r.n(8) == 0 ? r.w() : static_cast<u32>(r.n(2000)));
                 x.j = r.n(4) == 0 ? r.w() : static_cast<u32>(r.n(3000));
             },
             AMBOS(ORIG(T, 0x14027cd60)(m, x.j); return 0, oscilacao_cos(m, x.j); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(void*, const float*);
        roda("rect_reduz_40pct", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 6, 5000);
                 if (r.n(10) == 0) m[3] = r.uni(-1e11f, 1e11f);
                 x.a = r.n(10) == 0 ? r.n(3) : 16;
             },
             AMBOS(ORIG(T, 0x1404c1f70)(m + x.a, m); return 0,
                   rect_reduz_40pct(m + x.a, m); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(const void*, const float*, u32, float*, float*);
        roda("rect_desloca_por_direcao", N, seed,
             [](Rng& r, float* m, Args& x) {
                 vec(r, m, 0, 5, 1000);
                 vec(r, m, 46, 2, 1000);
                 x.j = r.n(8) == 0 ? r.w() : static_cast<u32>(r.n(5));
                 vec(r, m, 16, 2, 10);
                 vec(r, m, 20, 2, 10);
                 x.a = r.n(10) == 0 ? r.n(3) : 16;
                 x.b = r.n(10) == 0 ? x.a + r.n(2) : 20;
             },
             AMBOS(ORIG(T, 0x14089fa80)(m + 40, m, x.j, m + x.a, m + x.b); return 0,
                   rect_desloca_por_direcao(m + 40, m, x.j, m + x.a, m + x.b); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(const void*, i64, void*, const void*);
        roda("temporizador_avanca", N, seed,
             [](Rng& r, float* m, Args& x) {
                 poe<u32>(m, 4, r.n(3) == 0 ? 0u : r.w());
                 m[5] = fv(r, -4, 4);
                 m[6] = fv(r, -4, 4);
                 m[19] = fv(r, -10, 1000);
                 poe<u32>(m, 36, r.w() | (r.n(5) ? 0x800u : 0u));
                 poe<u32>(m, 51, r.n(3) == 0 ? r.w() : static_cast<u32>(r.n(2000)));
                 m[52] = fv(r, -4, 4);
                 x.i = tempo_us(r);
             },
             AMBOS(ORIG(T, 0x140923720)(m, x.i, m + 16, m + 32); return 0,
                   temporizador_avanca(m, x.i, m + 16, m + 32); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(const void*, i64, const void*, void*);
        roda("temporizador_avanca_razao", N, seed,
             [](Rng& r, float* m, Args& x) {
                 m[5] = fv(r, -4, 4);
                 poe<u32>(m, 30, r.n(4) == 0 ? r.w() : static_cast<u32>(r.n(2000)));
                 poe<u32>(m, 31, r.n(4) == 0 ? 0u : r.n(4) == 0 ? r.w() : 1u + r.n(2000));
                 m[42] = fv(r, -10, 2000);
                 x.i = tempo_us(r);
             },
             AMBOS(ORIG(T, 0x1409237a0)(m, x.i, m + 16, m + 40); return 0,
                   temporizador_avanca_razao(m, x.i, m + 16, m + 40); return 0), FLOAT);
    }
    {
        typedef MS float (*T)(float, float, void*, u32*, const void*);
        roda("rng_faixa_flags", N, seed,
             [](Rng& r, float* m, Args& x) {
                 estado_rng(r, m, 0);
                 poe<u32>(m, 16, r.n(4) == 0 ? r.w() : static_cast<u32>(r.n(32)));
                 x.f[0] = fv(r, -100, 100);
                 x.f[1] = fv(r, -100, 100);
                 x.a = r.n(6) == 0;
             },
             AMBOS(return cru(ORIG(T, 0x140744930)(x.f[0], x.f[1], nullptr, em<u32>(m, 0),
                                                   x.a ? nullptr : m + 8)),
                   return cru(rng_faixa_flags(x.f[0], x.f[1], em<u32>(m, 0),
                                              x.a ? nullptr : m + 8))), FLOAT, RF);
    }
    {
        typedef MS void (*T)(u32*, const float*, float*, float*);
        roda("rng_par_normalizado", N, seed,
             [](Rng& r, float* m, Args& x) {
                 estado_rng(r, m, 0);
                 vec(r, m, 8, 9, 10);
                 if (r.n(6) == 0) for (int c = 0; c < 3; c++) m[14 + c] = perto(r, m[11 + c]);
                 x.a = r.n(10) == 0 ? 8 + r.n(4) : 24;
                 x.b = r.n(10) == 0 ? 8 + r.n(4) : 28;
             },
             AMBOS(ORIG(T, 0x140588d80)(em<u32>(m, 0), m + 8, m + x.a, m + x.b); return 0,
                   rng_par_normalizado(em<u32>(m, 0), m + 8, m + x.a, m + x.b); return 0), FLOAT);
    }
    // ---- imagem ----
    {
        typedef MS void (*T)(u8*, float, const void*);
        roda("imagem_soma_saturada_a", N, seed,
             [](Rng& r, float* m, Args& x) {
                 bytes_rand(r, m, 0, 264);
                 bytes_rand(r, m, 303, 1);
                 static const float esp[] = {0.0f, 0.1f, 0.2f, 0.4f, 0.5f, 0.6f, 0.8f, 1.0f};
                 x.f[0] = r.n(3) == 0 ? esp[r.n(8)] : fv(r, -0.2f, 1.3f);
             },
             AMBOS(ORIG(T, 0x1405d5290)(em<u8>(m, 0), x.f[0], m + 300); return 0,
                   imagem_soma_saturada_a(em<u8>(m, 0), x.f[0], m + 300); return 0), ESTRITO);
    }
    {
        typedef MS void (*T)(const void*, u8*, float, const void*);
        roda("imagem_soma_saturada_b", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 740;
                 poe<u64>(m, 4, 0);
                 const int nn = r.n(31);
                 const float t = r.n(5) == 0 ? 0.5f : fv(r, -0.2f, 1.2f);
                 x.f[0] = t;
                 for (int k = 0; k < nn; k++) {
                     const int w = 16 + 10 * k;
                     poe<u64>(m, w + 2, 0);
                     poe<u64>(m, w + 4, 0);
                     const int key = r.n(8) == 0 ? 0x9a : r.n(8) == 0 ? r.n(300) - 50 : 1 + r.n(150);
                     poe<i32>(m, w + 6, key);
                     float v = fv(r, -0.3f, 2.5f);
                     if (r.n(6) == 0) v = (1.0f - t) * 2.0f - static_cast<float>(r.n(2));
                     m[w + 8] = v;
                     // insere na arvore
                     if (k == 0) { x.ptr(m, 4, w); continue; }
                     int no = 16;
                     for (;;) {
                         const int lado = pega<i32>(m, no + 6) < key ? 4 : 2;
                         const u64 f = pega<u64>(m, no + lado);
                         if (f == 0) { x.ptr(m, no + lado, w); break; }
                         no = static_cast<int>(f / 4);
                     }
                 }
                 bytes_rand(r, m, 400, 312);
                 bytes_rand(r, m, 723, 1);
             },
             AMBOS(ORIG(T, 0x1405d6540)(m, em<u8>(m, 400), x.f[0], m + 720); return 0,
                   imagem_soma_saturada_b(m, em<u8>(m, 400), x.f[0], m + 720); return 0), ESTRITO);
    }
    // ---- fita ----
    {
        typedef MS void (*T)(const void*, void*, const void*, float);
        roda("fita_emite_vertices", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 420;
                 const int ini = r.n(5);
                 poe<i32>(m, 18, ini);
                 poe<i32>(m, 19, ini - 2 + r.n(12));
                 vec(r, m, 32, 4, 1);
                 vec(r, m, 36, 3, 50);
                 m[39] = fv(r, -3, 3);
                 g_verts(r, m, 64, 16, 10);
                 x.f[0] = fv(r, -0.5f, 1.5f);
             },
             AMBOS(ORIG(T, 0x1405d0e50)(m, m + 64, m + 32, x.f[0]); return 0,
                   fita_emite_vertices(m, m + 64, m + 32, x.f[0]); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(const void*, void*);
        roda("fita_caixa_envolvente", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 420;
                 poe<i32>(m, 0, r.n(18) - 1);
                 x.ptr(m, 8, 32);
                 const bool sinais = r.n(8) == 0;  // +-0 / NaN: ordem dos operandos
                 for (int i = 0; i < 17; i++)
                     for (int c = 0; c < 3; c++) {
                         float v = fv(r, -100, 100);
                         if (sinais) v = r.n(3) == 0 ? r.especial() : (r.n(2) ? 0.0f : -0.0f);
                         m[32 + 21 * i + c] = v;
                     }
             },
             AMBOS(ORIG(T, 0x1405d1690)(m, m + 8); return 0,
                   fita_caixa_envolvente(m, m + 8); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(const void*, const void*, float);
        roda("fita_integra", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 280;
                 poe<i32>(m, 1, r.n(7) - 1);
                 x.ptr(m, 2, 32);
                 m[4] = r.n(12) == 0 ? 0.0f : fv(r, -0.5f, 5);
                 vec(r, m, 5, 3, 20);
                 x.ptr(m, 10, 100);
                 g_verts(r, m, 100, 8, 5);
                 for (int k = 0; k < 6; k++) {
                     float* f = m + 32 + 7 * k;
                     vec(r, f, 0, 4, 2);
                     for (int c = 4; c < 7; c++) poe<i32>(f, c, r.n(8));
                 }
                 if (r.n(10) == 0) {  // vento ~ velocidade: |r| ~ 0
                     for (int i = 0; i < 8; i++)
                         for (int c = 0; c < 3; c++) m[100 + 21 * i + 9 + c] = perto(r, m[5 + c]);
                 }
                 x.f[0] = fv(r, 0, 0.1f);
             },
             AMBOS(ORIG(T, 0x1405d2f50)(m, m + 10, x.f[0]); return 0,
                   fita_integra(m, m + 10, x.f[0]); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(i32, const float*, i32, i32, void*);
        roda("fita_tangentes", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 350;
                 const int ns = r.n(10) == 0 ? 16 : r.n(8) - 1;
                 g_segs(r, m, 0, ns);
                 g_verts(r, m, 128, 10, 4);
                 x.a = ns;
                 x.b = r.n(5);
                 x.c = x.b - 1 + r.n(8);
                 if (x.c > 10) x.c = 10;
             },
             AMBOS(ORIG(T, 0x1405d1de0)(x.a, m, x.b, x.c, m + 128); return 0,
                   fita_tangentes(x.a, m, x.b, x.c, m + 128); return 0), FLOAT);
    }
    {
        typedef MS void (*T)(const void*, const void*, float);
        roda("fita_gera_malha", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 520;
                 const int nv = 2 + r.n(9);
                 poe<i32>(m, 0, r.n(8) == 0 ? r.n(nv + 1) : nv);
                 for (int c = 9; c < 12; c++) m[c] = r.n(6) == 0 ? 0.0f : fv(r, -0.3f, 1.3f);
                 poe<i32>(m, 16, r.n(nv));
                 poe<i32>(m, 17, r.n(7));
                 x.ptr(m, 18, 220);
                 poe<i32>(m, 20, r.n(7));
                 x.ptr(m, 22, 260);
                 const int ns = r.n(10) == 0 ? 16 : r.n(5);
                 poe<i32>(m, 24, ns);
                 g_segs(r, m, 25, ns);
                 poe<i32>(m, 137, r.n(4));
                 for (int p = 0; p < 3; p++) {
                     vec(r, m, 138 + 4 * p, 3, 1);
                     m[141 + 4 * p] = fv(r, -3, 3);
                 }
                 x.ptr(m, 200, 300);
                 g_elos(r, m, 220, 6, nv);
                 g_elos(r, m, 260, 6, nv);
                 g_verts(r, m, 300, nv, 3);
                 x.f[0] = fv(r, 0, 0.05f);
             },
             AMBOS(ORIG(T, 0x1405d2490)(m, m + 200, x.f[0]); return 0,
                   fita_gera_malha(m, m + 200, x.f[0]); return 0), FLOAT);
    }
    // ---- audio / animacao ----
    {
        typedef MS u32 (*T)(void*, const float*, float*, u32, u32, const i32*);
        roda("envelope_por_amplitude", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.usado = 200;
                 x.ptr(m, 2, 16);
                 const int nb = r.n(4);
                 poe<i32>(m, 8, nb);
                 x.b = r.n(10) == 0 ? r.n(5) : nb;
                 x.a = r.n(6);
                 for (int k = 16; k < 16 + 23 * 3; k++) m[k] = fv(r, -1.5f, 1.5f);
                 for (int b = 0; b < 3; b++) {
                     float* f = m + 16 + 23 * b;
                     f[0] = r.n(3) == 0 ? 1e-4f * static_cast<float>(r.n(2)) : fv(r, -0.5f, 1);
                     f[1] = fv(r, 0, 1.2f);
                     f[2] = fv(r, 0, 1);
                 }
                 for (int k = 100; k < 120; k++) m[k] = r.n(12) == 0 ? static_cast<float>(r.n(3) - 1)
                                                                    : fv(r, -1.5f, 1.5f);
                 x.c = r.n(10) == 0 ? 100 + r.n(3) : 140;
             },
             AMBOS(return ORIG(T, 0x1406c71d0)(m, m + 100, m + x.c, x.a, x.b, em<i32>(m, 8)),
                   return envelope_por_amplitude(m, m + 100, m + x.c, x.a, x.b, em<i32>(m, 8))),
             FLOAT);
    }
    {
        typedef MS void (*T)(i32, const void*, const float*, void*, float, u32, float);
        roda("curva_anim_avalia", N, seed, g_arvore,
             AMBOS(ORIG(T, 0x140586c70)(x.a, m, m + 32, m + 16, x.f[0], x.b, x.f[1]); return 0,
                   curva_anim_avalia(x.a, m, m + 32, m + 16, x.f[0], x.b, x.f[1]); return 0),
             FLOAT);
    }
    {
        typedef MS void (*T)(float*, void*, const void*, u32, float, i32);
        roda("curva_anim_interpola", N, seed, g_trilhas,
             AMBOS(ORIG(T, 0x140587500)(m, m + 16, m + 60, x.a, x.f[0], x.b); return 0,
                   curva_anim_interpola(m, m + 16, m + 60, x.a, x.f[0], x.b); return 0), FLOAT);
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

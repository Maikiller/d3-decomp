// Frente codec: diferencial das puras de 0xa00000-0xa0ffff (PCRE + base64) contra as
// originais do exe mapeado em 0x140000000 (ms_abi + mmap, Linux x86-64).
// Harness copiado de utila_runner.cpp. Uso: codec_runner <exe> [N] [--seed S] [--so nome]
// O bytecode PCRE e gerado aqui (estruturalmente valido). Tabelas .rdata: as do exe,
// iguais nos dois lados. CRT (memcpy/memcmp/strcmp/cookie): a do proprio exe/IAT.
#include "d3priv/codec.hpp"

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
#include <string>
#include <vector>

#define MS __attribute__((ms_abi))

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

d3priv::PcreTab g_tab;
MS int memcmp_host(const void* a, const void* b, std::size_t n) { return std::memcmp(a, b, n); }
MS void* memcpy_host(void* a, const void* b, std::size_t n) { return std::memcpy(a, b, n); }
MS void* memmove_host(void* a, const void* b, std::size_t n) { return std::memmove(a, b, n); }

struct Arena {
    char* base = nullptr;
    void put_iat(u64 rva, void* f) { std::memcpy(base + rva, &f, sizeof f); }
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
        auto rva = [&](u64 o) { return reinterpret_cast<const u8*>(base + o); };
        g_tab = {rva(0x11457d0), rva(0x1144e80), rva(0x11475e0), rva(0x11497e0), rva(0x1145f60), rva(0x1145e20),
                 rva(0x11458f0), rva(0x11447e0), rva(0x1144680), rva(0x11453d0), rva(0x1144ec0), rva(0x1144e4c),
                 rva(0x1144e30), rva(0x1144e48), rva(0x1144e50), base + 0x1143940, base + 0x1144c28, rva(0x11435f0)};
        put_iat(0xfc1db0, reinterpret_cast<void*>(&memcpy_host));
        put_iat(0xfc1e30, reinterpret_cast<void*>(&memcmp_host));
        put_iat(0xfc1e48, reinterpret_cast<void*>(&memmove_host));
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
};

template <class T>
void poe(float* m, int palavra, T v) { std::memcpy(m + palavra, &v, sizeof v); }
template <class T>
T pega(const float* m, int palavra) { T v; std::memcpy(&v, m + palavra, sizeof v); return v; }
template <class T>
T* em(float* m, int palavra) { return reinterpret_cast<T*>(m + palavra); }
template <class T>
u64 cru(T v) { u64 r = 0; std::memcpy(&r, &v, sizeof v); return r; }

constexpr int kMax = 8192;  // folga p/ a saida de add_not_list caseless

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
constexpr int kCd = 64;        // byte do compile_data
constexpr int kWs = 512;       // workspace (hwm)
constexpr int kAux = 768;      // listas, fcc, recursoes
constexpr int kCode = 1280;    // bytecode / strings

u8* by(float* m) { return reinterpret_cast<u8*>(m); }
// grava em m+byte um ponteiro para m+alvo (vira endereco so durante a chamada)
void pt(float* m, Args& x, int byte, int alvo) {
    poe<u64>(m, byte / 4, static_cast<u64>(alvo));
    x.p[x.np++] = byte / 4;
}
void usa(Args& x, int bytes) { x.usado = std::min(kMax, bytes / 4 + 40); }
u64 rel(const void* p, const float* m) {
    return p ? static_cast<u64>(reinterpret_cast<const u8*>(p) - reinterpret_cast<const u8*>(m)) + 1 : 0;
}

enum Modo { GERAL, ANCORA, INICIO, PRIMEIRO, VAZIO, MINIMO };

struct Gen {
    Rng& r;
    u8* c;  // inicio do codigo
    Modo modo;
    bool utf;
    int n = 0;
    std::vector<int> grupos, capturas, recs;
    static constexpr int kTeto = 1500;

    void e(int v) { c[n++] = static_cast<u8>(v); }
    void e2(int v) { e(v >> 8); e(v); }
    void poe2(int p, int v) { c[p] = static_cast<u8>(v >> 8); c[p + 1] = static_cast<u8>(v); }
    template <std::size_t K>
    int um(const int (&v)[K]) { return v[r.n(static_cast<int>(K))]; }

    u32 codepoint() {
        static const u32 a[] = {'a', 'b', 'A', 'k', 's', '0', 0x7f, 0x80, 0xe9, 0xff, 0x100, 0x3a9, 0x17f, 0x1c4,
                                0x345, 0x212a, 0x10400, 0x1f600};
        if (r.n(6) == 0) return static_cast<u32>(r.n(utf ? 0x3000 : 256));
        const u32 v = a[r.n(18)];
        return utf ? v : (v & 0xff);
    }
    void ch() {
        u32 v = codepoint();
        if (!utf || v < 0x80) { e(v); return; }
        if (v < 0x800) { e(0xc0 | (v >> 6)); e(0x80 | (v & 0x3f)); }
        else if (v < 0x10000) { e(0xe0 | (v >> 12)); e(0x80 | ((v >> 6) & 0x3f)); e(0x80 | (v & 0x3f)); }
        else { e(0xf0 | (v >> 18)); e(0x80 | ((v >> 12) & 0x3f)); e(0x80 | ((v >> 6) & 0x3f)); e(0x80 | (v & 0x3f)); }
    }
    static bool tem_conta(int i) { return i == 6 || i == 7 || i == 8 || i == 12; }
    int conta() { return r.n(3) == 0 ? 0 : r.n(8) == 0 ? r.n(65536) : r.n(4); }
    void tipo_prop() { e(r.n(5) == 0 ? 9 : r.n(10)); e(r.n(8)); }
    void repete_char(int op) {
        e(op);
        if (tem_conta((op - 33) % 13)) e2(conta());
        ch();
    }
    void repete_tipo(int op) {
        e(op);
        if (tem_conta(op - 85)) e2(conta());
        static const int t[] = {6, 7, 8, 9, 10, 11, 12, 13, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22};
        const int ty = um(t);
        e(ty);
        if (ty == 15 || ty == 16) tipo_prop();
    }
    void cr() {
        if (r.n(3) == 0) return;
        const int op = 98 + r.n(12);
        e(op);
        if (op == 104 || op == 105 || op == 109) {
            const int a = r.n(2) ? 0 : r.n(5);
            e2(a);
            e2(r.n(2) ? a : r.n(6));
        }
    }
    void classe() {
        if (r.n(2)) {
            e(110 + r.n(2));
            for (int k = 0; k < 32; k++) e(r.n(256));
        } else {
            const int d = 1 + r.n(6);
            e(112);
            e2(3 + d);
            for (int k = 0; k < d; k++) e(r.n(4) == 0 ? 0 : r.n(256));
        }
        cr();
    }
    void marca() {
        static const int v[] = {149, 151, 153, 155};
        const int len = r.n(4);
        e(um(v));
        e(len);
        for (int k = 0; k < len; k++) e(r.n(256));
        e(0);
    }
    void verbo() {
        static const int v[] = {150, 152, 154, 156, 157, 158, 159, 160};
        const int op = um(v);
        e(op);
        if (op == 160) e2(r.n(4));
    }
    void simples() {
        static const int v[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28};
        static const int m[] = {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 18, 19, 20, 21, 23, 24, 25, 27};
        e(modo == MINIMO && r.n(30) ? um(m) : um(v));
    }
    void chamada() {
        e(118);
        for (int k = 0; k < 5; k++) e(r.n(256));
    }
    void item(int prof) {
        if (n > kTeto) return;
        int k = r.n(prof < 3 ? 16 : 13);
        if (modo == VAZIO && r.n(3)) {  // itens que podem casar vazio
            static const int v[] = {3, 4, 8, 9, 10, 13, 14, 15, 5, 6};
            k = um(v);
        }
        if (modo == MINIMO && r.n(30)) {
            static const int v[] = {0, 2, 13, 14, 15, 8, 9, 0, 2, 13};
            static const int exato[] = {41, 54, 67, 80};
            switch (r.n(8)) {
                case 0: repete_char(um(exato)); return;
                case 1: repete_tipo(93); return;
                case 2: {
                    e(110);
                    for (int j = 0; j < 32; j++) e(r.n(256));
                    if (r.n(2)) { const int a = r.n(5); e(104); e2(a); e2(r.n(10) ? a : a + 1); }
                    return;
                }
                case 3: e(15 + r.n(2)); tipo_prop(); return;
                default: k = um(v); if (k >= 13 && prof >= 3) k = 0;
            }
        }
        switch (k) {
            case 0: simples(); break;
            case 1: e(15 + r.n(2)); tipo_prop(); break;
            case 2: e(29 + r.n(4)); ch(); break;
            case 3: repete_char(33 + r.n(52)); break;
            case 4: repete_tipo(85 + r.n(13)); break;
            case 5: classe(); break;
            case 6:
                if (r.n(2)) { e(113 + r.n(2)); e2(r.n(4)); }
                else { e(115 + r.n(2)); e2(r.n(4)); e2(r.n(4)); }
                cr();
                break;
            case 7: chamada(); break;
            case 8: marca(); break;
            case 9: verbo(); break;
            case 10:
                if (recs.size() < 3) { recs.push_back(n); e(117); e2(0); }
                break;
            case 11:
                if (r.n(2)) { e(124); e2(r.n(5)); }
                break;
            case 12: {
                static const int v[] = {4, 5};
                e(um(v));
                break;
            }
            default: grupo_item(prof + 1); break;
        }
    }
    void grupo_item(int prof) {
        static const int asrt[] = {125, 126, 127, 128};
        static const int bra[] = {129, 130, 131, 131, 132, 136, 137};
        static const int cap[] = {133, 133, 134, 138, 139};
        static const int bram[] = {129, 130, 131};
        if (r.n(4) == 0) e(r.n(4) == 0 ? 161 : 146 + r.n(3));
        const int k = r.n(8);
        if (modo == MINIMO && r.n(30)) {
            if (k < 2) grupo(um(asrt), prof);
            else if (k < 5) grupo(um(bram), prof);
            else if (k < 7) grupo(133, prof);
            else grupo(135, prof);
            return;
        }
        if (k < 2) grupo(um(asrt), prof);
        else if (k < 4) grupo(um(bra), prof);
        else if (k < 6) grupo(um(cap), prof);
        else grupo(r.n(3) ? 135 : 140, prof);
    }
    void cabeca_cond(int prof) {
        const int k = r.n(9);
        if (k == 0) { e(141); e2(r.n(4)); }
        else if (k == 1) { e(142); e2(r.n(4)); e2(r.n(4)); }
        else if (k == 2) { e(143); e2(r.n(4)); }
        else if (k == 3) { e(144); e2(r.n(4)); e2(r.n(4)); }
        else if (k == 4) e(145);
        else if (k == 5) e(157);
        else {
            if (r.n(3) == 0) chamada();
            grupo(125 + r.n(4), prof + 1);
        }
    }
    // primeiro item de um ramo: os opcodes que as analises de inicio/ancora olham
    void cabeca(int prof) {
        if (r.n(5) == 0) chamada();
        if (r.n(10) == 0) e(4 + r.n(2));
        if (r.n(12) == 0) grupo(126 + r.n(3), 3);
        const int k = r.n(12);
        if (modo == PRIMEIRO) {
            static const int sens[] = {29, 35, 36, 43, 30, 48, 49, 56};
            static const int ex[] = {41, 54};
            if (k < 6) { e(um(sens)); e('a' + (r.n(8) == 0)); return; }
            if (k < 8) { e(um(ex)); e2(1); e('a' + (r.n(8) == 0)); return; }
        } else {
            static const int anc[] = {1, 2, 27, 28};
            static const int tip[] = {85, 86, 95, 87, 98};
            if (k < 4) { e(um(anc)); return; }
            if (k < 8) {
                const int op = um(tip);
                if (op != 98) { e(op); e(r.n(4) == 0 ? 6 : 12 + r.n(2)); return; }
            }
        }
        if (k < 11 && prof < 3 && n < kTeto) {
            static const int g[] = {125, 129, 130, 131, 132, 133, 134, 136, 137, 138, 139, 135};
            grupo(um(g), prof + 1);
            return;
        }
        item(prof);
    }
    void grupo(int op, int prof) {
        const int ini = n;
        grupos.push_back(ini);
        int ligado = n;
        e(op);
        e2(0);
        const bool captura = op == 133 || op == 134 || op == 138 || op == 139;
        if (captura) {
            if (op == 133) capturas.push_back(ini);
            e2(r.n(8) == 0 ? r.n(40) : r.n(5));
        }
        const bool cond = op == 135 || op == 140;
        if (cond) cabeca_cond(prof);
        const int ramos = prof >= 3 || n > kTeto ? 1 : 1 + (r.n(3) == 0 ? r.n(cond ? 2 : 3) : 0);
        for (int b = 0; b < ramos; b++) {
            if (b) {
                poe2(ligado + 1, n - ligado);
                ligado = n;
                e(119);
                e2(0);
            }
            if ((modo == ANCORA || modo == INICIO || modo == PRIMEIRO) && r.n(10) && n < kTeto) cabeca(prof);
            const int itens = r.n(modo == VAZIO ? 4 : 5);
            for (int i = 0; i < itens; i++) item(prof);
        }
        poe2(ligado + 1, n - ligado);
        const int ket = n;
        e(op >= 129 && op != 135 && r.n(4) == 0 ? 121 + r.n(3) : 120);
        e2(ket - ini);
    }
    void programa(int op_topo) {
        std::memset(c, 0, 4096);
        grupo(op_topo, 0);
        e(0);
        for (int p : recs) {
            const std::vector<int>& alvos = modo == MINIMO ? capturas : grupos;
            if (alvos.empty()) { c[p] = 1; c[p + 1] = 1; c[p + 2] = 1; }  // troca por itens de 1 byte
            else poe2(p + 1, alvos[r.n(static_cast<int>(alvos.size()))]);
        }
    }
};

// monta bytecode + compile_data. Retorna o gerador (posicoes dos grupos/recursoes).
Gen monta(Rng& r, float* m, Args& x, Modo modo, bool utf, int topo = 131) {
    u8* b = by(m);
    Gen g{r, b + kCode, modo, utf};
    g.programa(topo);
    std::memset(b + kCd, 0, 0xa8);
    std::memset(b + kWs, 0, 256);
    pt(m, x, kCd + 0x28, kCode);
    // workspace: entradas (deslocamento de 2 bytes) usadas como forward references
    int ne = 0;
    for (int p : g.recs)
        if (r.n(3) == 0) { g.poe2(kWs - kCode + 2 * ne, p + 1); ne++; }
    for (int k = r.n(3); k > 0; k--) { g.poe2(kWs - kCode + 2 * ne, r.n(g.n)); ne++; }
    pt(m, x, kCd + 0x20, kWs);
    pt(m, x, kCd + 0x40, kWs + 2 * ne);
    if (r.n(2)) poe<u32>(m, (kCd + 0x80) / 4, r.n(2) ? r.w() : 1u << r.n(5));
    poe<i32>(m, (kCd + 0xa0) / 4, r.n(6) == 0 ? 1 : 0);
    x.c = ne;
    usa(x, kCode + g.n);
    return g;
}

// string terminada em zero em kCode
void texto(Rng& r, float* m, Args& x, const std::vector<u8>& s) {
    u8* b = by(m);
    std::memset(b + kCode, 0, 512);
    std::memcpy(b + kCode, s.data(), std::min<std::size_t>(s.size(), 480));
    usa(x, kCode + 512);
    (void)r;
}
u8 de(Rng& r, const char* alfabeto) {
    if (r.extremo && r.n(8) == 0) return static_cast<u8>(r.n(256));
    return static_cast<u8>(alfabeto[r.n(static_cast<int>(std::strlen(alfabeto)))]);
}

u32 le_cs(int i) {
    u32 v;
    std::memcpy(&v, g_tab.caseless + 4 * i, 4);
    return v;
}
u32 le_u32_tab(Rng& r) {
    const u32 v = le_cs(r.n(100));
    return v == 0xffffffffu ? 'k' : v;
}
u32 cp_rand(Rng& r) {
    switch (r.n(8)) {
        case 0: return static_cast<u32>(r.n(0x110000));
        case 1: case 2: return static_cast<u32>(r.n(0x3100));
        case 3: {
            static const u32 v[] = {9, 13, 14, 0x20, 0x5f, 0x85, 0xa0, 0x1680, 0x180e, 0x1fff, 0x2000, 0x200a, 0x200b,
                                    0x2028, 0x2029, 0x202f, 0x205f, 0x3000, 0x3001, 0xd800, 0x10ffff, 0x212a, 0x1fbe};
            return v[r.n(23)] + (r.n(4) == 0 ? r.n(3) : 0) - (r.n(8) == 0 ? 1 : 0);
        }
        case 4: return le_u32_tab(r);
        default: return static_cast<u32>(r.n(0x500));
    }
}
#define ORIG(T, va) reinterpret_cast<T>(ar.at(0x140000000ull + va))

void testes(long N, u64 seed) {
    using namespace d3priv;
    const PcreTab& t = g_tab;

    // ---- base64 / diversos ----
    {
        typedef MS u8 (*T)(u8*, u64*, const u8*, u64);
        roda("base64_decodifica", N, seed,
             [](Rng& r, float* m, Args& x) {
                 u8* b = by(m);
                 const int q = r.n(12);
                 x.b = 4 * q + (r.n(10) == 0 ? r.n(4) : 0);
                 static const char* al = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
                 for (int i = 0; i < 64; i++) b[256 + i] = static_cast<u8>(al[r.n(64)]);
                 if (x.b >= 4 && r.n(2)) {
                     b[256 + x.b - 1] = '=';
                     if (r.n(2)) b[256 + x.b - 2] = '=';
                 }
                 if (r.n(3) == 0) b[256 + r.n(x.b + 1)] = r.n(2) ? '=' : static_cast<u8>(r.n(256));
                 const u64 precisa = static_cast<u64>(x.b) * 3 >> 2;
                 u64 cap = precisa + r.n(3);
                 if (r.n(6) == 0) cap = precisa ? precisa - 1 : 0;
                 if (r.extremo && r.n(4) == 0) cap = r.n(2) ? ~0ull : 0;
                 poe(m, 0, cap);
                 x.usado = 256;
             },
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0xa04390)(by(m) + 512, em<u64>(m, 0), by(m) + 256, x.b); },
             [&](float* m, const Args& x) -> u64 {
                 return base64_decodifica(t, by(m) + 512, em<u64>(m, 0), by(m) + 256, x.b); },
             ESTRITO);
    }
    {
        typedef MS void (*T)(void*);
        roda("campo_f8_recebe_5", N, seed,
             [](Rng& r, float* m, Args&) { poe(m, 62, r.w()); },
             [](float* m, const Args&) -> u64 { ORIG(T, 0xa04300)(m); return 0; },
             [](float* m, const Args&) -> u64 { campo_f8_recebe_5(m); return 0; }, ESTRITO);
    }
    // ---- bytecode ----
    auto g_busca = [](Rng& r, float* m, Args& x) {
        x.a = r.n(2);
        monta(r, m, x, GERAL, x.a, r.n(3) == 0 ? 133 : 131);
        x.b = r.n(10) == 0 ? -1 : r.n(6);
    };
    {
        typedef MS const u8* (*T)(const u8*, int, int);
        roda("pcre_find_bracket", N, seed, g_busca,
             [](float* m, const Args& x) -> u64 { return rel(ORIG(T, 0xa05170)(by(m) + kCode, x.a, x.b), m); },
             [&](float* m, const Args& x) -> u64 { return rel(pcre_find_bracket(t, by(m) + kCode, x.a, x.b), m); },
             ESTRITO);
    }
    {
        typedef MS const u8* (*T)(const u8*, int);
        roda("pcre_find_recurse", N, seed, g_busca,
             [](float* m, const Args& x) -> u64 { return rel(ORIG(T, 0xa0d2b0)(by(m) + kCode, x.a), m); },
             [&](float* m, const Args& x) -> u64 { return rel(pcre_find_recurse(t, by(m) + kCode, x.a), m); },
             ESTRITO);
    }
    {
        typedef MS const u8* (*T)(const u8*, int);
        roda("pcre_first_significant_code", N, seed,
             [](Rng& r, float* m, Args& x) {
                 u8* b = by(m);
                 Gen g{r, b + kCode, GERAL, false};
                 std::memset(g.c, 0, 2048);
                 for (int k = r.n(6); k > 0; k--) {
                     switch (r.n(5)) {
                         case 0: g.e(4 + r.n(2)); break;
                         case 1: g.grupo(125 + r.n(4), 2); break;
                         case 2: g.chamada(); break;
                         case 3: { const int op = 141 + r.n(5); g.e(op); if (op != 145) g.e2(r.n(4)); if (op == 142 || op == 144) g.e2(r.n(4)); break; }
                         default: break;
                     }
                 }
                 g.item(2);
                 g.e(0);
                 x.a = r.n(2);
                 usa(x, kCode + g.n);
             },
             [](float* m, const Args& x) -> u64 { return rel(ORIG(T, 0xa0d440)(by(m) + kCode, x.a), m); },
             [&](float* m, const Args& x) -> u64 { return rel(pcre_first_significant_code(t, by(m) + kCode, x.a), m); },
             ESTRITO);
    }
    {
        typedef MS u8* (*T)(u8*, const u8*, const u8*);
        auto g = [](Rng& r, float* m, Args& x) {
            bytes_rand(r, m, 0, 8);
            x.i = static_cast<i64>(r.n(2) ? r.g() : static_cast<u64>(r.n(70000)));
            poe<u64>(m, (kCd + 0x30) / 4, r.n(2) ? r.g() : static_cast<u64>(r.n(70000)));
            x.usado = 128;
        };
        auto pat = [](const Args& x) { return reinterpret_cast<const u8*>(x.i); };
        roda("pcre_auto_callout", N, seed, g,
             [pat](float* m, const Args& x) -> u64 {
                 return rel(ORIG(T, 0xa05910)(by(m), pat(x), by(m) + kCd), m); },
             [pat](float* m, const Args& x) -> u64 { return rel(pcre_auto_callout(by(m), pat(x), by(m) + kCd), m); },
             ESTRITO);
        typedef MS void (*U)(u8*, const u8*, const u8*);
        roda("pcre_complete_callout", N, seed, g,
             [pat](float* m, const Args& x) -> u64 { ORIG(U, 0xa0c610)(by(m), pat(x), by(m) + kCd); return 0; },
             [pat](float* m, const Args& x) -> u64 { pcre_complete_callout(by(m), pat(x), by(m) + kCd); return 0; },
             ESTRITO);
    }
    {
        typedef MS void (*T)(u8*, int, int, const u8*, u64);
        roda("pcre_adjust_recurse", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.a = r.n(2);
                 Gen g = monta(r, m, x, GERAL, x.a);
                 // mais referencias: aponta algumas recursoes e entradas do workspace
                 x.b = g.grupos[r.n(static_cast<int>(g.grupos.size()))];
                 x.d = r.n(4) == 0 ? r.n(65536) - 32768 : r.n(20) - 4;
                 x.e = 2 * r.n(x.c + 2);
             },
             [](float* m, const Args& x) -> u64 {
                 ORIG(T, 0xa05800)(by(m) + kCode + x.b, x.d, x.a, by(m) + kCd, x.e); return 0; },
             [&](float* m, const Args& x) -> u64 {
                 pcre_adjust_recurse(t, by(m) + kCode + x.b, x.d, x.a, by(m) + kCd, x.e); return 0; },
             ESTRITO);
    }
    {
        typedef MS int (*T)(const u8*, const u8*, int, const u8*, const void*);
        auto g = [](Rng& r, float* m, Args& x) {
            x.a = r.n(2);
            Gen gen = monta(r, m, x, VAZIO, x.a);
            x.b = gen.grupos[r.n(static_cast<int>(gen.grupos.size()))];
            x.d = r.n(8) == 0 ? r.n(gen.n) : gen.n - 1;
            if (r.n(2)) poe<u64>(m, (kCd + 0x20) / 4, 0);  // fase de casamento: sem workspace
            if (r.n(2)) x.b = 0;
            // grupo ainda aberto (link 0), como durante a compilacao
            if (gen.recs.empty() && r.n(6) == 0) {
                const int p = gen.grupos[r.n(static_cast<int>(gen.grupos.size()))];
                const u8 op = gen.c[p], ant = p ? gen.c[p - 1] : 0;
                if (p && op >= 0x81 && op <= 0x87 && !(ant >= 146 && ant <= 148) && ant != 161) gen.poe2(p + 1, 0);
            }
            // lista de recursoes em curso (0 ou 1 no)
            x.e = r.n(3) == 0;
            poe<u64>(m, kAux / 4, 0);
            pt(m, x, kAux + 8, kCode + gen.grupos[r.n(static_cast<int>(gen.grupos.size()))]);
        };
        roda("pcre_could_be_empty_branch", N, seed, g,
             [](float* m, const Args& x) -> u64 {
                 u8* c = by(m) + kCode;
                 return static_cast<u32>(ORIG(T, 0xa0c6c0)(c + x.b, c + x.d, x.a, by(m) + kCd, x.e ? by(m) + kAux : nullptr)); },
             [&](float* m, const Args& x) -> u64 {
                 u8* c = by(m) + kCode;
                 return static_cast<u32>(pcre_could_be_empty_branch(t, c + x.b, c + x.d, x.a, by(m) + kCd, x.e ? by(m) + kAux : nullptr)); },
             ESTRITO);
        typedef MS int (*U)(const u8*, const u8*, const void*, int, const u8*);
        auto g2 = [](Rng& r, float* m, Args& x) {
            x.a = r.n(2);
            Gen gen = monta(r, m, x, VAZIO, x.a);
            if (r.n(2)) poe<u64>(m, (kCd + 0x20) / 4, 0);
            x.b = r.n(2) ? 0 : gen.grupos[r.n(static_cast<int>(gen.grupos.size()))];
            x.d = gen.n - 1;
            const int nb = r.n(4);
            x.e = nb;
            for (int k = 0; k < nb; k++) {
                const int no = kAux + 16 * k;
                if (k + 1 < nb) pt(m, x, no, no + 16);
                else poe<u64>(m, no / 4, 0);
                pt(m, x, no + 8, kCode + gen.grupos[r.n(static_cast<int>(gen.grupos.size()))]);
            }
        };
        roda("pcre_could_be_empty", N, seed, g2,
             [](float* m, const Args& x) -> u64 {
                 u8* c = by(m) + kCode;
                 return static_cast<u32>(ORIG(U, 0xa0c640)(c + x.b, c + x.d, x.e ? by(m) + kAux : nullptr, x.a, by(m) + kCd)); },
             [&](float* m, const Args& x) -> u64 {
                 u8* c = by(m) + kCode;
                 return static_cast<u32>(pcre_could_be_empty(t, c + x.b, c + x.d, x.e ? by(m) + kAux : nullptr, x.a, by(m) + kCd)); },
             ESTRITO);
    }
    {
        typedef MS u32 (*T)(const u8*, int*, int);
        roda("pcre_find_firstassertedchar", N, seed,
             [](Rng& r, float* m, Args& x) {
                 monta(r, m, x, PRIMEIRO, false, r.n(3) == 0 ? 133 : 131);
                 x.a = r.n(2);
             },
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0xa0cc90)(by(m) + kCode, em<int>(m, 0), x.a); },
             [&](float* m, const Args& x) -> u64 {
                 return pcre_find_firstassertedchar(t, by(m) + kCode, em<int>(m, 0), x.a); },
             ESTRITO);
    }
    {
        typedef MS int (*T)(const u8*, int, int, const u8*, const void*);
        roda("pcre_find_minlength", N, seed,
             [](Rng& r, float* m, Args& x) {
                 x.a = r.n(2);
                 Gen g = monta(r, m, x, MINIMO, x.a);
                 x.b = r.n(8) != 0;
                 x.e = r.n(5) == 0 && !g.capturas.empty();
                 poe<u64>(m, kAux / 4, 0);
                 pt(m, x, kAux + 8, kCode + (g.capturas.empty() ? 0 : g.capturas[r.n(static_cast<int>(g.capturas.size()))]));
             },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0xa0ce50)(by(m) + kCode, x.a, x.b, by(m) + kCd, x.e ? by(m) + kAux : nullptr)); },
             [&](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(pcre_find_minlength(t, by(m) + kCode, x.a, x.b, by(m) + kCd, x.e ? by(m) + kAux : nullptr)); },
             ESTRITO);
    }
    {
        auto g_ini = [](Modo modo) {
            return [modo](Rng& r, float* m, Args& x) {
                monta(r, m, x, modo, false, r.n(3) == 0 ? 133 : 131);
                x.a = r.n(3) == 0 ? r.w() : 0;
                x.b = r.n(8) == 0 ? r.n(3) : 0;
                x.d = r.n(6) == 0;
            };
        };
        typedef MS int (*T)(const u8*, u32, const u8*, int);
        roda("pcre_is_anchored", N, seed, g_ini(ANCORA),
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0xa0de50)(by(m) + kCode, x.a, by(m) + kCd, x.b)); },
             [&](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(pcre_is_anchored(t, by(m) + kCode, x.a, by(m) + kCd, x.b)); },
             ESTRITO);
        typedef MS int (*U)(const u8*, u32, const u8*, int, int);
        roda("pcre_is_startline", N, seed, g_ini(INICIO),
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(U, 0xa0e010)(by(m) + kCode, x.a, by(m) + kCd, x.b, x.d)); },
             [&](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(pcre_is_startline(t, by(m) + kCode, x.a, by(m) + kCd, x.b, x.d)); },
             ESTRITO);
    }
    {
        typedef MS const u8* (*T)(const u8*, int, const u8*, u32*);
        roda("pcre_get_chr_property_list", N, seed,
             [](Rng& r, float* m, Args& x) {
                 u8* b = by(m);
                 x.a = r.n(2);
                 Gen g{r, b + kCode, GERAL, x.a != 0};
                 std::memset(g.c, 0, 512);
                 for (int i = 0; i < 256; i++) b[kAux + i] = static_cast<u8>(r.n(3) == 0 ? i : r.n(256));
                 switch (r.n(9)) {
                     case 0: g.e(r.n(0xa2)); g.e(r.n(10)); g.e(r.n(10)); break;
                     case 1: {  // PROP com lista de caixa (PT_CLIST)
                         static std::vector<int> ini;
                         if (ini.empty())
                             for (int i = 1; i < 120; i++)
                                 if (le_cs(i - 1) == 0xffffffffu) ini.push_back(i);
                         const int pd = r.n(6) == 0 ? r.n(100) : ini[r.n(static_cast<int>(ini.size()))];
                         if (r.n(2)) g.e(15 + r.n(2));
                         else { const int op = 85 + r.n(13); g.e(op); if (Gen::tem_conta(op - 85)) g.e2(g.conta()); g.e(15 + r.n(2)); }
                         g.e(9); g.e(pd);
                         break;
                     }
                     case 2: g.e(29 + r.n(4)); g.ch(); break;
                     case 3: case 4: g.repete_char(33 + r.n(52)); break;
                     case 5: g.repete_tipo(85 + r.n(13)); break;
                     case 6: case 7: g.classe(); break;
                     default: g.simples(); break;
                 }
                 g.e(0);
                 usa(x, kCode + 128);
             },
             [](float* m, const Args& x) -> u64 {
                 return rel(ORIG(T, 0xa0d560)(by(m) + kCode, x.a, by(m) + kAux, em<u32>(m, 0)), m); },
             [&](float* m, const Args& x) -> u64 {
                 return rel(pcre_get_chr_property_list(t, by(m) + kCode, x.a, by(m) + kAux, em<u32>(m, 0)), m); },
             ESTRITO);
    }
    {
        typedef MS u8 (*T)(u8);
        roda("pcre_get_repeat_base", N, seed, [](Rng& r, float*, Args& x) { x.a = r.n(256); x.usado = 4; },
             [](float*, const Args& x) -> u64 { return ORIG(T, 0xa0dc90)(static_cast<u8>(x.a)); },
             [](float*, const Args& x) -> u64 { return pcre_get_repeat_base(static_cast<u8>(x.a)); }, ESTRITO);
    }
    // ---- ucd / classes ----
    {
        typedef MS int (*T)(u32*, u32, u32*, u32*);
        roda("pcre_get_othercase_range", N, seed,
             [](Rng& r, float* m, Args& x) {
                 const u32 c = cp_rand(r) % 0x110000;
                 poe(m, 0, c);
                 x.a = static_cast<int>(std::min<u32>(0x10ffff, c + r.n(r.n(10) == 0 ? 2000 : 80)));
                 if (r.n(16) == 0 && c) x.a = static_cast<int>(c - 1);
                 x.usado = 16;
             },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0xa0db50)(em<u32>(m, 0), x.a, em<u32>(m, 4), em<u32>(m, 8))); },
             [&](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(pcre_get_othercase_range(t, em<u32>(m, 0), x.a, em<u32>(m, 4), em<u32>(m, 8))); },
             ESTRITO);
    }
    {
        typedef MS int (*T)(u32, u32, u32, int);
        roda("pcre_check_char_prop", N, seed,
             [](Rng& r, float*, Args& x) {
                 x.a = static_cast<int>(cp_rand(r) % 0x110000);
                 x.b = r.n(12);
                 x.d = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(x.b == 4 ? 140 : 32);
                 x.e = r.n(20) == 0 ? 2 : r.n(2);
                 x.usado = 4;
             },
             [](float*, const Args& x) -> u64 { return static_cast<u32>(ORIG(T, 0xa05d10)(x.a, x.b, x.d, x.e)); },
             [&](float*, const Args& x) -> u64 { return static_cast<u32>(pcre_check_char_prop(t, x.a, x.b, x.d, x.e)); },
             ESTRITO);
    }
    // cd: fcc em +8; bits em 0, ponteiro extra em 40, lista em kAux, saida em 4096
    auto g_cls = [](int tipo) {
        return [tipo](Rng& r, float* m, Args& x) {
            u8* b = by(m);
            std::memset(b + kCd, 0, 0xa8);
            for (int k = 0; k < 8; k++) poe<u32>(m, k, r.n(2) ? 0u : r.w() & r.w());
            for (int i = 0; i < 256; i++) b[kAux + 256 + i] = static_cast<u8>(r.n(3) == 0 ? i : r.n(256));
            pt(m, x, kCd + 8, kAux + 256);
            pt(m, x, 40, 4096);
            const bool utf = r.n(3) != 0;
            bool cl = r.n(2);
            if (tipo == 2 && utf && cl && r.n(1500) != 0) cl = false;  // o "nao-lista" vai ate 0x10ffff
            x.a = (utf ? 0x800 : 0) | (cl ? 1 : 0) | (r.n(8) == 0 ? static_cast<int>(r.w() & ~0x801u) : 0);
            u32 c = r.n(3) == 0 ? cp_rand(r) % 0x100000 : static_cast<u32>(r.n(r.n(2) ? 0x180 : 0x600));
            if (tipo == 0) {
                const u32 larg = static_cast<u32>(r.n(r.n(12) == 0 ? 600 : 40));
                x.b = static_cast<int>(c);
                x.d = static_cast<int>(std::min<u32>(0x10ffff, c + larg));
                if (r.n(30) == 0 && c > 3) x.d = static_cast<int>(c - 1 - r.n(3));
            } else {
                const int nl = tipo == 1 ? r.n(8) : 1 + r.n(5);  // nao-lista vazia sairia da UCD
                int k = 0;
                if (tipo == 2 && r.n(5) == 0) c = 0;
                for (int i = 0; i < nl; i++) {
                    poe<u32>(m, kAux / 4 + k++, c);
                    c += r.n(3) == 0 ? 1 : 2 + r.n(r.n(4) == 0 ? 200 : 12);
                }
                poe<u32>(m, kAux / 4 + k, 0xffffffffu);
                x.e = static_cast<int>(k && r.n(2) ? pega<u32>(m, kAux / 4 + r.n(k)) : (r.n(2) ? 0xffffffffu : r.w()));
            }
            x.usado = kMax;
        };
    };
    {
        typedef MS u32 (*T)(u8*, u8**, u32, const u8*, u32, u32);
        roda("pcre_add_to_class", N, seed, g_cls(0),
             [](float* m, const Args& x) -> u64 {
                 return ORIG(T, 0xa055b0)(by(m), em<u8*>(m, 10), x.a, by(m) + kCd, x.b, x.d); },
             [&](float* m, const Args& x) -> u64 {
                 return pcre_add_to_class(t, by(m), em<u8*>(m, 10), x.a, by(m) + kCd, x.b, x.d); },
             ESTRITO);
        typedef MS u32 (*U)(u8*, u8**, u32, const u8*, const u32*, u32);
        roda("pcre_add_list_to_class", N, seed, g_cls(1),
             [](float* m, const Args& x) -> u64 {
                 return ORIG(U, 0xa05360)(by(m), em<u8*>(m, 10), x.a, by(m) + kCd, em<u32>(m, kAux / 4), x.e); },
             [&](float* m, const Args& x) -> u64 {
                 return pcre_add_list_to_class(t, by(m), em<u8*>(m, 10), x.a, by(m) + kCd, em<u32>(m, kAux / 4), x.e); },
             ESTRITO);
        typedef MS u32 (*V)(u8*, u8**, u32, const u8*, const u32*);
        roda("pcre_add_not_list_to_class", N, seed, g_cls(2),
             [](float* m, const Args& x) -> u64 {
                 return ORIG(V, 0xa054e0)(by(m), em<u8*>(m, 10), x.a, by(m) + kCd, em<u32>(m, kAux / 4)); },
             [&](float* m, const Args& x) -> u64 {
                 return pcre_add_not_list_to_class(t, by(m), em<u8*>(m, 10), x.a, by(m) + kCd, em<u32>(m, kAux / 4)); },
             ESTRITO);
    }
    {
        typedef MS void (*T)(u8*, const u8*, int, u32);
        roda("pcre_add_name", N, seed,
             [](Rng& r, float* m, Args& x) {
                 u8* b = by(m);
                 const int tam = 6 + r.n(8), cnt = r.n(12);
                 std::memset(b + kCd, 0, 0xa8);
                 std::memset(b + kCode, 0, 512);
                 auto nome = [&](u8* p, int len) {
                     for (int i = 0; i < len; i++) p[i] = static_cast<u8>('a' + r.n(r.n(8) == 0 ? 26 : 2) + (r.n(32) == 0 ? 128 : 0));
                     p[len] = 0;
                 };
                 for (int i = 0; i < cnt; i++) {
                     b[kCode + i * tam + 1] = static_cast<u8>(i);
                     nome(b + kCode + i * tam + 2, 1 + r.n(tam - 3));
                 }
                 x.a = 1 + r.n(tam - 3);
                 nome(b + kAux, x.a);
                 x.b = r.n(8) == 0 ? static_cast<int>(r.w()) : r.n(100);
                 pt(m, x, kCd + 0x58, kCode);
                 poe<i32>(m, (kCd + 0x60) / 4, cnt);
                 poe<i32>(m, (kCd + 0x64) / 4, tam);
                 usa(x, kCode + 512);
             },
             [](float* m, const Args& x) -> u64 { ORIG(T, 0xa05410)(by(m) + kCd, by(m) + kAux, x.a, x.b); return 0; },
             [](float* m, const Args& x) -> u64 { pcre_add_name(by(m) + kCd, by(m) + kAux, x.a, x.b); return 0; },
             ESTRITO);
    }
    // ---- parsing de padrao ----
    {
        typedef MS int (*T)(const u8**, u32*, int*, int, u32, int);
        roda("pcre_check_escape", N, seed,
             [](Rng& r, float* m, Args& x) {
                 std::vector<u8> s{'\\'};
                 const bool utf = r.n(2);
                 static const char* letras = "0123456789LUcgloux";
                 if (r.n(2)) s.push_back(de(r, letras));
                 else if (r.n(8)) s.push_back(static_cast<u8>(0x20 + r.n(96)));
                 else if (r.n(4)) { Gen g{r, by(m) + kCode, GERAL, utf}; g.ch(); s.insert(s.end(), g.c, g.c + g.n); }
                 else s.push_back(static_cast<u8>(r.n(256)));
                 if (r.n(2)) s.push_back(de(r, "{{{<'-0123456789abcdefxX"));
                 if (r.n(4) == 0) s.push_back('-');
                 const int len = r.n(14);
                 const char* al = r.n(3) == 0 ? "0123456789" : r.n(2) ? "01234567}" : "0123456789abcdefABCDEF}{-,g>";
                 const bool zeros = r.n(5) == 0;
                 for (int i = 0; i < len; i++) s.push_back(zeros && i < 3 ? '0' : de(r, al));
                 if (r.n(3) == 0) s.push_back('}');
                 texto(r, m, x, s);
                 pt(m, x, 0, kCode);
                 poe(m, 2, r.w());
                 poe<i32>(m, 3, 0);
                 x.a = r.n(8) == 0 ? static_cast<int>(r.w() >> 1) : r.n(100);
                 x.b = (utf ? 0x800 : 0) | (r.n(4) == 0 ? 0x2000000 : 0) | (r.n(4) == 0 ? 0x20000000 : 0) |
                       (r.n(3) == 0 ? 0x40 : 0);
                 x.d = r.n(4) == 0;
             },
             [](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(ORIG(T, 0xa06030)(em<const u8*>(m, 0), em<u32>(m, 2), em<int>(m, 3), x.a, x.b, x.d)); },
             [&](float* m, const Args& x) -> u64 {
                 return static_cast<u32>(pcre_check_escape(t, em<const u8*>(m, 0), em<u32>(m, 2), em<int>(m, 3), x.a, x.b, x.d)); },
             ESTRITO);
    }
    {
        typedef MS int (*T)(const u8*, const u8**);
        roda("pcre_check_posix_syntax", N, seed,
             [](Rng& r, float* m, Args& x) {
                 std::vector<u8> s{'[', de(r, ":.=")};
                 for (int k = r.n(12); k > 0; k--) s.push_back(de(r, "ab:.=[]\\^"));
                 if (r.n(2)) { s.push_back(s[1]); s.push_back(']'); }
                 texto(r, m, x, s);
             },
             [](float* m, const Args&) -> u64 {
                 const u8* f = nullptr;
                 const int v = ORIG(T, 0xa06990)(by(m) + kCode, &f);
                 return rel(f, m) * 2 + static_cast<u32>(v); },
             [](float* m, const Args&) -> u64 {
                 const u8* f = nullptr;
                 const int v = pcre_check_posix_syntax(by(m) + kCode, &f);
                 return rel(f, m) * 2 + static_cast<u32>(v); },
             ESTRITO);
    }
    auto g_rep = [](Rng& r, float* m, Args& x) {
        std::vector<u8> s;
        auto num = [&]() {
            const int k = r.n(12) == 0 ? r.n(12) : r.n(5);
            for (int i = 0; i < k; i++) s.push_back(de(r, "0123456789"));
            if (r.n(12) == 0) for (char c : {'6', '5', '5', '3', static_cast<char>('4' + r.n(4))}) s.push_back(c);
        };
        num();
        if (r.n(3)) { s.push_back(r.n(10) == 0 ? de(r, ";a{") : ','); num(); }
        if (r.n(6)) s.push_back('}');
        if (r.n(8) == 0 && !s.empty()) s[r.n(static_cast<int>(s.size()))] = de(r, ",}a0 ");
        texto(r, m, x, s);
    };
    {
        typedef MS int (*T)(const u8*);
        roda("pcre_is_counted_repeat", N, seed, g_rep,
             [](float* m, const Args&) -> u64 { return static_cast<u32>(ORIG(T, 0xa0dfa0)(by(m) + kCode)); },
             [](float* m, const Args&) -> u64 { return static_cast<u32>(pcre_is_counted_repeat(by(m) + kCode)); },
             ESTRITO);
        typedef MS const u8* (*U)(const u8*, int*, int*, int*);
        roda("pcre_read_repeat_counts", N, seed, g_rep,
             [](float* m, const Args&) -> u64 {
                 return rel(ORIG(U, 0xa0eed0)(by(m) + kCode, em<int>(m, 0), em<int>(m, 1), em<int>(m, 2)), m); },
             [](float* m, const Args&) -> u64 {
                 return rel(pcre_read_repeat_counts(by(m) + kCode, em<int>(m, 0), em<int>(m, 1), em<int>(m, 2)), m); },
             ESTRITO);
    }
    {
        typedef MS int (*T)(const u8**, int*, u32*, u32*, int*);
        roda("pcre_get_ucp", N, seed,
             [](Rng& r, float* m, Args& x) {
                 std::vector<u8> s{'p'};
                 const int nt = static_cast<int>(pega<u32>(reinterpret_cast<const float*>(g_tab.utt_size), 0));
                 const u8* e = g_tab.utt + 6 * r.n(nt);
                 std::string nome(reinterpret_cast<const char*>(g_tab.utt_names + (e[0] | (e[1] << 8))));
                 if (r.n(4) == 0 && !nome.empty()) nome[r.n(static_cast<int>(nome.size()))] = static_cast<char>(de(r, "ALZaz_}^"));
                 if (r.n(10) == 0) nome.resize(r.n(static_cast<int>(nome.size()) + 1));
                 if (r.n(16) == 0) nome += std::string(20 + r.n(24), 'a');
                 if (r.n(5) == 0) s.push_back(r.n(8) == 0 ? 0 : static_cast<u8>(nome.empty() ? 'L' : nome[0]));
                 else {
                     s.push_back('{');
                     if (r.n(4) == 0) s.push_back('^');
                     s.insert(s.end(), nome.begin(), nome.end());
                     if (r.n(8)) s.push_back('}');
                 }
                 texto(r, m, x, s);
                 pt(m, x, 0, kCode);
             },
             [](float* m, const Args&) -> u64 {
                 return static_cast<u32>(ORIG(T, 0xa0dcd0)(em<const u8*>(m, 0), em<int>(m, 2), em<u32>(m, 3), em<u32>(m, 4), em<int>(m, 5))); },
             [&](float* m, const Args&) -> u64 {
                 return static_cast<u32>(pcre_get_ucp(t, em<const u8*>(m, 0), em<int>(m, 2), em<u32>(m, 3), em<u32>(m, 4), em<int>(m, 5))); },
             ESTRITO);
    }
    {
        typedef MS const char* (*T)(int);
        roda("pcre_find_error_text", N, seed,
             [](Rng& r, float*, Args& x) { x.a = r.n(10) == 0 ? r.n(1000) - 500 : r.n(100) - 3; x.usado = 4; },
             [](float*, const Args& x) -> u64 { return reinterpret_cast<u64>(ORIG(T, 0xa0cc60)(x.a)); },
             [&](float*, const Args& x) -> u64 { return reinterpret_cast<u64>(pcre_find_error_text(t, x.a)); },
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

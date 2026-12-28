// Fase 3 TXT-2: diferencial de caminho/string/parse (include/d3priv/txt_b.hpp) contra as
// originais do exe mapeado em 0x140000000 (ms_abi + mmap, Linux x86-64).
// Uso: txtb_runner <exe> [N] [--seed S] [--so nome]
// Método do txta_runner: cada lado roda sobre a sua cópia de uma arena idêntica; compara
// retorno (ponteiro = deslocamento na arena) e a arena inteira (escrita a mais, aliasing).
#include "d3priv/txt_b.hpp"

#include <sys/mman.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <set>
#include <string>
#include <vector>

#define MS __attribute__((ms_abi))
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

namespace {

constexpr u64 kBase = 0x140000000ull;
constexpr u64 kIatStrncmp = 0x140fc2630ull;

int MS strncmp_stub(const char* a, const char* b, std::size_t n) { return std::strncmp(a, b, n); }

char* g_exe = nullptr;

bool carrega(const char* caminho) {
    std::ifstream f(caminho, std::ios::binary);
    std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
    if (d.size() < 0x40) return false;
    auto r = [&](std::size_t o) {
        u32 x;
        std::memcpy(&x, &d[o], 4);
        return x;
    };
    const std::size_t pe = r(0x3c), op = pe + 24;
    u16 ns, so;
    std::memcpy(&ns, &d[pe + 6], 2);
    std::memcpy(&so, &d[pe + 20], 2);
    void* m = mmap(reinterpret_cast<void*>(kBase), r(op + 56), PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (m != reinterpret_cast<void*>(kBase)) return false;
    g_exe = static_cast<char*>(m);
    for (int i = 0; i < ns; i++) {
        const std::size_t s = op + so + 40 * i;
        std::memcpy(g_exe + r(s + 12), &d[r(s + 20)], std::min(r(s + 8), r(s + 16)));
    }
    const u64 stub = reinterpret_cast<u64>(&strncmp_stub);
    std::memcpy(g_exe + (kIatStrncmp - kBase), &stub, 8);
    return mprotect(g_exe, r(op + 56), PROT_READ | PROT_EXEC) == 0;
}

template <class F>
F orig(u64 va) {
    return reinterpret_cast<F>(g_exe + (va - kBase));
}

// Arena: X (entrada 1) 64.., Y (entrada 2) 1024.., Z (saídas) 2048.., ponteiros de
// saída 3200.., e do 3328 ao fim zeros (toda leitura sem limite termina ali).
constexpr std::size_t kTam = 4096;
constexpr std::size_t X = 64, Y = 1024, Z = 2048, P = 3200, FIM = 3328;
alignas(16) u8 A[kTam], B[kTam], M[kTam];  // original, nossa, molde

struct Rng {
    std::mt19937_64 g;
    explicit Rng(u64 s) : g(s) {}
    u64 u() { return g(); }
    u64 r(u64 n) { return g() % n; }
    bool p(int pct) { return r(100) < static_cast<u64>(pct); }
    std::size_t len() {
        switch (r(6)) {
            case 0: return r(2);
            case 1: return r(5);
            case 2:
            case 3: return r(24);
            case 4: return r(96);
            default: return p(10) ? 300 : r(300);
        }
    }
};

void molde(Rng& g) {
    const int modo = static_cast<int>(g.r(3));
    for (std::size_t i = 0; i < FIM; i += 8) {
        const u64 v = modo == 0 ? 0xa5a5a5a5a5a5a5a5ull : modo == 1 ? g.u() : g.u() | 0x0101010101010101ull;
        std::memcpy(M + i, &v, 8);
    }
    std::memset(M + FIM, 0, kTam - FIM);
}

std::size_t cstr(Rng& g, u8* d, std::size_t n) {
    const int modo = static_cast<int>(g.r(4));
    static const char alfa[] = "ab/\\.A";
    for (std::size_t i = 0; i < n; i++) {
        if (modo == 0) d[i] = alfa[g.r(sizeof alfa - 1)];
        else if (modo == 1) d[i] = "ab"[g.r(2)];
        else if (modo == 2) d[i] = static_cast<u8>(1 + g.r(255));
        else d[i] = static_cast<u8>(g.p(50) ? 0x7e + g.r(6) : 1 + g.r(255));
    }
    d[n] = 0;
    return n;
}

long g_difs = 0, g_total = 0;
const char* g_filtro = nullptr;

i64 rel(const void* p, const u8* base) {
    return p ? static_cast<i64>(reinterpret_cast<const u8*>(p) - base) : -999999;
}

// caso(g, lado_original, base) monta os argumentos a partir de uma cópia do Rng,
// de modo que os dois lados recebam exatamente os mesmos.
template <class Gera, class Chama>
void roda(const char* nome, long N, u64 seed, Gera gera, Chama chama) {
    if (g_filtro && std::strcmp(g_filtro, nome)) return;
    u64 h = 1469598103934665603ull;
    for (const char* c = nome; *c; c++) h = (h ^ static_cast<u8>(*c)) * 1099511628211ull;
    Rng g(seed ^ h);
    long difs = 0, escreveu = 0;
    std::set<i64> rets;
    for (long i = 0; i < N; i++) {
        molde(g);
        const auto caso = gera(g);
        std::memcpy(A, M, kTam);
        std::memcpy(B, M, kTam);
        const i64 ro = chama(caso, A, true);
        const i64 rn = chama(caso, B, false);
        if (rets.size() < 2000) rets.insert(ro);
        escreveu += std::memcmp(A, M, kTam) != 0;
        if (ro != rn || std::memcmp(A, B, kTam)) {
            if (difs < 5) {
                std::size_t k = 0;
                while (k < kTam && A[k] == B[k]) k++;
                std::printf("  DIF %s caso=%ld ret %lld/%lld byte=%zu\n", nome, i, (long long)ro,
                            (long long)rn, k);
            }
            difs++;
        }
    }
    g_difs += difs;
    g_total += N;
    std::printf("%-20s casos=%ld difs=%ld rets_distintos=%zu casos_com_escrita=%ld\n", nome, N, difs,
                rets.size(), escreveu);
    std::fflush(stdout);
}

#define O(tipo, va) const auto o = orig<tipo>(va)

// ---- geradores ----

// caminho: pedaços com '/', '\', pontos, UNC, drive; às vezes bytes altos
std::size_t caminho(Rng& g, u8* d, std::size_t alvo) {
    std::size_t n = 0;
    if (alvo && g.p(8)) {  // só separadores
        while (n < alvo % 9) d[n++] = g.p(50) ? '/' : '\\';
    } else if (alvo && g.p(10)) {
        return cstr(g, d, alvo);
    } else {
        static const char* const pedacos[] = {"a",  "bc",  "dir", "/",  "/",  "\\", "\\",  ".",
                                              "..", ".tx", "x.y", "C:", "//", "\\\\", " ", "\xe9"};
        const bool um_sep = g.p(20);
        const bool sem_ponto = g.p(20);
        const char sep = g.p(50) ? '/' : '\\';
        if (g.p(8) && alvo > 2) d[n++] = '\\', d[n++] = '\\';  // UNC
        while (n < alvo) {
            const char* t = pedacos[g.r(std::size(pedacos))];
            for (; *t && n < alvo; t++) {
                char c = *t;
                if (um_sep && (c == '/' || c == '\\')) c = sep;
                if (sem_ponto && c == '.') c = 'q';
                d[n++] = static_cast<u8>(c);
            }
        }
    }
    d[n] = 0;
    return n;
}

char caractere(Rng& g, const u8* s, std::size_t n) {
    if (g.p(8)) return 0;
    if (n && g.p(65)) return static_cast<char>(s[g.r(n)]);
    return static_cast<char>(g.u());
}

u64 limite_n(Rng& g, std::size_t len) {
    switch (g.r(8)) {
        case 0: return g.r(2);
        case 1: return len;
        case 2: return len ? len - 1 : 0;
        case 3: return len + g.r(3);
        case 4: return ~0ull - g.r(3);
        case 5: return 1ull << 63;
        default: return g.r(len + 4);
    }
}

i32 cap32(Rng& g, std::size_t len) {
    switch (g.r(10)) {
        case 0: return static_cast<i32>(g.r(3));
        case 1: return -static_cast<i32>(g.r(5));
        case 2: return static_cast<i32>(len);
        case 3: return static_cast<i32>(len) + 1;
        case 4: return static_cast<i32>(len) + 2;
        case 5: return static_cast<i32>(len) - 1;
        case 6: return g.p(50) ? INT32_MAX : INT32_MIN;
        case 7: return 700;
        default: return static_cast<i32>(g.r(len + 8));
    }
}

template <class T>
T* em(u8* a, std::size_t off) {
    return off ? reinterpret_cast<T*>(a + off) : nullptr;
}

// ponteiro devolvido: arena = deslocamento; "" fora da arena (NULL na entrada) = -2
i64 rel_s(const char* p, const u8* a) {
    if (!p) return -999999;
    const u8* q = reinterpret_cast<const u8*>(p);
    if (q >= a && q < a + kTam) return q - a;
    return *p ? -3 : -2;
}

// ponteiro gravado em arena vira deslocamento (A e B têm endereços diferentes)
void normaliza_ptr(u8* a, std::size_t off) {
    u64 v;
    std::memcpy(&v, a + off, 8);
    const u64 base = reinterpret_cast<u64>(a);
    if (v >= base && v < base + kTam) {
        v -= base;
        std::memcpy(a + off, &v, 8);
    }
}

// número em texto: espaço, sinal, prefixo, dígitos/limites/estouro, lixo
void numero(Rng& g, u8* d) {
    std::string s;
    static const char esp[] = " \t\n\v\f\r";
    if (g.p(30))
        for (u64 i = 1 + g.r(4); i; i--) s += esp[g.r(6)];
    if (g.p(3)) s += g.p(50) ? '\x08' : '\x0e';  // vizinhos que NÃO são espaço
    if (g.p(45)) s += g.p(60) ? '-' : '+';
    if (g.p(3)) s += g.p(50) ? '-' : ' ';
    static const char* const pref[] = {"", "", "", "0", "0x", "0X", "00", "0b", "x"};
    s += pref[g.r(std::size(pref))];
    static const char digs[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    switch (g.r(5)) {
        case 0:
        case 1: {  // limite +-2 em alguma base
            static const u64 lim[] = {0x7fffffffull, 0x80000000ull, 0xffffffffull,
                                      0x7fffffffffffffffull, 0x8000000000000000ull, ~0ull};
            u64 v = lim[g.r(std::size(lim))] + g.r(5) - 2;
            static const u64 bs[] = {2, 8, 10, 10, 16, 16, 36};
            const u64 b = bs[g.r(std::size(bs))];
            std::string t;
            do {
                t.insert(t.begin(), digs[v % b]);
                v /= b;
            } while (v);
            s += t;
            if (g.p(20)) s += digs[g.r(10)];
            break;
        }
        case 2:  // longo (estouro)
            for (u64 i = 15 + g.r(60); i; i--) s += digs[g.r(g.p(70) ? 10 : 16)];
            break;
        default: {
            const u64 b = g.p(50) ? 10 : 2 + g.r(35);
            for (u64 i = g.r(14); i; i--) {
                char c = digs[g.r(b)];
                if (c >= 'a' && g.p(40)) c = static_cast<char>(c - 32);
                s += c;
            }
        }
    }
    if (g.p(30))
        for (u64 i = 1 + g.r(4); i; i--) s += static_cast<char>(g.p(60) ? "g.z-+ _x/:@[`{"[g.r(14)] : 1 + g.r(255));
    std::memcpy(d, s.c_str(), s.size() + 1);
}

i32 base_parse(Rng& g) {
    static const i32 b[] = {0, 0, 0, 10, 10, 16, 16, 8, 2, 36};
    if (g.p(75)) return b[g.r(std::size(b))];
    if (g.p(90)) return 1 + static_cast<i32>(g.r(40));
    return g.p(50) ? -1 : static_cast<i32>(g.u() | 1);
}

void run(long N, u64 seed) {
    namespace d = d3priv;

    {
        struct C { std::size_t a, b; };
        O(u8(MS*)(const char*, const char*), 0x14010fc90);
        roda("str_igual", N, seed, [](Rng& g) {
            const std::size_t n = cstr(g, M + X, g.len());
            std::memcpy(M + Y, M + X, n + 1);
            switch (g.r(5)) {
                case 0:
                case 1: break;
                case 2: if (n) M[Y + g.r(n)] = static_cast<u8>(g.r(256)); break;
                case 3: M[Y + g.r(n + 1)] = 0; break;
                default: cstr(g, M + Y, g.len());
            }
            C c{X, Y};
            if (g.p(8)) c.b = X + g.r(2);
            if (g.p(4)) c.a = 0;
            if (g.p(4)) c.b = 0;
            if (g.p(50)) std::swap(c.a, c.b);
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* x = em<char>(a, c.a);
            const char* y = em<char>(a, c.b);
            return orig_ ? o(x, y) : static_cast<u8>(d::str_igual(x, y));
        });
    }
    // str/rstr com guarda
    {
        struct C { std::size_t h, a; u64 n; };
        auto gera = [](Rng& g) {
            const std::size_t lh = cstr(g, M + X, g.len());
            std::size_t la = 0;
            if (g.p(15)) la = cstr(g, M + Y, g.r(6));
            else if (g.p(95)) {
                const std::size_t i = g.p(25) ? 0 : g.r(lh + 1);
                la = std::min<std::size_t>(lh - i, 1 + g.r(8));
                std::memcpy(M + Y, M + X + i, la);
                M[Y + la] = 0;
                if (g.p(10) && la) M[Y + g.r(la)] = static_cast<u8>(1 + g.r(255));
            } else M[Y] = 0;
            C c{X, Y, limite_n(g, g.p(50) ? lh : la)};
            if (g.p(8)) c.h = 0;
            if (g.p(8)) c.a = 0;
            return c;
        };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                const char* h = em<char>(a, c.h);
                const char* ag = em<char>(a, c.a);
                return rel_s(orig_ ? o(h, ag, c.n) : n(h, ag, c.n), a);
            };
        };
        roda("str_str_n_guarda", N, seed, gera,
             chama(orig<const char*(MS*)(const char*, const char*, u64)>(0x14010fd50),
                   [](const char* h, const char* a, u64 n) { return d::str_str_n_guarda(h, a, static_cast<i64>(n)); }));
        roda("str_rstr_n_guarda", N, seed, gera,
             chama(orig<const char*(MS*)(const char*, const char*, u64)>(0x14010ff70), &d::str_rstr_n_guarda));
    }
    {
        struct C { std::size_t s; char c; u64 n; };
        auto gera = [](Rng& g) {
            const std::size_t len = cstr(g, M + X, g.len());
            C c{X, caractere(g, M + X, len), limite_n(g, len)};
            if (g.p(4)) c.s = 0;
            return c;
        };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                const char* s = em<char>(a, c.s);
                return rel_s(orig_ ? o(s, c.c, c.n) : n(s, c.c, c.n), a);
            };
        };
        using F = const char*(MS*)(const char*, char, u64);
        roda("str_chr_n", N, seed, gera, chama(orig<F>(0x14010fd70), &d::str_chr_n));
        roda("str_rchr_n", N, seed, gera, chama(orig<F>(0x14010ff30), &d::str_rchr_n));
    }
    // caminho: só leitura
    {
        auto gera = [](Rng& g) {
            caminho(g, M + X, g.len());
            return g.p(3) ? std::size_t{0} : X;
        };
        auto chama = [](auto o, auto n) {
            return [o, n](std::size_t s, u8* a, bool orig_) -> i64 {
                const char* p = em<char>(a, s);
                return rel_s(orig_ ? o(p) : n(p), a);
            };
        };
        using F = const char*(MS*)(const char*);
        roda("caminho_extensao", N, seed, gera, chama(orig<F>(0x14010fdb0), &d::caminho_extensao));
        roda("caminho_ext_apos_pto", N, seed, gera,
             chama(orig<F>(0x14010fda0), &d::caminho_extensao_apos_ponto));
        roda("caminho_nome_base", N, seed, gera, chama(orig<F>(0x14010fe20), &d::caminho_nome_base));
        O(char(MS*)(const char*), 0x140110b40);
        roda("caminho_detecta_sep", N, seed, gera, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            const char* p = em<char>(a, s);
            return orig_ ? o(p) : d::caminho_detecta_separador(p);
        });
    }
    {
        struct C { std::size_t s; u64 n; };
        O(const char*(MS*)(const char*, u64), 0x14010fee0);
        roda("caminho_ultimo_sep", N, seed, [](Rng& g) {
            const std::size_t len = caminho(g, M + X, g.len());
            C c{X, limite_n(g, len)};
            if (g.p(3)) c.s = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* s = em<char>(a, c.s);
            return rel_s(orig_ ? o(s, c.n) : d::caminho_ultimo_separador(s, c.n), a);
        });
    }
    // caminho: escrita
    {
        struct C { std::size_t s; i32 cap; char sep; };
        O(void(MS*)(char*, i32, char), 0x140110210);
        roda("caminho_poe_sep", N, seed, [](Rng& g) {
            const std::size_t len = caminho(g, M + Z, g.len());
            const char seps[] = {0, 0, '/', '\\', '|', 'a'};
            C c{Z, cap32(g, len), seps[g.r(6)]};
            if (g.p(3)) c.s = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* s = em<char>(a, c.s);
            orig_ ? o(s, c.cap, c.sep) : d::caminho_poe_separador(s, c.cap, c.sep);
            return 0;
        });
    }
    {
        O(void(MS*)(char*), 0x140110c10);
        roda("caminho_tira_sep", N, seed, [](Rng& g) {
            std::size_t len = caminho(g, M + Z, g.len());
            if (g.p(40)) M[Z + len++] = g.p(50) ? '/' : '\\', M[Z + len] = 0;
            return g.p(3) ? std::size_t{0} : Z;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            char* p = em<char>(a, s);
            orig_ ? o(p) : d::caminho_tira_separador(p);
            return 0;
        });
    }
    {
        struct C { std::size_t src, dst; i32 cap; };
        auto gera = [](Rng& g) {
            const std::size_t len = caminho(g, M + X, g.len());
            C c{X, Z + g.r(32), cap32(g, len)};
            if (g.p(15)) {  // sobreposição; cap limitado (cópia para frente se realimenta)
                c.src = Y;
                const std::size_t l2 = caminho(g, M + Y, g.len());
                c.dst = Y + g.r(17) - 8;
                c.cap = std::min<i32>(cap32(g, l2), 600);
            }
            if (g.p(3)) c.src = 0;
            if (g.p(3)) c.dst = 0;
            return c;
        };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                const char* s = em<char>(a, c.src);
                char* dst = em<char>(a, c.dst);
                return rel_s(orig_ ? o(s, dst, c.cap) : n(s, dst, c.cap), a);
            };
        };
        using F = char*(MS*)(const char*, char*, i32);
        // o retorno é o próprio dst (ou NULL), nunca uma string literal
        roda("caminho_copia_barra", N, seed, gera,
             chama(orig<F>(0x140110520), &d::caminho_copia_barra_invertida));
        roda("caminho_normaliza", N, seed, gera,
             chama(orig<F>(0x1401105a0), &d::caminho_normaliza_separador));
    }
    {
        struct C { std::size_t dst, base, suf; i32 cap; };
        O(void(MS*)(char*, i32, const char*, const char*), 0x140110460);
        roda("caminho_junta", N, seed, [](Rng& g) {
            const std::size_t lb = caminho(g, M + X, g.len());
            const std::size_t ls = caminho(g, M + Y, g.len());
            C c{Z + g.r(32), X, Y, 0};
            c.cap = cap32(g, g.p(50) ? lb + ls : lb);
            if (g.p(30)) c.cap = 700;
            if (g.p(10)) {  // base é o próprio destino
                caminho(g, M + c.dst, g.len());
                c.base = c.dst;
            } else if (!(g.p(70))) {
                caminho(g, M + c.dst, g.len());  // destino com lixo terminado
            }
            if (c.cap == 0) M[c.dst + g.r(64)] = 0;
            if (g.p(3)) c.base = 0;
            if (g.p(3)) c.suf = 0;
            if (g.p(2)) c.dst = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* dst = em<char>(a, c.dst);
            const char* b = em<char>(a, c.base);
            const char* s = em<char>(a, c.suf);
            orig_ ? o(dst, c.cap, b, s) : d::caminho_junta(dst, c.cap, b, s);
            return 0;
        });
    }
    {
        struct C { std::size_t p, dir, nome; i32 cd, cn; };
        O(void(MS*)(const char*, char*, i32, char*, i32), 0x140110b70);
        roda("caminho_separa", N, seed, [](Rng& g) {
            const std::size_t len = caminho(g, M + X, g.len());
            C c{X, Y + g.r(16), Z + g.r(16), cap32(g, len), cap32(g, len)};
            if (g.p(6)) c.dir = X;
            else if (g.p(6)) c.nome = X;
            if (g.p(4)) c.p = 0;
            if (g.p(6)) c.dir = 0;
            if (g.p(6)) c.nome = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* p = em<char>(a, c.p);
            char* dir = em<char>(a, c.dir);
            char* nome = em<char>(a, c.nome);
            orig_ ? o(p, dir, c.cd, nome, c.cn) : d::caminho_separa(p, dir, c.cd, nome, c.cn);
            return 0;
        });
    }
    // conjunto / cat / prefixo / token
    {
        struct C { char c; };
        O(i32(MS*)(char, const char*), 0x140178a30);
        roda("char_no_conjunto", N, seed, [](Rng& g) {
            const std::size_t len = cstr(g, M + X, g.p(80) ? g.r(8) : g.len());
            return C{caractere(g, M + X, len)};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* s = reinterpret_cast<char*>(a + X);
            return orig_ ? o(c.c, s) : d::char_no_conjunto(c.c, s);
        });
    }
    {
        struct C { std::size_t dst, src; u64 cap; i32 n; };
        auto gera = [](Rng& g) {
            const std::size_t ld = cstr(g, M + Z, g.p(10) ? 0 : g.r(200));
            const std::size_t ls = cstr(g, M + X, g.len());
            C c{Z, X, 0, 0};
            const std::size_t tot = ld + ls;
            bool enorme = false;
            switch (g.r(9)) {
                case 0: c.cap = g.r(3); break;
                case 1: c.cap = ld + g.r(3); break;
                case 2: c.cap = tot; break;
                case 3: c.cap = tot + 1; break;
                case 4: c.cap = tot + 2; break;
                case 5: c.cap = tot ? tot - 1 : 0; break;
                case 6:  // cap acima de 32 bits: a conta truncada vira negativa ou pequena
                    c.cap = g.p(50) ? ~0ull - g.r(3) : (1ull << 32) * (1 + g.r(3)) + g.r(ld + ls + 4) - 1;
                    enorme = true;
                    break;
                default: c.cap = g.r(600);
            }
            switch (g.r(7)) {
                case 0: c.n = 0; break;
                case 1: c.n = -1; break;
                case 2: c.n = g.p(50) ? -static_cast<i32>(g.r(100)) - 2 : INT32_MIN; break;
                case 3: c.n = static_cast<i32>(ls); break;
                case 4: c.n = INT32_MAX; break;
                default: c.n = static_cast<i32>(g.r(ls + 4));
            }
            if (!enorme && g.p(10)) {  // src dentro de dst, escrita limitada
                c.src = Z + g.r(ld + 1);
                c.cap = std::min<u64>(c.cap, 600);
                if (c.n < 0) c.n = -1;
            }
            return c;
        };
        O(u64(MS*)(char*, u64, const char*), 0x140178a50);
        roda("str_cat_cap", N, seed, gera, [&](C c, u8* a, bool orig_) -> i64 {
            char* dst = reinterpret_cast<char*>(a + c.dst);
            const char* s = reinterpret_cast<char*>(a + c.src);
            return static_cast<i64>(orig_ ? o(dst, c.cap, s) : d::str_cat_cap(dst, c.cap, s));
        });
        const auto o2 = orig<u64(MS*)(char*, u64, const char*, i32)>(0x140178ab0);
        roda("str_cat_cap_n", N, seed, gera, [&](C c, u8* a, bool orig_) -> i64 {
            char* dst = reinterpret_cast<char*>(a + c.dst);
            const char* s = reinterpret_cast<char*>(a + c.src);
            return static_cast<i64>(orig_ ? o2(dst, c.cap, s, c.n)
                                          : d::str_cat_cap_n(dst, c.cap, s, c.n));
        });
    }
    {
        struct C { std::size_t out, a, b; };
        O(i32(MS*)(char*, const char*, const char*), 0x140178b00);
        roda("str_prefixo_comum", N, seed, [](Rng& g) {
            const std::size_t n = cstr(g, M + X, g.len());
            std::memcpy(M + Y, M + X, n + 1);
            switch (g.r(5)) {
                case 0: break;
                case 1:
                case 2: if (n) M[Y + g.r(n)] = static_cast<u8>(g.r(256)); break;
                case 3: M[Y + g.r(n + 1)] = 0; break;
                default: cstr(g, M + Y, g.len());
            }
            C c{Z + g.r(16), X, Y};
            if (g.p(50)) std::swap(c.a, c.b);
            if (g.p(15)) c.out = (g.p(50) ? X : Y) + g.r(5) - 2;  // out sobre uma das entradas
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* out = reinterpret_cast<char*>(a + c.out);
            const char* x = reinterpret_cast<char*>(a + c.a);
            const char* y = reinterpret_cast<char*>(a + c.b);
            return orig_ ? o(out, x, y) : d::str_prefixo_comum(out, x, y);
        });
    }
    {
        struct C { std::size_t s, delim, out; u32 cap; int voltas; };
        O(u32(MS*)(d::TokenEstado*, char*, u32), 0x1401789a0);
        roda("str_token", N, seed, [](Rng& g) {
            static const char alfa[] = "ab ,;/\t.";
            const std::size_t len = g.len();
            for (std::size_t i = 0; i < len; i++)
                M[X + i] = g.p(3) ? static_cast<u8>(1 + g.r(255)) : alfa[g.r(sizeof alfa - 1)];
            M[X + len] = 0;
            const std::size_t nd = g.r(6);
            for (std::size_t i = 0; i < nd; i++)
                M[Y + i] = g.p(5) ? static_cast<u8>(1 + g.r(255)) : alfa[g.r(sizeof alfa - 1)];
            M[Y + nd] = 0;
            C c{X, Y, Z, 0, 1 + static_cast<int>(g.r(6))};
            bool enorme = false;
            switch (g.r(7)) {
                case 0: c.cap = 0; enorme = true; break;
                case 1: c.cap = 1; break;
                case 2: c.cap = 2; break;
                case 3: c.cap = static_cast<u32>(g.r(12)); enorme = !c.cap; break;
                case 4: c.cap = static_cast<u32>(len + g.r(3)); enorme = !c.cap; break;
                case 5: c.cap = ~0u - static_cast<u32>(g.r(2)); enorme = true; break;
                default: c.cap = 600;
            }
            if (g.p(12)) {  // in-place; destino à frente só com cap pequeno
                c.out = X - g.r(3);
                if (!enorme && c.cap <= 600 && g.p(50)) c.out = X + g.r(4);
            }
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            auto* st = reinterpret_cast<d::TokenEstado*>(a + P);
            st->p = reinterpret_cast<char*>(a + c.s);
            st->delim = reinterpret_cast<char*>(a + c.delim);
            char* out = reinterpret_cast<char*>(a + c.out);
            u64 h = 0;
            for (int i = 0; i < c.voltas; i++) {
                const u32 r = orig_ ? o(st, out, c.cap) : static_cast<u32>(d::str_token(st, out, c.cap));
                h = h * 1000003 + r + 1 + 4099 * static_cast<u64>(reinterpret_cast<const u8*>(st->p) - a);
                if (!r) break;
            }
            normaliza_ptr(a, P);
            normaliza_ptr(a, P + 8);
            return static_cast<i64>(h);
        });
    }
    // parse
    {
        O(i32(MS*)(char), 0x140c1c2b0);
        roda("digito_base36", N, seed, [](Rng& g) { return static_cast<char>(g.u()); },
             [&](char c, u8*, bool orig_) -> i64 { return orig_ ? o(c) : d::digito_base36(c); });
    }
    {
        struct C { u32 base; u64 max; bool fim, sujo; };
        auto gera = [](Rng& g) {
            numero(g, M + X);
            C c{static_cast<u32>(base_parse(g)), 0, g.p(85), g.p(10)};
            if (!c.base) c.base = 10;  // 0 = divisão por zero nas duas
            static const u64 m[] = {0, 1, 9, 10, 35, 255, 0x7fffffffull, 0x80000000ull,
                                    0xffffffffull, 0x7fffffffffffffffull, 0x8000000000000000ull, ~0ull};
            c.max = g.p(70) ? m[g.r(std::size(m))] : g.u() >> g.r(64);
            return c;
        };
        auto chama = [](auto o, auto n, auto conv) {
            return [o, n, conv](C c, u8* a, bool orig_) -> i64 {
                const char* s = reinterpret_cast<char*>(a + X);
                const char** fim = c.fim ? reinterpret_cast<const char**>(a + P) : nullptr;
                bool* e = reinterpret_cast<bool*>(a + P + 8);
                *e = c.sujo;
                const auto max = static_cast<decltype(conv)>(c.max);
                const auto r = orig_ ? o(*s, s + 1, fim, c.base, e, max)
                                     : n(*s, s + 1, fim, c.base, e, max);
                normaliza_ptr(a, P);
                return static_cast<i64>(r);
            };
        };
        roda("parse_u32_base", N, seed, gera,
             chama(orig<u32(MS*)(char, const char*, const char**, u32, bool*, u32)>(0x140c1c940),
                   &d::parse_u32_base, u32{}));
        roda("parse_u64_base", N, seed, gera,
             chama(orig<u64(MS*)(char, const char*, const char**, u32, bool*, u64)>(0x140c1ca50),
                   &d::parse_u64_base, u64{}));
    }
    {
        struct C { i32 base; bool fim, est; };
        auto gera = [](Rng& g) {
            numero(g, M + X);
            return C{base_parse(g), g.p(85), g.p(85)};
        };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                const char* s = reinterpret_cast<char*>(a + X);
                const char** fim = c.fim ? reinterpret_cast<const char**>(a + P) : nullptr;
                bool* e = c.est ? reinterpret_cast<bool*>(a + P + 8) : nullptr;
                const auto r = orig_ ? o(s, fim, c.base, e) : n(s, fim, c.base, e);
                normaliza_ptr(a, P);
                return static_cast<i64>(r);
            };
        };
        roda("parse_i32", N, seed, gera,
             chama(orig<i32(MS*)(const char*, const char**, i32, bool*)>(0x140c1c650), &d::parse_i32));
        roda("parse_u32", N, seed, gera,
             chama(orig<u32(MS*)(const char*, const char**, i32, bool*)>(0x140c1c730), &d::parse_u32));
        roda("parse_i64", N, seed, gera,
             chama(orig<i64(MS*)(const char*, const char**, i32, bool*)>(0x140c1c810), &d::parse_i64));
    }
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "uso: %s <exe> [N] [--seed S] [--so nome]\n", argv[0]);
        return 2;
    }
    long N = 300000;
    u64 seed = 1;
    for (int i = 2; i < argc; i++) {
        if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) seed = std::strtoull(argv[++i], nullptr, 0);
        else if (!std::strcmp(argv[i], "--so") && i + 1 < argc) g_filtro = argv[++i];
        else N = std::atol(argv[i]);
    }
    if (!carrega(argv[1])) {
        std::fprintf(stderr, "falha ao mapear %s\n", argv[1]);
        return 2;
    }
    std::printf("seed=%llu N=%ld\n", (unsigned long long)seed, N);
    run(N, seed);
    std::printf("TOTAL casos=%ld DIFERENCAS=%ld\n", g_total, g_difs);
    return g_difs ? 1 : 0;
}

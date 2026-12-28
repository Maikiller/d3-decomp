// Phase 3 TXT-4: differential of view/names/ca6xxx/comparators (include/d3priv/txt_d.hpp) against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: txtd_runner <exe> [N] [--seed S] [--so nome]
// Method of txtc_runner: each side runs over its own copy of an identical arena; compares
// return (pointer = offset in the arena) and the whole arena.
#include "d3priv/txt_d.hpp"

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
// like the original's CRT: -1/0/1
int MS memcmp_stub(const void* a, const void* b, std::size_t n) {
    const int r = std::memcmp(a, b, n);
    return r < 0 ? -1 : r > 0 ? 1 : 0;
}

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
    // thunks "jmp [rip+x]" -> fills the IAT entry of each one
    const std::pair<u64, void*> iat[] = {
        {0x140c7438cull, reinterpret_cast<void*>(&memcmp_stub)},
    };
    for (const auto& [thunk, fn] : iat) {
        const char* t = g_exe + (thunk - kBase);
        if (static_cast<u8>(t[0]) != 0xff || static_cast<u8>(t[1]) != 0x25) return false;
        i32 disp;
        std::memcpy(&disp, t + 2, 4);
        std::memcpy(g_exe + (thunk + 6 + disp - kBase), &fn, 8);
    }
    return mprotect(g_exe, r(op + 56), PROT_READ | PROT_EXEC) == 0;
}

template <class F>
F orig(u64 va) {
    return reinterpret_cast<F>(g_exe + (va - kBase));
}

// Arena: X (input 1) 64.., Y (input 2) 1024.., Z (outputs) 2048.., output
// pointers 3200.., and zeros from 3328 to the end (every unbounded read ends there).
constexpr std::size_t kTam = 4096;
constexpr std::size_t X = 64, Y = 1024, Z = 2048, P = 3200, FIM = 3328;
alignas(16) u8 A[kTam], B[kTam], M[kTam];  // original, ours, template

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

// caso(g, original_side, base) builds the arguments from a copy of the Rng,
// so that both sides receive exactly the same ones.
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

// ---- generators ----

template <class T>
T* em(u8* a, std::size_t off) {
    return off ? reinterpret_cast<T*>(a + off) : nullptr;
}

void poe64(std::size_t off, u64 v) { std::memcpy(M + off, &v, 8); }
void poe32(std::size_t off, u32 v) { std::memcpy(M + off, &v, 4); }
void grava64(u8* a, std::size_t off, const void* p) { std::memcpy(a + off, &p, 8); }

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

i32 n32(Rng& g, std::size_t len) {
    switch (g.r(8)) {
        case 0: return static_cast<i32>(g.r(3));
        case 1: return -static_cast<i32>(g.r(5));
        case 2: return static_cast<i32>(len);
        case 3: return static_cast<i32>(len) + 1;
        case 4: return static_cast<i32>(len) - 1;
        case 5: return g.p(50) ? INT32_MAX : INT32_MIN;
        default: return static_cast<i32>(g.r(len + 8));
    }
}

// pair of strings: equal, one a prefix of the other, one mutation, swapped case or independent
void par(Rng& g, std::size_t& la, std::size_t& lb) {
    la = cstr(g, M + X, g.p(85) ? g.r(20) : g.len());
    if (g.p(20)) {
        lb = cstr(g, M + Y, g.len());
        return;
    }
    lb = la;
    std::memcpy(M + Y, M + X, la + 1);
    for (std::size_t i = 0; i < lb; i++)
        if (g.p(15) && ((M[Y + i] | 0x20) >= 'a' && (M[Y + i] | 0x20) <= 'z')) M[Y + i] ^= 0x20;
    if (lb && g.p(40)) M[Y + g.r(lb)] = static_cast<u8>(g.p(50) ? 1 + g.r(255) : "@AZ[`az{\x80\xc1"[g.r(10)]);
    if (g.p(20)) {
        lb = g.r(lb + 1);
        M[Y + lb] = 0;
    } else if (g.p(15)) {
        M[Y + lb++] = static_cast<u8>(1 + g.r(255));
        M[Y + lb] = 0;
    }
    if (g.p(50)) {
        std::swap_ranges(M + X, M + X + 400, M + Y);
        std::swap(la, lb);
    }
}

// needle taken from the haystack (sometimes mutated), empty, longer or random
std::size_t agulha(Rng& g, std::size_t n) {
    std::size_t m;
    if (g.p(75) && n) {
        const std::size_t i = g.r(n);
        m = g.p(20) ? n - i : g.r(std::min<std::size_t>(n - i, 8) + 1);
        const std::size_t ini = g.p(25) ? n - m : g.p(25) ? 0 : i;
        std::memcpy(M + Y, M + X + ini, m);
        M[Y + m] = 0;
        if (m && g.p(15)) M[Y + g.r(m)] = static_cast<u8>(1 + g.r(255));
    } else {
        m = cstr(g, M + Y, g.p(20) ? 0 : g.p(20) ? n + g.r(3) : g.r(6));
    }
    return m;
}

const char* cc(const u8* a, std::size_t off) { return reinterpret_cast<const char*>(a + off); }

// pointer written in the arena becomes an offset (A and B have different addresses)
void normaliza_ptr(u8* a, std::size_t off) {
    u64 v;
    std::memcpy(&v, a + off, 8);
    const u64 base = reinterpret_cast<u64>(a);
    if (v >= base && v < base + kTam) {
        v -= base;
        std::memcpy(a + off, &v, 8);
    }
}

std::size_t pedacos(Rng& g, u8* d, const char* const* p, std::size_t np, std::size_t maxp) {
    std::string s;
    for (u64 i = g.r(maxp + 1); i; i--) {
        if (g.p(6)) s += static_cast<char>(1 + g.r(255));
        else s += p[g.r(np)];
    }
    std::memcpy(d, s.c_str(), s.size() + 1);
    return s.size();
}

void run_views(long N, u64 seed) {
    namespace d = d3priv;
    {
        struct C { u64 na, de, n, nb; };
        O(i32(MS*)(const char*, u64, u64, u64, const char*, u64), 0x140175c80);
        roda("view_compara", N, seed, [](Rng& g) {
            std::size_t la, lb;
            par(g, la, lb);
            const u64 na = g.p(80) ? la : g.r(la + 1);
            const u64 nb = g.p(80) ? lb : g.r(lb + 1);
            // de > na is not validated by the original; here it stays just beyond, inside the arena
            const u64 de = g.p(55) ? 0 : g.p(90) ? g.r(na + 1) : na + g.r(4);
            return C{na, de, limite_n(g, na), nb};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            return orig_ ? o(cc(a, X), c.na, c.de, c.n, cc(a, Y), c.nb)
                         : d::view_compara(cc(a, X), c.na, c.de, c.n, cc(a, Y), c.nb);
        });
    }
    {
        struct C { int x; };
        O(bool(MS*)(const d::View*, const d::View*), 0x140175c50);
        roda("view_menor", N, seed, [](Rng& g) {
            std::size_t la, lb;
            par(g, la, lb);
            poe64(P + 8, g.p(80) ? la : g.r(la + 1));
            poe64(P + 24, g.p(80) ? lb : g.r(lb + 1));
            return C{0};
        }, [&](C, u8* a, bool orig_) -> i64 {
            grava64(a, P, a + X);
            grava64(a, P + 16, a + Y);
            const auto* x = reinterpret_cast<d::View*>(a + P);
            const auto* y = reinterpret_cast<d::View*>(a + P + 16);
            const bool r = orig_ ? o(x, y) : d::view_menor(x, y);
            normaliza_ptr(a, P);
            normaliza_ptr(a, P + 16);
            return r;
        });
    }
    {
        struct C { u64 n, de, m; };
        O(u64(MS*)(const char*, u64, const char*, u64, u64), 0x140175cd0);
        roda("view_acha", N, seed, [](Rng& g) {
            const std::size_t l = cstr(g, M + X, g.len());
            const std::size_t lm = agulha(g, l);
            const u64 n = g.p(80) ? l : g.r(l + 1);
            u64 de = g.p(50) ? 0 : g.p(80) ? g.r(n + 2) : limite_n(g, n);
            // huge m only with de=0: otherwise de+m wraps around and the original reads without limit
            u64 m = g.p(85) ? lm : g.r(lm + 1);
            if (g.p(3)) de = 0, m = ~0ull - g.r(3);
            return C{n, de, m};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            return static_cast<i64>(orig_ ? o(cc(a, X), c.n, cc(a, Y), c.de, c.m)
                                          : d::view_acha(cc(a, X), c.n, cc(a, Y), c.de, c.m));
        });
    }
}

void run_tabelas(long N, u64 seed) {
    namespace d = d3priv;
    {
        struct C { std::size_t mn, mx, it; };
        using I = d::ItemValor;
        O(bool(MS*)(i32*, i32*, const I*), 0x140189990);
        roda("array_min_max", N, seed, [](Rng& g) {
            const std::size_t n = g.p(15) ? 0 : g.r(30);
            const int modo = static_cast<int>(g.r(4));
            for (std::size_t i = 0; i <= n; i++) {
                poe32(X + 16 * i, static_cast<u32>(modo == 0 ? g.r(5) : modo == 1 ? INT32_MIN + g.r(3)
                                                                    : modo == 2 ? INT32_MAX - g.r(3) : g.u()));
                poe64(X + 16 * i + 8, i < n ? (g.p(50) ? 1 : g.u() | 1) : 0);
            }
            C c{Z, Z + 4, X};
            if (g.p(5)) c.mx = c.mn;  // aliasing
            if (g.p(5)) c.it = 0;
            if (g.p(3) && n) c.mn = X + 16 * g.r(n);  // output over an item
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            i32* mn = em<i32>(a, c.mn);
            i32* mx = em<i32>(a, c.mx);
            const I* it = em<I>(a, c.it);
            return orig_ ? o(mn, mx, it) : d::array_min_max(mn, mx, it);
        });
    }
    {
        struct C { u64 addr; };
        O(const void*(MS*)(const void*, u64), 0x140177b90);
        roda("faixa_busca", N, seed, [](Rng& g) {
            // table at the start of the arena: 7 items of 0x230 fit in 4096
            const u32 n = static_cast<u32>(g.r(8));
            poe32(0, n);
            const u64 centro = g.p(20) ? ~0ull - g.r(64) : g.r(1000) + (g.p(30) ? 1ull << 32 : 0);
            for (u32 i = 0; i < 7; i++) {
                poe64(i * 0x230 + 8, centro + g.r(64) - 32);
                poe32(i * 0x230 + 16, g.p(10) ? 0 : g.p(10) ? ~0u - static_cast<u32>(g.r(3)) : static_cast<u32>(g.r(48)));
            }
            u64 addr = centro + g.r(96) - 48;
            if (g.p(20) && n) {
                const std::size_t i = g.r(n) * 0x230;
                u64 base;
                u32 tam;
                std::memcpy(&base, M + i + 8, 8);
                std::memcpy(&tam, M + i + 16, 4);
                addr = base + (g.p(50) ? tam : 0) - g.r(2);
            }
            return C{addr};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            return rel(orig_ ? o(a, c.addr) : d::faixa_busca(a, c.addr), a);
        });
    }
}

void nome(Rng& g, std::size_t nhex, const char* const* sufixos, std::size_t ns) {
    static const char hx[] = "0123456789abcdefABCDEF";
    static const char ruim[] = "gG/:@`.x_ \x80";
    std::string s;
    const std::size_t n = g.p(80) ? nhex : nhex + g.r(7) - 3;
    for (std::size_t i = 0; i < n; i++) s += g.p(1) ? ruim[g.r(sizeof ruim - 1)] : hx[g.r(22)];
    std::string f = sufixos[g.r(ns)];
    for (char& c : f)
        if (g.p(20) && c >= 'a' && c <= 'z') c = static_cast<char>(c - 32);
    if (!f.empty() && g.p(8)) f[g.r(f.size())] = static_cast<char>(1 + g.r(255));
    s += f;
    if (g.p(8)) s += static_cast<char>(1 + g.r(255));
    if (g.p(8)) s.resize(g.r(s.size() + 1));
    std::memset(M + X, 0, 64);
    std::memcpy(M + X, s.c_str(), s.size());
}

void run_nomes(long N, u64 seed) {
    namespace d = d3priv;
    {
        O(bool(MS*)(const char*), 0x140bfd650);
        roda("nome_lru_hex16", N, seed, [](Rng& g) {
            static const char* const f[] = {".lru", ".lru", ".lru", ".idx", "lru", ".lr", ".lrux", ""};
            nome(g, 16, f, std::size(f));
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            return orig_ ? o(cc(a, s)) : d::nome_e_lru_hex16(cc(a, s));
        });
    }
    {
        O(bool(MS*)(const char*, bool*), 0x140c01ff0);
        roda("nome_idx_hex10", N, seed, [](Rng& g) {
            static const char* const f[] = {".idx", ".idx", "._idx", "._idx", ".tempfile", "idx", ".id", ".idxx", "._", ""};
            nome(g, 10, f, std::size(f));
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            bool* t = reinterpret_cast<bool*>(a + Z);
            return orig_ ? o(cc(a, s), t) : d::nome_e_idx_hex10(cc(a, s), t);
        });
    }
}

void run_strings(long N, u64 seed) {
    namespace d = d3priv;
    {
        O(const char*(MS*)(const char*), 0x140ca6b80);
        roda("str_pula_espaco", N, seed, [](Rng& g) {
            static const char* const p[] = {" ", " ", "\t", "\n", "\r", "\v", "\b", "a", "\xa0"};
            pedacos(g, M + X, p, std::size(p), 14);
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            return rel(orig_ ? o(cc(a, s)) : d::str_pula_espaco(cc(a, s)), a);
        });
    }
    {
        O(i32(MS*)(const char*), 0x140ca6e70);
        roda("str_len_b", N, seed, [](Rng& g) {
            cstr(g, M + X, g.len());
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 { return orig_ ? o(cc(a, s)) : d::str_len_b(cc(a, s)); });
    }
    auto gera_par = [](Rng& g) {
        std::size_t la, lb;
        par(g, la, lb);
        return n32(g, std::min(la, lb));
    };
    using F2 = i32(MS*)(const char*, const char*);
    using F3 = i32(MS*)(const char*, const char*, i32);
    auto chama2 = [](auto o, auto n) {
        return [o, n](i32, u8* a, bool orig_) -> i64 {
            return orig_ ? o(cc(a, X), cc(a, Y)) : n(cc(a, X), cc(a, Y));
        };
    };
    auto chama3 = [](auto o, auto n) {
        return [o, n](i32 k, u8* a, bool orig_) -> i64 {
            return orig_ ? o(cc(a, X), cc(a, Y), k) : n(cc(a, X), cc(a, Y), k);
        };
    };
    roda("str_cmp_b", N, seed, gera_par, chama2(orig<F2>(0x140ca6c00), &d::str_cmp_b));
    roda("str_cmp_n_b", N, seed, gera_par, chama3(orig<F3>(0x140ca6e90), &d::str_cmp_n_b));
    roda("str_icmp_ascii", N, seed, gera_par, chama2(orig<F2>(0x140ca6e10), &d::str_icmp_ascii));
    roda("str_nicmp_ascii", N, seed, gera_par, chama3(orig<F3>(0x140ca6ed0), &d::str_nicmp_ascii));
    {
        O(const char*(MS*)(const char*, i32), 0x140ca6f50);
        roda("str_rchr_b", N, seed, [](Rng& g) {
            const std::size_t n = cstr(g, M + X, g.len());
            if (g.p(70) && n) return static_cast<i32>(static_cast<signed char>(M[X + g.r(n)]));
            // includes 0 and unsigned values (0x80..0xff never match)
            return g.p(20) ? 0 : g.p(70) ? static_cast<i32>(g.r(512)) - 256 : static_cast<i32>(g.u());
        }, [&](i32 c, u8* a, bool orig_) -> i64 {
            return rel(orig_ ? o(cc(a, X), c) : d::str_rchr_b(cc(a, X), c), a);
        });
    }
    {
        O(const char*(MS*)(const char*, const char*), 0x140ca6fa0);
        roda("str_str_b", N, seed, [](Rng& g) {
            agulha(g, cstr(g, M + X, g.len()));
            return 0;
        }, [&](int, u8* a, bool orig_) -> i64 {
            return rel(orig_ ? o(cc(a, X), cc(a, Y)) : d::str_str_b(cc(a, X), cc(a, Y)), a);
        });
    }
    {
        O(i32(MS*)(const void*, const void*), 0x1403e0300);
        roda("obj_str_compara", N, seed, [](Rng& g) {
            std::size_t la, lb;
            par(g, la, lb);
            return 0;
        }, [&](int, u8* a, bool orig_) -> i64 {
            grava64(a, P + 16, a + X);
            grava64(a, P + 48, a + Y);
            const i32 r = orig_ ? o(a + P, a + P + 32) : d::obj_str_compara(a + P, a + P + 32);
            normaliza_ptr(a, P + 16);
            normaliza_ptr(a, P + 48);
            return r;
        });
    }
}

u32 chave(Rng& g) {
    static const u32 v[] = {0, 1, 2, 0xffff, 0x10000, 0x7ffffffe, 0x7fffffff, 0x80000000u, 0x80000001u,
                            0xffffffffu, /* floats: */ 0x3f800000u, 0xbf800000u, 0x7f800000u, 0xff800000u,
                            0x7fc00000u, 0xffc00001u};
    return g.p(70) ? v[g.r(std::size(v))] : static_cast<u32>(g.u());
}

// two 0x40-byte structs at X and Y, fields almost always tied
void run_cmp(long N, u64 seed) {
    namespace d = d3priv;
    using F = i32(MS*)(const void*, const void*);
    auto gera = [](Rng& g) {
        for (std::size_t i = 0; i < 0x40; i += 4) {
            const u32 k = chave(g);
            poe32(X + i, k);
            poe32(Y + i, g.p(65) ? k : g.p(30) ? k ^ 0x80000000u : g.p(30) ? k + 1 : chave(g));
        }
        const bool mesmo = g.p(5);
        return mesmo ? X : Y;
    };
    auto direto = [](auto o, auto n) {
        return [o, n](std::size_t y, u8* a, bool orig_) -> i64 {
            return orig_ ? o(a + X, a + y) : n(a + X, a + y);
        };
    };
    auto por_ptr = [](auto o, auto n) {
        return [o, n](std::size_t y, u8* a, bool orig_) -> i64 {
            grava64(a, P, a + X);
            grava64(a, P + 8, a + y);
            const i32 r = orig_ ? o(a + P, a + P + 8) : n(a + P, a + P + 8);
            normaliza_ptr(a, P);
            normaliza_ptr(a, P + 8);
            return r;
        };
    };
    roda("cmp_i32_off4", N, seed, gera, direto(orig<F>(0x14041d970), &d::cmp_i32_off4));
    roda("cmp_i32_off20", N, seed, gera, direto(orig<F>(0x140830fa0), &d::cmp_i32_off20));
    roda("cmp_ptr_i32", N, seed, gera, por_ptr(orig<F>(0x1401d8340), &d::cmp_ptr_i32));
    roda("cmp_ptr_u32", N, seed, gera, por_ptr(orig<F>(0x140d5e3e0), &d::cmp_ptr_u32));
    roda("cmp_ptr_f32", N, seed, gera, por_ptr(orig<F>(0x140dcdc70), &d::cmp_ptr_f32));
    roda("cmp_f32", N, seed, gera, direto(orig<F>(0x140de05f0), &d::cmp_f32));
    roda("cmp_i32_off8", N, seed, gera, direto(orig<F>(0x140db5d20), &d::cmp_i32_off8));
    roda("cmp_chave_dupla", N, seed, gera, direto(orig<F>(0x140d88920), &d::cmp_chave_dupla));
    roda("cmp_u31_bit", N, seed, gera, direto(orig<F>(0x140da2990), &d::cmp_u31_bit));
    roda("cmp_multichave", N, seed, gera, direto(orig<F>(0x140191b40), &d::cmp_multichave));
}

void run(long N, u64 seed) {
    run_views(N, seed);
    run_tabelas(N, seed);
    run_nomes(N, seed);
    run_strings(N, seed);
    run_cmp(N, seed);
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

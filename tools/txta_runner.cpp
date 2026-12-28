// Phase 3 TXT-1: differential of the pure text functions (include/d3priv/txt_a.hpp) against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: txta_runner <exe> [N] [--seed S] [--so nome]
// Method: each side runs over its own copy of an identical arena; compares the return
// (pointer = offset in the arena) and the whole arena (catches extra writes and aliasing).
#include "d3priv/txt_a.hpp"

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

u32 codepoint(Rng& g) {
    static const u32 esp[] = {0,       1,        0x7f,      0x80,       0x7ff,      0x800,      0xd7ff,
                              0xd800,  0xdbff,   0xdc00,    0xdfff,     0xe000,     0xfffd,     0xffff,
                              0x10000, 0x10ffff, 0x110000,  0x1fffff,   0x200000,   0x3ffffff,  0x4000000,
                              0x7fffffff, 0x80000000u, 0xffffffffu};
    if (g.p(50)) return esp[g.r(std::size(esp))];
    return static_cast<u32>(g.u()) >> g.r(32);
}

// old UTF-8, valid and invalid; returns the length before the final NUL
std::size_t utf8(Rng& g, u8* d, std::size_t alvo) {
    std::size_t n = 0;
    const bool limpo = g.p(30);
    while (n < alvo) {
        const u64 k = limpo ? g.r(5) : g.r(16);
        u8 t[8];
        std::size_t m = 0;
        if (k < 3) {
            t[m++] = static_cast<u8>(1 + g.r(127));
        } else if (k < 8) {
            u32 cp = codepoint(g);
            if (limpo) cp %= 0x110000;
            if (!cp) cp = 'z';
            if (cp > 0x7fffffff) cp &= 0x7fffffff;
            d3priv::utf8_codifica(reinterpret_cast<char*>(t), cp);  // only generates input
            while (t[m]) m++;
            if (!limpo && g.p(20) && m > 1) m = 1 + g.r(m - 1);  // truncated
            if (!limpo && g.p(8) && m > 1) t[1 + g.r(m - 1)] = static_cast<u8>(1 + g.r(255));
        } else if (k == 8) {
            t[m++] = static_cast<u8>(0x80 + g.r(64));  // lone continuation
        } else if (k == 9) {
            static const u8 ov[][4] = {{2, 0xc0, 0x80}, {2, 0xc1, 0xbf}, {3, 0xe0, 0x80, 0x80}, {3, 0xed, 0xa0, 0x80}};
            const u8* o = ov[g.r(4)];
            for (int i = 1; i <= o[0]; i++) t[m++] = o[i];
        } else if (k == 10) {
            t[m++] = static_cast<u8>(0xf8 + g.r(8));
            for (u64 i = g.r(6); i; i--) t[m++] = static_cast<u8>(0x80 + g.r(64));
        } else if (k == 11) {
            t[m++] = static_cast<u8>(0xc0 + g.r(64));
        } else if (k == 12) {
            t[m++] = static_cast<u8>(g.r(256));  // may be a NUL in the middle
        } else {
            t[m++] = static_cast<u8>(0xc2 + g.r(50));
            for (u64 i = g.r(5); i; i--) t[m++] = static_cast<u8>(0x80 + g.r(64));
        }
        std::memcpy(d + n, t, m);
        n += m;
    }
    d[n] = 0;
    return n;
}

std::size_t utf16(Rng& g, u8* d, std::size_t alvo) {
    std::vector<u16> v;
    while (v.size() < alvo) {
        switch (g.r(9)) {
            case 0:
            case 1: v.push_back(static_cast<u16>(1 + g.r(127))); break;
            case 2: v.push_back(static_cast<u16>(g.p(50) ? 0x7f + g.r(3) : 0x7fe + g.r(4))); break;
            case 3: v.push_back(static_cast<u16>(g.u() | 1)); break;
            case 4:
            case 5:
                v.push_back(static_cast<u16>(0xd800 + g.r(0x400)));
                v.push_back(static_cast<u16>(0xdc00 + g.r(0x400)));
                break;
            case 6: v.push_back(static_cast<u16>(0xd800 + g.r(0x400))); break;  // orphan high
            case 7: v.push_back(static_cast<u16>(0xdc00 + g.r(0x400))); break;  // orphan low
            default: v.push_back(g.p(30) ? 0 : static_cast<u16>(g.p(50) ? 0xe000 : 0xffff)); break;
        }
    }
    v.push_back(0);
    std::memcpy(d, v.data(), v.size() * 2);
    return v.size() - 1;
}

u64 inteiro(Rng& g) {
    switch (g.r(5)) {
        case 0: {
            static const u64 esp[] = {0, 1, 9, 10, 11, 0x7fffffffull, 0x80000000ull, 0xffffffffull,
                                      0x100000000ull, 0x7fffffffffffffffull, 0x8000000000000000ull, ~0ull};
            const u64 v = esp[g.r(std::size(esp))];
            return g.p(30) ? 0 - v : v;
        }
        case 1: {
            u64 v = 1;
            for (u64 i = g.r(20); i; i--) v *= 10;
            v += g.r(3) - 1;
            return g.p(40) ? 0 - v : v;
        }
        case 2: {
            const u64 v = (1ull << g.r(64)) + g.r(3) - 1;
            return g.p(30) ? 0 - v : v;
        }
        default: {
            const u64 v = g.u() >> g.r(64);
            return g.p(30) ? 0 - v : v;
        }
    }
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

void run(long N, u64 seed) {
    namespace d = d3priv;

    {
        struct C { bool nulo; };
        O(u64(MS*)(const char*), 0x140110500);
        roda("str_len", N, seed, [](Rng& g) {
            cstr(g, M + X, g.len());
            return C{g.p(3)};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* s = c.nulo ? nullptr : reinterpret_cast<char*>(a + X);
            return static_cast<i64>(orig_ ? o(s) : d::str_len(s));
        });
    }
    {
        struct C { int a, b; };
        O(i32(MS*)(const char*, const char*), 0x14010f460);
        roda("str_cmp", N, seed, [](Rng& g) {
            const std::size_t n = cstr(g, M + X, g.len());
            std::memcpy(M + Y, M + X, n + 1);
            switch (g.r(4)) {
                case 0: break;
                case 1: if (n) M[Y + g.r(n)] = static_cast<u8>(g.r(256)); break;
                case 2: M[Y + g.r(n + 1)] = 0; break;
                default: cstr(g, M + Y, g.len());
            }
            C c{X, Y};
            if (g.p(10)) c.b = X;
            if (g.p(5)) c.a = 0;
            if (g.p(5)) c.b = 0;
            if (g.p(50)) std::swap(c.a, c.b);
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* x = c.a ? reinterpret_cast<char*>(a + c.a) : nullptr;
            const char* y = c.b ? reinterpret_cast<char*>(a + c.b) : nullptr;
            return orig_ ? o(x, y) : d::str_cmp(x, y);
        });
    }
    // copy_n / cat_n
    {
        struct C { std::size_t dst, src; u64 cap; };
        auto gera = [](bool cat) {
            return [cat](Rng& g) {
                const std::size_t ls = cstr(g, M + X, g.len());
                C c{Z + g.r(32), X, 0};
                std::size_t ld = 0;
                if (cat && !g.p(10)) ld = cstr(g, M + c.dst, g.p(5) ? 0 : g.r(200));
                const bool alias = g.p(12);
                if (alias) {  // src inside the dst region, small cap
                    if (!cat) ld = cstr(g, M + c.dst, g.len() % 200);
                    c.src = c.dst + g.r(ld + 8) - (g.p(25) ? g.r(16) : 0);
                }
                const std::size_t base = cat ? ld + (g.p(50) ? ls : 0) : ls;
                switch (g.r(8)) {
                    case 0: c.cap = g.r(2); break;
                    case 1: c.cap = base ? base - 1 : 0; break;
                    case 2: c.cap = base; break;
                    case 3: c.cap = base + 1; break;
                    case 4: c.cap = base + 2; break;
                    case 5: c.cap = alias ? g.r(16) : (g.p(50) ? ~0ull - g.r(3) : 1ull << 62); break;
                    default: c.cap = g.r(600);
                }
                if (alias) c.cap = std::min<u64>(c.cap, 600);
                if (g.p(3)) c.dst = 0;
                if (g.p(3)) c.src = 0;
                return c;
            };
        };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                char* dst = c.dst ? reinterpret_cast<char*>(a + c.dst) : nullptr;
                const char* src = c.src ? reinterpret_cast<char*>(a + c.src) : nullptr;
                return static_cast<i64>(orig_ ? o(dst, src, c.cap) : n(dst, src, c.cap));
            };
        };
        using F = u64(MS*)(char*, const char*, u64);
        roda("str_copy_n", N, seed, gera(false), chama(orig<F>(0x14010fb00), &d::str_copy_n));
        roda("str_cat_n", N, seed, gera(true), chama(orig<F>(0x14010f400), &d::str_cat_n));
    }
    // searches
    {
        struct C { std::size_t h, a; u64 n; };
        auto gera = [](int tipo) {
            return [tipo](Rng& g) {
                const std::size_t lh = cstr(g, M + X, g.len());
                std::size_t la = 0;
                switch (g.r(6)) {
                    case 0: la = cstr(g, M + Y, 0); break;
                    case 1: la = cstr(g, M + Y, g.r(6)); break;
                    case 2: la = cstr(g, M + Y, lh + g.r(4)); std::memcpy(M + Y, M + X, lh); break;
                    default: {  // haystack slice: start, middle or end
                        const std::size_t i = g.p(25) ? 0 : g.r(lh + 1);
                        la = std::min<std::size_t>(lh - i, 1 + g.r(8));
                        if (g.p(20)) la = lh - i;
                        std::memcpy(M + Y, M + X + i, la);
                        M[Y + la] = 0;
                        if (g.p(10) && la) M[Y + g.r(la)] = static_cast<u8>(1 + g.r(255));
                    }
                }
                C c{X, Y, 0};
                switch (g.r(9)) {
                    case 0: c.n = 0; break;
                    case 1: c.n = lh; break;
                    case 2: c.n = lh ? lh - 1 : 0; break;
                    case 3: c.n = lh + g.r(3); break;
                    case 4: c.n = la + g.r(3) - 1; break;
                    case 5: c.n = static_cast<u64>(-static_cast<i64>(g.r(400))); break;
                    case 6: c.n = g.p(50) ? 0x8000000000000000ull + g.r(3) : ~0ull >> g.r(2); break;
                    default: c.n = g.r(lh + 8);
                }
                if (tipo == 2) {  // pbrk: short set, 32-bit n
                    if (g.p(60)) la = cstr(g, M + Y, g.r(5));
                    if (g.p(5)) c.n = g.p(50) ? 0x7fffffffu : 0x80000000u;
                    if (g.p(4)) c.h = 0;
                    if (g.p(4)) c.a = 0;
                } else if (tipo == 1) {  // rstr accepts NULL
                    if (g.p(4)) c.h = 0;
                    if (g.p(4)) c.a = 0;
                } else if (!la && g.p(20)) {
                    c.h = 0;  // str_str: NULL haystack only with an empty needle
                }
                return c;
            };
        };
        auto chama = [](auto o, auto n, auto conv) {
            return [o, n, conv](C c, u8* a, bool orig_) -> i64 {
                const char* h = c.h ? reinterpret_cast<char*>(a + c.h) : nullptr;
                const char* ag = c.a ? reinterpret_cast<char*>(a + c.a) : nullptr;
                const auto k = static_cast<decltype(conv)>(c.n);
                return rel(orig_ ? o(h, ag, k) : n(h, ag, k), a);
            };
        };
        roda("str_str_n", N, seed, gera(0),
             chama(orig<const char*(MS*)(const char*, const char*, i64)>(0x14010ef30), &d::str_str_n, i64{}));
        roda("str_rstr_n", N, seed, gera(1),
             chama(orig<const char*(MS*)(const char*, const char*, u64)>(0x14010f070), &d::str_rstr_n, u64{}));
        roda("str_pbrk_n", N, seed, gera(2),
             chama(orig<const char*(MS*)(const char*, const char*, i32)>(0x14010fe80), &d::str_pbrk_n, i32{}));
    }
    // UTF
    {
        struct C { u32 cp; std::size_t out; };
        O(char*(MS*)(char*, u32), 0x14010f100);
        roda("utf8_codifica", N, seed, [](Rng& g) { return C{codepoint(g), Z + g.r(32)}; },
             [&](C c, u8* a, bool orig_) -> i64 {
                 char* out = reinterpret_cast<char*>(a + c.out);
                 return rel(orig_ ? o(out, c.cp) : d::utf8_codifica(out, c.cp), a);
             });
    }
    auto gera_u8 = [](Rng& g) {
        utf8(g, M + X, g.len());
        return X + (g.p(20) ? g.r(8) : 0);
    };
    {
        O(u32(MS*)(const u8**), 0x1401102e0);
        roda("utf8_decodifica", N, seed, gera_u8, [&](std::size_t off, u8* a, bool orig_) -> i64 {
            const u8* p = a + off;
            const u32 r = orig_ ? o(&p) : d::utf8_decodifica(&p);
            return static_cast<i64>((static_cast<u64>(p - a) << 32) | r);
        });
    }
    {
        O(u64(MS*)(const u8*), 0x140110400);
        roda("utf8_tam_char", N, seed, gera_u8, [&](std::size_t off, u8* a, bool orig_) -> i64 {
            return static_cast<i64>(orig_ ? o(a + off) : d::utf8_tam_char(a + off));
        });
    }
    {
        struct C { std::size_t s; u64 max; };
        O(u8(MS*)(const u8*, u64, u64*), 0x14010fb50);
        roda("utf8_valida_conta", N, seed, [](Rng& g) {
            const std::size_t n = utf8(g, M + X, g.len());
            C c{X, 0};
            switch (g.r(6)) {
                case 0: c.max = g.r(2); break;
                case 1: c.max = n; break;
                case 2: c.max = n ? n - 1 - g.r(std::min<std::size_t>(n, 4)) : 0; break;
                case 3: c.max = n + g.r(8); break;
                case 4: c.max = ~0ull; break;
                default: c.max = g.r(n + 1);
            }
            if (g.p(3)) c.s = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const u8* s = c.s ? a + c.s : nullptr;
            u64* n = reinterpret_cast<u64*>(a + P);
            return orig_ ? o(s, c.max, n) : static_cast<u8>(d::utf8_valida_conta(s, c.max, n));
        });
    }
    auto n_unid = [](Rng& g, std::size_t len) -> i32 {
        switch (g.r(8)) {
            case 0: return 0;
            case 1: return -1;
            case 2: return g.p(50) ? -static_cast<i32>(g.r(1000)) - 1 : INT32_MIN;
            case 3: return static_cast<i32>(len);
            case 4: return static_cast<i32>(len + 1);
            case 5: return static_cast<i32>(len + g.r(8));
            default: return static_cast<i32>(g.r(len + 1));
        }
    };
    {
        struct C { std::size_t s; i32 n; bool cons; };
        O(i32(MS*)(const u16*, i32, u32*), 0x14010f800);
        roda("utf16_tam_em_utf8", N, seed, [&](Rng& g) {
            const std::size_t len = utf16(g, M + X, g.len() % 200);
            C c{X, n_unid(g, len), g.p(85)};
            if (g.p(3)) c.s = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const u16* s = c.s ? reinterpret_cast<u16*>(a + c.s) : nullptr;
            u32* cons = c.cons ? reinterpret_cast<u32*>(a + P) : nullptr;
            return orig_ ? o(s, c.n, cons) : d::utf16_tam_em_utf8(s, c.n, cons);
        });
    }
    {
        struct C { std::size_t dst; u32 cap; i32 n; bool ud, us; };
        auto cap_de = [](Rng& g, std::size_t exato) -> u32 {
            switch (g.r(7)) {
                case 0: return static_cast<u32>(g.r(3));
                case 1: return static_cast<u32>(exato);
                case 2: return static_cast<u32>(exato + 1);
                case 3: return static_cast<u32>(exato ? exato - 1 : 0);
                case 4: return static_cast<u32>(g.r(exato + 1));
                default: return 450;
            }
        };
        O(i32(MS*)(char*, u32, const u16*, i32, u32*, u32*), 0x14010f5e0);
        roda("utf16_para_utf8", N, seed, [&](Rng& g) {
            const std::size_t len = utf16(g, M + X, g.len() % 150);
            u32 nec = 0;
            for (std::size_t i = 0; i < len; i++) {
                u16 u;
                std::memcpy(&u, M + X + 2 * i, 2);
                nec += u < 0x80 ? 1 : u < 0x800 ? 2 : (u >= 0xd800 && u < 0xe000) ? 2 : 3;
            }
            C c{Z + g.r(16), 0, 0, g.p(85), g.p(85)};
            c.cap = std::min<u32>(cap_de(g, nec + 1), 900);
            c.n = n_unid(g, len);
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* dst = reinterpret_cast<char*>(a + c.dst);
            const u16* s = reinterpret_cast<u16*>(a + X);
            u32* ud = c.ud ? reinterpret_cast<u32*>(a + P) : nullptr;
            u32* us = c.us ? reinterpret_cast<u32*>(a + P + 8) : nullptr;
            return orig_ ? o(dst, c.cap, s, c.n, ud, us)
                         : d::utf16_para_utf8(dst, c.cap, s, c.n, ud, us);
        });
        const auto o2 = orig<i32(MS*)(u16*, u32, const u8*, i32, u32*, u32*)>(0x14010f910);
        roda("utf8_para_utf16", N, seed, [&](Rng& g) {
            const std::size_t len = utf8(g, M + X, g.len() % 220);
            std::size_t unid = 0;
            for (std::size_t i = 0; i < len; i++) unid += (M[X + i] & 0xc0) != 0x80;
            C c{Z + 2 * g.r(8), 0, 0, g.p(85), g.p(85)};
            c.cap = std::min<u32>(cap_de(g, unid + 1), 450);
            c.n = n_unid(g, len);
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            u16* dst = reinterpret_cast<u16*>(a + c.dst);
            u32* ud = c.ud ? reinterpret_cast<u32*>(a + P) : nullptr;
            u32* us = c.us ? reinterpret_cast<u32*>(a + P + 8) : nullptr;
            return orig_ ? o2(dst, c.cap, a + X, c.n, ud, us)
                         : d::utf8_para_utf16(dst, c.cap, a + X, c.n, ud, us);
        });
    }
    // numbers
    {
        struct C { u64 v; std::size_t buf; };
        auto gera = [](Rng& g) { return C{inteiro(g), Z + g.r(32)}; };
        auto chama = [](auto o, auto n, auto conv) {
            return [o, n, conv](C c, u8* a, bool orig_) -> i64 {
                char* b = reinterpret_cast<char*>(a + c.buf);
                const auto v = static_cast<decltype(conv)>(c.v);
                return rel(orig_ ? o(v, b) : n(v, b), a);
            };
        };
        roda("i32_para_texto", N, seed, gera,
             chama(orig<char*(MS*)(i32, char*)>(0x140b1c5e0), &d::i32_para_texto, i32{}));
        roda("i64_para_texto", N, seed, gera,
             chama(orig<char*(MS*)(i64, char*)>(0x140b1c6c0), &d::i64_para_texto, i64{}));
        roda("u32_para_texto", N, seed, gera,
             chama(orig<char*(MS*)(u32, char*)>(0x140b1c7c0), &d::u32_para_texto, u32{}));
        roda("u64_para_texto", N, seed, gera,
             chama(orig<char*(MS*)(u64, char*)>(0x140b1c970), &d::u64_para_texto, u64{}));
    }
    {
        struct C { std::size_t dst, src; u64 cap, n; i32 min; };
        O(u64(MS*)(char*, u64, const u8*, u64, i32), 0x140c1d8b0);
        roda("hex_codifica", N, seed, [](Rng& g) {
            for (std::size_t i = 0; i < 80; i++) M[X + i] = static_cast<u8>(g.u());
            C c{Z + g.r(32), X, 0, g.r(65), static_cast<i32>(g.r(4)) - 1};
            const u64 t = 2 * c.n;
            const bool enorme_n = g.p(3);
            switch (g.r(8)) {
                case 0: c.cap = g.r(3); break;
                case 1: c.cap = t ? t - 1 : 0; break;
                case 2: c.cap = t; break;
                case 3: c.cap = t + 1; break;
                case 4: c.cap = t + 2; break;
                case 5: c.cap = enorme_n ? g.r(100) : (g.p(50) ? ~0ull : 1ull << 62); break;
                default: c.cap = g.r(140);
            }
            if (enorme_n) {  // huge n only with small cap (otherwise reads outside)
                c.n = (g.p(50) ? 1ull << 63 : ~0ull - g.r(4));
                c.cap = g.r(100);
            }
            if (g.p(8)) c.src = c.dst + g.r(8);  // overlap
            if (enorme_n && c.src != X) c.src = X;
            if (g.p(3)) c.dst = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* dst = c.dst ? reinterpret_cast<char*>(a + c.dst) : nullptr;
            const u8* s = a + c.src;
            return static_cast<i64>(orig_ ? o(dst, c.cap, s, c.n, c.min)
                                          : d::hex_codifica(dst, c.cap, s, c.n, c.min));
        });
    }
    {
        struct C { i32 n; bool out_no_texto; };
        O(u8(MS*)(const char*, i32, u32*), 0x140b1be50);
        roda("hex_parse_u32", N, seed, [](Rng& g) {
            static const char alfa[] = "0123456789abcdefABCDEF";
            static const char lixo[] = "gzGZ@[`{/:-+x .";
            const std::size_t len = g.r(4) ? g.r(12) : g.r(64);
            const int suj = g.p(40) ? 0 : 15;
            for (std::size_t i = 0; i < len; i++) {
                u8 c = alfa[g.r(sizeof alfa - 1)];
                if (g.p(suj)) c = lixo[g.r(sizeof lixo - 1)];
                if (g.p(suj / 3)) c = static_cast<u8>(g.r(256));
                M[X + i] = c;
            }
            M[X + len] = 0;
            C c{0, g.p(5)};
            switch (g.r(6)) {
                case 0: c.n = 0; break;
                case 1: c.n = -static_cast<i32>(g.r(100)); break;
                case 2: c.n = static_cast<i32>(len); break;
                case 3: c.n = static_cast<i32>(len + 1 + g.r(4)); break;
                case 4: c.n = INT32_MAX; break;
                default: c.n = static_cast<i32>(g.r(len + 1));
            }
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* s = reinterpret_cast<char*>(a + X);
            u32* out = reinterpret_cast<u32*>(a + (c.out_no_texto ? X + 4 : P));
            return orig_ ? o(s, c.n, out) : static_cast<u8>(d::hex_parse_u32(s, c.n, out));
        });
    }
    {
        O(i64(MS*)(u64), 0x140180cb0);
        roda("log2_piso_u64", N, seed, [](Rng& g) { return inteiro(g); },
             [&](u64 v, u8*, bool orig_) -> i64 { return orig_ ? o(v) : d::log2_piso_u64(v); });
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

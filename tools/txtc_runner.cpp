// Phase 3 TXT-3: differential of formatter/writer/conversion (include/d3priv/txt_c.hpp) against the
// originals of the exe mapped at 0x140000000 (ms_abi + mmap, Linux x86-64).
// Usage: txtc_runner <exe> [N] [--seed S] [--so nome]
// Method of txtb_runner: each side runs over its own copy of an identical arena; compares
// return (pointer = offset in the arena) and the whole arena.
#include "d3priv/txt_c.hpp"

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
const char* MS strchr_stub(const char* s, int c) { return std::strchr(s, c); }
const char* MS strstr_stub(const char* a, const char* b) { return std::strstr(a, b); }
void* MS memmove_stub(void* d, const void* s, std::size_t n) { return std::memmove(d, s, n); }
void* MS memcpy_stub(void* d, const void* s, std::size_t n) { return std::memcpy(d, s, n); }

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
        {0x140c74380ull, reinterpret_cast<void*>(&strchr_stub)},
        {0x140c74386ull, reinterpret_cast<void*>(&strstr_stub)},
        {0x140c7437aull, reinterpret_cast<void*>(&memmove_stub)},
        {0x140c74374ull, reinterpret_cast<void*>(&memcpy_stub)},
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

// bytes: valid and invalid UTF-8, ASCII, format separators
void texto(Rng& g, u8* d, std::size_t n) {
    const int modo = static_cast<int>(g.r(5));
    std::size_t i = 0;
    static const char* const u[] = {"a", "Z", "{", "`", "\xc3\xa9", "\xe2\x82\xac", "\xf0\x9f\x98\x80", " "};
    while (i < n) {
        if (modo <= 1) {
            const char* t = u[g.r(std::size(u))];
            const std::size_t l = std::strlen(t);
            if (i + l > n) t = "b";
            for (; *t; t++) d[i++] = static_cast<u8>(*t);
            if (modo == 1 && g.p(4)) d[i - 1] = static_cast<u8>(1 + g.r(255));
        } else if (modo == 2) d[i++] = static_cast<u8>("abz%$l"[g.r(6)]);
        else if (modo == 3) d[i++] = static_cast<u8>(1 + g.r(255));
        else d[i++] = static_cast<u8>(g.p(50) ? 0x7e + g.r(0x78) : 1 + g.r(255));
    }
    d[n] = 0;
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

u64 valor64(Rng& g) {
    switch (g.r(6)) {
        case 0: return g.r(12);
        case 1: return 0ull - g.r(12);
        case 2: {
            u64 p = 1;
            for (u64 i = g.r(20); i; i--) p *= g.p(50) ? 10 : 16;
            return p + g.r(3) - 1;
        }
        case 3: return g.p(50) ? 0x8000000000000000ull + g.r(3) - 1 : ~0ull - g.r(2);
        default: return g.u() >> g.r(64);
    }
}

i32 valor32(Rng& g) {
    switch (g.r(8)) {
        case 0: return static_cast<i32>(g.r(12));
        case 1: return -static_cast<i32>(g.r(120));
        case 2: return g.p(50) ? INT32_MAX - static_cast<i32>(g.r(2)) : INT32_MIN + static_cast<i32>(g.r(2));
        case 3: return static_cast<i32>(g.u());
        default: return static_cast<i32>(g.r(10000));
    }
}

void poe64(std::size_t off, u64 v) { std::memcpy(M + off, &v, 8); }
void poe32(std::size_t off, i32 v) { std::memcpy(M + off, &v, 4); }
u64 le64(const u8* a, std::size_t off) {
    u64 v;
    std::memcpy(&v, a + off, 8);
    return v;
}
void grava64(u8* a, std::size_t off, const void* p) { std::memcpy(a + off, &p, 8); }

const char* const kFmtArg[] = {"a", "bc", " ", "%", "%%", "%d", "%x", "%s", "%f", "%5", "-",
                               "%-08", "l", "sdxf", ";", "%q"};

void run_escritor(long N, u64 seed) {
    namespace d = d3priv;
    struct C { u64 v; std::size_t s; u64 n; bool fmt; };
    auto gera = [](Rng& g) {
        cstr(g, M + X, g.p(80) ? g.r(40) : g.len());
        pedacos(g, M + Y, kFmtArg, std::size(kFmtArg), 14);
        const u64 cap = g.p(15) ? g.r(4) : g.r(g.p(80) ? 80 : 700);
        const u64 len = g.p(90) ? g.r(std::min<u64>(cap, 50) + 1) : cap + g.r(4);
        C c{valor64(g), g.p(8) ? 0 : X, limite_n(g, 30), !g.p(8)};
        poe64(P + 24, cap);
        poe64(P + 32, len);
        return c;
    };
    auto monta = [](C c, u8* a) {
        grava64(a, P + 8, c.fmt ? a + Y : nullptr);
        grava64(a, P + 16, a + Z);
        return reinterpret_cast<d::Escritor*>(a + P);
    };
    auto fecha = [](u8* a) -> i64 {
        normaliza_ptr(a, P + 8);
        normaliza_ptr(a, P + 16);
        return 0;
    };
    using E = d::Escritor;
    {
        O(void(MS*)(E*), 0x140b75280);
        roda("fmt_copia_literal", N, seed, gera, [&](C c, u8* a, bool orig_) {
            E* e = monta(c, a);
            orig_ ? o(e) : d::fmt_copia_literal(e);
            return fecha(a);
        });
    }
    {
        O(void(MS*)(E*, const char*, u64), 0x140b75380);
        roda("escritor_anexa", N, seed, gera, [&](C c, u8* a, bool orig_) {
            E* e = monta(c, a);
            const char* s = reinterpret_cast<char*>(a + X);
            orig_ ? o(e, s, c.n) : d::escritor_anexa(e, s, c.n);
            return fecha(a);
        });
    }
    {
        O(void(MS*)(E*, i64, const char*), 0x140b753d0);
        roda("fmt_arg_int", N, seed, gera, [&](C c, u8* a, bool orig_) {
            E* e = monta(c, a);
            const char* s = em<char>(a, c.s);
            const i64 v = static_cast<i64>(c.v);
            orig_ ? o(e, v, s) : d::fmt_arg_int(e, v, s);
            return fecha(a);
        });
    }
    {
        O(void(MS*)(E*, const char*), 0x140b754e0);
        roda("fmt_arg_str", N, seed, gera, [&](C c, u8* a, bool orig_) {
            E* e = monta(c, a);
            const char* s = em<char>(a, c.s);
            orig_ ? o(e, s) : d::fmt_arg_str(e, s);
            return fecha(a);
        });
    }
}

void run_numeros(long N, u64 seed) {
    namespace d = d3priv;
    {
        struct C { std::size_t i, f; };
        O(void(MS*)(char*, char*), 0x140b75f30);
        roda("bytes_inverte", N, seed, [](Rng& g) {
            C c{Z + g.r(40), Z + g.r(40)};
            if (g.p(70) && c.i > c.f) std::swap(c.i, c.f);
            if (g.p(8)) c.f = c.i;
            if (g.p(20)) c.f = c.i + g.r(500);
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* i = reinterpret_cast<char*>(a + c.i);
            char* f = reinterpret_cast<char*>(a + c.f);
            orig_ ? o(i, f) : d::bytes_inverte(i, f);
            return 0;
        });
    }
    {
        auto chama = [](auto o, auto n) {
            return [o, n](u64 v, u8* a, bool orig_) -> i64 {
                char* out = reinterpret_cast<char*>(a + Z);
                return static_cast<i64>(orig_ ? o(v, out) : n(v, out));
            };
        };
        using F = u64(MS*)(u64, char*);
        auto gera = [](Rng& g) { return valor64(g); };
        roda("u64_para_dec", N, seed, gera, chama(orig<F>(0x140b75f60), &d::u64_para_dec));
        roda("u64_para_hex", N, seed, gera, chama(orig<F>(0x140b75ff0), &d::u64_para_hex));
    }
    {
        struct C { i32 v, l; };
        using E = d::EscritorFixo;
        O(void(MS*)(E*, i32, i32), 0x140c1b980);
        roda("escritor_int_zeros", N, seed, [](Rng& g) {
            const u64 cap = g.p(25) ? g.r(5) : g.r(100);
            poe64(P + 8, cap);
            poe64(P + 16, g.p(90) ? g.r(30) : cap + g.r(5));
            return C{valor32(g), g.p(5) ? INT32_MIN : static_cast<i32>(g.r(45)) - 5};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            grava64(a, P, a + Z);
            E* e = reinterpret_cast<E*>(a + P);
            orig_ ? o(e, c.v, c.l) : d::escritor_int_zeros(e, c.v, c.l);
            normaliza_ptr(a, P);
            return static_cast<i64>(le64(a, P + 16));
        });
    }
    {
        struct C { u64 nanos; i32 off; };
        using T = d::TempoCalendario;
        O(T*(MS*)(T*, u64, i32), 0x140c1bfc0);
        roda("tempo_calendario", N, seed, [](Rng& g) {
            u64 n;
            switch (g.r(6)) {
                case 0: n = g.r(200000) * 1000000000ull + g.r(3) - 1; break;
                case 1: n = g.r(214000) * 86400000000000ull + g.r(5) - 2; break;
                case 2: n = g.r(100000000000ull); break;
                case 3: n = ~0ull - g.r(1000); break;
                default: n = g.u() >> g.r(16);
            }
            i32 off = 0;
            switch (g.r(5)) {
                case 0: break;
                case 1: off = static_cast<i32>(g.r(3001)) - 1500; break;
                case 2: off = static_cast<i32>(g.u()); break;
                case 3: off = -static_cast<i32>(g.r(100000000)); break;
                default: off = g.p(50) ? INT32_MIN : INT32_MAX;
            }
            return C{n, off};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            T* t = reinterpret_cast<T*>(a + Z);
            T* r = orig_ ? o(t, c.nanos, c.off) : d::tempo_epoch_para_calendario(t, c.nanos, c.off);
            return rel(r, a);
        });
    }
    {
        struct C { u64 cap; };
        using T = d::TempoCalendario;
        O(u64(MS*)(char*, u64, const char*, const T*), 0x140c1ba60);
        roda("fmt_data_hora", N, seed, [](Rng& g) {
            static const char* const f[] = {"%a", "%A", "%b", "%B", "%c", "%D", "%F", "%T", "%d", "%H",
                                            "%I", "%M", "%S", "%j", "%m", "%p", "%q", "%w", "%y", "%Y",
                                            "%z", "%%", "%",  "%e", "%&", "%\x80", " ", ":", "xy", "-"};
            pedacos(g, M + X, f, std::size(f), 14);
            // wday/month >= 0: negative reads outside the table in the original
            const i32 campos[10] = {
                g.p(80) ? static_cast<i32>(g.r(1000000000)) : valor32(g), valor32(g), valor32(g),
                g.p(70) ? static_cast<i32>(g.r(30)) : valor32(g), valor32(g),
                g.p(85) ? static_cast<i32>(g.r(13)) : static_cast<i32>(g.u() & 0x7fffffff),
                g.p(70) ? static_cast<i32>(g.r(300)) : valor32(g),
                g.p(85) ? static_cast<i32>(g.r(8)) : static_cast<i32>(g.u() & 0x7fffffff),
                valor32(g), g.p(70) ? static_cast<i32>(g.r(2001)) - 1000 : valor32(g)};
            std::memcpy(M + Y, campos, sizeof campos);
            return C{g.p(20) ? g.r(4) : g.p(75) ? g.r(120) : g.r(900)};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* out = reinterpret_cast<char*>(a + Z);
            const char* fm = reinterpret_cast<char*>(a + X);
            const T* t = reinterpret_cast<T*>(a + Y);
            return static_cast<i64>(orig_ ? o(out, c.cap, fm, t) : d::fmt_data_hora(out, c.cap, fm, t));
        });
    }
}

void run_texto(long N, u64 seed) {
    namespace d = d3priv;
    {
        struct C { std::size_t s, d; u64 cap, max; };
        O(char*(MS*)(const char*, char*, u64, u64), 0x140110720);
        roda("utf8_abrevia_meio", N, seed, [](Rng& g) {
            const std::size_t n = g.p(70) ? g.r(48) : g.len();
            texto(g, M + X, n);
            C c{X, Z, 0, 0};
            c.max = g.p(10) ? g.r(4) : g.r(g.p(75) ? 30 : n + 6);
            c.cap = g.p(15) ? g.r(6) : g.p(50) ? c.max + g.r(4) : 500 + g.r(100);
            if (g.p(5)) c.d = X;  // aliasing
            if (g.p(3)) c.s = 0;
            if (g.p(3)) c.d = 0;
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            const char* s = em<char>(a, c.s);
            char* dst = em<char>(a, c.d);
            return rel(orig_ ? o(s, dst, c.cap, c.max) : d::utf8_abrevia_meio(s, dst, c.cap, c.max), a);
        });
    }
    auto gera_s = [](Rng& g) {
        static const char* const p[] = {"a", "$", "%", "l", "ll", "d", "%ll", "$d", " ", "I64", "x"};
        if (g.p(70)) pedacos(g, M + X, p, std::size(p), 20);
        else texto(g, M + X, g.len());
        return X;
    };
    {
        O(char*(MS*)(char*), 0x140110b10);
        roda("fmt_troca_cifrao", N, seed, gera_s, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            char* p = reinterpret_cast<char*>(a + s);
            return rel(orig_ ? o(p) : d::fmt_troca_cifrao(p), a);
        });
    }
    {
        O(void(MS*)(char*), 0x1401101b0);
        roda("fmt_ll_para_i64", N, seed, gera_s, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            char* p = reinterpret_cast<char*>(a + s);
            orig_ ? o(p) : d::fmt_ll_para_i64(p);
            return 0;
        });
    }
    {
        O(i32(MS*)(const char**, i32*, i32*), 0x140110980);
        roda("fmt_le_especif", N, seed, [](Rng& g) {
            static const char* const p[] = {"0", "1", "9", "$", "-", "+", " ", "#", ".", "%", "l",
                                            "I", "6", "4", "d", "s", "f", "*", "h", "z"};
            std::string s;
            for (u64 i = g.r(8); i; i--) s += p[g.r(std::size(p))];
            if (g.p(8)) s += std::string(55 + g.r(20), g.p(50) ? '1' : ' ');
            if (g.p(15)) s += std::string(g.r(12), '9');
            s += g.p(80) ? std::string(1, static_cast<char>(' ' + g.r(95))) : std::string(1, static_cast<char>(g.u()));
            if (g.p(40)) s += g.p(50) ? "l" : "64";
            std::memcpy(M + X, s.c_str(), s.size() + 1);
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            grava64(a, P, a + s);
            const char** f = reinterpret_cast<const char**>(a + P);
            i32* t = reinterpret_cast<i32*>(a + P + 8);
            i32* q = reinterpret_cast<i32*>(a + P + 16);
            const i32 r = orig_ ? o(f, t, q) : d::fmt_le_especificador(f, t, q);
            normaliza_ptr(a, P);
            return r;
        });
    }
    {
        O(void(MS*)(char*, i32), 0x1401892b0);
        roda("float_apara_zeros", N, seed, [](Rng& g) {
            static const char* const p[] = {"0", "0", "00", ".", "1", "5", "-", "a"};
            const std::size_t n = pedacos(g, M + X, p, std::size(p), 14);
            if (g.p(30)) M[X - 1] = g.p(50) ? '.' : '0';
            switch (g.r(5)) {
                case 0: return -static_cast<i32>(g.r(20));
                case 1: return static_cast<i32>(g.r(n + 4));
                default: return static_cast<i32>(n);
            }
        }, [&](i32 n, u8* a, bool orig_) -> i64 {
            char* s = reinterpret_cast<char*>(a + X);
            orig_ ? o(s, n) : d::float_texto_apara_zeros(s, n);
            return 0;
        });
    }
    {
        struct C { std::size_t s, d; u64 cap; };
        O(u64(MS*)(char*, u64, const char*), 0x140c1d950);
        roda("str_copia_ou_null", N, seed, [](Rng& g) {
            const std::size_t n = cstr(g, M + X, g.len());
            C c{X, Z, static_cast<u64>(limite_n(g, n))};
            if (g.p(10)) c.s = 0;
            if (g.p(8)) c.d = 0, c.cap = 0;  // null dst only with cap 0
            return c;
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* dst = em<char>(a, c.d);
            const char* s = em<char>(a, c.s);
            return static_cast<i64>(orig_ ? o(dst, c.cap, s) : d::str_copia_ou_null(dst, c.cap, s));
        });
    }
    {
        struct C { u32 a, b; };
        O(u32(MS*)(u32, u32), 0x140b19dd0);
        roda("surrogate_junta", N, seed, [](Rng& g) {
            C c{static_cast<u32>(g.u()), static_cast<u32>(g.u())};
            if (g.p(60)) c.a = 0xd800 + g.r(0x400), c.b = 0xdc00 + g.r(0x400);
            return c;
        }, [&](C c, u8*, bool orig_) -> i64 { return orig_ ? o(c.a, c.b) : d::surrogate_junta(c.a, c.b); });
    }
    {
        O(const char*(MS*)(const char*, u32*), 0x140b1afb0);
        roda("json_escape_unicode", N, seed, [](Rng& g) {
            static const char hx[] = "0123456789abcdefABCDEFgzG ";
            auto hex = [&](u32 v, int n) {
                std::string s;
                for (int i = n - 1; i >= 0; i--) {
                    char c = "0123456789abcdef"[(v >> (4 * i)) & 15];
                    if (g.p(30) && c >= 'a') c = static_cast<char>(c - 32);
                    if (g.p(2)) c = hx[g.r(sizeof hx - 1)];
                    s += c;
                }
                return s;
            };
            const bool longo = g.p(20);
            std::string s(1, g.p(4) ? static_cast<char>(g.u()) : longo ? 'U' : 'u');
            const u32 alto = g.p(70) ? 0xd800 + static_cast<u32>(g.r(0x400)) : static_cast<u32>(g.u());
            s += hex(alto, longo ? 8 : 4);
            if (g.p(75)) {
                s += g.p(92) ? "\\" : "/";
                s += g.p(92) ? "u" : "U";
                s += hex(g.p(75) ? 0xdc00 + static_cast<u32>(g.r(0x400)) : static_cast<u32>(g.u()), 4);
            }
            if (g.p(15)) s.resize(g.r(s.size() + 1));
            std::memcpy(M + X, s.c_str(), s.size() + 1);
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            const char* p = reinterpret_cast<char*>(a + s);
            u32* cp = reinterpret_cast<u32*>(a + P);
            return rel(orig_ ? o(p, cp) : d::json_escape_unicode(p, cp), a);
        });
    }
    {
        struct C { u64 cap; u32 v; };
        O(u64(MS*)(char*, u64, u32), 0x140c6e160);
        roda("u32_dec_limitado", N, seed, [](Rng& g) {
            return C{g.p(80) ? g.r(14) : limite_n(g, 10), static_cast<u32>(valor64(g))};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* out = reinterpret_cast<char*>(a + Z);
            return static_cast<i64>(orig_ ? o(out, c.cap, c.v) : d::u32_para_dec_limitado(out, c.cap, c.v));
        });
    }
    {
        struct C { u64 cap; std::size_t n; };
        O(u64(MS*)(char*, u64, const u8*, const u8*), 0x140c6e060);
        roda("oid_para_texto", N, seed, [](Rng& g) {
            const std::size_t n = g.r(g.p(85) ? 14 : 60);
            for (std::size_t i = 0; i < 80; i++)
                M[X + i] = i < n ? static_cast<u8>(g.p(65) ? g.r(128) : 128 + g.r(128)) : 0;
            return C{g.p(60) ? g.r(40) : g.p(50) ? g.r(6) : 500, n};
        }, [&](C c, u8* a, bool orig_) -> i64 {
            char* out = reinterpret_cast<char*>(a + Z);
            const u8* s = a + X;
            return static_cast<i64>(orig_ ? o(out, c.cap, s, s + c.n) : d::oid_para_texto(out, c.cap, s, s + c.n));
        });
    }
    {
        struct C { std::size_t s, d; i32 cap; };
        auto gera = [](Rng& g) {
            const std::size_t n = g.len();
            texto(g, M + X, n);
            return C{X, Z, cap32(g, n)};
        };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                char* dst = reinterpret_cast<char*>(a + c.d);
                const u8* s = a + c.s;
                return rel(orig_ ? o(dst, c.cap, s) : n(dst, c.cap, s), a);
            };
        };
        roda("latin1_para_utf8", N, seed, gera,
             chama(orig<char*(MS*)(char*, i32, const u8*)>(0x140ca6d90), &d::latin1_para_utf8));
    }
    {
        struct C { std::size_t d; i32 cap; };
        auto chama = [](auto o, auto n) {
            return [o, n](C c, u8* a, bool orig_) -> i64 {
                char* dst = reinterpret_cast<char*>(a + c.d);
                const char* s = reinterpret_cast<char*>(a + X);
                return rel(orig_ ? o(dst, s, c.cap) : n(dst, s, c.cap), a);
            };
        };
        using F = char*(MS*)(char*, const char*, i32);
        roda("utf8_copia_chars", N, seed, [](Rng& g) {
            const std::size_t n = g.len();
            texto(g, M + X, n);
            return C{g.p(8) ? X - g.r(20) : Z, cap32(g, n)};
        }, chama(orig<F>(0x140ca6c30), &d::utf8_copia_chars_inteiros));
        roda("utf8_anexa", N, seed, [](Rng& g) {
            const std::size_t n = g.len();
            texto(g, M + X, n);
            const std::size_t m = g.p(20) ? 0 : g.r(60);
            texto(g, M + Z, m);
            return C{Z, g.p(30) ? static_cast<i32>(m + g.r(8)) : cap32(g, n + m)};
        }, chama(orig<F>(0x140ca6bd0), &d::utf8_anexa));
    }
    {
        O(char*(MS*)(char*), 0x140ca7050);
        roda("str_maiuscula_ascii", N, seed, [](Rng& g) {
            texto(g, M + X, g.len());
            return X;
        }, [&](std::size_t s, u8* a, bool orig_) -> i64 {
            char* p = reinterpret_cast<char*>(a + s);
            return rel(orig_ ? o(p) : d::str_maiuscula_ascii(p), a);
        });
    }
}

void run(long N, u64 seed) {
    run_escritor(N, seed);
    run_numeros(N, seed);
    run_texto(N, seed);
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

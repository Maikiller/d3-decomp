// F4BC runner — TIER B ENCADEADO int, frente B. Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4bc-int-b.csv.
//
// ENCADEADO = a função faz deref de um ponteiro CARREGADO de uma base que NÃO é
// o próprio arg (ex.: p = [rcx+0x10]; usa [p+0x8]). Para validar na arena, no
// lambda `setup` escreva um ponteiro VÁLIDO dentro da arena no offset de onde a
// função carrega, p/ o deref cair numa região mapeada. Ex.:
//   roda("nome", N, seed,
//        [](Rng& r, char* m){ wq(m, R0+0x10, end_de(m+R1)); /* [obj+0x10] -> R1 */
//                             preenche_aleatorio(r, m+R1, 0x80); },
//        [&](char* m){ o(m+R0); return fecha(m); },
//        [&](char* m){ nossa(m+R0); return fecha(m); });
// Regras (docs/f4-layout.md): PROIBIDO chamar a original / inline asm / truque;
// ordem FP = ordem do disasm; int = comparação estrita (hash do buffer).
// Normalize ponteiros p/ dentro do buffer via fecha()/norm_self (ver f4b_int_a_runner).
// Disasm (exe r-------- do d3rea):
//   objdump -d --start-address=0xVA --stop-address=0x(VA+tam) D3_280_x64.exe
//   uso: f4bc_int_b_runner <exe> [N]
#include "f4b_arena.hpp"

using namespace f4b;

namespace {

using V1 = void(MS*)(void*);
using V1R = void*(MS*)(void*);
using V2 = void(MS*)(void*, void*);
using VI1 = int(MS*)(void*);

inline void wq(char* p, int off, u64 v) { std::memcpy(p + off, &v, 8); }
inline u64 rq(const char* p, int off) { u64 v; std::memcpy(&v, p + off, 8); return v; }
inline u64 end_de(const void* p) { return reinterpret_cast<u64>(p); }

u64 estrito(const char* m, u64 ret) {
    u64 h = 0xcbf29ce484222325ull ^ ret;
    h *= 0x100000001b3ull;
    for (int i = 0; i < kBuf; i++) h = (h ^ static_cast<u8>(m[i])) * 0x100000001b3ull;
    return h;
}
void norm_self(char* m) {
    const u64 b = end_de(m);
    for (int k = 0; k < kBuf; k += 8) {
        const u64 v = rq(m, k);
        if (v >= b && v < b + kBuf) wq(m, k, v - b);
    }
}
u64 fecha(char* m, const void* ret = nullptr) {
    const u64 b = end_de(m), r = end_de(ret);
    norm_self(m);
    return estrito(m, (r >= b && r < b + kBuf) ? r - b : r);
}

// ---- infra local ----
// Ponteiros da arena: o setup grava P(off) (marcado) e cada lado chama reloc(m),
// pois setup roda num buffer "base" e orig/reimpl rodam em cópias.
constexpr u64 kTag = 0x7A5A000000000000ull;
inline u64 P(int off) { return kTag | static_cast<u64>(off); }
void reloc(char* m) {
    for (int k = 0; k < kBuf; k += 8) {
        const u64 v = rq(m, k);
        if ((v & 0xffffffffffff0000ull) == kTag && (v & 0xffff) < kBuf) wq(m, k, end_de(m + (v & 0xffff)));
    }
}
template <class T> inline T L(const void* p) { T v; std::memcpy(&v, p, sizeof(T)); return v; }
template <class T> inline void S(void* p, T v) { std::memcpy(p, &v, sizeof(T)); }
inline char* LP(const void* p) { return reinterpret_cast<char*>(L<u64>(p)); }
inline void wd(char* p, int off, u32 v) { S<u32>(p + off, v); }
inline void wh(char* p, int off, std::uint16_t v) { S<std::uint16_t>(p + off, v); }
inline int rn(Rng& r, int n) { return static_cast<int>(r.g() % static_cast<u64>(n)); }

// Callbacks para chamadas indiretas (vtable/fnptr): registram os args.
char* g_b = nullptr;
u64 g_log = 0;
u64 nrm(u64 v) { const u64 b = end_de(g_b); return (v >= b && v < b + kBuf) ? v - b + 0x1000 : v; }
void lg(u64 v) { g_log = (g_log ^ nrm(v)) * 0x100000001b3ull; }
MS u64 st1(u64 a) { lg(a); return 0x1111; }
MS u64 st2(u64 a, u64 b) { lg(a); lg(b); return 0x2222; }
MS u64 st3(u64 a, u64 b, u64 c, u64 d) { lg(a); lg(static_cast<u32>(b)); lg(c); lg(d); return 0x3333; }
MS u64 st3b(u64 a, u64 b, u64 c, u64 d) { lg(a); lg(b); lg(static_cast<u32>(c)); lg(d); return 0x4444; }
void arma(char* m) { g_b = m; g_log = 0xcbf29ce484222325ull; reloc(m); }
u64 fim(char* m, u64 ret) { const u64 l = g_log; return fecha(m, reinterpret_cast<void*>(ret)) ^ l; }

// ---- reimpls portáveis ----

char* n_b7fb30(char* o) {
    S<u64>(o, 0); S<u64>(o + 8, 0); S<u64>(o + 0x18, 0);
    char* h = o + 0x10;
    S<u64>(h, end_de(h)); S<u64>(h + 8, end_de(h));
    return o;
}
char* n_bff700(char* o) {
    for (int k : {0, 8, 0x18, 0x20, 0x28}) S<u64>(o + k, 0);
    for (int k : {0x10, 0x20}) { S<u64>(o + k, end_de(o + k)); S<u64>(o + k + 8, end_de(o + k)); }
    return o;
}
void str_tail(char* o) {
    S<u64>(o + 0x18, 0);
    S<u64>(o + 0x10, end_de(o + 0x28));
    S<u64>(o + 0x20, 0x800000000000000full);
    o[0x28] = 0;
    S<u64>(o + 0x38, 0); S<u64>(o + 0x40, 0); S<u64>(o + 0x48, 0);
}
char* n_b55620(char* o) { S<u32>(o, 0); str_tail(o); return o; }
char* n_b55660(char* o, u8 d) { S<u32>(o, 1); o[8] = static_cast<char>(d); str_tail(o); return o; }
char* n_b555e0(char* o, u64 r8) { S<u32>(o, 5); S<u64>(o + 8, r8); str_tail(o); return o; }

using F3 = u64(MS*)(u64, u64, u64, u64);
u64 n_b59ce0(char* a, u64 b, const char* c, u64 d) {
    char* o = LP(a);
    const u64 f = L<u64>(o + 0x1c0);
    if (!f) return 0;
    return reinterpret_cast<F3>(f)(b, L<u32>(c), d, end_de(o + 0x1d0));
}
u64 n_b59c70(char* a, u64 b, u64 c, const char* d) {
    char* o = LP(a);
    const u64 f = L<u64>(o + 0x1e0);
    if (!f) return 0;
    return reinterpret_cast<F3>(f)(b, c, static_cast<u8>(*d), end_de(o + 0x1f0));
}
void n_beca70(char* a, char* n) {
    if (!n) return;
    char* r8 = LP(n + 8);
    S<u64>(r8, L<u64>(n));
    char* rdx = LP(n);
    S<u64>(rdx + 8, L<u64>(n + 8));
    S<u64>(n + 8, end_de(n));
    S<u64>(n, end_de(n));
    char* vt = LP(a);
    reinterpret_cast<u64(MS*)(u64, u64)>(LP(vt + 0x38))(end_de(a), end_de(n));
}

// std::map lower_bound + find
char* map_find(char* head, int key) {
    char* n = LP(head);
    char* best = head;
    while (n) {
        if (L<std::int32_t>(n + 0x18) < key) n = LP(n + 0x10);
        else { best = n; n = LP(n + 8); }
    }
    if (best == head || key < L<std::int32_t>(best + 0x18)) return nullptr;
    return best;
}
u32 n_adbab0(char* h, int k, u8 d) {
    char* n = map_find(h, k);
    return (n && !(static_cast<u8>(n[0x2a]) & 0xf)) ? static_cast<u8>(n[0x20]) : d;
}
u32 n_adbb50(char* h, int k, u32 d) {
    char* n = map_find(h, k);
    return (n && !(static_cast<u8>(n[0x2a]) & 0xf)) ? L<u32>(n + 0x20) : d;
}
u64 n_adbbf0(char* h, int k, u64 d) {
    char* n = map_find(h, k);
    return (n && !(static_cast<u8>(n[0x2a]) & 0xf)) ? L<u64>(n + 0x20) : d;
}
u64 n_adbc40(char* h, int k, u64 d) {
    char* n = map_find(h, k);
    if (!n) return d;
    char* c = LP(n + 0x20);
    if (!(static_cast<u8>(n[0x2a]) & 0xf0)) return end_de(c);
    char* vt = LP(c);
    return reinterpret_cast<u64(MS*)(u64, u64)>(LP(vt + 0x10))(end_de(c), d);
}

u64 n_c5b860(const u8* p, u64 len, u64* out) {
    u64 acc = 0, mul = 1, i = 0;
    u8 b = 0x80;
    if (len) do {
        if (!(b & 0x80)) break;
        b = p[i++];
        acc += static_cast<u64>(b & 0x7f) * mul;
        mul <<= 7;
    } while (i < len);
    if (out) S<u64>(out, i);
    return acc;
}

// insertion sort: menor(v, anterior) => desloca
template <class Less>
void isort8(char* first, char* last, Less menor) {
    char* r9 = first + 8;
    if (r9 == last) return;
    do {
        const u64 v = L<u64>(r9);
        char* at = r9;
        if (r9 != first) {
            do {
                const u64 prev = L<u64>(at - 8);
                if (!menor(v, prev)) break;
                S<u64>(at, prev);
                at -= 8;
            } while (at != first);
        }
        r9 += 8;
        S<u64>(at, v);
    } while (r9 != last);
}
char* as_p(u64 v) { return reinterpret_cast<char*>(v); }
void n_afa530(char* f, char* l) {
    isort8(f, l, [](u64 v, u64 p) { return L<std::int32_t>(as_p(v) + 0x28) < L<std::int32_t>(as_p(p) + 0x28); });
}
void n_c0d300(char* f, char* l) {
    isort8(f, l, [](u64 v, u64 p) { return L<u32>(as_p(v) + 4) > L<u32>(as_p(p) + 4); });
}
void n_c0d350(char* f, char* l) {
    isort8(f, l, [](u64 v, u64 p) { return static_cast<u32>(v >> 32) < static_cast<u32>(p >> 32); });
}
void n_ba3280(char* f, char* l) {
    isort8(f, l, [](u64 v, u64 p) {
        const u32 a = static_cast<u32>(v), b = static_cast<u32>(p);
        if (a < b) return true;
        if (a != b) return false;
        return static_cast<u32>(v >> 32) < static_cast<u32>(p >> 32);
    });
}
void n_baf800(char* f, char* l, const char* flag) {
    isort8(f, l, [flag](u64 v, u64 p) {
        const char d = *flag;
        const u32 a = L<u32>(LP(as_p(v) + 0x10) + 0x40);
        const u32 b = L<u32>(LP(as_p(p) + 0x10) + 0x40);
        return d ? a < b : b < a;
    });
}

template <class Gt>
void sift_up(char* arr, std::int64_t top, std::int64_t hole, const char* val, Gt menor) {
    while (hole > top) {
        const std::int64_t par = (hole - 1) >> 1;
        char* v = LP(val);
        char* pp = LP(arr + par * 8);
        if (!menor(pp, v)) { S<u64>(arr + hole * 8, end_de(v)); return; }
        S<u64>(arr + hole * 8, end_de(pp));
        hole = par;
    }
    S<u64>(arr + hole * 8, L<u64>(val));
}
void n_afa690(char* a, std::int64_t t, std::int64_t h, const char* v) {
    sift_up(a, t, h, v, [](char* p, char* x) { return L<std::int32_t>(p + 0x28) < L<std::int32_t>(x + 0x28); });
}
void n_c0d5e0(char* a, std::int64_t t, std::int64_t h, const char* v) {
    sift_up(a, t, h, v, [](char* p, char* x) { return L<u32>(p + 4) > L<u32>(x + 4); });
}

char* n_bfa650(char* f, char* last, u32 rem) {
    rem -= L<u32>(f + 4);
    char* rax = f + 0xc;
    char* r9 = f;
    if (rax == last) return r9;
    u32 cur = L<u32>(f);
    do {
        const u32 end = L<u32>(rax - 8) + cur;
        const u32 nx = L<u32>(rax);
        if (end != nx) break;
        const u32 len = L<u32>(rax + 4);
        if (len > rem) break;
        rem -= len;
        r9 += 0xc;
        rax += 0xc;
        cur = nx;
    } while (rax != last);
    return r9;
}

u32 n_da09f0(const char* o, u32* it) {
    const u32 lo = L<u32>(o + 0x18);
    u32 i = *it + 1;
    if (i < lo) i = lo;
    const u32 hi = L<u32>(o + 0x1c) + lo;
    if (i < hi) {
        const char* t = LP(o + 0x20);
        do {
            const u32 v = L<std::uint16_t>(t + static_cast<u64>(i) * 2);
            if (v) { *it = i; return v; }
            i++;
        } while (i < hi);
    }
    *it = 0;
    return 0;
}

void n_d8f400(char* o, std::int32_t x, std::int32_t y, u8 fl) {
    char* s = LP(o + 0x28);
    if (o[0x59]) {
        std::int64_t i = L<std::int16_t>(s + 2);
        char* rbx = LP(s + 8) + i * 8;
        char* r10 = as_p(static_cast<u64>(i) + L<u64>(s + 0x10));
        char* c = LP(LP(o + 8) + 0x90);
        const int sh = L<u32>(c + 0x38) == 1 ? 10 : 16;
        x >>= sh;
        y >>= sh;
        S<std::int32_t>(rbx + 4, y);
        S<std::int32_t>(rbx, x);
        *r10 = static_cast<char>((fl == 0) + 1);
    }
    S<std::uint16_t>(s + 2, static_cast<std::uint16_t>(L<std::uint16_t>(s + 2) + 1));
}

// hash map encadeado por índices: retorna {idx, &slot}
template <class Eq>
char* chain_find(const char* m, char* out, u64 slot0, Eq eq) {
    char* r10 = LP(m) + slot0 * 4;
    u32 i = L<u32>(r10);
    while (i != 0xffffffffu) {
        if (eq(LP(m + 8), i)) break;
        r10 = LP(m + 0x10) + static_cast<u64>(i) * 4;
        i = L<u32>(r10);
    }
    S<u32>(out, i);
    S<u64>(out + 8, end_de(r10));
    return out;
}
char* n_bfb0b0(const char* m, char* out, const char* k) {
    const u32 s = static_cast<u32>(L<u32>(m + 0x20) - 1) & L<u32>(k);
    return chain_find(m, out, s, [k](const char* e, u64 i) {
        return L<u64>(e + i * 16) == L<u64>(k) && e[i * 16 + 8] == k[8];
    });
}
char* n_baae60(const char* m, char* out, const char* k) {
    const u32 s = static_cast<u32>(L<u32>(m + 0x20) - 1) & L<u32>(k);
    return chain_find(m, out, s, [k](const char* e, u64 i) {
        return L<u64>(e + i * 24) == L<u64>(k) && L<u64>(e + i * 24 + 8) == L<u64>(k + 8);
    });
}
template <int Stride>
char* n_murmap(const char* m, char* out, const char* kp) {
    const u32 k = L<u32>(kp);
    u32 h = (k ^ (k >> 16)) * 0x85ebca6bu;
    h = (h ^ (h >> 13)) * 0xc2b2ae35u;
    const u32 s = ((h >> 16) ^ h) & static_cast<u32>(L<u32>(m + 0x20) - 1);
    return chain_find(m, out, s, [k](const char* e, u64 i) { return L<u32>(e + i * Stride) == k; });
}

int n_c491b0(const char* a, const char* b) {
    if (!a) return b ? 1 : 0;
    if (!b) return 1;
    int ca = static_cast<std::int8_t>(*a), cb = static_cast<std::int8_t>(*b);
    int acc = ca ^ cb;
    if (static_cast<u8>(ca)) {
        std::size_t i = 0;
        do {
            if (!static_cast<u8>(cb)) break;
            ca = static_cast<std::int8_t>(a[i + 1]);
            i++;
            cb = static_cast<std::int8_t>(b[i]);
            acc |= ca ^ cb;
        } while (static_cast<u8>(ca));
    }
    return acc;
}

char* n_ca6d90(char* dst, std::int32_t cap, const u8* src) {
    std::int32_t n = 0;
    if (*src) {
        std::size_t w = 0;
        const std::int32_t lim = cap - 2;
        do {
            if (n >= lim) break;
            u8 c = *src++;
            char* p = dst + w;
            w++;
            if (c < 0x80) {
                *p = static_cast<char>(c);
            } else {
                const u8 hi = static_cast<u8>((c >> 6) | 0xc0);
                *p = static_cast<char>(hi);
                dst[w] = static_cast<char>((c & 0x3f) | 0x80);
                w++;
                n++;
            }
            n++;
        } while (*src);
    }
    dst[static_cast<std::int64_t>(n)] = 0;
    return dst;
}

void slide(char* p, u32 n, u32 w) {
    do {
        p -= 2;
        const u32 v = L<std::uint16_t>(p);
        S<std::uint16_t>(p, v < w ? 0 : static_cast<std::uint16_t>(v - w));
    } while (--n);
}
void n_c27db0(char* o) {
    const u32 n = L<u32>(o + 0x74);
    const u32 w = L<u32>(o + 0x44);
    slide(LP(o + 0x68) + static_cast<u64>(n) * 2, n, w);
    slide(LP(o + 0x60) + static_cast<u64>(w) * 2, w, w);
}

void n_d80b20(char* o, u32 from, u32 last, u32 at) {
    const u64 off = static_cast<u64>(at) * 8;
    const u32 d = L<u32>(LP(o + 8) + off) - L<u32>(LP(o) + off);
    if (!d) return;
    if (from < at) {
        u64 c = static_cast<u64>(from) * 8;
        for (u32 n = at - from; n; n--, c += 8) {
            char* q = LP(o + 8) + c;
            S<u32>(q, L<u32>(q) + d);
        }
    }
    u32 i = at + 1;
    if (i <= last) do {
        char* q = LP(o + 8) + static_cast<u64>(i) * 8;
        S<u32>(q, L<u32>(q) + d);
        i++;
    } while (i <= last);
}

char* n_b7fb90(char* out, char* in, u64 n) {
    for (u64 i = 0; i < n; i++) {
        char* s = in + i * 0x18;
        char* d = out + i * 0x18;
        const u64 v = L<u64>(s);
        S<u64>(s, 0);
        S<u64>(d, v);
        S<u64>(d + 8, 0);
        S<u64>(d + 0x10, 0);
    }
    return out;
}

void n_d76880(char* first, char* last, char* piv) {
    const u32 d = L<u32>(piv + 0x18) - L<u32>(piv + 0x1c);
    if (!d) return;
    for (char* e = first; e < piv; e += 0x30) S<u32>(e + 0x18, L<u32>(e + 0x1c) + d);
    for (char* e = piv + 0x30; e <= last; e += 0x30) S<u32>(e + 0x18, L<u32>(e + 0x1c) + d);
}

void n_d83390(char* o, const char* s, u32 a, u32 b) {
    S<std::uint16_t>(o + 0xc, static_cast<std::uint16_t>(L<std::uint16_t>(s + 2) - a));
    S<std::uint16_t>(o + 0xe, static_cast<std::uint16_t>(L<std::uint16_t>(s) - b));
    S<u64>(o + 0x10, L<u64>(s + 0x28) + static_cast<u64>(a) * 8);
    S<u64>(o + 0x18, L<u64>(s + 8) + static_cast<u64>(a) * 8);
    S<u64>(o + 0x20, L<u64>(s + 0x30) + static_cast<u64>(a) * 8);
    S<u64>(o + 0x28, L<u64>(s + 0x10) + a);
    const u64 r = L<u64>(s + 0x18);
    S<std::uint16_t>(o + 0x38, static_cast<std::uint16_t>(a));
    S<u64>(o + 0x30, r + static_cast<u64>(b) * 2);
}

std::int32_t n_d7d5e0(const char* o, std::int32_t x, std::int32_t y) {
    if (x >= 0) {
        const std::int32_t d = L<std::int32_t>(o + 0x2c0);
        const u32 base = L<u32>(o + 0x2c4);
        const std::int32_t v = static_cast<std::int32_t>(L<u32>(o + 0x2c8) - base + static_cast<u32>(x) + static_cast<u32>(y));
        std::int32_t q = static_cast<std::int32_t>(static_cast<u32>(v / d) * static_cast<u32>(d));
        if (x && q < 0) q = 0;
        return static_cast<std::int32_t>(static_cast<u32>(q) + base);
    }
    const u32 base = L<u32>(o + 0x2c4);
    const std::int32_t d = L<std::int32_t>(o + 0x2c0);
    const std::int32_t v = static_cast<std::int32_t>(L<u32>(o + 0x2c8) - base - static_cast<u32>(x) + static_cast<u32>(y));
    std::int32_t q = static_cast<std::int32_t>(0u - static_cast<u32>(v / d) * static_cast<u32>(d));
    if (q > 0) q = 0;
    return static_cast<std::int32_t>(static_cast<u32>(q) - base);
}

bool str_eq(const char* a, const char* b) {
    for (;; a++, b++) {
        if (*a != *b) return false;
        if (!*b) return true;
    }
}
u64 n_d6d380(const char* o, const char* s) {
    if (!o || !s) return 0;
    const u32 n = L<u32>(o + 0x14);
    const char* it = o + 0x18;
    const char* end = it + static_cast<u64>(n) * 8;
    for (; it < end; it += 8) {
        const char* name = LP(LP(LP(it)) + 8);
        if (str_eq(name, s)) return L<u64>(it);
    }
    return 0;
}
u32 n_d84b30(const char* o, const char* s) {
    const std::int32_t n = L<std::int32_t>(o + 0x238);
    if (n > 0) {
        const char* arr = LP(o + 0x240);
        for (std::int32_t i = 0; i < n; i++)
            if (str_eq(LP(arr + 8 * static_cast<std::int64_t>(i)), s)) return static_cast<u32>(i);
    }
    return 0;
}

const char* n_ba32f0(const char* a, const char* b, const char* c) {
    auto lt = [](const char* x, const char* y) {
        const u32 x0 = L<u32>(x), y0 = L<u32>(y);
        if (x0 < y0) return true;
        if (x0 != y0) return false;
        return L<u32>(x + 4) < L<u32>(y + 4);
    };
    if (lt(a, b)) {
        if (lt(b, c)) return b;
        return lt(a, c) ? c : a;
    }
    if (lt(a, c)) return a;
    return lt(b, c) ? c : b;
}

u64 n_d3d810(const char* o, std::int32_t i) {
    if (L<std::int32_t>(o + 0x80) < 2 || L<u32>(o + 8) == 0 || i >= L<std::int32_t>(o + 0x40))
        return 0xffffffffffffff7dull;
    if (i < 0) {
        u64 sum = 0;
        if (L<std::int32_t>(o + 0x40) > 0) {
            std::int32_t k = 0;
            do { sum += n_d3d810(o, k); k++; } while (k < L<std::int32_t>(o + 0x40));
        }
        return sum;
    }
    return L<u64>(LP(o + 0x60) + static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<u32>(i) * 2)) * 8 + 8);
}

char* n_b1dbf0(char* o) {
    S<u64>(o, 0x141169ea0ull);
    S<u64>(o, 0x141169ed0ull);
    for (int k : {8, 0x28, 0x48}) {
        S<u64>(o + k, 0);
        S<u64>(o + k + 8, end_de(o + k));
        S<u64>(o + k + 0x10, end_de(o + k));
        S<u64>(o + k + 0x18, 0);
    }
    S<u64>(o + 0x68, 0); S<u64>(o + 0x70, 0); S<u64>(o + 0x78, 0);
    return o;
}

std::int32_t n_d64aa0(char* o, u64* out) {
    const std::int32_t i = L<std::int32_t>(o + 0x20);
    if (i <= -1) return 0;
    if (i >= L<std::int32_t>(o + 0x1c)) return 0;
    if (out) {
        char* h = LP(o);
        if (L<std::int32_t>(h + 4) > 0) {
            u64 c = 0;
            std::int32_t k = 0;
            do {
                char* src = LP(o + 8);
                c += 8;
                const std::int64_t idx = L<std::int32_t>(o + 0x20);
                k++;
                const u64 p = L<u64>(src + c - 8);
                char* dst = LP(o + 0x10);
                S<u64>(dst + c - 8, p + static_cast<u64>(idx * 4));
            } while (k < L<std::int32_t>(h + 4));
        }
        S<u64>(out, L<u64>(o + 0x10));
    }
    return static_cast<std::int32_t>(L<u32>(o + 0x1c) - L<u32>(o + 0x20));
}

void n_d7c730(char* o, u32* out) {
    const std::uint16_t n = static_cast<std::uint16_t>(static_cast<u8>(o[0x218]) - 0xaf);
    const u32 lim = L<u32>(o + 0x20) - L<u32>(o + 0x1c) + 1;
    if (!(static_cast<u32>(n) < lim)) { S<u32>(o + 0x18, 0x82); return; }
    std::uint16_t i = 1;
    if (i > n) return;
    do {
        const u32 k = i;
        i++;
        const std::int32_t at = static_cast<std::int32_t>(L<u32>(o + 0x210) + k);
        const char* t = LP(o + 0x208);
        const u32 v = static_cast<u8>(t[static_cast<std::int64_t>(at)]);
        S<u32>(reinterpret_cast<char*>(out) + static_cast<std::int64_t>(static_cast<std::int32_t>(k - 1)) * 4, v);
    } while (i <= n);
}

u64 n_d82350(const char* o, u32 key, u32 col) {
    const u64 base = L<u64>(o + 0x3d0) + 8;
    const u32 n = L<u32>(o + 0x3dc), stride = L<u32>(o + 0x3e0);
    if (n) {
        const u8* t = reinterpret_cast<const u8*>(LP(o + 0x3e8));
        u32 i = 0;
        do {
            if (t[i] == key) {
                const u32 c = col + 2;
                if (c >= stride) return 0;
                return static_cast<u64>(c) + (base + static_cast<u64>(i * stride));
            }
            i++;
        } while (i < n);
    }
    return 0;
}

// ---- setups ----
// árvore: nós em 0x40*i (i=1..6), filhos sempre com índice maior.
void set_tree(Rng& r, char* m) {
    wq(m, 0, r.g() % 8 ? P(0x40) : 0);
    for (int i = 1; i <= 6; i++) {
        const int b = 0x40 * i;
        for (int c : {8, 0x10}) {
            const int j = i + 1 + rn(r, 3);
            wq(m, b + c, j <= 6 ? P(0x40 * j) : 0);
        }
        wd(m, b + 0x18, static_cast<u32>(rn(r, 12) - 4));
        m[b + 0x2a] = static_cast<char>(r.g() % 3 == 0 ? r.g() : 0);
    }
}
void set_strs(Rng& r, char* p, int n) {  // string curta, alfabeto pequeno, NUL garantido
    for (int i = 0; i < n; i++) p[i] = static_cast<char>("ab\0\x80" "c"[rn(r, 5)]);
    p[n - 1] = 0;
}
// mapa: buckets@R1, next@R1+0x40, entries@R2; chave@0x40; saída@0x60.
void set_map(Rng& r, char* m, int stride, int nb) {
    wq(m, 0, P(R1)); wq(m, 8, P(R2)); wq(m, 0x10, P(R1 + 0x40));
    wd(m, 0x20, 1u << rn(r, nb == 8 ? 4 : 3));
    for (int i = 0; i < nb; i++) {
        wd(m, R1 + 4 * i, r.g() % 4 ? static_cast<u32>(rn(r, nb)) : 0xffffffffu);
        const int j = i + 1 + rn(r, 2);
        wd(m, R1 + 0x40 + 4 * i, j < nb ? static_cast<u32>(j) : 0xffffffffu);
        char* e = m + R2 + i * stride;
        S<u64>(e, static_cast<u64>(rn(r, 6)));
        if (stride >= 24) S<u64>(e + 8, static_cast<u64>(rn(r, 2)));
        if (stride == 16) e[8] = static_cast<char>(rn(r, 2));
    }
    wq(m, 0x40, static_cast<u64>(rn(r, 6)));
    wq(m, 0x48, static_cast<u64>(rn(r, 2)));
}

// ---- lote 2 ----
int low_ch(int c) { return static_cast<u32>(c - 0x41) <= 0x19 ? c + 0x20 : c; }
bool ieq(const char* a, const char* b) {
    for (;; a++, b++) {
        const int x = low_ch(static_cast<std::int8_t>(*a)), y = low_ch(static_cast<std::int8_t>(*b));
        if (x != y) return false;
        if (!x) return true;
    }
}
// tabela .rdata 0x141175a50: {"http", 0x141100754}, {"https", 0x141175a70}
u64 n_baddf0(const char* in) {
    static const char* const nm[2] = {"http", "https"};
    static const u64 val[2] = {0x141100754ull, 0x141175a70ull};
    for (int i = 0; i < 2; i++)
        if (ieq(in, nm[i])) return val[i];
    return end_de(in);
}
u8 n_bade80(const char* in) {
    if (!in || !*in) return 1;
    return (ieq(in, "http") || ieq(in, "https")) ? 1 : 0;
}

void n_d976f0(char* o) {
    if (!o[0x30]) return;
    char* s = LP(o + 0x28);
    std::int32_t n = L<std::int16_t>(s + 0x62);
    std::int32_t last = 0;
    std::int32_t top = n - 1;
    if (L<std::int16_t>(s + 0x60) > 0) {
        const std::int32_t c = L<std::int16_t>(s + 0x60) - 1;
        last = L<std::int16_t>(LP(s + 0x78) + static_cast<std::int64_t>(c) * 2);
    }
    if (top > last) {
        const char* a = LP(s + 0x68);
        const char* p = a + static_cast<std::int64_t>(last) * 8;
        const char* q = a + static_cast<std::int64_t>(top) * 8;
        if (L<u32>(p) == L<u32>(q) && L<u32>(p + 4) == L<u32>(q + 4)) {
            n--;
            S<std::uint16_t>(s + 0x62, static_cast<std::uint16_t>(n));
            top--;
        }
    }
    if (!(top < last)) {
        const std::int64_t c = L<std::int16_t>(s + 0x60);
        S<std::uint16_t>(LP(s + 0x78) + c * 2, static_cast<std::uint16_t>(top));
        S<std::uint16_t>(s + 0x60, static_cast<std::uint16_t>(L<std::uint16_t>(s + 0x60) + 1));
    }
    o[0x30] = 0;
}

// CRC16 (poly 0x8005, MSB) — mesma tabela de 0x14141f260
u32 crc16_tab(u32 i) {
    u32 c = i << 8;
    for (int b = 0; b < 8; b++) c = (c & 0x8000) ? ((c << 1) ^ 0x8005) : (c << 1);
    return c & 0xffff;
}
std::uint16_t n_d59de0(char* o) {
    const u32 len = L<u32>(o + 0x18);
    if (len) {
        u32 pos = L<u32>(o + 0x20);
        const u32 idx = L<u32>(o + 0x14);
        const char* t = LP(o);
        if (pos < len) {
            u32 crc = L<u32>(o + 0x1c);
            const u64 word = L<u32>(t + static_cast<u64>(idx) * 4);
            do {
                const u32 sh = (0x18 - pos) & 63;
                pos += 8;
                const u64 by = static_cast<u8>(word >> sh);
                const u64 k = by ^ (static_cast<u64>(crc) >> 8);
                crc = ((crc & 0xff) << 8) ^ crc16_tab(static_cast<u32>(k));
                S<u32>(o + 0x1c, crc);
                S<u32>(o + 0x20, pos);
            } while (pos < len);
        }
    }
    return L<std::uint16_t>(o + 0x1c);
}

char* n_b7cdc0(const char* m, char* out, const char* kp) {
    const u64 k = L<u64>(kp);
    u64 h = ((k >> 33) ^ k) * 0xff51afd7ed558ccdull;
    h = ((h >> 33) ^ h) * 0xc4ceb9fe1a85ec53ull;
    const u64 s = ((h >> 33) ^ static_cast<u32>(h)) & static_cast<u32>(L<u32>(m + 0x20) - 1);
    return chain_find(m, out, s, [k](const char* e, u64 i) { return L<u64>(e + i * 16) == k; });
}

// ring split: (obj, pos, len) -> ptr1, ptr2, len1, len2
int ring(const char* o, int off_div, int off_base, u32 pos, u32 len, u64* p1, u64* p2, u32* n1, u32* n2) {
    const u32 d = L<u32>(o + off_div);
    const u32 rem = pos % d;
    const u32 end = rem + len;
    const u64 base = L<u64>(o + off_base);
    S<u64>(p1, base + rem);
    if (end > L<u32>(o + off_div)) {
        S<u64>(p2, L<u64>(o + off_base));
        S<u32>(n1, L<u32>(o + off_div) - rem);
        S<u32>(n2, rem - L<u32>(o + off_div) + len);
    } else {
        S<u64>(p2, 0);
        S<u32>(n1, len);
        S<u32>(n2, 0);
    }
    return 0;
}

int n_d27450(const char* o, u32 off, u32 len, u64* p1, u64* p2, u32* n1, u32* n2) {
    const u32 cap = L<u32>(o + 0x1ac0) * 100u;
    if (len > cap) len = cap;
    if (off >= cap || static_cast<std::int32_t>(len) < 0) {
        S<u64>(p1, 0); S<u64>(p2, 0); S<u32>(n1, 0); S<u32>(n2, 0);
        return 0x1f;
    }
    const u32 end = len + off;
    S<u64>(p1, static_cast<u64>(off) + L<u64>(o + 0x1ab8));
    u64 second = 0;
    if (end <= cap) {
        S<u32>(n1, len);
        len = 0;
    } else {
        S<u32>(n1, cap - off);
        len = len - cap + off;
        second = L<u64>(o + 0x1ab8);
    }
    S<u64>(p2, second);
    S<u32>(n2, len);
    return 0;
}

u64 n_c1d8b0(char* dst, u64 cap, const u8* src, u64 n, int mode) {
    const u64 ret = n * 2;
    if (dst && cap) {
        char* end = dst + (cap - 1);
        if (dst < end) {
            const u8* s = src;
            do {
                if (static_cast<u64>(s - src) >= n) break;
                const char* tb = mode == 1 ? "0123456789abcdef" : "0123456789ABCDEF";
                *dst++ = tb[*s >> 4];
                if (dst == end) break;
                const u8 c = *s++;
                *dst++ = tb[c & 0xf];
            } while (dst < end);
        }
        *dst = 0;
    }
    return ret;
}

u32 n_d9c4f0(const char* o, u32* it) {
    const u32 cnt = L<u32>(o + 0x18);
    const char* e = LP(o + 0x20);
    const u32 want = *it + 1;
    u32 lo = 0, hi = cnt;
    if (hi) do {
        const u32 mid = (hi + lo) >> 1;
        const u32 k = L<u32>(e + static_cast<u64>(mid) * 8);
        if (want == k) {
            const u32 v = L<std::uint16_t>(e + static_cast<u64>(mid) * 8 + 4) + 1u;
            *it = want;
            return v;
        }
        if (want >= k) lo = mid + 1;
        else hi = mid;
    } while (lo < hi);
    u32 key = 0, v = 0;
    if (lo < cnt) {
        key = L<u32>(e + static_cast<u64>(lo) * 8);
        v = L<std::uint16_t>(e + static_cast<u64>(lo) * 8 + 4) + 1u;
    }
    *it = key;
    return v;
}

u32 n_d96840(const char* o, u32* it) {
    u32 want = *it;
    const u32 cnt = L<u32>(o + 0x18);
    u32 lo, hi;
restart:
    want++;
    lo = 0;
    hi = cnt;
    while (lo < hi) {
        const u32 mid = ((hi - lo) >> 1) + lo;
        const u32 k = L<u32>(LP(o + 0x20) + (static_cast<u64>(mid) << 4));
        if (k == want) {
            if (!mid) goto restart;
            *it = want;
            return mid + 1;
        }
        if (k < want) lo = mid + 1;
        else hi = mid;
    }
    if (lo >= cnt || lo == 0) {
        *it = 0;
        return lo >= cnt ? 0 : lo;
    }
    *it = L<u32>(LP(o + 0x20) + static_cast<u64>(lo) * 16);
    return lo + 1;
}

u32 n_da0b90(char** sp, const char* end, char* dst, u64 n, std::uint16_t* kp) {
    const char* src = *sp;
    u32 key = *kp;
    if (!(src < end)) return 0;
    const u64 avail = static_cast<u32>(static_cast<u32>(end_de(end)) - static_cast<u32>(end_de(src)));
    if (n > avail) n = avail;
    u32 i = 0;
    if (n) {
        u64 k = 0;
        do {
            const u32 c = static_cast<u8>(src[k]);
            const u32 x = (key >> 8) ^ c;
            i++;
            dst[k] = static_cast<char>(x);
            key = static_cast<std::uint16_t>(0x58bf - (c + key) * 0x3193u);
            k = i;
        } while (k < n);
    }
    S<u64>(sp, end_de(src + n));
    *kp = static_cast<std::uint16_t>(key);
    return i;
}

u32 n_c044f0(const char* o) {
    u32 acc = 0;
    const u32 n = L<u32>(o + 0x60);
    if (n) {
        const char* prev = LP(o + 0x58);
        acc = 1;
        if (n > acc) {
            const char* cur = prev + 0x12;
            u64 left = n - 1;
            do {
                if (L<u64>(cur) != L<u64>(prev) || static_cast<u8>(cur[8]) != static_cast<u8>(prev[8])) {
                    acc++;
                    prev = cur;
                }
                cur += 0x12;
            } while (--left);
        }
    }
    const u32 rows = L<u32>(o + 0x70);
    if (rows) {
        const char* row = LP(o + 0x68);
        u32 r = 0;
        do {
            u32 c = 0;
            const char* p = row;
            do {
                if (!L<u32>(p)) return acc;
                const u8 t = static_cast<u8>(p[0x16]);
                if (static_cast<u8>(t - 1) <= 1) acc++;
                else if (t == 3) acc--;
                c++;
                p += 0x18;
            } while (c < 0x15);
            r++;
            row += 0x200;
        } while (r < rows);
    }
    return acc;
}

void n_d7c5f0(char* o, u32* out) {
    const std::int64_t first = static_cast<std::int32_t>(L<u32>(o + 0x210) + 1);
    const u32 cnt = static_cast<u8>(LP(o + 0x208)[first]);
    const u32 lim = L<u32>(o + 0x20) - L<u32>(o + 0x1c) + 1;
    if (!(cnt < lim)) { S<u32>(o + 0x18, 0x82); return; }
    std::uint16_t i = 1;
    if (!(i > static_cast<std::uint16_t>(cnt))) do {
        const u32 k = i;
        i++;
        const std::int32_t at = static_cast<std::int32_t>(L<u32>(o + 0x210) + 1 + k);
        const u32 v = static_cast<u8>(LP(o + 0x208)[static_cast<std::int64_t>(at)]);
        S<u32>(reinterpret_cast<char*>(out) + static_cast<std::int64_t>(static_cast<std::int32_t>(k - 1)) * 4, v);
    } while (i <= static_cast<std::uint16_t>(cnt));
    S<u32>(o + 0x34, L<u32>(o + 0x34) + cnt);
}

u64 n_d9cd00(const char* o, const char* s) {
    const std::int64_t n = L<std::int32_t>(o + 0x19c);
    const char* arr = LP(o + 0x1a0);
    bool found = false;
    std::int32_t cnt = 0;
    if (n > 0) {
        std::int64_t i = 0;
        const char* e = arr;
        do {
            if (found) break;
            if (str_eq(LP(e), s)) found = true;
            cnt++;
            i++;
            e += 0x18;
        } while (i < n);
    }
    if (!found) return 0;
    return end_de(arr) - 0x18 + static_cast<u64>(static_cast<std::int64_t>(cnt) * 24);
}

void n_d97370(char* st, const u8* src, const u8* end) {
    std::int32_t left = L<std::int32_t>(st + 0xc);
    std::int32_t bits = static_cast<std::int32_t>(
        (static_cast<u32>(end_de(end)) - static_cast<u32>(end_de(src))) << 3);
    char* d = LP(st);
    u32 cur = 0, acc = 0, mask = 0x80;
    if (bits > L<std::int32_t>(st + 0x14)) bits = L<std::int32_t>(st + 0x14);
    const u32 phase = static_cast<u32>(bits) & 7;
    if (bits <= 0) return;
    do {
        if ((static_cast<u32>(bits) & 7) == phase) cur = *src++;
        if (static_cast<std::int8_t>(cur) < 0) acc |= mask;
        cur += cur;
        mask >>= 1;
        if (--left > 0) {
            if (!mask) {
                *d = static_cast<char>(acc);
                acc = 0;
                d++;
                mask = 0x80;
            }
        } else {
            *d = static_cast<char>(acc);
            S<u64>(st, L<u64>(st) + static_cast<std::int64_t>(L<std::int32_t>(st + 8)));
            left = L<std::int32_t>(st + 0xc);
            acc = 0;
            d = LP(st);
            mask = 0x80;
        }
        bits--;
    } while (bits > 0);
    if (mask != 0x80) *d = static_cast<char>(acc);
}

void n_d97510(char* st, const u8* src, const u8* end) {
    std::int32_t bits = L<std::int32_t>(st + 0x14);
    u32 acc = 0;
    std::int32_t row = L<std::int32_t>(st + 0xc);
    std::int32_t run = 0;
    char* d = LP(st);
    u32 flag = 1, mask = 0x80, need = 1;
    if (bits > 0) do {
        if (need) {
            do {
                if (src >= end) break;
                run = *src;
                flag ^= 1;
                src++;
            } while (run == 0);
        }
        if (flag) acc |= mask;
        mask >>= 1;
        if (--row > 0) {
            if (!mask) {
                *d = static_cast<char>(acc);
                acc = 0;
                d++;
                mask = 0x80;
            }
        } else {
            *d = static_cast<char>(acc);
            acc = 0;
            S<u64>(st, L<u64>(st) + static_cast<std::int64_t>(L<std::int32_t>(st + 8)));
            d = LP(st);
            row = L<std::int32_t>(st + 0xc);
            mask = 0x80;
        }
        run--;
        need = run <= 0;
        bits--;
    } while (bits > 0);
    if (mask != 0x80) *d = static_cast<char>(acc);
}

u64 hash5(const char* s) {
    u64 h = 0;
    for (; *s; s++) h = h * 5 + static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int8_t>(*s)));
    return h;
}
u64 n_ae2200(const char* m, const char* kp) {
    char* b = LP(m + 8);
    if (!b) return 0;
    const char* str = LP(kp);
    const u64 i = (L<u64>(m) - 1) & hash5(str);
    char* link = b + i * 8;
    char* node = LP(link);
    while (node) {
        if (str_eq(LP(node + 8), str)) break;
        link = node;
        node = LP(node);
    }
    const u64 r = L<u64>(link);
    return r ? r + 0x10 : 0;
}
u64 n_ae2490(const char* m, const char* kp) {
    char* b = LP(m + 8);
    if (!b) return 0;
    const char* str = LP(kp + 8);
    const u64 h = hash5(str);
    const u64 key = L<u64>(kp);
    const u64 i = (key * 0xffff + h) & (L<u64>(m) - 1);
    char* link = b + i * 8;
    char* node = LP(link);
    while (node) {
        if (key == L<u64>(node + 8) && str_eq(LP(node + 0x10), str)) break;
        link = node;
        node = LP(node);
    }
    const char* r = LP(link);
    return r ? L<u64>(r + 0x18) : 0;
}

void n_baffe0(char* arr, std::int64_t top, std::int64_t hole, const char* valp, const char* flag) {
    while (hole > top) {
        char* v = LP(valp);
        const std::int64_t par = (hole - 1) >> 1;
        const char d = *flag;
        const u32 a = L<u32>(LP(v + 0x10) + 0x40);
        char* pp = LP(arr + par * 8);
        const u32 b = L<u32>(LP(pp + 0x10) + 0x40);
        const bool mv = d ? b < a : a < b;
        if (!mv) break;
        S<u64>(arr + hole * 8, end_de(pp));
        hole = par;
    }
    S<u64>(arr + hole * 8, L<u64>(valp));
}

void n_d6f0a0(const char* o, char* out) {
    if (!o || !out) return;
    const std::int16_t n = L<std::int16_t>(o + 2);
    if (!n) {
        for (int k : {0, 8, 4, 0xc}) S<u32>(out + k, 0);
        return;
    }
    const char* p = LP(o + 8);
    std::int32_t x1 = L<std::int32_t>(p), y1 = L<std::int32_t>(p + 4);
    const char* end = reinterpret_cast<const char*>(end_de(p) + static_cast<u64>(static_cast<std::int64_t>(n) * 8));
    std::int32_t x0 = x1, y0 = y1;
    for (p += 8; p < end; p += 8) {
        const std::int32_t x = L<std::int32_t>(p), y = L<std::int32_t>(p + 4);
        if (x < x0) x0 = x;
        if (x > x1) x1 = x;
        if (y < y0) y0 = y;
        if (y > y1) y1 = y;
    }
    S<std::int32_t>(out, x0);
    S<std::int32_t>(out + 8, x1);
    S<std::int32_t>(out + 4, y0);
    S<std::int32_t>(out + 0xc, y1);
}

u8 n_d91aa0(char* o, u32 cp) {
    const u8 t = static_cast<u8>(o[0]);
    if (!t) return static_cast<u8>(LP(o + 8)[static_cast<u64>(cp)]);
    if (t != 3) return 0;
    if (cp - L<u32>(o + 0x14) < L<u32>(o + 0x18)) return static_cast<u8>(o[0x1c]);
    const u8* p = reinterpret_cast<const u8*>(LP(o + 8));
    const u8* end = p + L<u32>(o + 0x10);
    u32 first = (static_cast<u32>(p[0]) << 8) | p[1];
    p += 2;
    do {
        if (cp < first) return 0;
        const u8 cls = p[0];
        const u32 nxt = (static_cast<u32>(p[1]) << 8) | p[2];
        p += 3;
        if (cp < nxt) {
            S<u32>(o + 0x18, nxt - first);
            S<u32>(o + 0x14, first);
            o[0x1c] = static_cast<char>(cls);
            return cls;
        }
        first = nxt;
    } while (p < end);
    return 0;
}

void n_d8f4d0(const char* o) {
    char* s = LP(o + 0x28);
    if (!s) return;
    const std::uint16_t cnt = L<std::uint16_t>(s);
    std::int32_t base = 0;
    if (static_cast<std::int16_t>(cnt) > 1) {
        const std::int32_t k = static_cast<std::int16_t>(cnt) - 2;
        base = L<std::int16_t>(LP(s + 0x18) + static_cast<std::int64_t>(k) * 2) + 1;
    }
    std::uint16_t m = L<std::uint16_t>(s + 2);
    if (static_cast<std::int16_t>(m) > 1) {
        const char* a = LP(s + 8);
        const std::int64_t mm = static_cast<std::int16_t>(m);
        const char* p = a + static_cast<std::int64_t>(base) * 8;
        if (L<u32>(p) == L<u32>(a + mm * 8 - 8) && L<u32>(p + 4) == L<u32>(a + mm * 8 - 4) &&
            static_cast<u8>(LP(s + 0x10)[mm - 1]) == 1) {
            m--;
            S<std::uint16_t>(s + 2, m);
        }
    }
    if (static_cast<std::int16_t>(cnt) <= 0) return;
    std::int32_t j = L<std::int16_t>(s + 2);
    if (base == j - 1) {
        S<std::uint16_t>(s, static_cast<std::uint16_t>(cnt - 1));
        S<std::uint16_t>(s + 2, static_cast<std::uint16_t>(j - 1));
    } else {
        const std::int32_t k = static_cast<std::int16_t>(cnt) - 1;
        S<std::uint16_t>(LP(s + 0x18) + static_cast<std::int64_t>(k) * 2, static_cast<std::uint16_t>(j - 1));
    }
}

void n_d943d0(char* s) {
    std::int64_t len = 0;
    while (s[len]) len++;
    std::int32_t n = static_cast<std::int32_t>(len) + 1;
    u8 ok = 1;
    auto up = [s](int k) { return static_cast<u8>(static_cast<u8>(s[k]) - 0x41) <= 0x19; };
    while (n >= 7 && s[6] == 0x2b) {
        for (int k = 0; k < 5; k++)
            if (!up(k)) ok = 0;
        if (!up(5)) break;
        if (!ok) break;
        const std::int64_t c = n;
        if (c > 7)
            for (std::int64_t i = 0; i < c - 7; i++) s[i] = s[i + 7];
        n -= 7;
    }
}

void n_d942f0(char* s, const char* suf) {
    std::int64_t a = 0, b = 0;
    while (s[a]) a++;
    while (suf[b]) b++;
    const std::int32_t len = static_cast<std::int32_t>(a), sl = static_cast<std::int32_t>(b);
    if (len <= sl) return;
    std::int32_t k = 1;
    for (std::int64_t i = 1; i <= sl; i++) {
        if (s[len - i] != suf[sl - i]) break;
        k++;
    }
    if (k <= sl) return;
    std::int32_t e = len - sl - 1;
    if (e <= 0) return;
    char* p = s + e;
    do {
        const u8 c = static_cast<u8>(static_cast<u8>(*p) - 0x20);
        if (c > 0x3f || !((0x8000000000002801ull >> c) & 1)) break;
        p--;
        e--;
    } while (p - s > 0);
    if (e <= 0) return;
    e++;
    s[e] = 0;
}

const char* n_bafae0(const char* a, const char* b, const char* c, const char* fl) {
    const u8 d = static_cast<u8>(*fl);
    auto key = [](const char* x) { return L<u32>(LP(LP(x) + 0x10) + 0x40); };
    const u32 ka = key(a), kb = key(b), kc = key(c);
    auto lt = [d](u32 x, u32 y) { return d ? x < y : y < x; };
    if (lt(ka, kb)) {
        if (lt(kb, kc)) return b;
        return lt(ka, kc) ? c : a;
    }
    if (lt(ka, kc)) return a;
    return lt(kb, kc) ? c : b;
}

// ---- setups lote 2 ----
void set_url(Rng& r, char* p) {
    const int n = rn(r, 7);
    static const char* const w[] = {"http", "https", "HTTP", "hTtPs"};
    if (r.g() % 2) { std::strcpy(p, w[rn(r, 4)]); if (r.g() % 4 == 0) p[rn(r, 4)] = 'x'; return; }
    for (int i = 0; i < n; i++) p[i] = "htpsHT"[rn(r, 6)];
    p[n] = 0;
}
void set_stream(Rng& r, char* m) {
    wq(m, 0, P(R2));
    wd(m, 8, 1 + rn(r, 2));
    wd(m, 0xc, 1 + rn(r, 32));
    wd(m, 0x14, static_cast<u32>(rn(r, 58) - 1));
}

// obj deslocado p/ campos > kBuf: buffer lateral por lado (d7c730/d7c5f0)

// ---- lote 3 ----
void n_b75380(char* o, const u8* src, u64 n) {
    u64 w = L<u64>(o + 0x20) + L<u64>(o + 0x10);
    const u64 lim = L<u64>(o + 0x18) + L<u64>(o + 0x10);
    for (u64 i = 0; i < n; i++) {
        const u8 c = src[i];
        if (!c) break;
        if (w < lim) { *reinterpret_cast<u8*>(w) = c; w++; }
    }
    S<u64>(o + 0x20, w - L<u64>(o + 0x10));
}
void list_ctor8(char* o) {
    for (int b : {0, 0x20, 0x40, 0x60, 0x80, 0xa8}) {
        S<u64>(o + b, 8);
        S<u64>(o + b + 0x10, 0);
        S<u64>(o + b + 8, 0);
        S<u32>(o + b + 0x18, 0x3f800000);
    }
    S<u64>(o + 0xa0, 0);
}
char* n_ae37a0(char* o) { list_ctor8(o); return o; }
u64 n_ae22b0(const char* m, const char* kp) {
    char* b = LP(m + 8);
    if (!b) return 0;
    const char* str = LP(kp + 8);
    const u64 h = hash5(str);
    const u64 key = L<u64>(kp);
    const u64 i = (key * 0xffff + h) & (L<u64>(m) - 1);
    char* link = b + i * 8;
    char* node = LP(link);
    while (node) {
        if (key == L<u64>(node + 8) && str_eq(LP(node + 0x10), str)) break;
        link = node;
        node = LP(node);
    }
    const u64 r = L<u64>(link);
    return r ? r + 0x18 : 0;
}

// hex-ASCII -> bytes (tabela .rdata 0x1411c3690: 0-9, A-Z/a-z = 10..35, resto -1)
std::int32_t alnum_val(u32 c) {
    if (c >= '0' && c <= '9') return static_cast<std::int32_t>(c - '0');
    if (c >= 'A' && c <= 'Z') return static_cast<std::int32_t>(c - 'A' + 10);
    if (c >= 'a' && c <= 'z') return static_cast<std::int32_t>(c - 'a' + 10);
    return -1;
}
u32 n_da0ab0(char** sp, const char* end, char* dst, u64 n) {
    const char* src = *sp;
    n += n;
    u32 i = 0, out = 0, acc = 1;
    if (!(src < end)) return 0;
    const u64 avail = static_cast<u32>(static_cast<u32>(end_de(end)) - static_cast<u32>(end_de(src)));
    if (n > avail) n = avail;
    if (n) {
        do {
            const u32 c = static_cast<u8>(src[i]);
            if (!(c <= 0x20 && ((0x100003601ull >> c) & 1))) {
                if (c >= 0x80) break;
                const std::int32_t v = alnum_val(c);
                if (static_cast<u32>(v) >= 0x10) break;
                acc = (acc << 4) | static_cast<u32>(v);
                if (acc & 0x100) { dst[out++] = static_cast<char>(acc); acc = 1; }
            }
            i++;
        } while (i < n);
        if (acc != 1) dst[out++] = static_cast<char>(static_cast<u8>(acc << 4));
    }
    S<u64>(sp, end_de(src + i));
    return out;
}

// sift-down de heap (estilo zlib pqdownheap)
void n_c2ad60(char* o, const char* freq, std::int32_t k0) {
    const std::int32_t len0 = L<std::int32_t>(o + 0x149c);
    std::int64_t k = k0;
    const std::int64_t v = L<std::int32_t>(o + k * 4 + 0xba8);
    std::int32_t j = static_cast<std::int32_t>(static_cast<u32>(k) * 2);
    auto f = [freq](std::int64_t i) { return L<std::uint16_t>(freq + i * 4); };
    auto d = [o](std::int64_t i) { return static_cast<u8>(o[i + 0x14a4]); };
    std::int32_t len = len0;
    while (j <= len) {
        if (j < len) {
            const std::int64_t a = L<std::int32_t>(o + static_cast<std::int64_t>(j) * 4 + 0xba8);
            const std::int64_t b = L<std::int32_t>(o + static_cast<std::int64_t>(j) * 4 + 0xbac);
            if (f(b) < f(a) || (f(b) == f(a) && d(b) <= d(a))) j++;
        }
        const std::int32_t c = L<std::int32_t>(o + static_cast<std::int64_t>(j) * 4 + 0xba8);
        if (f(v) < f(c) || (f(v) == f(c) && d(v) <= d(c))) break;
        S<std::int32_t>(o + k * 4 + 0xba8, c);
        k = j;
        j = static_cast<std::int32_t>(static_cast<u32>(j) * 2);
        len = L<std::int32_t>(o + 0x149c);
    }
    S<std::int32_t>(o + k * 4 + 0xba8, static_cast<std::int32_t>(v));
}

// mediana de 3; flag@+0x10 = menor que tudo, chave u32@+4
const char* n_bb74d0(const char* a, const char* b, const char* c) {
    auto lt = [](const char* x, const char* y) {
        const bool fx = x[0x10] != 0, fy = y[0x10] != 0;
        if (fx != fy) return fx;
        return L<u32>(x + 4) < L<u32>(y + 4);
    };
    if (lt(a, b)) {
        if (lt(b, c)) return b;
        return lt(a, c) ? c : a;
    }
    if (lt(a, c)) return a;
    return lt(b, c) ? c : b;
}

void n_d97420(char* st, const u8* src, const u8* end) {
    std::int32_t bits = L<std::int32_t>(st + 0x14);
    u32 acc = 0, low = 0;
    std::int32_t row = L<std::int32_t>(st + 0xc);
    std::int32_t run = 0;
    char* d = LP(st);
    u32 hi = 1, mask = 0x80, need = 1;
    if (bits <= 0) return;
    do {
        if (need) {
            do {
                if (hi) {
                    if (src >= end) break;
                    low = *src++;
                    run = static_cast<std::int32_t>(low >> 4);
                    low &= 0xf;
                    hi = 0;
                } else {
                    hi = 1;
                    run = static_cast<std::int32_t>(low);
                }
            } while (run == 0);
        }
        if (hi) acc |= mask;
        mask >>= 1;
        if (--row > 0) {
            if (!mask) {
                *d = static_cast<char>(acc);
                acc = 0;
                d++;
                mask = 0x80;
            }
        } else {
            *d = static_cast<char>(acc);
            S<u64>(st, L<u64>(st) + static_cast<std::int64_t>(L<std::int32_t>(st + 8)));
            row = L<std::int32_t>(st + 0xc);
            acc = 0;
            d = LP(st);
            mask = 0x80;
        }
        run--;
        need = run <= 0;
        bits--;
    } while (bits > 0);
    if (mask != 0x80) *d = static_cast<char>(acc);
}

// CORDIC vetorização (atan .rdata 0x1411be670)
void n_d72940(char* v) {
    static const u32 tab[22] = {0x1a90a7, 0xe0947, 0x72001, 0x3938b, 0x1ca38, 0xe52a, 0x7297, 0x394c,
        0x1ca6, 0xe53, 0x729, 0x395, 0x1ca, 0xe5, 0x73, 0x39, 0x1d, 0xe, 0x7, 0x4, 0x2, 0x1};
    using i32 = std::int32_t;
    auto neg = [](i32 a) { return static_cast<i32>(0u - static_cast<u32>(a)); };
    auto add = [](i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) + static_cast<u32>(b)); };
    auto sub = [](i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) - static_cast<u32>(b)); };
    const i32 x0 = L<i32>(v), y0 = L<i32>(v + 4);
    i32 x, y;
    u32 ang;
    if (y0 > x0) {
        if (y0 > neg(x0)) { x = y0; y = neg(x0); ang = 0x5a0000; }
        else { x = neg(x0); y = neg(y0); ang = y0 > 0 ? 0xb40000u : 0xff4c0000u; }
    } else {
        if (y0 >= neg(x0)) { x = x0; y = y0; ang = 0; }
        else { x = neg(y0); y = x0; ang = 0xffa60000u; }
    }
    i32 r = 1;
    for (int i = 1; i < 0x17; i++) {
        i32 nx;
        if (y > 0) {
            nx = add(add(r, y) >> i, x);
            y = sub(y, add(r, x) >> i);
            ang += tab[i - 1];
        } else {
            nx = sub(x, add(r, y) >> i);
            y = add(y, add(r, x) >> i);
            ang -= tab[i - 1];
        }
        r = add(r, r);
        x = nx;
    }
    S<i32>(v, x);
    u32 out;
    if (static_cast<i32>(ang) >= 0) out = (ang + 0x10) & 0xffffffe0u;
    else out = 0u - ((0x10u - ang) & 0xffffffe0u);
    S<u32>(v + 4, out);
}

void str_member(char* o, int len, int ptr, int cap, int buf) {
    S<u64>(o + len, 0);
    S<u64>(o + ptr, end_de(o + buf));
    S<u64>(o + cap, 0x800000000000000full);
    o[buf] = 0;
}
char* n_b3c4b0(char* o) {
    S<u64>(o + 8, 0);
    S<u64>(o, end_de(o + 0x18));
    const u64 c = (L<u64>(o + 0x10) & 0x800000000000000full) | 0xf | 0x8000000000000000ull;
    S<u64>(o + 0x10, c);
    o[0x18] = 0;
    str_member(o, 0x30, 0x28, 0x38, 0x40);
    str_member(o, 0x58, 0x50, 0x60, 0x68);
    str_member(o, 0x80, 0x78, 0x88, 0x90);
    str_member(o, 0xa8, 0xa0, 0xb0, 0xb8);
    for (int k = 0xc8; k <= 0x120; k += 8) S<u64>(o + k, 0);
    return o;
}
char* n_b22160(char* o) {
    S<u64>(o, 1);
    str_member(o, 0x10, 8, 0x18, 0x20);
    for (int b = 0x30; b <= 0x148; b += 0x28) str_member(o, b + 8, b, b + 0x10, b + 0x18);
    o[0x170] = 0;
    return o;
}

char* n_beb6c0(char* o, u64 k1, u64 k2, u32 ver, u8* found, const char* skip) {
    u64 best_age = 0;
    char* best = nullptr;
    *found = 0;
    const u32 n = L<u32>(o + 8);
    if (n) {
        char* arr = LP(o + 0x28);
        u32 i = 0;
        do {
            char* e = arr + static_cast<u64>(i) * 0x70;
            if (!e[0x2d] && L<u64>(e + 8) == k1 && L<u64>(e + 0x10) == k2 &&
                (L<u32>(e + 0x28) >= ver || e[0x2e])) {
                *found = e[0x2e] == 0;
                best = e;
                break;
            }
            if (!e[0x2e] && e != skip) {
                const u64 age = L<u64>(o + 0x20) - L<u64>(e + 0x20);
                if (age > best_age || !best) { best_age = age; best = e; }
            }
            i++;
        } while (i < n);
    }
    if (best) {
        const u64 t = L<u64>(o + 0x20) + 1;
        S<u64>(o + 0x20, t);
        S<u64>(best + 0x20, t);
    }
    return best;
}

int n_d31ed0(char* o, char* h, char** out) {
    const std::int64_t n = L<std::int32_t>(o + 0x5f0);
    std::int32_t idx = 0;
    char* arr = nullptr;
    bool ok = false;
    if (n > 0) {
        arr = LP(o + 0x5f8);
        std::int64_t i = 0;
        do {
            if (!arr[i * 0xc8 + 0x1c]) { ok = true; break; }
            idx++;
            i++;
        } while (i < n);
    }
    if (!ok) return 0x1c;
    char* e = arr + static_cast<std::int64_t>(idx) * 0xc8;
    char* head = h + 8;
    e[0x1c] = 1;
    char* first = LP(head);
    S<u64>(e + 8, end_de(head));
    S<u64>(e, end_de(first));
    S<u64>(first + 8, end_de(e));
    S<u64>(LP(e + 8), end_de(e));
    e[0x3b] = 0;
    S<u64>(e + 0x64, 0);
    S<u32>(e + 0x70, 0x40);
    S<u32>(e + 0x6c, 0x400000);
    S<u32>(e + 0x74, 0);
    e[0x78] = 0;
    S<u64>(e + 0x7c, 0);
    S<u32>(e + 0x88, 0x80);
    S<u32>(e + 0x84, 0x800000);
    S<u32>(e + 0x8c, 0);
    e[0x90] = 0;
    S<u64>(e + 0x94, 0);
    S<u64>(e + 0x9c, 0);
    S<u32>(e + 0xa4, 0);
    e[0xa8] = 0;
    S<u32>(e + 0xb0, 0x400);
    if (out) S<u64>(out, end_de(e));
    return 0;
}

int n_d23630(const char* o, const char* fmt, u32 off, u32 len, u64* p1, u64* p2, u32* n1, u32* n2) {
    const u32 t = L<u32>(fmt + 0x18);
    u64 total = L<u32>(fmt + 0x24);
    static const u32 bits[6] = {0, 8, 16, 24, 32, 32};
    if (t >= 1 && t <= 5) total = (total * bits[t]) >> 3;
    const u32 cap = static_cast<u32>(total) * L<u32>(fmt + 0x20);
    if (len > cap) len = cap;
    if (off >= cap) {
        S<u64>(p2, 0); S<u64>(p1, 0); S<u32>(n2, 0); S<u32>(n1, 0);
        return 0x1f;
    }
    const u32 end = len + off;
    S<u64>(p1, static_cast<u64>(off) + L<u64>(o + 0x388));
    u64 second = 0;
    if (end <= cap) {
        S<u32>(n1, len);
        len = 0;
    } else {
        S<u32>(n1, cap - off);
        len = len - cap + off;
        second = L<u64>(o + 0x388);
    }
    S<u64>(p2, second);
    S<u32>(n2, len);
    return 0;
}

const u8* n_c6e1e0(char* out, const u8* p, const u8* end) {
    if (!p || !end || p >= end || !*p) return nullptr;
    if (static_cast<u64>(end - p) > 0x40000) return nullptr;
    S<u64>(out, end_de(p));
    const u8 b = *p++;
    const u8 cons = (b >> 5) & 1;
    out[0x1a] = static_cast<char>(cons);
    out[0x18] = static_cast<char>(b >> 6);
    const u8 tag = b & 0x1f;
    if (tag == 0x1f) return nullptr;
    out[0x19] = static_cast<char>(tag);
    if (p >= end) return nullptr;
    u8 l = *p++;
    u64 len = l;
    if (static_cast<std::int8_t>(l) < 0) {
        l &= 0x7f;
        if (!l) {
            if (!cons) return nullptr;
            S<u64>(out + 8, end_de(p));
            if (p >= end) return nullptr;
            while (*p) {
                char tmp[0x20];
                const u8* r = n_c6e1e0(tmp, p, end);
                if (!r) return nullptr;
                p = r;
                if (!(p < end)) return nullptr;
            }
            S<u64>(out + 0x10, end_de(p));
            return p + 1;
        }
        if (l > static_cast<u64>(end - p)) return nullptr;
        len = 0;
        do {
            if (len & 0xff000000ull) return nullptr;
            len = (len << 8) | *p++;
        } while (--l);
    }
    if (len > static_cast<u64>(end - p)) return nullptr;
    S<u64>(out + 8, end_de(p));
    p += len;
    S<u64>(out + 0x10, end_de(p));
    return p;
}

void run(long N, u64 seed) {
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140b7fb30ull));
        roda("b7fb30", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R0))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b7fb30(m+R0))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140bff700ull));
        roda("bff700", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R0))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_bff700(m+R0))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140b55620ull));
        roda("b55620", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R0))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b55620(m+R0))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, u8)>(ar.at(0x140b55660ull));
        roda("b55660", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R0, L<u8>(m+0x100)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b55660(m+R0, L<u8>(m+0x100)))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, u64, u64)>(ar.at(0x140b555e0ull));
        roda("b555e0", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R0, 0, L<u64>(m+0x100)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b555e0(m+R0, L<u64>(m+0x100)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, u64, char*, u64)>(ar.at(0x140b59ce0ull));
        roda("b59ce0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(R1)); wq(m,R1+0x1c0-0x100,0); wq(m,0,P(0x10)); wq(m,0x10+0x1c0, r.g()%4 ? (u64)&st3 : 0); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<u64>(m+0x80), m+0x90, L<u64>(m+0xa0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b59ce0(m, L<u64>(m+0x80), m+0x90, L<u64>(m+0xa0)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, u64, u64, char*)>(ar.at(0x140b59c70ull));
        roda("b59c70", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(8)); wq(m,8+0x1e0, r.g()%4 ? (u64)&st3b : 0); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<u64>(m+0x80), L<u64>(m+0xa0), m+0x90))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b59c70(m, L<u64>(m+0x80), L<u64>(m+0xa0), m+0x90))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140beca70ull));
        roda("beca70", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(0x20)); wq(m,0x20+0x38,(u64)&st2); wq(m,R1,P(0x140+8*rn(r,4))); wq(m,R1+8,P(0x180+8*rn(r,4))); },
             [&](char* m) { arma(m); auto f = o; f(m, m+R1); return fim(m, 0); },
             [&](char* m) { arma(m); n_beca70(m, m+R1); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, int, u64)>(ar.at(0x140adbab0ull));
        roda("adbab0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_tree(r,m); wd(m,0x1f8,(u32)(rn(r,14)-5)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<int>(m+0x1f8), L<u8>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_adbab0(m, L<int>(m+0x1f8), L<u8>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, int, u64)>(ar.at(0x140adbb50ull));
        roda("adbb50", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_tree(r,m); wd(m,0x1f8,(u32)(rn(r,14)-5)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<int>(m+0x1f8), L<u32>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_adbb50(m, L<int>(m+0x1f8), L<u32>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, int, u64)>(ar.at(0x140adbbf0ull));
        roda("adbbf0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_tree(r,m); wd(m,0x1f8,(u32)(rn(r,14)-5)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<int>(m+0x1f8), L<u64>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_adbbf0(m, L<int>(m+0x1f8), L<u64>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, int, u64)>(ar.at(0x140adbc40ull));
        roda("adbc40", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_tree(r,m); wd(m,0x1f8,(u32)(rn(r,14)-5)); for(int i=1;i<=6;i++){ wq(m,0x40*i+0x20,P(0x1c0)); if(r.g()%2) m[0x40*i+0x2a]=(char)(r.g()%2?0x10:0x01);} wq(m,0x1c0,P(0x1d0)); wq(m,0x1d0+0x10,(u64)&st2); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<int>(m+0x1f8), L<u64>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_adbc40(m, L<int>(m+0x1f8), L<u64>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(u8*, u64, u64*)>(ar.at(0x140c5b860ull));
        roda("c5b860", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<32;i++) m[R1+i]=(char)(r.g()%3? (r.g()|0x80) : r.g()); wq(m,0x80,(u64)rn(r,13)); wq(m,0x88, r.g()%4?1:0); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f((u8*)m+R1, L<u64>(m+0x80), L<u64>(m+0x88)?(u64*)(m+0x90):nullptr))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_c5b860((u8*)m+R1, L<u64>(m+0x80), L<u64>(m+0x88)?(u64*)(m+0x90):nullptr))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140afa530ull));
        roda("afa530", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=1+rn(r,8); wd(m,0x1f0,n); for(int i=0;i<8;i++){ wq(m,8*i,P(0x100+0x30*rn(r,5))); } for(int i=0;i<5;i++){ wd(m,0x100+0x30*i+0x28,(u32)(rn(r,7)-3)); wd(m,0x100+0x30*i+4,(u32)(rn(r,7)-3)); } },
             [&](char* m) { arma(m); auto f = o; f(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_afa530(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140c0d300ull));
        roda("c0d300", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=1+rn(r,8); wd(m,0x1f0,n); for(int i=0;i<8;i++){ wq(m,8*i,P(0x100+0x30*rn(r,5))); } for(int i=0;i<5;i++){ wd(m,0x100+0x30*i+0x28,(u32)(rn(r,7)-3)); wd(m,0x100+0x30*i+4,(u32)(rn(r,7)-3)); } },
             [&](char* m) { arma(m); auto f = o; f(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_c0d300(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140c0d350ull));
        roda("c0d350", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=1+rn(r,8); wd(m,0x1f0,n); for(int i=0;i<8;i++){ wd(m,8*i,(u32)rn(r,4)-(r.g()%4==0)); wd(m,8*i+4,(u32)rn(r,4)-(r.g()%4==0)); } },
             [&](char* m) { arma(m); auto f = o; f(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_c0d350(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140ba3280ull));
        roda("ba3280", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=1+rn(r,8); wd(m,0x1f0,n); for(int i=0;i<8;i++){ wd(m,8*i,(u32)rn(r,4)-(r.g()%4==0)); wd(m,8*i+4,(u32)rn(r,4)-(r.g()%4==0)); } },
             [&](char* m) { arma(m); auto f = o; f(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_ba3280(m, m+8*L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*, char*)>(ar.at(0x140baf800ull));
        roda("baf800", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=1+rn(r,8); wd(m,0x1f0,n); for(int i=0;i<8;i++){ wq(m,8*i,P(0x100+0x18*rn(r,6))); } for(int i=0;i<6;i++){ wq(m,0x100+0x18*i+0x10,P(0x40+4*i)); wd(m,0x80+4*i,(u32)rn(r,5)); } m[0x60]=(char)(r.g()&1); },
             [&](char* m) { arma(m); auto f = o; f(m, m+8*L<int>(m+0x1f0), m+0x60); return fim(m, 0); },
             [&](char* m) { arma(m); n_baf800(m, m+8*L<int>(m+0x1f0), m+0x60); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, std::int64_t, std::int64_t, char*)>(ar.at(0x140afa690ull));
        roda("afa690", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<8;i++){ wq(m,8*i,P(0x100+0x30*rn(r,5))); } for(int i=0;i<5;i++){ wd(m,0x100+0x30*i+0x28,(u32)(rn(r,7)-3)); wd(m,0x100+0x30*i+4,(u32)(rn(r,7)-3)); } wq(m,0x80,P(0x100+0x30*rn(r,5))); wd(m,0x1f0,(u32)rn(r,8)); wd(m,0x1f4,(u32)rn(r,8)); },
             [&](char* m) { arma(m); auto f = o; f(m, L<int>(m+0x1f0), L<int>(m+0x1f4), m+0x80); return fim(m, 0); },
             [&](char* m) { arma(m); n_afa690(m, L<int>(m+0x1f0), L<int>(m+0x1f4), m+0x80); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, std::int64_t, std::int64_t, char*)>(ar.at(0x140c0d5e0ull));
        roda("c0d5e0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<8;i++){ wq(m,8*i,P(0x100+0x30*rn(r,5))); } for(int i=0;i<5;i++){ wd(m,0x100+0x30*i+0x28,(u32)(rn(r,7)-3)); wd(m,0x100+0x30*i+4,(u32)(rn(r,7)-3)); } wq(m,0x80,P(0x100+0x30*rn(r,5))); wd(m,0x1f0,(u32)rn(r,8)); wd(m,0x1f4,(u32)rn(r,8)); },
             [&](char* m) { arma(m); auto f = o; f(m, L<int>(m+0x1f0), L<int>(m+0x1f4), m+0x80); return fim(m, 0); },
             [&](char* m) { arma(m); n_c0d5e0(m, L<int>(m+0x1f0), L<int>(m+0x1f4), m+0x80); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, u32)>(ar.at(0x140bfa650ull));
        roda("bfa650", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=1+rn(r,8); wd(m,0x1f0,n); u32 st=(u32)rn(r,10); for(int i=0;i<=8;i++){ u32 len=(u32)rn(r,6); wd(m,12*i,st); wd(m,12*i+4,len); st+=len+(r.g()%8==0); } wd(m,0x1f4, L<u32>(m+4)+(u32)rn(r,30)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+12*L<int>(m+0x1f0), L<u32>(m+0x1f4)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_bfa650(m, m+12*L<int>(m+0x1f0), L<u32>(m+0x1f4)))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, u32*)>(ar.at(0x140da09f0ull));
        roda("da09f0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x18,(u32)rn(r,8)); wd(m,0x1c,(u32)rn(r,8)); wq(m,0x20,P(R2)); wd(m,R1,(u32)(rn(r,20)-1)); for(int i=0;i<20;i++) wh(m,R2+2*i,(std::uint16_t)(r.g()%3?0:r.g())); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, (u32*)(m+R1)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_da09f0(m, (u32*)(m+R1)))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, int, int, u8)>(ar.at(0x140d8f400ull));
        roda("d8f400", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x28,P(R1)); wq(m,R1+8,P(R2)); wq(m,R1+0x10,P(R1+0x40)); wq(m,8,P(0x40)); wq(m,0x40+0x90,P(0x60)); wd(m,0x98,(u32)rn(r,3)); wh(m,R1+2,(std::uint16_t)rn(r,8)); m[0x59]=(char)(r.g()%4?1:0); wd(m,0x1f0,r.w()); wd(m,0x1f4,r.w()); m[0x1f8]=(char)(r.g()&1); },
             [&](char* m) { arma(m); auto f = o; f(m, L<int>(m+0x1f0), L<int>(m+0x1f4), L<u8>(m+0x1f8)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d8f400(m, L<int>(m+0x1f0), L<int>(m+0x1f4), L<u8>(m+0x1f8)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, char*)>(ar.at(0x140bfb0b0ull));
        roda("bfb0b0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_map(r,m,16,8); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x60, m+0x40))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_bfb0b0(m, m+0x60, m+0x40))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, char*)>(ar.at(0x140baae60ull));
        roda("baae60", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_map(r,m,24,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x60, m+0x40))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_baae60(m, m+0x60, m+0x40))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, char*)>(ar.at(0x140baad40ull));
        roda("baad40", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_map(r,m,16,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x60, m+0x40))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_murmap<16>(m, m+0x60, m+0x40))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, char*)>(ar.at(0x140bae9e0ull));
        roda("bae9e0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_map(r,m,24,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x60, m+0x40))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_murmap<24>(m, m+0x60, m+0x40))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, char*)>(ar.at(0x140baadd0ull));
        roda("baadd0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_map(r,m,32,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x60, m+0x40))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_murmap<32>(m, m+0x60, m+0x40))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, char*)>(ar.at(0x140c491b0ull));
        roda("c491b0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_strs(r,m+R1,12); if(r.g()&1) std::memcpy(m+R2,m+R1,12); else set_strs(r,m+R2,12); wd(m,0,(u32)rn(r,8)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)((u32)f(L<u32>(m)==0||L<u32>(m)==2?nullptr:m+R1, L<u32>(m)==1||L<u32>(m)==2?nullptr:m+R2))); },
             [&](char* m) { arma(m); return fim(m, (u64)((u32)n_c491b0(L<u32>(m)==0||L<u32>(m)==2?nullptr:m+R1, L<u32>(m)==1||L<u32>(m)==2?nullptr:m+R2))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, int, u8*)>(ar.at(0x140ca6d90ull));
        roda("ca6d90", N, seed, [](Rng& r, char* m) { (void)r; (void)m; int n=rn(r,40); for(int i=0;i<n;i++) m[R1+i]=(char)(1+rn(r,255)); m[R1+n]=0; wd(m,0x1f0,(u32)(rn(r,90)-4)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<int>(m+0x1f0), (u8*)m+R1))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_ca6d90(m, L<int>(m+0x1f0), (u8*)m+R1))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*)>(ar.at(0x140c27db0ull));
        roda("c27db0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x68,P(R1)); wq(m,0x60,P(R2)); wd(m,0x74,1+rn(r,32)); wd(m,0x44,1+rn(r,32)); for(int i=R1;i<kBuf;i+=2) wh(m,i,(std::uint16_t)(r.g()&1? rn(r,64): r.g())); },
             [&](char* m) { arma(m); auto f = o; f(m); return fim(m, 0); },
             [&](char* m) { arma(m); n_c27db0(m); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u32, u32, u32)>(ar.at(0x140d80b20ull));
        roda("d80b20", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(R1)); wq(m,8,P(R2)); wd(m,0x40,rn(r,16)); wd(m,0x44,rn(r,16)); wd(m,0x48,rn(r,16)); if(r.g()%5==0) std::memcpy(m+R2,m+R1,0x80); },
             [&](char* m) { arma(m); auto f = o; f(m, L<u32>(m+0x40), L<u32>(m+0x44), L<u32>(m+0x48)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d80b20(m, L<u32>(m+0x40), L<u32>(m+0x44), L<u32>(m+0x48)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, u64)>(ar.at(0x140b7fb90ull));
        roda("b7fb90", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x1f0,(u64)rn(r,6)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R2, m+R1, L<u64>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b7fb90(m+R2, m+R1, L<u64>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*, char*)>(ar.at(0x140d76880ull));
        roda("d76880", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x1f0,rn(r,9)); wd(m,0x1f4,rn(r,9)); wd(m,0x1f8,rn(r,9)); if(r.g()%4==0) wd(m,0x30*L<u32>(m+0x1f8)+0x1c, L<u32>(m+0x30*L<u32>(m+0x1f8)+0x18)); },
             [&](char* m) { arma(m); auto f = o; f(m+0x30*L<u32>(m+0x1f0), m+0x30*L<u32>(m+0x1f4), m+0x30*L<u32>(m+0x1f8)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d76880(m+0x30*L<u32>(m+0x1f0), m+0x30*L<u32>(m+0x1f4), m+0x30*L<u32>(m+0x1f8)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*, u32, u32)>(ar.at(0x140d83390ull));
        roda("d83390", N, seed, [](Rng& r, char* m) { (void)r; (void)m; },
             [&](char* m) { arma(m); auto f = o; f(m, m+R2, L<u32>(m+0x1f0), L<u32>(m+0x1f4)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d83390(m, m+R2, L<u32>(m+0x1f0), L<u32>(m+0x1f4)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, int, int)>(ar.at(0x140d7d5e0ull));
        roda("d7d5e0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x40,(u32)((r.g()%4?1+rn(r,100):2+rn(r,1000000)) * (r.g()%8==0?-1:1))); wd(m,0x1f0,(u32)(rn(r,400)-200)); wd(m,0x1f4,r.g()&1?(u32)(rn(r,400)-200):r.w()); if(L<int>(m+0x40)==-1) wd(m,0x40,7); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)((u32)f(m-0x280, L<int>(m+0x1f0), L<int>(m+0x1f4)))); },
             [&](char* m) { arma(m); return fim(m, (u64)((u32)n_d7d5e0(m-0x280, L<int>(m+0x1f0), L<int>(m+0x1f4)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, char*)>(ar.at(0x140d6d380ull));
        roda("d6d380", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x14,rn(r,5)); for(int i=0;i<4;i++){ wq(m,0x18+8*i,P(R1+0x10*i)); wq(m,R1+0x10*i,P(R2+0x10*i)); wq(m,R2+0x10*i+8,P(0x1c0+8*i)); set_strs(r,m+0x1c0+8*i,4); } set_strs(r,m+0x60,4); wd(m,0x70,rn(r,12)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(L<u32>(m+0x70)==0?nullptr:m, L<u32>(m+0x70)==1?nullptr:m+0x60))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d6d380(L<u32>(m+0x70)==0?nullptr:m, L<u32>(m+0x70)==1?nullptr:m+0x60))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, char*)>(ar.at(0x140d84b30ull));
        roda("d84b30", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x38,(u32)(rn(r,8)-1)); wq(m,0x40,P(R1)); for(int i=0;i<8;i++){ wq(m,R1+8*i,P(R2+8*i)); set_strs(r,m+R2+8*i,4);} set_strs(r,m+0x60,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x200, m+0x60))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d84b30(m-0x200, m+0x60))); });
    }
    {
        auto o = reinterpret_cast<const char*(MS*)(char*, char*, char*)>(ar.at(0x140ba32f0ull));
        roda("ba32f0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<24;i++) wd(m,4*i,(u32)rn(r,3)-(r.g()%5==0)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x10, m+0x20))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_ba32f0(m, m+0x10, m+0x20))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, int)>(ar.at(0x140d3d810ull));
        roda("d3d810", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x80,rn(r,6)); wd(m,8,r.g()%6?1:0); wd(m,0x40,rn(r,7)); wq(m,0x60,P(R1)); wd(m,0x1f0,(u32)(rn(r,12)-3)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<int>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d3d810(m, L<int>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140b1dbf0ull));
        roda("b1dbf0", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b1dbf0(m))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, u64*)>(ar.at(0x140d64aa0ull));
        roda("d64aa0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(0x40)); wd(m,0x44,(u32)(rn(r,9)-1)); wq(m,8,P(R1)); wq(m,0x10,P(R2)); wd(m,0x1c,(u32)(rn(r,12)-1)); wd(m,0x20,(u32)(rn(r,12)-2)); wd(m,0x70,rn(r,4)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)((u32)f(m, L<u32>(m+0x70)?(u64*)(m+0x60):nullptr))); },
             [&](char* m) { arma(m); return fim(m, (u64)((u32)n_d64aa0(m, L<u32>(m+0x70)?(u64*)(m+0x60):nullptr))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u32*)>(ar.at(0x140d7c730ull));
        auto lado = [](char* m, auto fn) {
            static char big[0x400];
            std::memset(big, 0, sizeof big);
            std::memcpy(big, m, 0x100);
            arma(m);
            S<u64>(big + 0x208, end_de(m + R1));
            S<u32>(big + 0x210, L<u32>(m + 0x1f0));
            big[0x218] = m[0x1f4];
            fn(big, reinterpret_cast<u32*>(m + R2));
            u64 h = fim(m, 0);
            for (int i = 0; i < 0x100; i++) h = (h ^ static_cast<u8>(big[i])) * 0x100000001b3ull;
            return h;
        };
        roda("d7c730", N, seed,
             [](Rng& r, char* m) {
                 const u32 base = r.w();
                 wd(m, 0x1c, base); wd(m, 0x20, base + static_cast<u32>(rn(r, 24)) - 2);
                 wd(m, 0x1f0, static_cast<u32>(rn(r, 32)));
                 m[0x1f4] = static_cast<char>(0xaf + rn(r, 24));
             },
             [&](char* m) { return lado(m, [&](char* a, u32* b) { o(a, b); }); },
             [&](char* m) { return lado(m, [](char* a, u32* b) { n_d7c730(a, b); }); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, u32, u32)>(ar.at(0x140d82350ull));
        roda("d82350", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x3d0-0x390,r.g()); wd(m,0x3dc-0x390,rn(r,16)); wd(m,0x3e0-0x390,rn(r,20)); wq(m,0x3e8-0x390,P(R1)); for(int i=0;i<16;i++) m[R1+i]=(char)rn(r,8); wd(m,0x1f0,rn(r,10)); wd(m,0x1f4,(u32)(rn(r,24)-3)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x390, L<u32>(m+0x1f0), L<u32>(m+0x1f4)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d82350(m-0x390, L<u32>(m+0x1f0), L<u32>(m+0x1f4)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*)>(ar.at(0x140baddf0ull));
        roda("baddf0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_url(r,m+R1); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m+R1))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_baddf0(m+R1))); });
    }
    {
        auto o = reinterpret_cast<u8(MS*)(char*)>(ar.at(0x140bade80ull));
        roda("bade80", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_url(r,m+R1); if(r.g()%8==0) m[R1]=0; wd(m,0,rn(r,8)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)((u8)f(L<u32>(m)?m+R1:nullptr))); },
             [&](char* m) { arma(m); return fim(m, (u64)((u8)n_bade80(L<u32>(m)?m+R1:nullptr))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*)>(ar.at(0x140d976f0ull));
        roda("d976f0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x28,P(R1)); m[0x30]=(char)(r.g()%4?1:0); wh(m,R1+0x60,rn(r,6)); wh(m,R1+0x62,1+rn(r,8)); wq(m,R1+0x68,P(R2)); wq(m,R1+0x78,P(0x80)); for(int i=0;i<8;i++){ wd(m,R2+8*i,rn(r,2)); wd(m,R2+8*i+4,rn(r,2)); wh(m,0x80+2*i,rn(r,8)); } },
             [&](char* m) { arma(m); auto f = o; f(m); return fim(m, 0); },
             [&](char* m) { arma(m); n_d976f0(m); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<std::uint16_t(MS*)(char*)>(ar.at(0x140d59de0ull));
        roda("d59de0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(R1)); wd(m,0x14,rn(r,8)); wd(m,0x18,r.g()%8?rn(r,48):0); wd(m,0x1c,r.g()&0xffff); wd(m,0x20,rn(r,40)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d59de0(m))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, char*, char*)>(ar.at(0x140b7cdc0ull));
        roda("b7cdc0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_map(r,m,16,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x60, m+0x40))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b7cdc0(m, m+0x60, m+0x40))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, u32, u32, u64*, u64*, u32*, u32*)>(ar.at(0x140d069b0ull));
        roda("d069b0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x320-0x300,1+rn(r,64)); wd(m,0x1f0,r.g()%2?rn(r,500):r.w()); wd(m,0x1f4,rn(r,100)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x300, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(ring(m-0x300, 0x320, 0x328, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, u32, u32, u64*, u64*, u32*, u32*)>(ar.at(0x140d07190ull));
        roda("d07190", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x428-0x300,1+rn(r,64)); wd(m,0x1f0,r.g()%2?rn(r,500):r.w()); wd(m,0x1f4,rn(r,100)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x300, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(ring(m-0x300, 0x428, 0x420, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, u32, u32, u64*, u64*, u32*, u32*)>(ar.at(0x140d270e0ull));
        roda("d270e0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x36c-0x300,1+rn(r,64)); wd(m,0x1f0,r.g()%2?rn(r,500):r.w()); wd(m,0x1f4,rn(r,100)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x300, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(ring(m-0x300, 0x36c, 0x328, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, u64, u32, u32, u64*, u64*, u32*, u32*)>(ar.at(0x140d27450ull));
        roda("d27450", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0xc0,rn(r,5)); wd(m,0x1f0,r.g()%8?rn(r,500):r.w()); wd(m,0x1f4,r.g()%8?rn(r,500):r.w()); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x1a00, 0, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d27450(m-0x1a00, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, u64, u8*, u64, int)>(ar.at(0x140c1d8b0ull));
        roda("c1d8b0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x1f0,rn(r,80)); wd(m,0x1f4,rn(r,45)); wd(m,0x1f8,rn(r,3)); wd(m,0x1ec,rn(r,10)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(L<u32>(m+0x1ec)?m:nullptr, L<u32>(m+0x1f0), (u8*)m+R1, L<u32>(m+0x1f4), L<int>(m+0x1f8)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_c1d8b0(L<u32>(m+0x1ec)?m:nullptr, L<u32>(m+0x1f0), (u8*)m+R1, L<u32>(m+0x1f4), L<int>(m+0x1f8)))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, u32*)>(ar.at(0x140d9c4f0ull));
        roda("d9c4f0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x18,rn(r,9)); wq(m,0x20,P(R2)); u32 k=rn(r,3); for(int i=0;i<12;i++){ wd(m,R2+8*i,k); k+=1+rn(r,3);} wd(m,R1,r.g()%6?(u32)(rn(r,30)-2):r.w()); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, (u32*)(m+R1)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d9c4f0(m, (u32*)(m+R1)))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, u32*)>(ar.at(0x140d96840ull));
        roda("d96840", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x18,rn(r,8)); wq(m,0x20,P(R2)); u32 k=rn(r,3); for(int i=0;i<8;i++){ wd(m,R2+16*i,k); k+=1+rn(r,3);} wd(m,R1,(u32)(rn(r,20)-2)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, (u32*)(m+R1)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d96840(m, (u32*)(m+R1)))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char**, char*, char*, u64, std::uint16_t*)>(ar.at(0x140da0b90ull));
        roda("da0b90", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(R1)); wd(m,0x1f0,rn(r,48)-4); wd(m,0x1f4,rn(r,48)); wh(m,0x60,r.g()); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f((char**)m, m+R1+L<int>(m+0x1f0), m+R2, L<u32>(m+0x1f4), (std::uint16_t*)(m+0x60)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_da0b90((char**)m, m+R1+L<int>(m+0x1f0), m+R2, L<u32>(m+0x1f4), (std::uint16_t*)(m+0x60)))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*)>(ar.at(0x140c044f0ull));
        roda("c044f0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x60,rn(r,10)); wq(m,0x58,P(R1)); wq(m,0x68,P(0)); wd(m,0x70,rn(r,2)); for(int i=0;i<10;i++){ std::memset(m+R1+0x12*i,0,9); m[R1+0x12*i]=(char)rn(r,2); m[R1+0x12*i+8]=(char)rn(r,2);} for(int i=0;i<21;i++){ if(i*0x18+0x18<=0x58 || i*0x18>=0x78){ if(r.g()%12==0) wd(m,0x18*i,0); m[0x18*i+0x16]=(char)rn(r,5);} } },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_c044f0(m))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u32*)>(ar.at(0x140d7c5f0ull));
        auto lado = [](char* m, auto fn) {
            static char big[0x400];
            std::memset(big, 0, sizeof big);
            std::memcpy(big, m, 0x100);
            arma(m);
            S<u64>(big + 0x208, end_de(m + R1));
            S<u32>(big + 0x210, L<u32>(m + 0x1f0) & 31);
            fn(big, reinterpret_cast<u32*>(m + R2));
            u64 h = fim(m, 0);
            for (int i = 0; i < 0x100; i++) h = (h ^ static_cast<u8>(big[i])) * 0x100000001b3ull;
            return h;
        };
        roda("d7c5f0", N, seed,
             [](Rng& r, char* m) {
                 const u32 base = r.w();
                 wd(m, 0x1c, base); wd(m, 0x20, base + static_cast<u32>(rn(r, 34)) - 2);
                 wd(m, 0x1f0, static_cast<u32>(rn(r, 32)));
                 for (int i = 0; i < 0x50; i++) m[R1 + i] = static_cast<char>(rn(r, 32));
             },
             [&](char* m) { return lado(m, [&](char* a, u32* b) { o(a, b); }); },
             [&](char* m) { return lado(m, [](char* a, u32* b) { n_d7c5f0(a, b); }); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, char*)>(ar.at(0x140d9cd00ull));
        roda("d9cd00", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x1c,(u32)(rn(r,8)-1)); wq(m,0x20,P(R1)); for(int i=0;i<6;i++){ wq(m,R1+0x18*i,P(R2+0x40+8*i)); set_strs(r,m+R2+0x40+8*i,4);} set_strs(r,m+0x60,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x180, m+0x60))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d9cd00(m-0x180, m+0x60))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u8*, u8*)>(ar.at(0x140d97370ull));
        roda("d97370", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_stream(r,m); wd(m,0x1f0,rn(r,12)-1); },
             [&](char* m) { arma(m); auto f = o; f(m, (u8*)m+R1, (u8*)m+R1+L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d97370(m, (u8*)m+R1, (u8*)m+R1+L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u8*, u8*)>(ar.at(0x140d97510ull));
        roda("d97510", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_stream(r,m); for(int i=0;i<40;i++) m[R1+i]=(char)(r.g()%3?rn(r,10):0); wd(m,0x1f0,rn(r,32)); },
             [&](char* m) { arma(m); auto f = o; f(m, (u8*)m+R1, (u8*)m+R1+L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d97510(m, (u8*)m+R1, (u8*)m+R1+L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, char*)>(ar.at(0x140ae2200ull));
        roda("ae2200", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,1u<<rn(r,3)); wq(m,8,r.g()%16?P(0x40):0); for(int i=0;i<4;i++) wq(m,0x40+8*i,r.g()%4?P(R1+0x20*rn(r,4)):0); for(int i=0;i<4;i++){ int j=i+1+rn(r,2); wq(m,R1+0x20*i,j<4?P(R1+0x20*j):0); } for(int i=0;i<4;i++){ wq(m,R1+0x20*i+8,P(R2+8*i)); set_strs(r,m+R2+8*i,4);} wq(m,0x80,P(0x90)); set_strs(r,m+0x90,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x80))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_ae2200(m, m+0x80))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, char*)>(ar.at(0x140ae2490ull));
        roda("ae2490", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,1u<<rn(r,3)); wq(m,8,r.g()%16?P(0x40):0); for(int i=0;i<4;i++) wq(m,0x40+8*i,r.g()%4?P(R1+0x20*rn(r,4)):0); for(int i=0;i<4;i++){ int j=i+1+rn(r,2); wq(m,R1+0x20*i,j<4?P(R1+0x20*j):0); } for(int i=0;i<4;i++){ wq(m,R1+0x20*i+8,rn(r,3)); wq(m,R1+0x20*i+0x10,P(R2+8*i)); set_strs(r,m+R2+8*i,4);} wq(m,0x80,rn(r,3)); wq(m,0x88,P(0x90)); set_strs(r,m+0x90,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x80))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_ae2490(m, m+0x80))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, std::int64_t, std::int64_t, char*, char*)>(ar.at(0x140baffe0ull));
        roda("baffe0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<8;i++){ wq(m,8*i,P(0x100+0x18*rn(r,6))); } for(int i=0;i<6;i++){ wq(m,0x100+0x18*i+0x10,P(0x40+4*i)); wd(m,0x80+4*i,(u32)rn(r,5)); } m[0x60]=(char)(r.g()&1); wq(m,0x68,P(0x100+0x18*rn(r,6))); wd(m,0x1f0,rn(r,8)); wd(m,0x1f4,rn(r,8)); },
             [&](char* m) { arma(m); auto f = o; f(m, L<int>(m+0x1f0), L<int>(m+0x1f4), m+0x68, m+0x60); return fim(m, 0); },
             [&](char* m) { arma(m); n_baffe0(m, L<int>(m+0x1f0), L<int>(m+0x1f4), m+0x68, m+0x60); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140d6f0a0ull));
        roda("d6f0a0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wh(m,2,r.g()%10==0?0x8000|r.g():rn(r,9)); wq(m,8,P(R1)); wd(m,0x1f0,rn(r,10)); },
             [&](char* m) { arma(m); auto f = o; f(L<u32>(m+0x1f0)==0?nullptr:m, L<u32>(m+0x1f0)==1?nullptr:m+R2); return fim(m, 0); },
             [&](char* m) { arma(m); n_d6f0a0(L<u32>(m+0x1f0)==0?nullptr:m, L<u32>(m+0x1f0)==1?nullptr:m+R2); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<u8(MS*)(char*, u32)>(ar.at(0x140d91aa0ull));
        roda("d91aa0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; m[0]=(char)(r.g()%4==0?0:r.g()%8==0?1:3); wq(m,8,P(R1)); wd(m,0x10,rn(r,60)); wd(m,0x14,rn(r,200)); wd(m,0x18,rn(r,60)); u32 k=rn(r,40); for(int i=0;i<24;i++){ int at=R1+3*i; m[at]=(char)(k>>8); m[at+1]=(char)k; m[at+2]=(char)r.g(); k+=rn(r,30);} wd(m,0x1f0,rn(r,250)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<u32>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d91aa0(m, L<u32>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*)>(ar.at(0x140d8f4d0ull));
        roda("d8f4d0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x28,r.g()%8?P(R1):0); wh(m,R1,rn(r,7)-(r.g()%6==0)); wh(m,R1+2,1+rn(r,7)); wq(m,R1+8,P(R2)); wq(m,R1+0x10,P(0x80)); wq(m,R1+0x18,P(0xa0)); for(int i=0;i<8;i++){ wd(m,R2+8*i,rn(r,2)); wd(m,R2+8*i+4,0); m[0x80+i]=(char)rn(r,3); wh(m,0xa0+2*i,rn(r,7));} },
             [&](char* m) { arma(m); auto f = o; f(m); return fim(m, 0); },
             [&](char* m) { arma(m); n_d8f4d0(m); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*)>(ar.at(0x140d943d0ull));
        roda("d943d0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; { int p=R1; int g=rn(r,4); for(int i=0;i<g;i++){ for(int k=0;k<6;k++) m[p++]=(char)(r.g()%10==0?"a@[1"[rn(r,4)]:(char)(65+rn(r,26))); m[p++]=r.g()%8?43:65; } int t=rn(r,9); for(int k=0;k<t;k++) m[p++]=(char)(65+rn(r,30)); m[p]=0; } },
             [&](char* m) { arma(m); auto f = o; f(m+R1); return fim(m, 0); },
             [&](char* m) { arma(m); n_d943d0(m+R1); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140d942f0ull));
        roda("d942f0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; { int n=rn(r,20); for(int i=0;i<n;i++) m[R1+i]=" +-_ab"[rn(r,6)]; m[R1+n]=0; int q=rn(r,4); for(int i=0;i<q;i++) m[R2+i]="ab"[rn(r,2)]; m[R2+q]=0; if(n>q && r.g()%2) std::memcpy(m+R1+n-q,m+R2,q); } },
             [&](char* m) { arma(m); auto f = o; f(m+R1, m+R2); return fim(m, 0); },
             [&](char* m) { arma(m); n_d942f0(m+R1, m+R2); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<const char*(MS*)(char*, char*, char*, char*)>(ar.at(0x140bafae0ull));
        roda("bafae0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<3;i++){ wq(m,8*i,P(0x100+0x18*rn(r,6))); } for(int i=0;i<6;i++){ wq(m,0x100+0x18*i+0x10,P(0x40+4*i)); wd(m,0x80+4*i,(u32)rn(r,4)); } m[0x60]=(char)(r.g()&1); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+8, m+16, m+0x60))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_bafae0(m, m+8, m+16, m+0x60))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u8*, u64)>(ar.at(0x140b75380ull));
        roda("b75380", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0x10,P(R1)); wq(m,0x20,rn(r,20)); wq(m,0x18,rn(r,40)); for(int i=0;i<48;i++) m[R2+i]=(char)(r.g()%20?1+rn(r,255):0); wq(m,0x80,rn(r,40)); },
             [&](char* m) { arma(m); auto f = o; f(m, (u8*)m+R2, L<u64>(m+0x80)); return fim(m, 0); },
             [&](char* m) { arma(m); n_b75380(m, (u8*)m+R2, L<u64>(m+0x80)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140ae37a0ull));
        roda("ae37a0", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_ae37a0(m))); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(char*, char*)>(ar.at(0x140ae22b0ull));
        roda("ae22b0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,1u<<rn(r,3)); wq(m,8,r.g()%16?P(0x40):0); for(int i=0;i<4;i++) wq(m,0x40+8*i,r.g()%4?P(R1+0x20*rn(r,4)):0); for(int i=0;i<4;i++){ int j=i+1+rn(r,2); wq(m,R1+0x20*i,j<4?P(R1+0x20*j):0); } for(int i=0;i<4;i++){ wq(m,R1+0x20*i+8,rn(r,3)); wq(m,R1+0x20*i+0x10,P(R2+8*i)); set_strs(r,m+R2+8*i,4);} wq(m,0x80,rn(r,3)); wq(m,0x88,P(0x90)); set_strs(r,m+0x90,4); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x80))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_ae22b0(m, m+0x80))); });
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char**, char*, char*, u64)>(ar.at(0x140da0ab0ull));
        roda("da0ab0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wq(m,0,P(R1)); wd(m,0x1f0,rn(r,48)-4); wd(m,0x1f4,rn(r,24)); for(int i=0;i<48;i++) m[R1+i]=(char)(r.g()%25?"0123456789abcdefABCDEF \t\n\r"[rn(r,26)]:r.g()); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f((char**)m, m+R1+L<int>(m+0x1f0), m+R2, L<u32>(m+0x1f4)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_da0ab0((char**)m, m+R1+L<int>(m+0x1f0), m+R2, L<u32>(m+0x1f4)))); });
    }
    {
        auto o = reinterpret_cast<const char*(MS*)(char*, char*, char*)>(ar.at(0x140bb74d0ull));
        roda("bb74d0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; for(int i=0;i<3;i++){ m[0x40*i+0x10]=(char)(r.g()%3==0); wd(m,0x40*i+4,rn(r,4)-(r.g()%5==0)); } },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, m+0x40, m+0x80))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_bb74d0(m, m+0x40, m+0x80))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, u8*, u8*)>(ar.at(0x140d97420ull));
        roda("d97420", N, seed, [](Rng& r, char* m) { (void)r; (void)m; set_stream(r,m); for(int i=0;i<40;i++) m[R1+i]=(char)(r.g()%3?r.g()&0x33:0); wd(m,0x1f0,rn(r,32)); },
             [&](char* m) { arma(m); auto f = o; f(m, (u8*)m+R1, (u8*)m+R1+L<int>(m+0x1f0)); return fim(m, 0); },
             [&](char* m) { arma(m); n_d97420(m, (u8*)m+R1, (u8*)m+R1+L<int>(m+0x1f0)); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*)>(ar.at(0x140d72940ull));
        roda("d72940", N, seed, [](Rng& r, char* m) { (void)r; (void)m; if(r.g()&1){ wd(m,0,rn(r,200001)-100000); wd(m,4,rn(r,200001)-100000);} else if(r.g()&1){ wd(m,0,r.w()); wd(m,4,r.g()&1?L<u32>(m):0u-L<u32>(m)); } else { wd(m,0,r.w()); wd(m,4,r.w()); } },
             [&](char* m) { arma(m); auto f = o; f(m); return fim(m, 0); },
             [&](char* m) { arma(m); n_d72940(m); return fim(m, 0); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140b3c4b0ull));
        roda("b3c4b0", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b3c4b0(m))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*)>(ar.at(0x140b22160ull));
        roda("b22160", N, seed, [](Rng& r, char* m) { (void)r; (void)m;  },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_b22160(m))); });
    }
    {
        auto o = reinterpret_cast<char*(MS*)(char*, u64, u64, u32, u8*, const char*)>(ar.at(0x140beb6c0ull));
        roda("beb6c0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,8,rn(r,5)); wq(m,0x20,rn(r,20)); wq(m,0x28,P(0x40)); for(int i=0;i<4;i++){ char* e=m+0x40+0x70*i; e[0x2d]=(char)(r.g()%5==0); e[0x2e]=(char)(r.g()%4==0); S<u64>(e+8,rn(r,2)); S<u64>(e+0x10,rn(r,2)); S<u64>(e+0x20,rn(r,20)); S<u32>(e+0x28,rn(r,4)); } wd(m,0x30,rn(r,6)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<u32>(m+0x30)&1, L<u32>(m+0x30)>>1&1, L<u32>(m+0x34)&3, (u8*)(m+0x38), m+0x40+0x70*(L<u32>(m+0x30)%5%4)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_beb6c0(m, L<u32>(m+0x30)&1, L<u32>(m+0x30)>>1&1, L<u32>(m+0x34)&3, (u8*)(m+0x38), m+0x40+0x70*(L<u32>(m+0x30)%5%4)))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, char*, u64, char**)>(ar.at(0x140d31ed0ull));
        roda("d31ed0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x30,rn(r,4)-1); wq(m,0x38,P(0x40)); m[0x40+0x1c]=(char)(r.g()%2); m[0x108+0x1c]=(char)(r.g()%2); wq(m,0x1c8,P(0x1d8)); wd(m,0x1f8,rn(r,4)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x5c0, m+0x1c0, 0, L<u32>(m+0x1f8)?(char**)(m+0x1f0):nullptr))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d31ed0(m-0x5c0, m+0x1c0, L<u32>(m+0x1f8)?(char**)(m+0x1f0):nullptr))); });
    }
    {
        auto o = reinterpret_cast<int(MS*)(char*, char*, u32, u32, u64*, u64*, u32*, u32*)>(ar.at(0x140d23630ull));
        roda("d23630", N, seed, [](Rng& r, char* m) { (void)r; (void)m; wd(m,0x18,r.g()%8?rn(r,8):r.w()); wd(m,0x24,r.g()%6?rn(r,100):r.w()); wd(m,0x20,rn(r,5)); wd(m,0x1f0,r.g()%8?rn(r,300):r.w()); wd(m,0x1f4,r.g()%8?rn(r,300):r.w()); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m-0x300, m, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_d23630(m-0x300, m, L<u32>(m+0x1f0), L<u32>(m+0x1f4), (u64*)(m+0x100), (u64*)(m+0x108), (u32*)(m+0x110), (u32*)(m+0x118)))); });
    }
    {
        auto o = reinterpret_cast<const u8*(MS*)(char*, const u8*, const u8*)>(ar.at(0x140c6e1e0ull));
        roda("c6e1e0", N, seed, [](Rng& r, char* m) { (void)r; (void)m; { u8* p=(u8*)m+R1; for(int i=0;i<64;i++){ static const u8 v[]={0,0,0x30,0x80,0x81,0x82,0x02,0x01,0x05,0x1f,0x24,0x84}; p[i]=r.g()%8?v[r.g()%12]:(u8)r.g(); } } wd(m,0x1f0,rn(r,64)); wd(m,0x1f4,rn(r,12)); },
             [&](char* m) { arma(m); auto f = o; return fim(m, (u64)(f(m, L<u32>(m+0x1f4)==0?nullptr:(u8*)m+R1, L<u32>(m+0x1f4)==1?nullptr:(u8*)m+R1+L<u32>(m+0x1f0)))); },
             [&](char* m) { arma(m); return fim(m, (u64)(n_c6e1e0(m, L<u32>(m+0x1f4)==0?nullptr:(u8*)m+R1, L<u32>(m+0x1f4)==1?nullptr:(u8*)m+R1+L<u32>(m+0x1f0)))); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*, int)>(ar.at(0x140c2ad60ull));
        auto lado = [](char* m, auto fn) {
            static char big[0x1800];
            std::memset(big, 0, sizeof big);
            arma(m);
            std::memcpy(big + 0xba8, m, 0x80);
            S<u32>(big + 0x149c, L<u32>(m + 0x1f0));
            std::memcpy(big + 0x14a4, m + 0x80, 0x40);
            fn(big, m + R1, static_cast<int>(L<u32>(m + 0x1f4)));
            u64 h = fim(m, 0);
            for (int i = 0; i < 0x1800; i++) h = (h ^ static_cast<u8>(big[i])) * 0x100000001b3ull;
            return h;
        };
        roda("c2ad60", N, seed,
             [](Rng& r, char* m) {
                 for (int i = 0; i < 32; i++) {
                     wd(m, 4 * i, static_cast<u32>(rn(r, 32)));
                     wh(m, R1 + 4 * i, static_cast<std::uint16_t>(rn(r, 5) * (r.g() % 4 ? 1 : 10000)));
                     m[0x80 + i] = static_cast<char>(rn(r, 4) * 80);
                 }
                 wd(m, 0x1f0, static_cast<u32>(rn(r, 16)));
                 wd(m, 0x1f4, static_cast<u32>(1 + rn(r, 10)));
             },
             [&](char* m) { return lado(m, [&](char* a, char* b, int k) { o(a, b, k); }); },
             [&](char* m) { return lado(m, [](char* a, char* b, int k) { n_c2ad60(a, b, k); }); });
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 300000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) run(N, s);
    std::printf("\n=== F4BC int B: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

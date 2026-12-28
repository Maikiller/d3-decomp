// F4BC runner — TIER B leaf_le_global (reads a const global table). Arena template in f4b_arena.hpp.
// Self-contained: edit ONLY this file + its CSV docs/data/f4-leaf-global.csv.
//
// CHAINED = the function derefs a pointer LOADED from a base that is NOT
// the arg itself (e.g. p = [rcx+0x10]; uses [p+0x8]). To validate in the arena, in
// the `setup` lambda write a VALID pointer inside the arena at the offset the
// function loads from, so that the deref falls in a mapped region. E.g.:
//   roda("name", N, seed,
//        [](Rng& r, char* m){ wq(m, R0+0x10, end_de(m+R1)); /* [obj+0x10] -> R1 */
//                             preenche_aleatorio(r, m+R1, 0x80); },
//        [&](char* m){ o(m+R0); return fecha(m); },
//        [&](char* m){ nossa(m+R0); return fecha(m); });
// Rules (docs/f4-layout.md): FORBIDDEN to call the original / inline asm / tricks;
// FP order = disasm order; int = strict comparison (buffer hash).
// Normalize pointers into the buffer via fecha()/norm_self (see f4b_int_a_runner).
// Disasm (exe r-------- of d3rea):
//   objdump -d --start-address=0xVA --stop-address=0x(VA+tam) D3_280_x64.exe
//   usage: f4lg_runner <exe> [N]
#include <immintrin.h>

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

// ---- local infra ----

// Large auxiliary memory (structures that do not fit in the 512 B): read-only
// for the tested functions, therefore shared by both sides.
alignas(16) char g_aux[0x10000];

// Runtime global pointers (singletons): sets up the same address the original
// reads; the reimpl reads it back via ar.at().
void gset(u64 va, const void* v) {
    char* p = static_cast<char*>(ar.at(va));
    mprotect(reinterpret_cast<void*>(reinterpret_cast<u64>(p) & ~0xfffull), 0x2000,
             PROT_READ | PROT_WRITE);
    const u64 x = end_de(v);
    std::memcpy(p, &x, 8);
}

template <class T> inline T rd(const void* p) { T v; std::memcpy(&v, p, sizeof v); return v; }
template <class T> inline void wr(void* p, T v) { std::memcpy(p, &v, sizeof v); }
template <class T> inline T g_(u64 va) { return rd<T>(ar.at(va)); }
inline const char* gp(u64 va) { return g_<const char*>(va); }
inline char* pp(const void* p) { return const_cast<char*>(rd<const char*>(p)); }
inline const char* ou(const char* p, const char* padrao) { return p ? p : padrao; }

// SSE
using m4 = __m128;
inline m4 L(const void* p) { return _mm_loadu_ps(static_cast<const float*>(p)); }
inline void S(void* p, m4 v) { _mm_storeu_ps(static_cast<float*>(p), v); }
inline m4 K(u64 va) { return L(ar.at(va)); }
inline m4 spl(const void* p) { m4 v = _mm_load_ss(static_cast<const float*>(p)); return _mm_shuffle_ps(v, v, 0); }
#define SH(a, b, i) _mm_shuffle_ps((a), (b), (i))
#define SW(a, i) _mm_shuffle_ps((a), (a), (i))
inline m4 mul(m4 a, m4 b) { return _mm_mul_ps(a, b); }
inline m4 add(m4 a, m4 b) { return _mm_add_ps(a, b); }
inline m4 sub(m4 a, m4 b) { return _mm_sub_ps(a, b); }
inline bool todos(m4 v) { return _mm_movemask_ps(v) == 0xf; }
inline m4 hsum3(m4 v) { return add(add(SW(v, 0x55), SW(v, 0)), SW(v, 0xaa)); }
inline m4 hsum4(m4 v) { return add(add(add(SW(v, 0x55), SW(v, 0)), SW(v, 0xaa)), SW(v, 0xff)); }
// 1/sqrt(x) with one Newton step (rsqrtps).
inline m4 inv_raiz(m4 x, m4 meio) {
    const m4 e = _mm_rsqrt_ps(x);
    const m4 t = mul(mul(e, e), mul(meio, x));
    return add(mul(sub(meio, t), e), e);
}
inline m4 absv(m4 d) { return _mm_max_ps(sub(_mm_setzero_ps(), d), d); }
// 1/det with one Newton step, zeroed when |det| <= eps.
inline m4 inv_seguro(m4 det) {
    const m4 r = _mm_rcp_ps(det);
    const m4 e = mul(sub(K(0x14185e9e0), mul(det, r)), r);
    return _mm_and_ps(e, _mm_cmplt_ps(K(0x14185ea30), absv(det)));
}
// cross "c9/d2": a.d2*b.c9 - a.c9*b.d2
inline m4 cruz(m4 a, m4 b) { return sub(mul(SW(a, 0xd2), SW(b, 0xc9)), mul(SW(a, 0xc9), SW(b, 0xd2))); }

// ---- portable reimpls: integer ----

void n_315e20() {
    char* o = pp(ar.at(0x14166efe0));
    if (!o) return;
    wr<u64>(o, ~0ull);
    wr<u32>(o + 8, 0xffffffffu);
}

void* n_71cad0(char* o) {
    const u32 b = g_<u32>(0x1413fbf04), a = g_<u32>(0x1413fbf00);
    wr(o, a);
    wr(o + 4, b);
    for (int k = 8; k <= 0x20; k += 8) wr<u64>(o + k, 0);
    return o;
}

int n_26ea90(const char* a, u8* out) {
    const u32 n = rd<u32>(a + 4);
    if (!n) {
        *out = 0;
        return 1;
    }
    const u32 e = rd<u32>(gp(0x1416f5250) + 0x54) - rd<u32>(a);
    const float total = static_cast<float>(static_cast<long long>(n));
    const float x = static_cast<float>(static_cast<long long>(e)) / total;
    const float um = g_<float>(0x140fce4fc);
    float c = 0.0f;
    if (x >= 0.0f) c = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(x), _mm_set_ss(um)));
    const float v = (um - c) * g_<float>(0x140fd5ff8);
    const u8 b = static_cast<u8>(_mm_cvttss_si32(_mm_set_ss(v)));
    *out = b;
    return b == 0;
}

char* n_6b9100(char* it, char* fim) {
    if (it == fim) return it;
    const char* padrao = gp(0x1418085b0);
    const u32 a = g_<u32>(0x1417ef220), c = g_<u32>(0x1417ef230), b = g_<u32>(0x1417ef224);
    const u64 d = g_<u64>(0x1417ef228);
    do {
        const char* p = rd<const char*>(it + 0x18);
        if (!p) p = rd<const char*>(padrao + 0x18);
        if (rd<u32>(p + 0x18) == a && rd<u32>(p + 0x1c) == b && rd<u32>(p + 0x28) == c &&
            rd<u64>(p + 0x20) == d)
            break;
        it += 0x28;
    } while (it != fim);
    return it;
}

char* n_dffd30(char* it, char* fim, const char* chave) {
    if (it == fim) return it;
    const char* g1 = gp(0x1418087e0);
    const char* g2 = gp(0x1418080e0);
    const u64 k = rd<u64>(chave + 0x18);
    do {
        const char* p = rd<const char*>(it + 0x18);
        if (!p) p = rd<const char*>(g1 + 0x18);
        const char* q = rd<const char*>(p + 0x20);
        if (!q) q = rd<const char*>(g2 + 0x20);
        if (rd<u64>(q + 0x18) == k && rd<u64>(q + 0x20) == rd<u64>(chave + 0x20)) break;
        it += 0x28;
    } while (it != fim);
    return it;
}

// constructor: only the final state of the writes (intermediate vtables overwritten).
void* n_e68250(char* o) {
    wr<u64>(o, 0x1412076c8ull);
    wr<u64>(o + 8, 4);
    wr<u64>(o + 0x10, 0);
    const m4 um = K(0x14185e9d0);
    S(o + 0x50, um);
    S(o + 0x60, um);
    for (int k = 0x70; k <= 0x88; k += 8) wr<u64>(o + k, 0);
    wr<u32>(o + 0x90, 0);
    return o;
}

char* n_5f6ba0(void*, char* slot, const char* chave) {
    char* no = pp(slot);
    char* ant = slot;
    if (!no) return ant;
    const char* g = gp(0x141808780);
    const u32 k = rd<u32>(chave + 0x24);
    do {
        if (k == rd<u32>(no + 0x2c)) {
            const char* a = rd<const char*>(no + 0x20);
            if (!a) a = rd<const char*>(g + 0x18);
            const char* b = rd<const char*>(chave + 0x18);
            if (!b) b = rd<const char*>(g + 0x18);
            if (rd<u32>(b + 0x18) == rd<u32>(a + 0x18) && rd<u32>(b + 0x1c) == rd<u32>(a + 0x1c) &&
                rd<u32>(chave + 0x20) == rd<u32>(no + 0x28))
                break;
        }
        ant = no;
        no = pp(no);
    } while (no);
    return ant;
}

void n_369df0(int desliga, const char* lista) {
    char* obj = pp(ar.at(0x141672b18));
    if (!obj || desliga) return;
    const u64 n = rd<u64>(lista + 8);
    if (!n) return;
    const char* itens = rd<const char*>(lista);
    u32 i = 0;
    do {
        const char* it = itens + static_cast<u64>(i) * 0x28;
        const u64 m = rd<u64>(it + 0x18);
        if (m) {
            const char* sub_ = rd<const char*>(it + 0x10);
            u32 j = 0;
            do {
                if (rd<u32>(sub_ + static_cast<u64>(j) * 0x28) == 0x10) {
                    wr<u32>(obj + 8, 1);
                    return;
                }
                ++j;
            } while (j < m);
        }
        ++i;
    } while (i < n);
}

void* n_6abe10(char* out, char* it, char* fim, const u32* chave) {
    if (it != fim) {
        const char* g = gp(0x1417a3c48);
        do {
            const char* o = rd<const char*>(it);
            const u32 f = rd<u32>(o + 0x10);
            if (((f >> 1) & 1) && (f & 1)) {
                const char* c = rd<const char*>(o + 0x18);
                const char* a = c ? c : rd<const char*>(g + 0x18);
                if ((rd<u32>(a + 0x10) >> 1) & 1) {
                    if (!c) c = rd<const char*>(g + 0x18);
                    if (rd<u32>(c + 0x1c) == *chave) break;
                }
            }
            it += 8;
        } while (it != fim);
    }
    wr(out, it);
    return out;
}

void* n_6abea0(char* out, char* it, char* fim, const u32* const* chave) {
    if (it != fim) {
        const char* g = gp(0x1417a3c48);
        do {
            const char* o = rd<const char*>(it);
            const u32 f = rd<u32>(o + 0x10);
            if (((f >> 1) & 1) && (f & 1)) {
                const char* c = rd<const char*>(o + 0x18);
                const char* a = c ? c : rd<const char*>(g + 0x18);
                if (rd<u8>(a + 0x10) & 1) {
                    if (!c) c = rd<const char*>(g + 0x18);
                    if (rd<u32>(c + 0x18) == **chave) break;
                }
            }
            it += 8;
        } while (it != fim);
    }
    wr(out, it);
    return out;
}

int n_3f1e00(const u64* chave, u32* out) {
    const char* g = gp(0x14167d9e0);
    const u64 k = *chave;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 2; j++) {
            if (rd<u64>(g + 0x30 + i * 0x1040 + j * 0x820) != k) continue;
            const int idx = rd<int>(g + 0xc);
            const u32 t = rd<u32>(g + 0x14 + static_cast<long long>(idx) * 4);
            out[1] = 0;
            if (t == 4) {
                out[0] = static_cast<u32>(j + i * 2);
                return 0xe;
            }
            out[0] = static_cast<u32>(j) + (static_cast<u32>(i) + t * 3u * 2u) * 2u;
            return 0x12;
        }
    }
    return -1;
}

void n_1c1570(u32* mn, u32* mx) {
    const char* q = rd<const char*>(gp(0x1416f5250) + 0xb28);
    const u64 n = rd<u64>(q + 0xa360);
    if (!n) {
        *mn = 0;
        *mx = 0;
        return;
    }
    auto anel = [q](u64 k) {
        const u64 idx = k >= 6 ? k - 6 : k;
        return rd<u32>(q + 0xa368 + idx * 4);
    };
    const u32 v0 = anel(rd<u64>(q + 0xa350));
    *mn = v0;
    *mx = v0;
    for (u64 i = 1; i < n; i++) {
        const u32 a = anel(rd<u64>(q + 0xa350) + i);
        const u32 cur = *mn;
        *mn = a < cur ? a : cur;
        const u32 b = anel(rd<u64>(q + 0xa350) + i);
        *mx = *mx >= b ? *mx : b;
    }
}

inline u64 fmix64(u64 x) {
    x *= 0xff51afd7ed558ccdull;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ull;
    x ^= x >> 33;
    return x;
}

int n_75bb10(int chave, u64* out) {
    const char* g = gp(0x1416f6558);
    const char* tab = rd<const char*>(g + 0x1c0);
    if (!tab) return 0;
    const u64 k = static_cast<u64>(static_cast<long long>(chave));
    // hash: k ^ (k>>33), *M1, ^>>33, *M2, ^>>33
    u64 h = ((k >> 33) ^ k) * 0xff51afd7ed558ccdull;
    h = ((h >> 33) ^ h) * 0xc4ceb9fe1a85ec53ull;
    h ^= h >> 33;
    h &= rd<u64>(g + 0x1b8) - 1;
    const char* elo = tab + h * 8;
    const char* no = rd<const char*>(elo);
    while (no && rd<int>(no + 8) != chave) {
        elo = no;
        no = rd<const char*>(no);
    }
    const char* achado = rd<const char*>(elo);
    if (!achado) return 0;
    *out = rd<u64>(achado + 0xc);
    return 1;
}

void* n_516240(const char* obj, u8* out, float t) {
    const u32 c1 = g_<u32>(0x141426398), c2 = g_<u32>(0x14142639c);
    const float x = rd<u32>(obj + 0x10) ? g_<float>(0x140fce4fc) - t : t;
    const float lim = g_<float>(0x141042120);
    if (x >= lim) {
        const int f = _mm_cvttss_si32(_mm_set_ss((x - lim) * g_<float>(0x14105e13c)));
        u8 px[4];
        for (int ch = 0; ch < 4; ch++) {
            const u32 a = (c1 >> (8 * ch)) & 0xff, b = (c2 >> (8 * ch)) & 0xff;
            const int d = static_cast<int>((a - b) * static_cast<u32>(f)) >> 8;
            px[ch] = static_cast<u8>(d + static_cast<int>(b));
        }
        std::memcpy(out, px, 4);
    } else {
        wr(out, c2);
    }
    out[3] = 0xc0;
    return out;
}

u64 n_5e3ae0(void*, const char* o) {
    constexpr u64 C = 0x9e3779b9ull;
    const u64 h24 = fmix64(rd<u32>(o + 0x24)) + C;
    const char* p = rd<const char*>(o + 0x18);
    if (!p) p = rd<const char*>(gp(0x141808780) + 0x18);
    const u64 a = fmix64(rd<u32>(p + 0x18)) + C;
    const u64 s = (fmix64(rd<u32>(p + 0x1c)) + (a << 6) + C + (a >> 2)) ^ a;
    const u64 r = h24 ^ ((h24 >> 2) + (h24 << 6) + s + C);
    const u64 f = fmix64(rd<u32>(o + 0x20));
    return ((r << 6) + f + C + (r >> 2)) ^ r;
}

u64 n_635bd0(const char* it, const char* fim, const char* par) {
    u64 n = 0;
    if (it == fim) return n;
    const char* g1 = gp(0x1418080e0);
    const char* g2 = gp(0x141809348);
    const char* k = rd<const char*>(par);
    const u64 k18 = rd<u64>(k + 0x18);
    do {
        const char* a = rd<const char*>(it);
        const char* c = rd<const char*>(a + 0x48);
        const char* p = c ? c : rd<const char*>(g2 + 0x48);
        const char* d = rd<const char*>(p + 0x18);
        if (!d) d = rd<const char*>(g1 + 0x18);
        if (rd<u64>(d + 0x18) == k18 && rd<u64>(d + 0x20) == rd<u64>(k + 0x20)) {
            ++n;
        } else {
            const char* k2 = rd<const char*>(par + 8);
            if (!c) c = rd<const char*>(g2 + 0x48);
            const char* e = rd<const char*>(c + 0x20);
            if (!e) e = rd<const char*>(g1 + 0x20);
            if (rd<u64>(e + 0x18) == rd<u64>(k2 + 0x18) && rd<u64>(e + 0x20) == rd<u64>(k2 + 0x20)) ++n;
        }
        it += 8;
    } while (it != fim);
    return n;
}

u32 n_832bb0(int ini) {
    const long long r = ini;
    u32 a = 0, b = 0, c = 0;
    if (r > 2) return 0;
    const char* t = gp(0x1417a47b0);
    long long i = 2;
    if (3 - r >= 2) {
        u64 voltas = (static_cast<u64>(1 - r) >> 1) + 1;
        const char* p = t + 0x180;
        i -= static_cast<long long>(voltas * 2);
        do {
            a += rd<u32>(p + 0x190) + rd<u32>(p);
            p -= 0xb0;  // the second pair already uses the decremented pointer
            b += rd<u32>(p + 0x1e8) + rd<u32>(p + 0x58);
        } while (--voltas);
    }
    if (!(i < r)) c = rd<u32>(t + i * 0x58 + 0x260) + rd<u32>(t + i * 0x58 + 0xd0);
    return b + a + c;
}

void n_c15960(u64* h1, u64* h2, const u64* dado, long long n) {
    if (n <= 0) return;
    const u64 k1 = g_<u64>(0x1414126d0), k2 = g_<u64>(0x1414126d8);
    auto rot = [](u64 x, int s) { return (x << s) | (x >> (64 - s)); };
    do {
        const u64 d1 = dado[1];
        u64 x = rot(k1 * dado[0], 31) * k2 ^ *h1;  // ror 33 == rol 31
        dado += 2;
        u64 y = rot(x, 27);
        *h1 = y;
        y += *h2;
        *h1 = y * 4 + 0x52dce729 + y;
        x = rot(k2 * d1, 33) * k1 ^ *h2;  // ror 31 == rol 33
        y = rot(x, 31);
        *h2 = y;
        y += *h1 + 0xb41def1;
        *h2 = y + y * 4;
    } while (--n);
}

// ---- portable reimpls: float/SSE ----

void* n_4eb850(char* out, const float* v) {
    const float x = v[0], y = v[1], z = v[2];
    const float menos_x = -x;
    const float q = z * z + menos_x * menos_x;
    float o[9];
    if (q > g_<float>(0x140fcd918)) {
        const float inv = g_<float>(0x140fce4fc) / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(q)));
        const float a = menos_x * inv, b = z * inv;
        o[0] = b;
        o[1] = 0.0f;
        o[2] = a;
        o[3] = a * y;
        o[4] = b * z - a * x;
        o[5] = -(b * y);
        o[6] = x;
        o[7] = y;
        o[8] = z;
    } else {
        o[0] = g_<float>(0x1413e0c40);
        o[1] = g_<float>(0x1413e0c44);
        o[2] = g_<float>(0x1413e0c48);
        o[6] = g_<float>(0x1413e0c50);
        o[7] = g_<float>(0x1413e0c54);
        o[8] = g_<float>(0x1413e0c58);
        o[3] = g_<float>(0x1413e0c60);
        o[4] = g_<float>(0x1413e0c64);
        o[5] = g_<float>(0x1413e0c68);
        const int base = y > 0.0f ? 3 : 6;
        for (int i = base; i < base + 3; i++) o[i] = -o[i];
    }
    std::memcpy(out, o, sizeof o);
    return out;
}

void* n_e433c0(char* out, const char* in) {
    const m4 l1 = L(in + 0x10), l0 = L(in), zero = _mm_setzero_ps();
    const m4 a = SW(l0, 0), b = SW(l0, 0x55), c = SW(l1, 0x55);
    S(out + 0x20, zero);
    const m4 inv = inv_seguro(sub(mul(c, a), mul(b, b)));
    const m4 nb = mul(sub(zero, inv), b);
    const m4 r0 = _mm_unpacklo_ps(mul(inv, c), nb);
    const m4 r1 = _mm_unpacklo_ps(nb, mul(inv, a));
    S(out + 0x10, _mm_movelh_ps(r1, zero));
    S(out, _mm_movelh_ps(r0, zero));
    return out;
}

m4 n_e436f0(const char* mat, const char* vec) {
    const m4 v = L(vec), l1 = L(mat + 0x10), l0 = L(mat), zero = _mm_setzero_ps();
    const m4 vx = SW(v, 0), vy = SW(v, 0x55), a = SW(l0, 0), b = SW(l0, 0x55), c = SW(l1, 0x55);
    const m4 det = sub(mul(c, a), mul(b, b));
    const m4 x = sub(mul(vx, c), mul(vy, b));
    const m4 y = sub(mul(vy, a), mul(vx, b));
    const m4 xy = _mm_movelh_ps(_mm_unpacklo_ps(x, y), zero);
    return mul(inv_seguro(det), xy);
}

void* n_e43460(char* out, const char* in) {
    const m4 r2 = L(in + 0x20), r1 = L(in + 0x10), r0 = L(in);
    const m4 r2d = SW(r2, 0xd2), r2c = SW(r2, 0xc9), r1c = SW(r1, 0xc9), r1d = SW(r1, 0xd2);
    const m4 c0 = sub(mul(r2d, r1c), mul(r2c, r1d));
    const m4 inv = inv_seguro(hsum3(mul(r0, c0)));
    const m4 r0d = SW(r0, 0xd2), r0c = SW(r0, 0xc9);
    const m4 i0 = mul(inv, c0);
    const m4 i2 = mul(sub(mul(r0c, r1d), mul(r0d, r1c)), inv);
    const m4 i1 = mul(sub(mul(r0d, r2c), mul(r0c, r2d)), inv);
    const m4 o0 = SH(SH(i0, i1, 0), i2, 0xc8);
    const m4 o1 = SH(SH(i0, i1, 0x55), i2, 0xd8);
    const m4 o2 = SH(SH(i0, i1, 0xaa), i2, 0xe8);
    S(out, o0);
    S(out + 0x10, o1);
    S(out + 0x20, o2);
    return out;
}

struct Cofat { m4 det, h0, h1, h2; };
inline Cofat cofat3(const char* mat, const char* vec) {
    const m4 r0 = L(mat), r2 = L(mat + 0x20), r1 = L(mat + 0x10), v = L(vec);
    const m4 r2c = SW(r2, 0xc9), r2d = SW(r2, 0xd2), r1d = SW(r1, 0xd2), r1c = SW(r1, 0xc9);
    const m4 c0 = sub(mul(r1c, r2d), mul(r1d, r2c));
    const m4 vc = SW(v, 0xc9), vd = SW(v, 0xd2);
    const m4 c1 = mul(sub(mul(vc, r2d), mul(vd, r2c)), r0);
    const m4 c2 = mul(sub(mul(vd, r1c), mul(vc, r1d)), r0);
    return {hsum3(mul(c0, r0)), hsum3(mul(c0, v)), hsum3(c1), hsum3(c2)};
}

m4 n_e437b0(const char* mat, const char* vec) {
    const Cofat c = cofat3(mat, vec);
    m4 s = add(mul(c.h1, K(0x14185ea60)), mul(c.h0, K(0x14185ea50)));
    s = add(s, mul(c.h2, K(0x14185ea70)));
    return mul(inv_seguro(c.det), s);
}

m4 n_e43590(const char* mat, const char* vec) {
    const Cofat c = cofat3(mat, vec);
    const m4 s = _mm_movelh_ps(_mm_unpacklo_ps(c.h0, c.h1), c.h2);
    return mul(inv_seguro(c.det), s);
}

void n_e40e40(char* o, const char* in) {
    const m4 q = L(in);
    const m4 n = mul(inv_raiz(hsum4(mul(q, q)), K(0x14185e9c0)), q);
    S(o + 0x10, n);
    const m4 p = L(in + 0x10);
    const m4 nd = SW(n, 0xd2), nc = SW(n, 0xc9);
    S(o + 0x60, n);
    S(o + 0x90, n);
    const m4 w = SW(n, 0xff);
    S(o + 0x20, p);
    const m4 t = L(o + 0x70);
    const m4 u = add(sub(mul(SW(t, 0xd2), nc), mul(SW(t, 0xc9), nd)), mul(w, t));
    m4 r = sub(mul(SW(u, 0xd2), nc), mul(SW(u, 0xc9), nd));
    r = add(add(add(r, r), t), p);
    S(o + 0x50, r);
    S(o + 0x80, r);
}

void* n_e534d0(char* out, const char* xf, const char* caixa) {
    const m4 q = L(xf), mask = K(0x14185ead0), zero = _mm_setzero_ps();
    const m4 q2 = add(q, q);
    m4 w = SW(q, 0xff);
    const m4 qq = mul(q, q2);
    m4 diag = sub(K(0x1412045a0), _mm_and_ps(SW(qq, 0xc1), mask));
    const m4 a = mul(SW(q, 0xd0), SW(q2, 0xe6));
    diag = sub(diag, _mm_and_ps(SW(qq, 0xda), mask));
    const m4 b = mul(SW(q2, 0xc9), w);
    const m4 lo = L(caixa);
    const m4 soma = add(b, a);
    const m4 dif = sub(a, b);
    const m4 t0 = SW(SH(soma, dif, 0x49), 0x78);
    m4 col1 = SH(diag, t0, 0x4c);
    m4 col2 = SH(diag, t0, 0xed);
    m4 col0 = SH(soma, dif, 0xa0);
    const m4 qc = SW(q, 0xc9), qd = SW(q, 0xd2);
    col0 = SH(SW(col0, 0x88), diag, 0xe4);
    const m4 hi = L(caixa + 0x10);
    const m4 centro = mul(add(lo, hi), K(0x14185e9c0));
    col2 = SW(col2, 0x72);
    const m4 meio = mul(sub(hi, L(caixa)), K(0x14185e9c0));
    col1 = SW(col1, 0x78);
    w = mul(w, centro);
    const m4 u = add(sub(mul(SW(centro, 0xd2), qc), mul(SW(centro, 0xc9), qd)), w);
    m4 r = sub(mul(SW(u, 0xd2), qc), mul(SW(u, 0xc9), qd));
    const m4 a1 = _mm_max_ps(sub(zero, col1), col1);
    r = add(add(add(r, r), centro), L(xf + 0x10));
    const m4 a2 = _mm_max_ps(sub(zero, col2), col2);
    const m4 e2 = mul(a2, SW(meio, 0x55));
    const m4 e1 = mul(a1, SW(meio, 0));
    const m4 a0 = _mm_max_ps(sub(zero, col0), col0);
    m4 ext = add(e2, e1);
    ext = add(ext, mul(a0, SW(meio, 0xaa)));
    S(out, sub(r, ext));
    S(out + 0x10, add(ext, r));
    return out;
}

void n_e55330(char* o, const char* p) {
    const m4 ant = L(o + 0x50), t = L(p);
    if (!todos(_mm_cmplt_ps(ant, t))) return;
    const m4 rest = sub(K(0x14185e9d0), ant);
    if (!todos(_mm_cmplt_ps(K(0x141206d00), rest))) return;
    const m4 d = sub(t, ant);
    m4 r = _mm_rcp_ps(rest);
    const m4 e = mul(mul(r, r), rest);
    r = mul(sub(add(r, r), e), d);
    const m4 base = L(o + 0x30);
    S(o + 0x30, add(mul(sub(L(o), base), r), L(o + 0x30)));
    const m4 v = L(o + 0x10);
    const m4 neg = sub(_mm_setzero_ps(), v);
    const m4 dot = hsum4(mul(v, L(o + 0x40)));
    const m4 m = _mm_cmplt_ps(_mm_setzero_ps(), dot);
    m4 w = _mm_or_ps(_mm_andnot_ps(m, neg), _mm_and_ps(v, m));
    w = add(mul(sub(w, L(o + 0x40)), r), L(o + 0x40));
    S(o + 0x40, mul(inv_raiz(hsum4(mul(w, w)), K(0x14185e9c0)), w));
    S(o + 0x50, L(p));
}

void* n_e58050(const char* o, char* out_n, char* out_p, const char* xf, const char* dir, const char* ref) {
    const m4 v = L(o + 0x10), q = L(xf);
    const m4 qc = SW(q, 0xc9), qd = SW(q, 0xd2);
    m4 u = sub(mul(SW(v, 0xd2), qc), mul(SW(v, 0xc9), qd));
    const m4 w = mul(SW(q, 0xff), v);
    const m4 n = L(dir);
    u = add(u, w);
    m4 p = sub(mul(SW(u, 0xd2), qc), mul(SW(u, 0xc9), qd));
    p = add(add(p, p), v);
    const m4 raio = spl(o + 0xc);
    p = add(p, L(xf + 0x10));
    const m4 dist = sub(hsum3(mul(n, p)), L(ref));
    if (todos(_mm_cmplt_ps(dist, raio))) {
        const m4 d2 = mul(raio, K(0x14185e9e0));
        const m4 pen = sub(raio, dist);
        const m4 d3 = mul(raio, K(0x14185e9f0));
        const m4 kk = mul(K(0x14185e9b0), K(0x14185ea90));
        const m4 h = _mm_min_ps(d2, pen);
        const m4 den = sub(d3, h);
        const m4 vol = mul(mul(mul(kk, h), h), den);
        const m4 r = _mm_rcp_ps(den);
        m4 z = sub(d2, h);
        z = mul(z, z);
        const m4 t = mul(mul(r, r), den);
        z = mul(mul(z, n), K(0x141206da0));
        S(out_n, vol);
        const m4 prof = mul(sub(add(r, r), t), z);
        S(out_p, sub(p, prof));
    } else {
        S(out_p, _mm_setzero_ps());
        S(out_n, _mm_setzero_ps());
    }
    return out_n;
}

u8 n_e58c90(const char* esf, char* out, const char* seg) {
    m4 eixo = sub(L(seg + 0x10), L(seg));
    const m4 rel = sub(L(seg), L(esf + 0x10));
    const m4 eps = K(0x14185ea30), zero = _mm_setzero_ps();
    const m4 len2 = hsum3(mul(eixo, eixo));
    if (!todos(_mm_cmplt_ps(eps, len2))) return 0;
    m4 rr = add(spl(esf + 0xc), L(seg + 0x30));
    const m4 d2 = hsum3(mul(rel, rel));
    rr = mul(rr, rr);
    if (todos(_mm_cmplt_ps(d2, rr))) return 0;
    const m4 meio = K(0x14185e9c0);
    const m4 inv = inv_raiz(len2, meio);
    const m4 len = _mm_sqrt_ps(len2);
    const m4 dir = mul(inv, eixo);
    m4 t = sub(zero, hsum3(mul(dir, rel)));
    m4 c = add(mul(t, dir), rel);
    const m4 h2 = hsum3(mul(c, c));
    if (todos(_mm_cmplt_ps(rr, h2))) return 0;
    t = sub(t, _mm_sqrt_ps(sub(rr, h2)));
    if (todos(_mm_cmplt_ps(t, zero))) return 0;
    if (todos(_mm_cmplt_ps(mul(L(seg + 0x20), len), t))) return 0;
    m4 n = add(mul(t, dir), rel);
    const m4 n2 = hsum3(mul(n, n));
    if (todos(_mm_cmplt_ps(eps, n2)))
        n = mul(n, inv_raiz(n2, meio));
    else
        n = sub(zero, dir);
    S(out, n);
    const m4 al = _mm_max_ps(sub(zero, len), len);
    const m4 r = _mm_rcp_ps(len);
    m4 f = mul(sub(K(0x14185e9e0), mul(r, len)), r);
    f = _mm_and_ps(f, _mm_cmplt_ps(eps, al));
    S(out + 0x20, mul(f, t));
    return 1;
}

u8 n_e593e0(const char* cap, const char* esf) {
    const m4 b = L(cap + 0x20), p = L(esf + 0x10), a = L(cap + 0x10);
    const m4 ab = sub(b, a);
    const m4 len2 = hsum3(mul(ab, ab));
    const m4 proj = hsum3(mul(sub(p, a), ab));
    m4 c = a;
    if (!todos(_mm_cmple_ps(proj, _mm_setzero_ps())) && todos(_mm_cmplt_ps(K(0x14185ea30), len2))) {
        if (todos(_mm_cmple_ps(len2, proj))) {
            c = b;
        } else {
            m4 r = _mm_rcp_ps(len2);
            const m4 e = mul(mul(r, r), len2);
            r = sub(add(r, r), e);
            c = add(mul(mul(r, proj), ab), a);
        }
    }
    m4 d = sub(p, c);
    float soma = rd<float>(esf + 0xc) + rd<float>(cap + 0xc);
    d = mul(d, d);
    soma = soma * soma;
    return todos(_mm_cmplt_ps(hsum3(d), _mm_set1_ps(soma)));
}

m4 n_e5a380(char* oa, char* ob, const char* ea, const char* eb) {
    const m4 a = L(ea + 0x10), ra = spl(ea + 0xc), rb = spl(eb + 0xc), b = L(eb + 0x10);
    const m4 zero = _mm_setzero_ps();
    m4 d = sub(b, a);
    const m4 soma = add(rb, ra);
    const m4 len2 = hsum3(mul(d, d));
    if (!todos(_mm_cmplt_ps(K(0x14185ea30), len2))) {
        S(oa, a);
        S(ob, a);
        return zero;
    }
    const m4 meio = K(0x14185e9c0);
    const m4 inv = inv_raiz(len2, meio);
    if (todos(_mm_cmplt_ps(mul(soma, soma), len2))) {
        const m4 pen = sub(_mm_sqrt_ps(len2), soma);
        d = mul(d, inv);
        S(oa, add(mul(ra, d), a));
        S(ob, sub(b, mul(rb, d)));
        return pen;
    }
    m4 v = mul(mul(inv, d), sub(ra, rb));
    v = mul(add(v, add(b, a)), meio);
    S(oa, v);
    S(ob, v);
    return zero;
}

u8 n_e5b650(char* out, char* o) {
    const m4 b = L(o + 0x50), zero = _mm_setzero_ps(), a = L(o);
    const m4 ab = sub(b, a);
    const m4 va = sub(zero, hsum3(mul(ab, a)));
    if (todos(_mm_cmple_ps(va, zero))) {
        const m4 um = K(0x14185e9d0);
        const m4 neg = sub(zero, a);
        S(o + 0x30, um);
        wr<u32>(o + 0x140, 1);
        S(out, neg);
        return 1;
    }
    const m4 vb = hsum3(mul(ab, b));
    if (todos(_mm_cmple_ps(vb, zero))) {
        const m4 um = K(0x14185e9d0);
        const m4 neg = sub(zero, b);
        S(o + 0x80, um);
        const m4 s1 = L(o + 0x60);
        wr<u32>(o + 0x140, 1);
        const m4 s2 = L(o + 0x70);
        S(o, b);
        S(o + 0x10, s1);
        const m4 s3 = L(o + 0x80);
        S(o + 0x20, s2);
        const m4 s4 = L(o + 0x90);
        S(o + 0x30, s3);
        S(o + 0x40, s4);
        S(out, neg);
        return 1;
    }
    const m4 den = add(vb, va);
    if (todos(_mm_cmple_ps(den, zero))) return 0;
    const m4 s = add(b, a);
    const m4 r = _mm_rcp_ps(den);
    const m4 al = _mm_max_ps(sub(zero, den), den);
    m4 inv = mul(sub(K(0x14185e9e0), mul(r, den)), r);
    wr<u32>(o + 0x140, 2);
    const m4 abd = SW(ab, 0xd2), abc = SW(ab, 0xc9);
    inv = _mm_and_ps(inv, _mm_cmplt_ps(K(0x14185ea30), al));
    const m4 wb = mul(inv, vb);
    S(o + 0x80, mul(inv, va));
    S(o + 0x30, wb);
    const m4 c = sub(mul(SW(s, 0xc9), abd), mul(SW(s, 0xd2), abc));
    S(out, sub(mul(SW(c, 0xc9), abd), mul(SW(c, 0xd2), abc)));
    return 1;
}

void* n_e62bf0(const char* o, char* out, const char* mat) {
    const int n = rd<int>(o + 0x40);
    const char* v = rd<const char*>(o + 0x20);
    m4 mn = K(0x14185ea00);
    m4 mx = sub(_mm_setzero_ps(), mn);
    if (n > 0) {
        const m4 c0 = L(mat), c1 = L(mat + 0x10), c3 = L(mat + 0x30), c2 = L(mat + 0x20);
        for (int i = 0; i < n; i++) {
            const m4 p = L(v + 16 * i);
            m4 w = add(mul(SW(p, 0), c0), mul(SW(p, 0x55), c1));
            w = add(add(w, mul(SW(p, 0xaa), c2)), c3);
            mn = _mm_min_ps(mn, w);
            mx = _mm_max_ps(mx, w);
        }
    }
    const m4 r = spl(o + 0xc);
    S(out, sub(mn, r));
    S(out + 0x10, add(r, mx));
    return out;
}

m4 n_e63930(char* acc, const char* p3, const char* p0, const char* p1, const char* p2) {
    const m4 a = L(p0);
    m4 s = L(p1);
    const m4 e2 = sub(L(p2), a);
    const m4 e1 = sub(s, a);
    s = add(add(s, a), L(p2));
    const m4 p = L(p3);
    s = add(s, L(p3));
    const m4 n = sub(mul(SW(e2, 0xc9), SW(e1, 0xd2)), mul(SW(e2, 0xd2), SW(e1, 0xc9)));
    const m4 h = hsum3(mul(n, sub(p, a)));
    const m4 meio = K(0x14185e9c0);
    const m4 vol = mul(h, mul(meio, K(0x14185e9b0)));
    s = mul(s, mul(mul(meio, meio), vol));
    S(acc, add(s, L(acc)));
    return vol;
}

void n_e6a630(char* corpo, const char* mundo, const char* def) {
    char* arr = pp(mundo + 0x48);
    const long long off = static_cast<long long>(rd<int>(def + 0xbc)) * 32;
    char* e = arr + off;
    const m4 v = L(corpo + 0x30), w = L(e + 0x10), x = L(e);
    m4 s = add(mul(SW(w, 0x55), L(corpo + 0x50)), mul(SW(w, 0), L(corpo + 0x40)));
    const m4 lim0 = spl(corpo + 0x114);
    const m4 g = mul(spl(corpo + 0x110), v);
    s = add(add(s, mul(SW(w, 0xaa), L(corpo + 0x60))), x);
    const m4 d = sub(sub(L(corpo + 0x100), s), g);
    m4 nv = add(mul(SW(d, 0x55), L(corpo + 0xd0)), mul(SW(d, 0), L(corpo + 0xc0)));
    nv = add(add(nv, mul(SW(d, 0xaa), L(corpo + 0xe0))), v);
    S(corpo + 0x30, nv);
    const m4 lim = mul(lim0, L(mundo));
    const m4 len2 = hsum3(mul(nv, nv));
    if (todos(_mm_cmplt_ps(mul(lim, lim), len2))) {
        nv = mul(mul(nv, inv_raiz(len2, K(0x14185e9c0))), lim);
        S(corpo + 0x30, nv);
    }
    const m4 dv = sub(nv, v);
    m4 ang = add(mul(SW(dv, 0x55), L(corpo + 0x90)), mul(SW(dv, 0), L(corpo + 0x80)));
    const m4 lin = add(mul(spl(def + 0x84), dv), x);
    ang = add(add(mul(SW(dv, 0xaa), L(corpo + 0xa0)), ang), w);
    S(e, lin);
    S(e + 0x10, ang);
}

void* n_e7a380(const char* t, char* out, int i) {
    const m4 p = L(t + 0xb0);
    m4 ax = sub(L(t + 0xc0), p);
    const int prox = i + 1 <= 2 ? i + 1 : 0;
    const m4 a = L(t + 16 * (static_cast<long long>(i) + 1));
    const m4 e = sub(L(t + 16 * (static_cast<long long>(prox) + 1)), a);
    m4 n = sub(mul(SW(ax, 0xd2), SW(e, 0xc9)), mul(SW(ax, 0xc9), SW(e, 0xd2)));
    const m4 len2 = hsum3(mul(n, n));
    if (!todos(_mm_cmplt_ps(K(0x14185ea30), len2))) {
        S(out, sub(_mm_setzero_ps(), K(0x14185ea00)));
        return out;
    }
    const int ter = prox + 1 <= 2 ? prox + 1 : 0;
    const m4 inv = inv_raiz(len2, K(0x14185e9c0));
    n = mul(n, inv);
    const m4 lado = hsum3(mul(sub(a, L(t + 16 * (static_cast<long long>(ter) + 1))), n));
    if (!(_mm_cvtss_f32(lado) >= 0.0f)) n = sub(_mm_setzero_ps(), n);
    S(out, hsum3(mul(sub(p, a), n)));
    return out;
}

void n_e800b0(char* m, const char* ea, const char* eb) {
    const m4 ra = spl(ea + 0xc), a = L(ea + 0x10), rb = spl(eb + 0xc);
    m4 b = L(eb + 0x10);
    const m4 d = sub(b, a);
    const m4 soma = add(rb, ra);
    const m4 len2 = hsum3(mul(d, d));
    if (todos(_mm_cmplt_ps(mul(soma, soma), len2))) {
        wr<u32>(m + 0xf4, 0);
        return;
    }
    wr<u32>(m + 0xf4, 1);
    wr<u64>(m + 0x18, 0);
    m4 eps = K(0x14185ea20);
    eps = mul(eps, eps);
    if (todos(_mm_cmplt_ps(len2, eps))) {
        S(m + 0xc0, K(0x14185ea60));
        const m4 neg = _mm_xor_ps(soma, K(0x140fce530));
        _mm_store_ss(reinterpret_cast<float*>(m + 0x10), neg);
        S(m, a);
        return;
    }
    const m4 meio = K(0x14185e9c0);
    m4 c = sub(ra, rb);
    b = add(b, a);
    const m4 inv = inv_raiz(len2, meio);
    const m4 sep = sub(_mm_sqrt_ps(len2), soma);
    const m4 n = mul(inv, d);
    c = mul(c, n);
    S(m + 0xc0, n);
    _mm_store_ss(reinterpret_cast<float*>(m + 0x10), sep);
    S(m, mul(add(c, b), meio));
}

void* n_e815e0(const char* o, char* out, int i) {
    const char* malha = rd<const char*>(o);
    const m4 p = L(o + 0x20);
    const m4 ax = sub(L(o + 0x30), p);
    const long long k = i;
    const u8* he = reinterpret_cast<const u8*>(rd<const char*>(malha + 0x38)) + k * 4;
    const char* vs = rd<const char*>(malha + 0x20);
    const m4 a = L(vs + 16 * he[1]);
    const long long prox = static_cast<signed char>(he[0]);
    const m4 e = sub(L(vs + 16 * he[prox * 4 + 1]), a);
    m4 n = sub(mul(SW(ax, 0xd2), SW(e, 0xc9)), mul(SW(ax, 0xc9), SW(e, 0xd2)));
    const m4 len2 = hsum3(mul(n, n));
    if (!(_mm_cvtss_f32(len2) >= g_<float>(0x14103cc44))) {
        S(out, sub(_mm_setzero_ps(), K(0x14185ea00)));
        return out;
    }
    const m4 inv = inv_raiz(len2, K(0x14185e9c0));
    const m4 rel = sub(a, L(malha + 0x10));
    n = mul(n, inv);
    if (todos(_mm_cmplt_ps(hsum3(mul(rel, n)), _mm_setzero_ps()))) n = sub(_mm_setzero_ps(), n);
    S(out, hsum3(mul(sub(p, a), n)));
    return out;
}

// ---- setups ----

// Half of the cases: small "geometric" floats (exercises the branches).
void suave(Rng& r, char* m, int ini = 0, int fim = kBuf) {
    const u32 modo = r.w() % 4;
    if (modo == 0) return;
    for (int i = ini; i < fim; i += 4) {
        float f = r.uni(-3.0f, 3.0f);
        if (modo == 3) f = static_cast<float>(static_cast<int>(r.w() % 5) - 2);
        if (modo == 2 && r.w() % 16 == 0) continue;
        wr(m + i, f);
    }
}
inline u32 poucos(Rng& r, u32 n) { return r.w() % n; }
inline void ptr(char* m, int off, const void* alvo) { wq(m, off, end_de(alvo)); }

void run_int(long N, u64 seed) {
    const long n = N;
    roda("315e20", n, seed, [](Rng&, char*) {},
         [](char* m) { gset(0x14166efe0, (rd<u32>(m + 0x40) & 1) ? m + R0 : nullptr);
                       reinterpret_cast<void(MS*)()>(ar.at(0x140315e20))(); return fecha(m); },
         [](char* m) { gset(0x14166efe0, (rd<u32>(m + 0x40) & 1) ? m + R0 : nullptr);
                       n_315e20(); return fecha(m); });
    roda("71cad0", n, seed, [](Rng&, char*) {},
         [](char* m) { auto* p = reinterpret_cast<void*(MS*)(void*)>(ar.at(0x14071cad0))(m); return fecha(m, p); },
         [](char* m) { auto* p = n_71cad0(m); return fecha(m, p); });
    roda("26ea90", n, seed,
         [](Rng& r, char* m) {
             const u32 alvo = poucos(r, 3) ? poucos(r, 2000) : r.w();
             wr<u32>(g_aux + 0x54, alvo);
             if (poucos(r, 4)) {
                 wr<u32>(m + R0, alvo - poucos(r, 300));
                 wr<u32>(m + R0 + 4, poucos(r, 300));
             }
             gset(0x1416f5250, g_aux);
         },
         [](char* m) { int x = reinterpret_cast<int(MS*)(void*, void*)>(ar.at(0x14026ea90))(m, m + R1);
                       return fecha(m) ^ static_cast<u32>(x); },
         [](char* m) { int x = n_26ea90(m, reinterpret_cast<u8*>(m + R1));
                       return fecha(m) ^ static_cast<u32>(x); });

    // 6b9100: up to 8 elements of 0x28; objects at 0x180/0x1b0.
    auto arma_6b = [](char* m) {
        const int cnt = static_cast<u8>(m[0x1fc]) % 9;
        for (int i = 0; i < 8; i++) {
            const int s = static_cast<u8>(m[0x1e0 + i]) % 3;
            ptr(m, i * 0x28 + 0x18, m + (s == 1 ? 0x180 : 0x1b0));
            if (s == 0) wq(m, i * 0x28 + 0x18, 0);
        }
        ptr(m, 0x158, m + 0x1b0);  // default: [g+0x18]
        gset(0x1418085b0, m + 0x140);
        return m + cnt * 0x28;
    };
    roda("6b9100", n, seed,
         [](Rng& r, char* m) {
             // values from a small alphabet so there are matches
             for (int b : {0x180, 0x1b0})
                 for (int k = 0x18; k < 0x2c; k += 4) wr<u32>(m + b + k, poucos(r, 8) ? 7 : 8);
             for (u64 va : {0x1417ef220ull, 0x1417ef224ull, 0x1417ef228ull, 0x1417ef22cull, 0x1417ef230ull}) {
                 gset(va & ~7ull, nullptr);
             }
             for (u64 va : {0x1417ef220ull, 0x1417ef224ull, 0x1417ef228ull, 0x1417ef22cull, 0x1417ef230ull})
                 wr<u32>(ar.at(va), 7);
         },
         [&](char* m) { char* f = arma_6b(m);
                        auto* p = reinterpret_cast<void*(MS*)(void*, void*)>(ar.at(0x1406b9100))(m, f); return fecha(m, p); },
         [&](char* m) { char* f = arma_6b(m); auto* p = n_6b9100(m, f); return fecha(m, p); });

    auto arma_df = [](char* m) {
        const int cnt = static_cast<u8>(m[0x1fc]) % 6;
        for (int i = 0; i < 5; i++) {
            const int s = static_cast<u8>(m[0x1e0 + i]) % 3;
            if (s == 0) wq(m, i * 0x28 + 0x18, 0);
            else ptr(m, i * 0x28 + 0x18, g_aux + 0x100 * s);
        }
        gset(0x1418087e0, g_aux + 0x400);
        gset(0x1418080e0, g_aux + 0x500);
        return m + cnt * 0x28;
    };
    auto setup_df = [](Rng& r, char* m) {
        auto v = [&] { return static_cast<u64>(poucos(r, 6) ? 5 : 6); };
        for (int b : {0x600, 0x700, 0x800}) { wr<u64>(g_aux + b + 0x18, v()); wr<u64>(g_aux + b + 0x20, v()); }
        ptr(g_aux, 0x120, poucos(r, 3) ? g_aux + 0x600 : nullptr);
        ptr(g_aux, 0x220, g_aux + 0x700);
        if (poucos(r, 3) == 0) wq(g_aux, 0x220, 0);
        ptr(g_aux, 0x418, g_aux + 0x200);
        ptr(g_aux, 0x520, g_aux + 0x800);
        wq(m, 0x198, v());
        wq(m, 0x1a0, v());
    };
    roda("dffd30", n, seed, setup_df,
         [&](char* m) { char* f = arma_df(m);
                        auto* p = reinterpret_cast<void*(MS*)(void*, void*, void*)>(ar.at(0x140dffd30))(m, f, m + R2); return fecha(m, p); },
         [&](char* m) { char* f = arma_df(m); auto* p = n_dffd30(m, f, m + R2); return fecha(m, p); });

    roda("e68250", n, seed, [](Rng&, char*) {},
         [](char* m) { auto* p = reinterpret_cast<void*(MS*)(void*)>(ar.at(0x140e68250))(m); return fecha(m, p); },
         [](char* m) { auto* p = n_e68250(m); return fecha(m, p); });

    // 5f6ba0: list of up to 4 nodes (0x30) at 0x40..; key at R1.
    auto arma_5f = [](char* m) {
        const int cnt = static_cast<u8>(m[0x1fc]) % 5;
        for (int i = 0; i < 4; i++) {
            char* no = m + 0x40 + i * 0x30;
            if (i + 1 < cnt) ptr(no, 0, no + 0x30); else wq(no, 0, 0);
            if (static_cast<u8>(m[0x1e0 + i]) & 1) ptr(no, 0x20, g_aux + 0x100);
            else wq(no, 0x20, 0);
        }
        if (cnt) ptr(m, R0, m + 0x40); else wq(m, R0, 0);
        if (static_cast<u8>(m[0x1f0]) & 1) ptr(m, R1 + 0x18, g_aux + 0x200);
        else wq(m, R1 + 0x18, 0);
        gset(0x141808780, g_aux + 0x300);
    };
    auto setup_5f = [](Rng& r, char* m) {
        for (int b : {0x100, 0x200, 0x400}) {
            wr<u32>(g_aux + b + 0x18, poucos(r, 8) ? 1 : 2);
            wr<u32>(g_aux + b + 0x1c, poucos(r, 8) ? 1 : 2);
        }
        ptr(g_aux, 0x318, g_aux + 0x400);
        for (int i = 0; i < 4; i++) {
            wr<u32>(m + 0x40 + i * 0x30 + 0x28, poucos(r, 4) ? 3 : 4);
            wr<u32>(m + 0x40 + i * 0x30 + 0x2c, poucos(r, 4) ? 5 : 6);
        }
        wr<u32>(m + R1 + 0x20, 3);
        wr<u32>(m + R1 + 0x24, 5);
    };
    roda("5f6ba0", n, seed, setup_5f,
         [&](char* m) { arma_5f(m);
                        auto* p = reinterpret_cast<void*(MS*)(void*, void*, void*)>(ar.at(0x1405f6ba0))(nullptr, m, m + R1); return fecha(m, p); },
         [&](char* m) { arma_5f(m); auto* p = n_5f6ba0(nullptr, m, m + R1); return fecha(m, p); });

    // 369df0: list at R0 {items, n}; items in g_aux (constants), obj in the arena.
    auto arma_369 = [](char* m) {
        ptr(m, R0, g_aux + 0x1000);
        gset(0x141672b18, (static_cast<u8>(m[0x1f0]) % 4) ? m + R1 : nullptr);
    };
    roda("369df0", n, seed,
         [](Rng& r, char* m) {
             for (int i = 0; i < 4; i++) {
                 char* it = g_aux + 0x1000 + i * 0x28;
                 ptr(it, 0x10, g_aux + 0x2000 + i * 0x200);
                 wq(it, 0x18, poucos(r, 5));
                 for (int j = 0; j < 5; j++)
                     wr<u32>(g_aux + 0x2000 + i * 0x200 + j * 0x28, poucos(r, 6) ? 0x11 : 0x10);
             }
             wq(m, R0 + 8, poucos(r, 5));
             wr<u32>(m + 0x180, poucos(r, 4) == 0);
         },
         [&](char* m) { arma_369(m);
                        reinterpret_cast<void(MS*)(int, void*)>(ar.at(0x140369df0))(rd<int>(m + 0x180), m); return fecha(m); },
         [&](char* m) { arma_369(m); n_369df0(rd<int>(m + 0x180), m); return fecha(m); });

    // 6abe10/6abea0: array of pointers at R1; constant objects in g_aux.
    auto arma_6a = [](char* m) {
        const int cnt = static_cast<u8>(m[0x1fc]) % 5;
        for (int i = 0; i < 4; i++) ptr(m, R1 + i * 8, g_aux + 0x100 * (1 + static_cast<u8>(m[0x1e0 + i]) % 4));
        ptr(m, R2, g_aux + 0x900);
        gset(0x1417a3c48, g_aux + 0x800);
        return m + R1 + cnt * 8;
    };
    auto setup_6a = [](Rng& r, char*) {
        for (int i = 1; i <= 4; i++) {
            char* o = g_aux + 0x100 * i;
            wr<u32>(o + 0x10, poucos(r, 4) ? 3 : poucos(r, 4));
            ptr(o, 0x18, g_aux + 0x500 + 0x40 * (i % 3));
            if (poucos(r, 3) == 0) wq(o, 0x18, 0);
        }
        for (int b : {0x500, 0x540, 0x580, 0x600}) {
            wr<u32>(g_aux + b + 0x10, poucos(r, 4) ? 3 : poucos(r, 4));
            wr<u32>(g_aux + b + 0x18, poucos(r, 3) ? 9 : 10);
            wr<u32>(g_aux + b + 0x1c, poucos(r, 3) ? 9 : 10);
        }
        ptr(g_aux, 0x818, g_aux + 0x600);
        wr<u32>(g_aux + 0x900, 9);
    };
    roda("6abe10", n, seed, setup_6a,
         [&](char* m) { char* f = arma_6a(m);
                        auto* p = reinterpret_cast<void*(MS*)(void*, void*, void*, void*)>(ar.at(0x1406abe10))(m, m + R1, f, g_aux + 0x900); return fecha(m, p); },
         [&](char* m) { char* f = arma_6a(m);
                        auto* p = n_6abe10(m, m + R1, f, reinterpret_cast<const u32*>(g_aux + 0x900)); return fecha(m, p); });
    roda("6abea0", n, seed, setup_6a,
         [&](char* m) { char* f = arma_6a(m);
                        auto* p = reinterpret_cast<void*(MS*)(void*, void*, void*, void*)>(ar.at(0x1406abea0))(m, m + R1, f, m + R2); return fecha(m, p); },
         [&](char* m) { char* f = arma_6a(m);
                        auto* p = n_6abea0(m, m + R1, f, reinterpret_cast<const u32* const*>(m + R2)); return fecha(m, p); });

    roda("3f1e00", n, seed,
         [](Rng& r, char* m) {
             for (int i = 0; i < 6; i++)
                 for (int j = 0; j < 2; j++) wq(g_aux, 0x30 + i * 0x1040 + j * 0x820, 100 + poucos(r, 20));
             wr<u32>(g_aux + 0xc, poucos(r, 4));
             for (int k = 0; k < 4; k++) wr<u32>(g_aux + 0x14 + 4 * k, poucos(r, 4) ? poucos(r, 6) : 4);
             wq(m, R0, 100 + poucos(r, 20));
             gset(0x14167d9e0, g_aux);
         },
         [](char* m) { int x = reinterpret_cast<int(MS*)(void*, void*)>(ar.at(0x1403f1e00))(m, m + R1);
                       return fecha(m) ^ static_cast<u32>(x); },
         [](char* m) { int x = n_3f1e00(reinterpret_cast<const u64*>(m), reinterpret_cast<u32*>(m + R1));
                       return fecha(m) ^ static_cast<u32>(x); });

    roda("1c1570", n, seed,
         [](Rng& r, char*) {
             ptr(g_aux, 0xb28, g_aux + 0x1000);
             wq(g_aux, 0x1000 + 0xa350, poucos(r, 7));
             wq(g_aux, 0x1000 + 0xa360, poucos(r, 9));
             for (int k = 0; k < 24; k++) wr<u32>(g_aux + 0x1000 + 0xa368 + 4 * k, poucos(r, 2) ? r.w() : poucos(r, 16));
             gset(0x1416f5250, g_aux);
         },
         [](char* m) { reinterpret_cast<V2>(ar.at(0x1401c1570))(m, m + R1); return fecha(m); },
         [](char* m) { n_1c1570(reinterpret_cast<u32*>(m), reinterpret_cast<u32*>(m + R1)); return fecha(m); });

    roda("75bb10", n, seed,
         [](Rng& r, char* m) {
             const u64 cap = 1ull << poucos(r, 3);
             const bool vazio = poucos(r, 16) == 0;
             wq(g_aux, 0x1b8, cap);
             ptr(g_aux, 0x1c0, g_aux + 0x1000);
             if (vazio) wq(g_aux, 0x1c0, 0);
             for (u64 b = 0; b < cap; b++) {
                 const u32 len = poucos(r, 4);
                 char* ant = g_aux + 0x1000 + b * 8;
                 for (u32 i = 0; i < len; i++) {
                     char* no = g_aux + 0x2000 + (b * 4 + i) * 0x20;
                     ptr(ant, 0, no);
                     wr<u32>(no + 8, poucos(r, 6) - 1);
                     wq(no, 0xc, r.g());
                     ant = no;
                 }
                 wq(ant, 0, 0);
             }
             wr<int>(m + 0x180, static_cast<int>(poucos(r, 6)) - 1);
             gset(0x1416f6558, g_aux);
         },
         [](char* m) { int x = reinterpret_cast<int(MS*)(int, void*)>(ar.at(0x14075bb10))(rd<int>(m + 0x180), m);
                       return fecha(m) ^ static_cast<u32>(x); },
         [](char* m) { int x = n_75bb10(rd<int>(m + 0x180), reinterpret_cast<u64*>(m));
                       return fecha(m) ^ static_cast<u32>(x); });

    auto t516 = [](char* m) { return rd<float>(m + 0x180); };
    roda("516240", n, seed,
         [](Rng& r, char* m) {
             for (u64 va : {0x141426398ull}) gset(va, reinterpret_cast<void*>(r.g()));
             wr<u32>(m + R0 + 0x10, poucos(r, 2));
             if (poucos(r, 4)) wr(m + 0x180, r.uni(-0.5f, 1.5f));
         },
         [&](char* m) { auto* p = reinterpret_cast<void*(MS*)(void*, void*, float)>(ar.at(0x140516240))(m, m + R1, t516(m)); return fecha(m, p); },
         [&](char* m) { auto* p = n_516240(m, reinterpret_cast<u8*>(m + R1), t516(m)); return fecha(m, p); });

    auto arma_5e = [](char* m) {
        if (static_cast<u8>(m[0x1f0]) & 1) ptr(m, 0x18, m + R1); else wq(m, 0x18, 0);
        ptr(m, 0x198, m + R2 + 0x40);
        gset(0x141808780, m + R2);
    };
    roda("5e3ae0", n, seed, [](Rng&, char*) {},
         [&](char* m) { arma_5e(m);
                        u64 x = reinterpret_cast<u64(MS*)(void*, void*)>(ar.at(0x1405e3ae0))(nullptr, m); return fecha(m) ^ x; },
         [&](char* m) { arma_5e(m); u64 x = n_5e3ae0(nullptr, m); return fecha(m) ^ x; });

    // 635bd0: array at R1 (up to 4), pair at R2 {k1*, k2*}.
    auto arma_635 = [](char* m) {
        const int cnt = static_cast<u8>(m[0x1fc]) % 5;
        for (int i = 0; i < 4; i++) ptr(m, R1 + i * 8, g_aux + 0x100 * (1 + static_cast<u8>(m[0x1e0 + i]) % 4));
        ptr(m, R2, g_aux + 0x900);
        ptr(m, R2 + 8, g_aux + 0x940);
        gset(0x1418080e0, g_aux + 0xa00);
        gset(0x141809348, g_aux + 0xb00);
        return m + R1 + cnt * 8;
    };
    auto setup_635 = [](Rng& r, char*) {
        auto v = [&] { return static_cast<u64>(poucos(r, 5) ? 5 : 6); };
        for (int i = 1; i <= 4; i++) {
            ptr(g_aux, 0x100 * i + 0x48, g_aux + 0x500 + 0x80 * (i - 1));
            if (poucos(r, 4) == 0) wq(g_aux, 0x100 * i + 0x48, 0);
        }
        for (int i = 0; i < 5; i++) {  // i==4: default (c)
            char* c = g_aux + 0x500 + 0x80 * i;
            ptr(c, 0x18, g_aux + 0xc00 + 0x40 * poucos(r, 3));
            if (poucos(r, 4) == 0) wq(c, 0x18, 0);
            ptr(c, 0x20, g_aux + 0xc00 + 0x40 * poucos(r, 3));
            if (poucos(r, 4) == 0) wq(c, 0x20, 0);
        }
        ptr(g_aux, 0xa18, g_aux + 0xcc0);
        ptr(g_aux, 0xa20, g_aux + 0xd00);
        ptr(g_aux, 0xb48, g_aux + 0x700);
        for (int b : {0x900, 0x940, 0xc00, 0xc40, 0xc80, 0xcc0, 0xd00}) {
            wq(g_aux, b + 0x18, v());
            wq(g_aux, b + 0x20, v());
        }
    };
    roda("635bd0", n, seed, setup_635,
         [&](char* m) { char* f = arma_635(m);
                        u64 x = reinterpret_cast<u64(MS*)(void*, void*, void*)>(ar.at(0x140635bd0))(m + R1, f, m + R2); return fecha(m) ^ x; },
         [&](char* m) { char* f = arma_635(m); u64 x = n_635bd0(m + R1, f, m + R2); return fecha(m) ^ x; });

    roda("832bb0", n, seed,
         [](Rng& r, char* m) {
             for (int k = 0; k < 0x3000; k += 4) wr<u32>(g_aux + k, r.w());
             gset(0x1417a47b0, g_aux + 0x1000);
             wr<int>(m, static_cast<int>(poucos(r, 16)) - 8);
         },
         [](char* m) { u32 x = reinterpret_cast<u32(MS*)(int)>(ar.at(0x140832bb0))(rd<int>(m)); return fecha(m) ^ x; },
         [](char* m) { u32 x = n_832bb0(rd<int>(m)); return fecha(m) ^ x; });

    roda("c15960", n, seed,
         [](Rng& r, char* m) {
             for (int k = 0; k < kBuf; k += 8) wq(m, k, r.g());
             wq(m, 0x1f8, poucos(r, 10) - 1ull);
         },
         [](char* m) { reinterpret_cast<void(MS*)(void*, void*, void*, long long)>(ar.at(0x140c15960))(
                           m, m + 8, m + R1, rd<long long>(m + 0x1f8)); return fecha(m); },
         [](char* m) { n_c15960(reinterpret_cast<u64*>(m), reinterpret_cast<u64*>(m + 8),
                                reinterpret_cast<const u64*>(m + R1), rd<long long>(m + 0x1f8)); return fecha(m); });
}

// Return in xmm0: stores at the end of the buffer for roda() to compare (NaN tolerated).
inline u64 ret_xmm(char* m, m4 v) { S(m + 0x1f0, v); return 0; }
inline u64 ret_ptr(const void* p) { return reinterpret_cast<u64>(p); }

void run_float(long N, u64 seed) {
    const long n = N;
    auto geo = [](Rng& r, char* m) { suave(r, m); };
#define ORIG(va, T) reinterpret_cast<T>(ar.at(va))
    roda("4eb850", n, seed,
         [](Rng& r, char* m) { suave(r, m, R1, R1 + 12);
                               if (poucos(r, 4) == 0) { wr(m + R1, 0.0f); wr(m + R1 + 8, 0.0f); } },
         [](char* m) { return ret_ptr(ORIG(0x1404eb850, void*(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return ret_ptr(n_4eb850(m, reinterpret_cast<const float*>(m + R1))); });
    roda("e433c0", n, seed, geo,
         [](char* m) { return ret_ptr(ORIG(0x140e433c0, void*(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return ret_ptr(n_e433c0(m, m + R1)); });
    roda("e436f0", n, seed, geo,
         [](char* m) { return ret_xmm(m, ORIG(0x140e436f0, m4(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return ret_xmm(m, n_e436f0(m, m + R1)); });
    roda("e43460", n, seed, geo,
         [](char* m) { return ret_ptr(ORIG(0x140e43460, void*(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return ret_ptr(n_e43460(m, m + R1)); });
    roda("e437b0", n, seed, geo,
         [](char* m) { return ret_xmm(m, ORIG(0x140e437b0, m4(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return ret_xmm(m, n_e437b0(m, m + R1)); });
    roda("e43590", n, seed, geo,
         [](char* m) { return ret_xmm(m, ORIG(0x140e43590, m4(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return ret_xmm(m, n_e43590(m, m + R1)); });
    roda("e40e40", n, seed, geo,
         [](char* m) { ORIG(0x140e40e40, V2)(m, m + R1); return 0ull; },
         [](char* m) { n_e40e40(m, m + R1); return 0ull; });
    roda("e534d0", n, seed, geo,
         [](char* m) { return ret_ptr(ORIG(0x140e534d0, void*(MS*)(void*, void*, void*))(m, m + R1, m + R2)); },
         [](char* m) { return ret_ptr(n_e534d0(m, m + R1, m + R2)); });
    roda("e55330", n, seed,
         [](Rng& r, char* m) {
             suave(r, m);
             if (poucos(r, 4)) {
                 for (int k = 0; k < 16; k += 4) {
                     const float a = r.uni(-0.5f, 1.0f);
                     wr(m + 0x50 + k, a);
                     wr(m + R1 + k, a + r.uni(-0.05f, 1.0f));
                 }
                 if (poucos(r, 2)) for (int k = 4; k < 16; k += 4) {
                     std::memcpy(m + 0x50 + k, m + 0x50, 4);
                     std::memcpy(m + R1 + k, m + R1, 4);
                 }
             }
         },
         [](char* m) { ORIG(0x140e55330, V2)(m, m + R1); return 0ull; },
         [](char* m) { n_e55330(m, m + R1); return 0ull; });
    // splats: replicates the 1st lane so that the "all lanes" tests pass.
    auto replica = [](char* m, int off) { for (int k = 4; k < 16; k += 4) std::memcpy(m + off + k, m + off, 4); };
    roda("e58050", n, seed,
         [&](Rng& r, char* m) { suave(r, m); if (poucos(r, 2)) replica(m, 0x1c0); },
         [](char* m) { return ret_ptr(ORIG(0x140e58050, void*(MS*)(void*, void*, void*, void*, void*, void*))(
                           m, m + 0x40, m + 0x60, m + R1, m + R2, m + 0x1c0)); },
         [](char* m) { return ret_ptr(n_e58050(m, m + 0x40, m + 0x60, m + R1, m + R2, m + 0x1c0)); });
    roda("e58c90", n, seed,
         [&](Rng& r, char* m) {
             suave(r, m);
             if (poucos(r, 2)) {
                 replica(m, R1 + 0x20);
                 replica(m, R1 + 0x30);
                 wr(m + 0xc, r.uni(0.0f, 1.5f));
                 wr(m + R1 + 0x30, r.uni(0.0f, 0.5f));
                 replica(m, R1 + 0x30);
                 wr(m + R1 + 0x20, r.uni(0.0f, 3.0f));
                 replica(m, R1 + 0x20);
             }
         },
         [](char* m) { return static_cast<u64>(ORIG(0x140e58c90, u8(MS*)(void*, void*, void*))(m, m + R2, m + R1)); },
         [](char* m) { return static_cast<u64>(n_e58c90(m, m + R2, m + R1)); });
    roda("e593e0", n, seed, geo,
         [](char* m) { return static_cast<u64>(ORIG(0x140e593e0, u8(MS*)(void*, void*))(m, m + R1)); },
         [](char* m) { return static_cast<u64>(n_e593e0(m, m + R1)); });
    roda("e5a380", n, seed, geo,
         [](char* m) { return ret_xmm(m, ORIG(0x140e5a380, m4(MS*)(void*, void*, void*, void*))(m, m + 0x40, m + R1, m + R2)); },
         [](char* m) { return ret_xmm(m, n_e5a380(m, m + 0x40, m + R1, m + R2)); });
    roda("e5b650", n, seed, geo,
         [](char* m) { return static_cast<u64>(ORIG(0x140e5b650, u8(MS*)(void*, void*))(m + R2, m)); },
         [](char* m) { return static_cast<u64>(n_e5b650(m + R2, m)); });
    auto arma_62 = [](char* m) {
        ptr(m, 0x20, m + R1);
        wr<int>(m + 0x40, static_cast<int>(static_cast<u8>(m[0x1fc]) % 8) - 1);
    };
    roda("e62bf0", n, seed, geo,
         [&](char* m) { arma_62(m);
                        auto* p = ORIG(0x140e62bf0, void*(MS*)(void*, void*, void*))(m, m + 0x1c0, m + R2);
                        wq(m, 0x20, 0); return ret_ptr(p); },
         [&](char* m) { arma_62(m); auto* p = n_e62bf0(m, m + 0x1c0, m + R2); wq(m, 0x20, 0); return ret_ptr(p); });
    roda("e63930", n, seed, geo,
         [](char* m) { return ret_xmm(m, ORIG(0x140e63930, m4(MS*)(void*, void*, void*, void*, void*))(
                           m, m + 0x40, m + R1, m + R2, m + 0x1c0)); },
         [](char* m) { return ret_xmm(m, n_e63930(m, m + 0x40, m + R1, m + R2, m + 0x1c0)); });
    // e6a630: body 0..0x120, world 0x130 {lim, arr@+0x48}, arr at 0x1a0 (3 x 32), def in g_aux.
    roda("e6a630", n, seed,
         [&](Rng& r, char* m) {
             suave(r, m);
             if (poucos(r, 2)) { replica(m, 0x130); wr(m + 0x114, r.uni(0.0f, 2.0f)); }
             wr<int>(g_aux + 0xbc, static_cast<int>(poucos(r, 3)));
             wr(g_aux + 0x84, r.uni(-3.0f, 3.0f));
         },
         [](char* m) { ptr(m, 0x178, m + 0x1a0);
                       ORIG(0x140e6a630, void(MS*)(void*, void*, void*))(m, m + 0x130, g_aux); wq(m, 0x178, 0); return 0ull; },
         [](char* m) { ptr(m, 0x178, m + 0x1a0); n_e6a630(m, m + 0x130, g_aux); wq(m, 0x178, 0); return 0ull; });
    roda("e7a380", n, seed,
         [](Rng& r, char* m) { suave(r, m); wr<int>(m + 0x1f8, static_cast<int>(poucos(r, 3))); },
         [](char* m) { return ret_ptr(ORIG(0x140e7a380, void*(MS*)(void*, void*, int))(m, m + R1, rd<int>(m + 0x1f8))); },
         [](char* m) { return ret_ptr(n_e7a380(m, m + R1, rd<int>(m + 0x1f8))); });
    roda("e800b0", n, seed,
         [](Rng& r, char* m) {
             suave(r, m);
             if (poucos(r, 8) == 0) std::memcpy(m + 0x150, m + 0x110, 16);
         },
         [](char* m) { ORIG(0x140e800b0, void(MS*)(void*, void*, void*))(m, m + R1, m + 0x140); return 0ull; },
         [](char* m) { n_e800b0(m, m + R1, m + 0x140); return 0ull; });
    // e815e0: constant mesh/half-edges/vertices in g_aux.
    roda("e815e0", n, seed,
         [](Rng& r, char* m) {
             suave(r, m);
             suave(r, g_aux, 0x10, 0x20);
             ptr(g_aux, 0x20, g_aux + 0x1000);
             ptr(g_aux, 0x38, g_aux + 0x100);
             for (int i = 0; i < 16; i++) {
                 const int alvo = static_cast<int>(poucos(r, 16));
                 g_aux[0x100 + 4 * i] = static_cast<char>(alvo - i);
                 g_aux[0x100 + 4 * i + 1] = static_cast<char>(poucos(r, 8));
             }
             for (int k = 0; k < 8 * 16; k += 4) wr(g_aux + 0x1000 + k, poucos(r, 8) ? r.uni(-3.0f, 3.0f) : r.especial());
             wr<int>(m + 0x1f8, static_cast<int>(poucos(r, 16)));
         },
         [](char* m) { ptr(m, 0, g_aux);
                       return ret_ptr(ORIG(0x140e815e0, void*(MS*)(void*, void*, int))(m, m + R1, rd<int>(m + 0x1f8))); },
         [](char* m) { ptr(m, 0, g_aux); return ret_ptr(n_e815e0(m, m + R1, rd<int>(m + 0x1f8))); });
#undef ORIG
}

void run(long N, u64 seed) {
    std::printf("--- seed %llu ---\n", static_cast<unsigned long long>(seed));
    run_int(N, seed);
    run_float(N, seed);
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
    std::printf("\n=== F4 leaf-global: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

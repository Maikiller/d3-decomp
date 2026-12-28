// F4BC runner — TIER B ENCADEADO float, frente A. Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4bc-float-a.csv.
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
//   uso: f4bc_float_a_runner <exe> [N]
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

// ---- reimpls portáveis (preencher) ----

// canoniza NaN SÓ em campo float de saída conhecido (convenção NaN==NaN)
inline void canon(char* m, int off) {
    float f;
    std::memcpy(&f, m + off, 4);
    const u32 q = 0x7fc00000u;
    if (f != f) std::memcpy(m + off, &q, 4);
}

// Ponteiros encadeados: o setup escreve no `base` um valor TAG|offset; a chamada
// (sobre a cópia mo/mn) reloca p/ o endereço real da própria cópia (reloc()).
constexpr u64 kTag = 0xA5C3F00D00000000ull;
inline void wp(char* m, int off, int alvo) { wq(m, off, kTag | static_cast<u64>(alvo)); }
void reloc(char* m) {
    for (int k = 0; k < kBuf; k += 8) {
        const u64 v = rq(m, k);
        if ((v >> 32) == (kTag >> 32)) wq(m, k, end_de(m) + (v & 0xffffffffull));
    }
}

template <class T> inline T rd(const char* p) { T v; std::memcpy(&v, p, sizeof v); return v; }
template <class T> inline void wr(char* p, T v) { std::memcpy(p, &v, sizeof v); }
inline char* rp(const char* p) { return reinterpret_cast<char*>(rd<u64>(p)); }
using i32 = std::int32_t;
using i64 = std::int64_t;
inline void mv(char* d, const char* s, int n) {  // load completo, depois store
    char t[0x50];
    std::memcpy(t, s, n);
    std::memcpy(d, t, n);
}
inline __m128 ss(const char* p) { return _mm_load_ss(reinterpret_cast<const float*>(p)); }
inline void sts(char* p, __m128 v) { _mm_store_ss(reinterpret_cast<float*>(p), v); }
inline __m128 k32(u32 u) { return _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(u))); }
inline float f32(u32 u) { float f; std::memcpy(&f, &u, 4); return f; }
inline u64 bitsf(float f) { u32 u; std::memcpy(&u, &f, 4); return u; }
inline u64 bitsd(double d) { u64 u; std::memcpy(&u, &d, 8); return u; }

// 0x140b55540 — ctor de string SSO + double
void* n_b55540(char* c, double d) {
    wr<u32>(c, 2);
    wr<double>(c + 8, d);
    wr<u64>(c + 0x18, 0);
    wr<u64>(c + 0x10, end_de(c + 0x28));
    wr<u64>(c + 0x20, 0x800000000000000full);
    c[0x28] = 0;
    wr<u64>(c + 0x38, 0);
    wr<u64>(c + 0x40, 0);
    wr<u64>(c + 0x48, 0);
    return c;
}

// 0x140adbb00 / 0x140adbba0 — find em árvore (chave int @0x18)
const char* busca_arvore(const char* h, i32 k) {
    const char* r = h;
    for (const char* n = rp(h); n;) {
        if (rd<i32>(n + 0x18) < k) n = rp(n + 0x10);
        else { r = n; n = rp(n + 8); }
    }
    if (r == h || k < rd<i32>(r + 0x18) || (r[0x2a] & 0xf)) return nullptr;
    return r;
}
double n_adbb00(const char* h, i32 k, double def) {
    const char* r = busca_arvore(h, k);
    return r ? rd<double>(r + 0x20) : def;
}
float n_adbba0(const char* h, i32 k, float def) {
    const char* r = busca_arvore(h, k);
    return r ? rd<float>(r + 0x20) : def;
}

// 0x140361110 — fração de células 0xff numa grade w*h
float n_361110(const char* c) {
    const i32 h = rd<i32>(c + 0x34);
    const i64 w = rd<i32>(c + 0x30);
    const u8* p = reinterpret_cast<const u8*>(rp(c + 0x28));
    u32 n = 0;
    for (i64 y = 0; y < h; y++, p += w)
        for (i64 x = 0; x < w; x++)
            if (p[x] == 0xff) n++;
    __m128 fw = _mm_set_ss(static_cast<float>(static_cast<i32>(w)));
    __m128 fh = _mm_set_ss(static_cast<float>(h));
    __m128 fn = _mm_set_ss(static_cast<float>(static_cast<i32>(n)));
    fh = _mm_mul_ss(fh, fw);
    return _mm_cvtss_f32(_mm_div_ss(fn, fh));
}

// 0x14089fc00 — coleta caixas que se sobrepõem
u32 n_89fc00(const char* c, const char* lo, const char* hi, char* out) {
    u32 n = 0;
    for (u32 i = 0; i < rd<u32>(c + 0x78); i++) {
        const char* b = rp(c + 0x80 + 8ull * i);
        if (!(rd<float>(hi) >= rd<float>(b + 0x18))) continue;
        if (!(rd<float>(b + 0x20) >= rd<float>(lo))) continue;
        if (rd<float>(b + 0x1c) > rd<float>(hi + 4)) continue;
        if (!(rd<float>(b + 0x24) >= rd<float>(lo + 4))) continue;
        wr<u64>(out + 8ull * n, end_de(b));
        n++;
    }
    return n;
}

// 0x1403441c0 — sift-up de heap, elemento 0x18, chave int
void n_3441c0(char* a, i64 top, i64 hole, const char* v) {
    while (hole > top) {
        const i64 par = (hole - 1) >> 1;
        if (rd<i32>(a + par * 24) >= rd<i32>(v)) break;
        mv(a + hole * 24, a + par * 24, 16);
        mv(a + hole * 24 + 16, a + par * 24 + 16, 8);
        hole = par;
    }
    mv(a + hole * 24, v, 16);
    mv(a + hole * 24 + 16, v + 16, 8);
}

// chave composta {i32@0, u32@0x10, i64@8, u32@0x14}: a < b
bool menor4(const char* a, const char* b) {
    const i32 k = rd<i32>(a), kb = rd<i32>(b);
    if (k != kb) return k < kb;
    const u32 u = rd<u32>(a + 0x10), ub = rd<u32>(b + 0x10);
    if (u != ub) return u < ub;
    const i64 q = rd<i64>(a + 8), qb = rd<i64>(b + 8);
    if (q != qb) return q < qb;
    return rd<u32>(a + 0x14) < rd<u32>(b + 0x14);
}

// 0x140344120 — sift-up com chave composta
void n_344120(char* a, i64 top, i64 hole, const char* v) {
    while (hole > top) {
        const i64 par = (hole - 1) >> 1;
        if (!menor4(a + par * 24, v)) break;
        mv(a + hole * 24, a + par * 24, 16);
        mv(a + hole * 24 + 16, a + par * 24 + 16, 8);
        hole = par;
    }
    mv(a + hole * 24, v, 16);
    mv(a + hole * 24 + 16, v + 16, 8);
}

// 0x140343ca0 — insertion sort, elemento 0x18, chave composta
void n_343ca0(char* first, char* last) {
    for (char* it = first + 24; it != last; it += 24) {
        char t[24];
        std::memcpy(t, it, 24);
        char* h = it;
        while (h != first && menor4(t, h - 24)) {
            mv(h, h - 24, 16);
            mv(h + 16, h - 8, 8);
            h -= 24;
        }
        std::memcpy(h, t, 24);
    }
}

// 0x140bb70d0 — insertion sort, elemento 0x14 {u32@4, flag u8@0x10}
void n_bb70d0(char* first, char* last) {
    for (char* it = first + 0x14; it != last; it += 0x14) {
        char t[0x14];
        std::memcpy(t, it, 0x14);
        const u8 f = static_cast<u8>(t[0x10]);
        const u32 k = rd<u32>(t + 4);
        char* h = it;
        while (h != first) {
            const char* p = h - 0x14;
            const bool pf = p[0x10] != 0;
            bool desloca;
            if (f) desloca = !pf || k < rd<u32>(p + 4);
            else desloca = !pf && k < rd<u32>(p + 4);
            if (!desloca) break;
            mv(h, p, 0x14);
            h -= 0x14;
        }
        std::memcpy(h, t, 0x14);
    }
}

// 0x140bb72c0 — insertion sort, elemento 0x50 {flag u8@8, u32@0x40, u64@0x48}
void n_bb72c0(char* first, char* last) {
    for (char* it = first + 0x50; it != last; it += 0x50) {
        char t[0x50];
        std::memcpy(t, it, 0x50);
        const bool f = t[8] != 0;
        const u32 k = rd<u32>(t + 0x40);
        const u64 q = rd<u64>(t + 0x48);
        char* h = it;
        while (h != first) {
            const char* p = h - 0x50;
            const bool pf = p[8] != 0;
            const u32 pk = rd<u32>(p + 0x40);
            const bool lt = k < pk || (k == pk && q < rd<u64>(p + 0x48));
            bool desloca;
            if (f) desloca = !pf || lt;
            else desloca = !pf && lt;
            if (!desloca) break;
            mv(h, p, 0x50);
            h -= 0x50;
        }
        std::memcpy(h, t, 0x50);
    }
}

// 0x140bb7f30 — sift-up, elemento 0x50
void n_bb7f30(char* a, i64 top, i64 hole, const char* v) {
    while (hole > top) {
        const i64 par = (hole - 1) >> 1;
        const char* p = a + par * 0x50;
        const bool pf = p[8] != 0, vf = v[8] != 0;
        const u32 pk = rd<u32>(p + 0x40), vk = rd<u32>(v + 0x40);
        const bool lt = pk < vk || (pk == vk && rd<u64>(p + 0x48) < rd<u64>(v + 0x48));
        bool move;
        if (pf) move = !vf || lt;
        else move = !vf && lt;
        if (!move) break;
        mv(a + hole * 0x50, p, 0x50);
        hole = par;
    }
    mv(a + hole * 0x50, v, 0x50);
}

// 0x140bb7d50 — sift-up, elemento 0x14 {u32@4, flag u8@0x10}
void n_bb7d50(char* a, i64 top, i64 hole, const char* v) {
    while (hole > top) {
        const i64 par = (hole - 1) >> 1;
        const char* p = a + par * 0x14;
        const bool pf = p[0x10] != 0, vf = v[0x10] != 0;
        const bool lt = rd<u32>(p + 4) < rd<u32>(v + 4);
        bool move;
        if (pf) move = !vf || lt;
        else move = !vf && lt;
        if (!move) break;
        mv(a + hole * 0x14, p, 0x14);
        hole = par;
    }
    mv(a + hole * 0x14, v, 0x14);
}

// 0x140143470 / 0x140143590 — adjust-heap (sift-down + sift-up), elemento 0x18
template <class MaiorDir, class Menor>
void ajusta_heap(char* a, i64 hole, i64 len, const char* v, MaiorDir dir, Menor menor) {
    const i64 lim = (len - 1) >> 1;
    const i64 top = hole;
    i64 idx = hole, h = hole;
    while (idx < lim) {
        const i64 base = 2 * idx;
        idx = base + (dir(a + (base + 2) * 24, a + (base + 1) * 24) ? 2 : 1);
        mv(a + h * 24, a + idx * 24, 16);
        mv(a + h * 24 + 16, a + idx * 24 + 16, 8);
        h = idx;
    }
    if (idx == lim && !(len & 1)) {
        mv(a + h * 24, a + len * 24 - 24, 16);
        mv(a + h * 24 + 16, a + len * 24 - 8, 8);
        h = len - 1;
    }
    while (top < h) {
        const i64 par = (h - 1) >> 1;
        if (!menor(a + par * 24, v)) break;
        mv(a + h * 24, a + par * 24, 16);
        mv(a + h * 24 + 16, a + par * 24 + 16, 8);
        h = par;
    }
    mv(a + h * 24, v, 16);
    mv(a + h * 24 + 16, v + 16, 8);
}
void n_143470(char* a, i64 hole, i64 len, const char* v) {
    ajusta_heap(a, hole, len, v,
                [](const char* r, const char* l) { return rd<i64>(r) >= rd<i64>(l); },
                [](const char* p, const char* x) { return rd<i64>(p) < rd<i64>(x); });
}
void n_143590(char* a, i64 hole, i64 len, const char* v) {
    ajusta_heap(a, hole, len, v,
                [](const char* r, const char* l) { return !(rd<u64>(r + 8) < rd<u64>(l + 8)); },
                [](const char* p, const char* x) { return rd<u64>(p + 8) < rd<u64>(x + 8); });
}

// 0x140665630 — avança iterador de hash até nó com id == *id
void* n_665630(char* out, char* it, const char* fim, const i32* id) {
    u64 cur = rd<u64>(it);
    const u64 end = rd<u64>(fim);
    while (cur != end && rd<i32>(reinterpret_cast<char*>(cur) + 0x14) != *id) {
        u64 prox = rd<u64>(reinterpret_cast<char*>(cur));
        wr<u64>(it, prox);
        cur = prox;
        if (!prox) {
            u64 b = rd<u64>(it + 8);
            const u64 e = rd<u64>(it + 16);
            b += 8;
            wr<u64>(it + 8, b);
            while (b < e) {
                cur = rd<u64>(reinterpret_cast<char*>(b));
                wr<u64>(it, cur);
                if (cur) break;
                b += 8;
                wr<u64>(it + 8, b);
            }
        }
    }
    mv(out, it, 24);
    return out;
}

// 0x1403e3820 — begin() de hash
void* n_3e3820(const char* c, char* out) {
    char* b = rp(c + 8);
    const u64 n = rd<u64>(c);
    if (!b) {
        const u64 e = n * 8;
        wr<u64>(out, 0);
        wr<u64>(out + 8, e);
        wr<u64>(out + 16, e);
        return out;
    }
    u64 cur = rd<u64>(b);
    u64 p = end_de(b);
    const u64 e = end_de(b) + n * 8;
    if (!cur) {
        p += 8;
        while (p < e) {
            cur = rd<u64>(reinterpret_cast<char*>(p));
            if (cur) break;
            p += 8;
        }
    }
    wr<u64>(out, cur);
    wr<u64>(out + 8, p);
    wr<u64>(out + 16, e);
    return out;
}

// 0x14053e180 — ctor
void* n_53e180(char* c) {
    std::memset(c, 0, 0x60);
    wr<u32>(c + 0x30, 0);
    wr<u64>(c + 0x34, 1);
    wr<u32>(c + 0x3c, 1);
    wr<u32>(c + 0x40, 1);
    wr<u64>(c + 0x48, 0);
    std::memset(c + 0x60, 0, 0x20);
    wr<u64>(c + 0x80, 8);
    wr<u64>(c + 0x90, 0);
    wr<u64>(c + 0x88, 0);
    wr<u32>(c + 0x98, 0x3f800000);
    wr<u64>(c + 0xa0, 0);
    return c;
}

// 0x140b7dc90 / dd40 / de00 — ctors de nó com muitos args
void* ctor_b7d(char* c, u64 a2, const char* a3, u8 a4, u64 a5, u32 a6, const u64* a7, const u64* a8,
               const char* a9, u8 a10, u8 a11, u32 a12, u64 a13, u64 a14, u8 tipo, int n9) {
    wr<u64>(c, 0);
    wr<u64>(c + 0x18, end_de(c + 0x18));
    wr<u64>(c + 0x20, end_de(c + 0x18));
    wr<u64>(c + 0x28, a2);
    wr<u64>(c + 0x30, a5);
    mv(c + 0x38, a9, 16);
    if (n9 > 16) {
        mv(c + 0x48, a9 + 16, 16);
        mv(c + 0x58, a9 + 32, 8);
    }
    wr<u64>(c + 0x60, a13);
    wr<u64>(c + 0x68, a14);
    mv(c + 0x70, a3, 16);
    wr<u64>(c + 0x80, *a7);
    wr<u64>(c + 0x88, *a8);
    wr<u32>(c + 0x90, a6);
    wr<u32>(c + 0x94, a12);
    c[0x98] = static_cast<char>(a4);
    c[0x99] = static_cast<char>(a11);
    c[0x9a] = static_cast<char>(a10);
    c[0x9b] = static_cast<char>(tipo);
    return c;
}

// 0x140b7deb0 — ctor variante
void* n_b7deb0(char* c, u64 a2, const char* a3, u8 a4, u64 a5, u32 a6, u64 a7, const u64* a8,
               const u64* a9, u64 a10, u8 a11, u8 a12, u32 a13, u64 a14, u64 a15, u64 a16) {
    wr<u64>(c, 0);
    wr<u64>(c + 0x18, end_de(c + 0x18));
    wr<u64>(c + 0x20, end_de(c + 0x18));
    wr<u64>(c + 0x28, a2);
    wr<u64>(c + 0x30, a5);
    wr<u64>(c + 0x38, a7);
    wr<u64>(c + 0x40, a16);
    wr<u64>(c + 0x48, 0);
    wr<u64>(c + 0x50, a10);
    wr<u64>(c + 0x60, a14);
    wr<u64>(c + 0x68, a15);
    mv(c + 0x70, a3, 16);
    wr<u64>(c + 0x80, *a8);
    wr<u64>(c + 0x88, *a9);
    wr<u32>(c + 0x90, a6);
    wr<u32>(c + 0x94, a13);
    c[0x98] = static_cast<char>(a4);
    c[0x99] = static_cast<char>(a12);
    c[0x9a] = static_cast<char>(a11 | 2);
    c[0x9b] = 1;
    return c;
}

// 0x14018ca00 — cópia de 0x40 bytes
void* n_18ca00(char* d, const char* s) {
    mv(d, s, 0x40);
    return d;
}

// 0x1404d3f50 — extrai o máximo (int@0xc, float@0x10) e remove
u64 n_4d3f50(i32* cnt, char* a, u32* out) {
    const i32 n = *cnt;
    i32 best = 0;
    for (i32 i = 1; i < n; i++) {
        const char* e = a + i * 24;
        const char* b = a + best * 24;
        const i32 ki = rd<i32>(e + 0xc), kb = rd<i32>(b + 0xc);
        if (ki > kb) best = i;
        else if (ki == kb && !(rd<float>(b + 0x10) >= rd<float>(e + 0x10))) best = i;
    }
    char* b = a + static_cast<i64>(best) * 24;
    const u32 d = rd<u32>(b + 8);
    const u64 q = rd<u64>(b);
    *out = d;
    const i64 last = static_cast<i64>(*cnt) * 24 - 24;
    mv(b, a + last, 16);
    mv(b + 16, a + last + 16, 8);
    --*cnt;
    return q;
}

// 0x1408cd940 — posição -> célula (x,y)
void n_8cd940(const i32* g, const char* pos, i32* ox, i32* oy) {
    const __m128 esc = k32(0x3ecccccd);
    auto piso = [&](const char* p) {
        const __m128 f = _mm_mul_ss(ss(p), esc);
        u32 v = static_cast<u32>(_mm_cvttss_si32(f));
        if (!(_mm_cvtss_f32(f) >= 0.0f)) v--;
        return static_cast<i32>(v);
    };
    const i32 x = piso(pos), y = piso(pos + 4);
    if (x >= 0) {
        *ox = x / g[0] - g[4];
        if (*ox > g[2]) *ox = g[2];
    } else {
        *ox = -1;
    }
    if (y >= 0) {
        *oy = y / g[1] - g[5];
        if (*oy > g[3]) *oy = g[3];
    } else {
        *oy = -1;
    }
}

// 0x140d12920 — união de AABBs de uma lista
void n_d12920(const char* c, char* out) {
    const char* no = rp(c);
    if (!no) {
        std::memset(out, 0, 24);
        return;
    }
    mv(out, no, 16);
    mv(out + 16, no + 16, 8);
    const char* n = rp(rp(c) + 0x48);
    if (!n) return;
    __m128 a1 = ss(out + 4), a2 = ss(out + 8), a3 = ss(out + 12), a4 = ss(out + 16), a5 = ss(out + 20);
    do {
        sts(out, _mm_min_ss(ss(n), ss(out)));
        a1 = _mm_max_ss(ss(n + 4), a1);
        sts(out + 4, a1);
        a2 = _mm_min_ss(ss(n + 8), a2);
        sts(out + 8, a2);
        a3 = _mm_max_ss(ss(n + 12), a3);
        sts(out + 12, a3);
        a4 = _mm_min_ss(ss(n + 16), a4);
        sts(out + 16, a4);
        a5 = _mm_max_ss(ss(n + 20), a5);
        sts(out + 20, a5);
        n = rp(n + 0x48);
    } while (n);
}

// 0x1407cf690 — sift-down de heap com índice de volta no objeto
void n_7cf690(const char* c, i32 i) {
    for (;;) {
        char* arr = rp(c + 8);
        const i32 cnt = rd<i32>(c + 4);
        const i32 d = static_cast<i32>(2u * static_cast<u32>(i));
        i32 ch = d + 1;
        const i32 r = ch + 1;
        char* cur = arr + static_cast<i64>(i) * 16;
        char* alvo = nullptr;
        if (r < cnt) {
            const float k = rd<float>(cur);
            char* l = arr + (static_cast<i64>(d) + 1) * 16;
            char* rr = arr + (static_cast<i64>(d) + 2) * 16;
            const float kl = rd<float>(l), kr = rd<float>(rr);
            if (!(kl >= kr)) {
                const bool acima = k > kl;
                alvo = acima ? l : nullptr;
                if (!acima) ch = 0;
            } else {
                if (kr >= k) return;
                alvo = rr;
                ch = r;
            }
        } else {
            if (ch >= cnt) return;
            alvo = arr + static_cast<i64>(ch) * 16;
            if (!(rd<float>(cur) > rd<float>(alvo))) return;
        }
        if (!alvo) return;
        char a[16], b[16];
        std::memcpy(a, cur, 16);
        std::memcpy(b, alvo, 16);
        std::memcpy(alvo, a, 16);
        std::memcpy(cur, b, 16);
        wr<std::uint16_t>(rp(cur + 8) + 0x26, static_cast<std::uint16_t>(i));
        i = ch;
        wr<std::uint16_t>(rp(alvo + 8) + 0x26, static_cast<std::uint16_t>(ch));
    }
}

// 0x14037cf20 — monta 4 vértices (stride 0x2c)
void n_37cf20(char* out, const char* pos, const char* uv1, const char* uv2, const char* uv3,
              const u8* c1, const u8* c2, float off, float z) {
    auto cor = [](const u8* c) {
        return (static_cast<u32>(c[3]) << 24) | (static_cast<u32>(c[0]) << 16) |
               (static_cast<u32>(c[1]) << 8) | c[2];
    };
    const u32 a = cor(c1), b = cor(c2);
    static const int tbl[4] = {0, 3, 1, 2};
    for (int i = 0; i < 4; i++) {
        const int j = tbl[i];
        const __m128 y = _mm_add_ss(_mm_set_ss(off), ss(pos + j * 8 + 4));
        const __m128 x = _mm_add_ss(_mm_set_ss(off), ss(pos + j * 8));
        char* v = out + i * 0x2c;
        sts(v, x);
        sts(v + 4, y);
        wr<float>(v + 8, z);
        wr<u32>(v + 0xc, a);
        wr<u32>(v + 0x10, b);
        mv(v + 0x14, uv1 + j * 8, 4);
        mv(v + 0x18, uv1 + j * 8 + 4, 4);
        mv(v + 0x1c, uv2 + j * 8, 4);
        mv(v + 0x20, uv2 + j * 8 + 4, 4);
        mv(v + 0x24, uv3 + j * 8, 4);
        mv(v + 0x28, uv3 + j * 8 + 4, 4);
    }
}

// 0x1408f4d50 — interseção de segmentos, t em *out
int n_8f4d50(const char* a, const char* b, const char* c, const char* d, char* out) {
    const __m128 ax = ss(a), ay = ss(a + 4), bx = ss(b), by = ss(b + 4);
    const __m128 cx = ss(c), cy = ss(c + 4), dx = ss(d), dy = ss(d + 4);
    const __m128 s2 = _mm_sub_ss(_mm_mul_ss(_mm_sub_ss(ax, dx), _mm_sub_ss(by, dy)),
                                 _mm_mul_ss(_mm_sub_ss(bx, dx), _mm_sub_ss(ay, dy)));
    const __m128 s1 = _mm_sub_ss(_mm_mul_ss(_mm_sub_ss(ax, cx), _mm_sub_ss(by, cy)),
                                 _mm_mul_ss(_mm_sub_ss(bx, cx), _mm_sub_ss(ay, cy)));
    if (_mm_cvtss_f32(_mm_mul_ss(s1, s2)) >= 0.0f) return 0;
    const __m128 s3 = _mm_sub_ss(_mm_mul_ss(_mm_sub_ss(cx, ax), _mm_sub_ss(dy, ay)),
                                 _mm_mul_ss(_mm_sub_ss(cy, ay), _mm_sub_ss(dx, ax)));
    const __m128 s4 = _mm_sub_ss(_mm_add_ss(s3, s1), s2);
    if (_mm_cvtss_f32(_mm_mul_ss(s4, s3)) >= 0.0f) return 0;
    sts(out, _mm_div_ss(s3, _mm_sub_ss(s3, s4)));
    return 1;
}

// 0x140839af0 — limita ponto a um raio restante
int n_839af0(char* o, const char* id, const char* c, char* ido, char* p) {
    __m128 rest = ss(o + 0x5c);
    const float eps = f32(0x358637bd);
    if (!(_mm_cvtss_f32(rest) >= eps)) return 1;
    const __m128 dx = _mm_sub_ss(ss(p), ss(c));
    const __m128 dy = _mm_sub_ss(ss(p + 4), ss(c + 4));
    const __m128 len = _mm_sqrt_ss(_mm_add_ss(_mm_mul_ss(dy, dy), _mm_mul_ss(dx, dx)));
    if (!(_mm_cvtss_f32(len) > eps)) return 1;
    const __m128 usado = ss(o + 0x80);
    rest = _mm_sub_ss(rest, usado);
    if (!(_mm_cvtss_f32(len) > _mm_cvtss_f32(rest))) {
        sts(o + 0x80, _mm_add_ss(usado, len));
        return 1;
    }
    __m128 z = _mm_sub_ss(ss(p + 8), ss(c + 8));
    const __m128 t = _mm_div_ss(rest, len);
    z = _mm_add_ss(_mm_mul_ss(z, t), ss(c + 8));
    const __m128 x = _mm_add_ss(_mm_mul_ss(t, dx), ss(c));
    const __m128 y = _mm_add_ss(_mm_mul_ss(t, dy), ss(c + 4));
    sts(p + 8, z);
    sts(p, x);
    sts(p + 4, y);
    mv(p + 8, c + 8, 4);
    mv(ido, id, 8);
    mv(o + 0x80, o + 0x5c, 4);
    return 0;
}

// 0x140a68fe0 — soma thing->q@0x18 de todos os nós da hash
u64 n_a68fe0(const char* c) {
    const char* b = rp(c + 0x3e0);
    u64 soma = 0;
    if (!b) return 0;
    const char* n = rp(b);
    const char* p = b;
    const char* e = b + rd<u64>(c + 0x3d8) * 8;
    if (!n) {
        p += 8;
        while (p < e) {
            n = rp(p);
            if (n) break;
            p += 8;
        }
    }
    while (n) {
        const char* t = rp(n + 8);
        if (t) soma += rd<u64>(t + 0x18);
        n = rp(n);
        if (n) continue;
        p += 8;
        if (p >= e) break;
        n = rp(p);
        if (n) continue;
        p += 8;
        while (p < e) {
            n = rp(p);
            if (n) break;
            p += 8;
        }
    }
    return soma;
}

// 0x140cdc240 — índices de fase por modo
void n_cdc240(char* c) {
    static const u32 tab[45] = {
        0xbe800000, 0x3e800000, 0, 0, 0, 0, 0, 0, 4,
        0xbe000000, 0x3e000000, 0xbec00000, 0x3ec00000, 0, 0, 0, 0, 5,
        0xbe4ccccd, 0x3e4ccccd, 0, 0xbecccccd, 0x3ecccccd, 0, 0, 0, 6,
        0xbe4ccccd, 0x3e4ccccd, 0, 0, 0xbecccccd, 0x3ecccccd, 0, 0, 8,
        0xbe126e98, 0x3e126e98, 0, 0, 0xbe926e98, 0x3e926e98, 0xbedba5e3, 0x3edba5e3, 0};
    i32 modo = rd<i32>(c + 0x3d0);
    i32 r;
    if (modo == 2) r = 0;
    else if (modo == 4) r = 1;
    else if (modo == 5) r = 2;
    else if (modo == 6) r = 3;
    else if (modo == 8) r = 4;
    else if (modo <= 0) return;
    else r = -1;
    i64 i = 0;
    do {
        __m128 v = ss(c + 0x228);
        if (r >= 0) {
            const __m128 t = _mm_mul_ss(_mm_set_ss(f32(tab[i + 9 * r])), ss(c + 0x230));
            v = _mm_sub_ss(v, t);
        } else {
            __m128 t = _mm_div_ss(_mm_set_ss(5.0f), _mm_set_ss(static_cast<float>(modo)));
            t = _mm_mul_ss(t, ss(c + 0x230));
            v = _mm_sub_ss(v, t);
        }
        v = _mm_mul_ss(v, ss(c + 0x254));
        i32 k = _mm_cvttss_si32(v);
        char* o = c + 0x288 + 4 * i;
        wr<i32>(o, k);
        const i32 tam = rd<i32>(c + 0x258);
        if (k >= tam) wr<i32>(o, static_cast<i32>(static_cast<u32>(k) - static_cast<u32>(tam)));
        else if (k < 0) wr<i32>(o, static_cast<i32>(static_cast<u32>(k) + static_cast<u32>(tam)));
        modo = rd<i32>(c + 0x3d0);
        i++;
    } while (static_cast<i32>(i) < modo);
}

// 0x140c875f0 — valida e registra curva de pontos
int n_c875f0(char* o, const char* p, i32 n) {
    if (n < 0) return 0x1f;
    if (p && n > 0) {
        for (i64 i = 0; i < n; i++) {
            const char* e = p + i * 12;
            auto ruim = [](u32 u) { return (u & 0x7f800000) == 0x7f800000; };
            if (ruim(rd<u32>(e + 8)) || ruim(rd<u32>(e + 4)) || ruim(rd<u32>(e))) return 0x1d;
            if (i > 0 && !(rd<float>(e) > rd<float>(e - 12))) return 0x1f;
            const float y = rd<float>(e + 4);
            if (!(y >= 0.0f) || y > 1.0f) return 0x1f;
        }
    }
    wr<u32>(o + 0x48, rd<u32>(o + 0x48) | 4);
    wr<u64>(o + 0xe0, end_de(p));
    wr<i32>(o + 0xe8, n);
    return 0;
}

// 0x140c94f70 — copia pontos de uma voz (inverte sinal em versões >= 0x6d)
int n_c94f70(const char* h, i32* n, char* out) {
    if (!h || !n || !out) return 0x1f;
    const char* v = rp(h);
    if (!v) return 0x1f;
    i32 q = *n;
    if (q <= 0) return 0x1f;
    const char* s = rp(v + 0xb0);
    if (!s) return 0x1c;
    const i32 mx = rd<i32>(s + 0x11358);
    if (q >= mx) q = mx;
    *n = q;
    if (q <= 0) return 0;
    i32 i = 0;
    do {
        const char* e = s + 0x10ff0 + static_cast<i64>(i) * 0x70;
        char* o = out + 0x18 + static_cast<i64>(i) * 0x30;
        mv(o - 0x18, e - 0x18, 8);
        mv(o - 0x10, e - 0x10, 4);
        mv(o - 0xc, e, 8);
        mv(o - 4, e + 8, 4);
        mv(o, e + 0x30, 8);
        mv(o + 8, e + 0x38, 4);
        mv(o + 0xc, e + 0x18, 8);
        mv(o + 0x14, e + 0x20, 4);
        if ((s[0x48] & 4) && rd<u32>(rp(v + 0xf0)) >= 0x6d) {
            for (int d : {-0x10, -4, 8, 0x14}) wr<u32>(o + d, rd<u32>(o + d) ^ 0x80000000u);
        }
        i++;
    } while (i < *n);
    return 0;
}

// 0x140a9cb30 — preenche o vec3 em cada elemento (stride 0x100) e no destino
void* n_a9cb30(char* ret, char* first, char* last, const char* v) {
    if (first != last) {
        const u32 a = rd<u32>(v), b = rd<u32>(v + 4), c = rd<u32>(v + 8);
        for (char* p = first; p != last; p += 0x100) {
            wr<u32>(p + 0xc, a);
            wr<u32>(p + 0x10, b);
            wr<u32>(p + 0x14, c);
        }
    }
    const u32 z = rd<u32>(v + 8);
    mv(ret, v, 8);
    wr<u32>(ret + 8, z);
    return ret;
}

inline __m128 fa(__m128 a, __m128 b) { return _mm_add_ss(a, b); }
inline __m128 fs(__m128 a, __m128 b) { return _mm_sub_ss(a, b); }
inline __m128 fm(__m128 a, __m128 b) { return _mm_mul_ss(a, b); }
inline __m128 fd(__m128 a, __m128 b) { return _mm_div_ss(a, b); }
inline float fv(__m128 a) { return _mm_cvtss_f32(a); }

// 0x140bbb650 — ctor
void* n_bbb650(char* c) {
    std::memset(c + 0x10, 0, 0x80);
    wr<u64>(c, 0);
    wr<u64>(c + 8, end_de(c + 8));
    wr<u64>(c + 0x10, end_de(c + 8));
    c[0x18] = 1;
    wr<u32>(c + 0x1c, 0xffffffff);
    c[0x70] = 0;
    wr<u64>(c + 0x80, 0);
    return c;
}

// 0x1401d24a0 — dist² do ponto (cruzamento em z) à sua projeção no plano
float n_1d24a0(const char* a, const char* b, const char* c, const char* d, const char* n) {
    const __m128 bz = ss(b + 8);
    __m128 t = _mm_setzero_ps();
    __m128 dz = fs(ss(a + 8), bz);
    if (std::fabs(fv(dz)) > f32(0x358637bd)) t = fd(fs(ss(c + 8), bz), dz);
    __m128 dy = fs(ss(a + 4), ss(b + 4));
    __m128 dx = fs(ss(a), ss(b));
    const __m128 nz = ss(n + 8), ny = ss(n + 4), nx = ss(n);
    const __m128 pz = fa(fm(dz, t), bz);
    const __m128 py = fa(fm(dy, t), ss(b + 4));
    const __m128 px = fa(fm(dx, t), ss(b));
    const __m128 ez = fm(fs(pz, ss(d + 8)), nz);
    const __m128 ey = fm(fs(py, ss(d + 4)), ny);
    const __m128 ex = fm(fs(px, ss(d)), nx);
    const __m128 k = fa(fa(ey, ex), ez);
    const __m128 rz = fs(pz, fa(fm(nz, k), ss(d + 8)));
    const __m128 rx = fs(px, fa(fm(nx, k), ss(d)));
    const __m128 ry = fs(py, fa(fm(ny, k), ss(d + 4)));
    return fv(fa(fa(fm(ry, ry), fm(rx, rx)), fm(rz, rz)));
}

// busca em árvore (head = obj+0x10): valor float em node+off, ou 0
float valor_arvore(const char* h, i32 k, int off) {
    const char* r = h;
    for (const char* n = rp(h); n;) {
        if (rd<i32>(n + 0x18) < k) n = rp(n + 0x10);
        else { r = n; n = rp(n + 8); }
    }
    if (r == h || k < rd<i32>(r + 0x18)) return 0.0f;
    return rd<float>(r + off);
}
void soma_sat(u8* out, const u8* cor) {
    for (int i = 0; i < 3; i++) {
        const u32 v = static_cast<u32>(cor[0xc + i]) + out[i];
        out[i] = static_cast<u8>(v < 0xff ? v : 0xff);
    }
}
// 0x1405d6540 / 0x1405d63e0 — acumula cor das entradas cujo peso cai na janela
template <class Aceita>
void acumula(const char* obj, u8* out, const u8* cor, int off, Aceita aceita) {
    for (u64 i = 0; i < 0x94; i++) {
        const bool ult = i == 0x93;
        const i32 key = ult ? 0x9a : static_cast<i32>(i + 1);
        const u64 oc = ult ? 0x268 : 4 + 4 * i;
        const u64 of = ult ? 0x4d4 : 0x270 + 4 * i;
        if (!aceita(valor_arvore(obj + 0x10, key, off))) continue;
        soma_sat(out + oc, cor);
        wr<u32>(reinterpret_cast<char*>(out) + of, 1);
    }
}
void n_5d6540(const char* obj, u8* out, float f, const u8* cor) {
    const __m128 um = _mm_set_ss(1.0f);
    __m128 hi = fs(um, _mm_set_ss(f));
    hi = fa(hi, hi);
    const float lo = fv(_mm_max_ss(fs(hi, um), _mm_setzero_ps()));
    const float h = fv(hi);
    acumula(obj, out, cor, 0x20, [&](float v) { return v > lo && !(v >= h); });
}
void n_5d63e0(const char* obj, u8* out, float f, const u8* cor) {
    const __m128 meio = _mm_set_ss(0.5f);
    const __m128 x4 = _mm_max_ss(fs(_mm_set_ss(f), meio), _mm_setzero_ps());
    const float x5 = fv(fs(meio, _mm_set_ss(f)));
    const float b = fv(fs(meio, x4));
    const float c = fv(fa(x4, meio));
    const float d = fv(fa(_mm_set_ss(f), meio));
    acumula(obj, out, cor, 0x1c, [&](float v) {
        if (v > x5 && !(v >= b)) return true;
        return v > c && !(v >= d);
    });
}

// 0x1401b6390 — cópia de struct 0x98
void* n_1b6390(char* d, const char* s) {
    std::memcpy(d, s, 0x98);
    return d;
}

// 0x140142480 — make_heap, elemento 0x10 {i64, u32}
void n_142480(char* a, char* last) {
    const i64 n = (last - a) >> 4;
    i64 ini = n >> 1;
    if (ini <= 0) return;
    const i64 lim = (n - 1) >> 1;
    do {
        --ini;
        const i64 vk = rd<i64>(a + ini * 16);
        const u32 vu = rd<u32>(a + ini * 16 + 8);
        i64 h = ini, c = ini;
        while (c < lim) {
            c = 2 * c + 2;
            const char* r = a + c * 16;
            const i64 rk = rd<i64>(r), lk = rd<i64>(r - 16);
            if (rk < lk || (rk == lk && rd<u32>(r + 8) < rd<u32>(r - 8))) c--;
            mv(a + h * 16, a + c * 16, 8);
            mv(a + h * 16 + 8, a + c * 16 + 8, 4);
            h = c;
        }
        if (c == lim && !(n & 1)) {
            mv(a + h * 16, a + n * 16 - 16, 8);
            mv(a + h * 16 + 8, a + n * 16 - 8, 4);
            h = n - 1;
        }
        while (ini < h) {
            const i64 par = (h - 1) >> 1;
            const i64 pk = rd<i64>(a + par * 16);
            if (!(pk < vk || (pk == vk && rd<u32>(a + par * 16 + 8) < vu))) break;
            wr<i64>(a + h * 16, pk);
            mv(a + h * 16 + 8, a + par * 16 + 8, 4);
            h = par;
        }
        wr<i64>(a + h * 16, vk);
        wr<u32>(a + h * 16 + 8, vu);
    } while (ini > 0);
}

// 0x14018bc40 — quaternion -> matriz 3x3
void n_18bc40(const char* q, char* m) {
    const __m128 x = ss(q), y = ss(q + 4), z = ss(q + 8), w = ss(q + 12);
    const __m128 um = _mm_set_ss(1.0f);
    const __m128 zy = fm(z, y), yx = fm(y, x), zx = fm(z, x), wx = fm(w, x), wy = fm(w, y), wz = fm(w, z);
    __m128 yy = fm(y, y), zz = fm(z, z), xx = fm(x, x);
    yy = fa(yy, yy);
    xx = fa(xx, xx);
    zz = fa(zz, zz);
    __m128 d = fs(yx, wz);
    d = fa(d, d);
    __m128 e = fs(zx, wy);
    e = fa(e, e);
    sts(m + 0xc, d);
    sts(m, fs(um, fa(yy, zz)));
    sts(m + 8, e);
    sts(m + 0x18, fa(fa(zx, zx), fa(wy, wy)));
    sts(m + 0x10, fs(um, fa(zz, xx)));
    sts(m + 4, fa(fa(yx, yx), fa(wz, wz)));
    sts(m + 0x20, fs(um, fa(yy, xx)));
    sts(m + 0x14, fa(fa(wx, wx), fa(zy, zy)));
    __m128 g = fs(zy, wx);
    sts(m + 0x1c, fa(g, g));
}

// 0x1401e88e0 — avalia curva de chaves {t, tipo, x, y} em lista
int n_1e88e0(const char* o, float t, char* out) {
    if (rd<u32>(o + 0x18) == 0) return 0;
    const char* no = rp(o + 8);
    const char* k = rp(no);
    auto copia = [&](const char* key) {
        mv(out, key + 8, 4);
        mv(out + 4, key + 12, 4);
        return 1;
    };
    if (!(t >= rd<float>(k))) return copia(k);
    const char* ult = rp(rp(o + 0x10));
    if (t > rd<float>(ult)) return copia(ult);
    const char* ant;
    for (;;) {
        k = rp(no);
        ant = no;
        no = rp(no + 0x10);
        if (!(t >= rd<float>(k))) break;
        if (!no) return copia(ult);
    }
    const char* p = rp(rp(ant + 8));
    __m128 kx = ss(k + 8), ky = ss(k + 12);
    const __m128 px = ss(p + 8), py = ss(p + 12);
    const __m128 u = fd(fs(_mm_set_ss(t), ss(p)), fs(ss(k), ss(p)));
    const u32 tipo = rd<u32>(k + 4);
    __m128 x, y;
    if (tipo == 0 || tipo == 1) {
        const __m128 s = fm(fs(_mm_set_ss(3.0f), fa(u, u)), fm(u, u));
        x = fa(fm(fs(kx, px), s), px);
        y = fa(fm(fs(ky, py), s), py);
    } else if (tipo == 2) {
        x = fa(fm(fs(kx, px), u), px);
        y = fa(fm(fs(ky, py), u), py);
    } else {
        const float uf = fv(u);
        const bool eq = uf == 1.0f || uf != uf;
        bool atual = true;
        if (!eq) {
            const float d = std::fabs(fv(fs(_mm_set_ss(1.0f), u)));
            atual = !(d >= f32(0x358637bd));
        }
        x = atual ? kx : px;
        y = atual ? ky : py;
    }
    sts(out, x);
    sts(out + 4, y);
    return 1;
}

// 0x1404d58d0 — esfera envolvente (centro da AABB + raio)
void n_4d58d0(char* out, const char* obj) {
    const __m128 mx = _mm_set_ss(f32(0x7f7fffff)), mn = _mm_set_ss(f32(0xff7fffff));
    __m128 lx = mx, ly = mx, lz = mx, hx = mn, hy = mn, hz = mn;
    for (const char* n = rp(obj + 8); n;) {
        const char* p = rp(n);
        n = rp(n + 0x10);
        const __m128 x = ss(p + 4), y = ss(p + 8), z = ss(p + 12);
        lx = _mm_min_ss(x, lx);
        hx = _mm_max_ss(x, hx);
        ly = _mm_min_ss(y, ly);
        hy = _mm_max_ss(y, hy);
        lz = _mm_min_ss(z, lz);
        hz = _mm_max_ss(z, hz);
    }
    const __m128 meio = _mm_set_ss(0.5f);
    const __m128 cx = fm(fa(lx, hx), meio);
    const __m128 cy = fm(fa(hy, ly), meio);
    const __m128 cz = fm(fa(hz, lz), meio);
    sts(out, cx);
    sts(out + 4, cy);
    sts(out + 8, cz);
    __m128 r = _mm_setzero_ps();
    for (const char* n = rp(obj + 8); n;) {
        const char* p = rp(n);
        n = rp(n + 0x10);
        const __m128 b = fs(cy, ss(p + 8)), a = fs(cx, ss(p + 4)), c = fs(cz, ss(p + 12));
        r = _mm_max_ss(fa(fa(fm(b, b), fm(a, a)), fm(c, c)), r);
    }
    sts(out + 12, _mm_sqrt_ss(r));
}

// 0x14018c7b0 / 0x1405ab8a0 / 0x1404bf380 — rotação de vetor por quaternion
// ordem_d=true: D soma y antes de x (0x1405ab8a0); t = translação (q+0x10) ou null
void rot_quat(const char* q, const char* v, char* out, bool ordem_d, bool transl) {
    const __m128 qx = ss(q), qy = ss(q + 4), qz = ss(q + 8), qw = ss(q + 12);
    const __m128 vx = ss(v), vy = ss(v + 4), vz = ss(v + 8);
    const __m128 A = fa(fs(fm(qy, vz), fm(qz, vy)), fm(vx, qw));
    const __m128 B = fa(fs(fm(vx, qz), fm(qx, vz)), fm(qw, vy));
    const __m128 C = fa(fs(fm(qx, vy), fm(vx, qy)), fm(qw, vz));
    const __m128 D = ordem_d ? fa(fa(fm(qy, vy), fm(qx, vx)), fm(qz, vz))
                             : fa(fa(fm(qx, vx), fm(vy, qy)), fm(qz, vz));
    const __m128 xa = fs(fm(C, qy), fm(B, qz)), ya = fs(fm(A, qz), fm(C, qx)), za = fs(fm(B, qx), fm(A, qy));
    if (!transl) {
        sts(out, fa(fa(xa, fm(qx, D)), fm(A, qw)));
        sts(out + 4, fa(fa(ya, fm(qy, D)), fm(B, qw)));
        sts(out + 8, fa(fa(za, fm(qz, D)), fm(C, qw)));
    } else {
        sts(out, fa(fa(xa, ss(q + 0x10)), fa(fm(qx, D), fm(A, qw))));
        sts(out + 4, fa(fa(ya, fm(qy, D)), fa(fm(B, qw), ss(q + 0x14))));
        sts(out + 8, fa(fa(za, fm(qz, D)), fa(fm(C, qw), ss(q + 0x18))));
    }
}

// 0x140c83ac0 — converte posição/tamanho entre unidades de áudio
int n_c83ac0(const char* f, u32* p1, i32 ua, u32* p2, i32 ub) {
    auto ruim = [](i32 u) { return (static_cast<u32>(u - 1) & 0xfffffffcu) != 0 || u == 3; };
    if (ruim(ua) || ruim(ub)) return 0x13;
    auto bits = [&]() -> u64 {
        switch (rd<u32>(f + 0x28)) {
            case 1: return 8;
            case 2: return 16;
            case 3: return 24;
            case 4:
            case 5: return 32;
            default: return 0;
        }
    };
    auto tempo = [&](u32 v) {
        const __m128 x = fd(fm(_mm_set_ss(static_cast<float>(static_cast<i64>(v))), _mm_set_ss(1000.0f)), ss(f + 0x6c));
        return static_cast<u32>(_mm_cvttss_si64(x));
    };
    auto bytes = [&](u32 v) {
        const u64 b = bits();
        u32 r = v;
        if (b) r = static_cast<u32>((static_cast<u64>(v) * b) >> 3);
        return r * rd<u32>(f + 0x68);
    };
    if (p1) {
        if (ua == 2) *p1 = rd<u32>(f + 0x4c);
        else if (ua == 4) *p1 = bytes(rd<u32>(f + 0x4c));
        else if (ua == 1) *p1 = tempo(rd<u32>(f + 0x4c));
    }
    if (p2) {
        const u32 v = rd<u32>(f + 0x4c) - 1 + rd<u32>(f + 0x50);
        if (ub == 2) *p2 = v;
        else if (ub == 4) *p2 = bytes(v);
        else if (ub == 1) *p2 = tempo(v);
    }
    return 0;
}

// 0x140cd09c0 — biquad com coeficientes em rampa
void n_cd09c0(const char* in, char* out, u32 n, const char* c, const char* st, char* z, i32 passo) {
    const __m128 c0 = ss(c), c1 = ss(c + 4), c2 = ss(c + 8), c3 = ss(c + 12), c4 = ss(c + 16);
    const __m128 s0 = ss(st), s1 = ss(st + 4), s2 = ss(st + 8), s3 = ss(st + 12), s4 = ss(st + 16);
    __m128 z1 = ss(z), z2 = ss(z + 4);
    __m128 a0 = _mm_setzero_ps(), a1 = a0, a2 = a0, a3 = a0, a4 = a0;
    const i64 d = static_cast<i64>(passo) * 4;
    for (i64 off = 0; n != 0; n--, off += d) {
        const __m128 x = ss(in + off);
        const __m128 k3 = fa(a3, c3);
        a3 = fa(a3, s3);
        const __m128 k0 = fa(a0, c0);
        a0 = fa(a0, s0);
        const __m128 y = fa(fm(k0, x), z1);
        const __m128 k1 = fa(a1, c1);
        a1 = fa(a1, s1);
        sts(out + off, y);
        z1 = fs(fm(k1, x), fm(k3, y));
        const __m128 k4 = fa(a4, c4);
        a4 = fa(a4, s4);
        z1 = fa(z1, z2);
        const __m128 k2 = fa(a2, c2);
        a2 = fa(a2, s2);
        z2 = fs(fm(k2, x), fm(k4, y));
    }
    sts(z + 4, z2);
    sts(z, z1);
}

// 0x140ca9650 — soft-clip
int n_ca9650(char* o, const char* in, char* out, u32 a, i32 b) {
    __m128 g = ss(o + 0x210);
    const __m128 alvo = ss(o + 0x218);
    if (fv(g) != fv(alvo) && fv(g) == fv(g) && fv(alvo) == fv(alvo)) {
        sts(o + 0x210, alvo);
        g = alvo;
    }
    if (!in) return 0;
    const __m128 um = _mm_set_ss(1.0f);
    const __m128 k = (fv(g) >= 1.0f) ? _mm_set_ss(f32(0x469c355d)) : fd(fa(g, g), fs(um, g));
    const __m128 k1 = fa(k, um);
    const u32 n = a * static_cast<u32>(b);
    for (u32 i = 0; i < n; i++) {
        const __m128 x = ss(in + 4ull * i);
        const __m128 ax = _mm_set_ss(f32(rd<u32>(in + 4ull * i) & 0x7fffffffu));
        sts(out + 4ull * i, fd(fm(x, k1), fa(fm(ax, k), um)));
    }
    return 0;
}

// 0x1408a3bb0 — segmento x plano do triângulo
int n_8a3bb0(const char* p0, const char* p1, const char* a, const char* b, const char* c, char* t, char* hit) {
    wr<u32>(t, 0x3f800000);
    const __m128 ax = ss(a), ay = ss(a + 4), az = ss(a + 8);
    const __m128 ux = fs(ss(b), ax), uy = fs(ss(b + 4), ay), uz = fs(ss(b + 8), az);
    const __m128 vx = fs(ss(c), ax), vy = fs(ss(c + 4), ay), vz = fs(ss(c + 8), az);
    __m128 nx = fs(fm(uy, vz), fm(uz, vy));
    __m128 ny = fs(fm(uz, vx), fm(ux, vz));
    __m128 nz = fs(fm(ux, vy), fm(uy, vx));
    const __m128 l2 = fa(fa(fm(ny, ny), fm(nx, nx)), fm(nz, nz));
    if (!(fv(l2) >= f32(0x2b8cbccc))) return 0;
    const float eps = f32(0x358637bd);
    const __m128 len = _mm_sqrt_ss(l2);
    if (fv(len) > eps) {
        const __m128 inv = fd(_mm_set_ss(1.0f), len);
        nx = fm(nx, inv);
        ny = fm(ny, inv);
        nz = fm(nz, inv);
    }
    const __m128 d0 = fa(fa(fm(fs(ss(p0 + 4), ay), ny), fm(fs(ss(p0), ax), nx)), fm(fs(ss(p0 + 8), az), nz));
    __m128 d1 = fa(fa(fm(fs(ss(p1 + 4), ay), ny), fm(fs(ss(p1), ax), nx)), fm(fs(ss(p1 + 8), az), nz));
    const float f0 = fv(d0), f1 = fv(d1);
    if (f0 > 0.0f || !(f1 >= 0.0f)) {
        if (f1 > 0.0f) return 0;
        if (!(f0 >= 0.0f)) return 0;
    }
    d1 = fs(d1, d0);
    __m128 r = _mm_setzero_ps();
    if (std::fabs(fv(d1)) > eps) r = _mm_xor_ps(fd(d0, d1), k32(0x80000000u));
    sts(t, r);
    const __m128 x = fa(fm(fs(ss(p1), ss(p0)), r), ss(p0));
    const __m128 y = fa(fm(fs(ss(p1 + 4), ss(p0 + 4)), r), ss(p0 + 4));
    const __m128 z = fa(fm(fs(ss(p1 + 8), ss(p0 + 8)), r), ss(p0 + 8));
    sts(hit, x);
    sts(hit + 4, y);
    sts(hit + 8, z);
    return 1;
}

// 0x140c99ca0 — matriz de mixagem é "trivial"?
int n_c99ca0(i32 n, i32 m, const char* mat) {
    const float eps = f32(0x37a7c5ac);
    auto ab = [](const char* p) { return std::fabs(rd<float>(p)); };
    if (n == 2) {
        if (ab(mat + 4) > eps || ab(mat + 0x80) > eps) return 9;
        return 0;
    }
    if (n == 8) {
        for (int i = 0; i < 8; i++) {
            const char* l = mat + i * 0x80;
            auto v = [&](int j) { return _mm_set_ss(ab(l + 4 * j)); };
            const __m128 s76 = fa(v(7), v(6)), s54 = fa(v(5), v(4));
            const __m128 s32 = fa(v(3), v(2)), s01 = fa(v(0), v(1));
            __m128 s = fa(fa(s76, s54), fa(s32, s01));
            s = fs(s, v(i));
            if (fv(s) > eps) return 9;
        }
        return 0;
    }
    for (i64 i = 0; i < n; i++)
        for (i64 j = 0; j < m; j++)
            if (i != j && ab(mat + (i * 32 + j) * 4) > eps) return 9;
    return 0;
}

// 0x140ca9be0 — rampa de ganho em PCM16 (fade)
void n_ca9be0(char* buf, i32 ch, i32 total, i32 per, i32 rest) {
    const __m128 passo = fd(_mm_set_ss(1.0f), _mm_set_ss(static_cast<float>(static_cast<i32>(static_cast<u32>(rest) + 1))));
    char* p = buf + 2ll * static_cast<i32>(static_cast<u32>(ch) * static_cast<u32>(per));
    __m128 g = passo;
    while (rest != 0) {
        const i32 soma = static_cast<i32>(static_cast<u32>(per) + static_cast<u32>(rest));
        const i32 q = (soma < total ? soma : total) - per;
        for (u32 f = static_cast<u32>(q); f != 0; f--) {
            const __m128 gk = fm(g, _mm_set_ss(f32(0x38000100)));
            for (i32 c = 0; c < ch; c++, p += 2) {
                const __m128 s = fm(_mm_cvtepi32_ps(_mm_cvtsi32_si128(rd<std::int16_t>(p))), gk);
                const float v = fv(s);
                std::uint16_t o;
                if (v > 1.0f) o = 0x7fff;
                else if (!(v >= -1.0f)) o = 0x8000;
                else o = static_cast<std::uint16_t>(_mm_cvttss_si32(fm(s, _mm_set_ss(f32(0x46fffe00)))));
                wr<std::uint16_t>(p, o);
            }
            g = fa(g, passo);
        }
        per = 0;
        p = buf;
        rest -= q;
    }
}

// 0x1405d6eb0 — Catmull-Rom de 6 canais
void n_5d6eb0(const char* o, i32 idx, i32 i, float tf) {
    const char* pts = rp(o + 0x30);
    const i32 ult = rd<i32>(o + 4) - 1;
    const i32 i0 = i - 1 < 0 ? 0 : i - 1;
    i32 i2 = i + 1, i3 = i + 2;
    if (ult < i2) i2 = ult;
    if (ult < i3) i3 = ult;
    const __m128 t = _mm_set_ss(tf), meio = _mm_set_ss(0.5f);
    const __m128 t2 = fm(t, t), t22 = fa(t2, t2), t3 = fm(t2, t);
    const __m128 t315 = fm(t3, _mm_set_ss(3.0f));
    const __m128 w0 = fm(fs(fs(t22, t3), t), meio);
    const __m128 w1 = fa(fm(fs(t315, fm(t2, _mm_set_ss(5.0f))), meio), _mm_set_ss(1.0f));
    const __m128 w2 = fa(fs(t22, fm(t315, meio)), fm(t, meio));
    const __m128 w3 = fm(fs(t3, t2), meio);
    char* out = rp(o + 0x28) + static_cast<i64>(idx) * 32;
    const char* p0 = pts + static_cast<i64>(i0) * 24;
    const char* p1 = pts + static_cast<i64>(i) * 24;
    const char* p2 = pts + static_cast<i64>(i2) * 24;
    const char* p3 = pts + static_cast<i64>(i3) * 24;
    for (int c = 0; c < 6; c++) {
        const __m128 a = fa(fm(w1, ss(p1 + 4 * c)), fm(w0, ss(p0 + 4 * c)));
        const __m128 b = fa(fm(w3, ss(p3 + 4 * c)), fm(w2, ss(p2 + 4 * c)));
        sts(out + 4 * c, fa(a, b));
    }
}

// 0x1406c71d0 — banco de filtros IIR (waveshaper + biquad)
int n_6c71d0(const char* o, const char* in, char* out, u32 frames, i32 nch, const i32* pch) {
    const i64 n = *pch;
    if (nch != static_cast<i32>(n)) return 0x35;
    char* base = rp(o + 8);
    char* fim = base + n * 0x5c;
    for (u32 f = 0; f < frames; f++) {
        if (base == fim) continue;
        for (char* c = base; c != fim; c += 0x5c) {
            __m128 x = ss(in);
            if (fv(x) > 1.0f) x = _mm_set_ss(f32(0x3f7fffef));
            else if (!(fv(x) >= -1.0f)) x = _mm_set_ss(f32(0xbf7fffef));
            if (!(f32(0x38d1b717) >= rd<float>(c))) {
                const float ax = std::fabs(fv(x));
                if (!(ax >= rd<float>(c + 4))) {
                    if (!(ax >= rd<float>(c + 8))) {
                        x = fm(x, ss(c + 0x10));
                    } else {
                        const bool pos = fv(x) > 0.0f;
                        x = fm(x, ss(c + 0x14));
                        x = pos ? fa(x, ss(c + 0x18)) : fs(x, ss(c + 0x18));
                    }
                }
            }
            x = fm(x, ss(c + 0x50));
            in += 4;
            const __m128 y1 = ss(c + 0x3c), y0 = ss(c + 0x38), z0 = ss(c + 0x44), z1 = ss(c + 0x48);
            __m128 acc = fm(y1, ss(c + 0x24));
            __m128 v = fm(fm(x, _mm_set_ss(f32(0x3e5fc4c9))), x);
            v = fs(_mm_set_ss(f32(0x3f79bee1)), v);
            acc = fa(acc, fm(ss(c + 0x28), ss(c + 0x40)));
            v = fm(v, x);
            const __m128 a0 = fm(y0, ss(c + 0x20));
            v = fm(v, ss(c + 0x58));
            sts(c + 0x40, y1);
            sts(c + 0x3c, y0);
            sts(c + 0x38, v);
            const __m128 a1 = fa(fm(v, ss(c + 0x1c)), a0);
            sts(c + 0x48, z0);
            const __m128 a2 = fm(z0, ss(c + 0x2c));
            acc = fa(acc, a1);
            const __m128 a3 = fm(z1, ss(c + 0x30));
            acc = fs(acc, a2);
            const __m128 a4 = fm(ss(c + 0x34), ss(c + 0x4c));
            sts(c + 0x4c, z1);
            acc = fs(acc, a3);
            acc = fs(acc, a4);
            sts(c + 0x44, acc);
            sts(out, acc);
            out += 4;
        }
    }
    return 0;
}

// 0x140a1ef10 — dst[i] |= ~src[off+i]
void n_a1ef10(char* dst, u32 off, u32 n, const char* obj) {
    for (u32 i = 0; i < n; i++)
        dst[i] = static_cast<char>(static_cast<u8>(dst[i]) | static_cast<u8>(~static_cast<u8>(rp(obj + 0x10)[static_cast<u32>(off + i)])));
    if (n != 0x20) wr<u64>(dst + 0x18, ~0ull);
}

// 0x1404a6e20 / 0x1404ad7a0 / 0x1404dcd10 — compõe transformação {quat, pos, [escala@0x1c]}
void compoe(const char* p, char* out, const char* c, bool escala, bool t_fim, bool s_out) {
    const __m128 qx = ss(p), qy = ss(p + 4), qz = ss(p + 8), qw = ss(p + 12);
    __m128 vx = ss(c + 0x10), vy = ss(c + 0x14), vz = ss(c + 0x18);
    if (escala) {
        const __m128 k = ss(p + 0x1c);
        vx = fm(k, vx);
        vy = fm(k, vy);
        vz = fm(k, vz);
    }
    const __m128 A = fa(fs(fm(qy, vz), fm(qz, vy)), fm(vx, qw));
    const __m128 B = fa(fs(fm(vx, qz), fm(qx, vz)), fm(qw, vy));
    const __m128 C = fa(fs(fm(qx, vy), fm(vx, qy)), fm(qw, vz));
    const __m128 D = fa(fa(fm(qx, vx), fm(vy, qy)), fm(qz, vz));
    const __m128 xa = fs(fm(C, qy), fm(B, qz)), ya = fs(fm(A, qz), fm(C, qx)), za = fs(fm(B, qx), fm(A, qy));
    const __m128 tx = ss(p + 0x10), ty = ss(p + 0x14), tz = ss(p + 0x18);
    const __m128 x = t_fim ? fa(fa(xa, fm(qx, D)), fa(fm(A, qw), tx)) : fa(fa(xa, tx), fa(fm(qx, D), fm(A, qw)));
    sts(out + 0x10, x);
    sts(out + 0x14, fa(fa(ya, fm(qy, D)), fa(fm(B, qw), ty)));
    sts(out + 0x18, fa(fa(za, fm(qz, D)), fa(fm(C, qw), tz)));

    const __m128 cx = ss(c), cy = ss(c + 4), cz = ss(c + 8), cw = ss(c + 12);
    sts(out + 12, fs(fs(fs(fm(qw, cw), fm(cx, qx)), fm(cy, qy)), fm(qz, cz)));
    const __m128 rx = fa(fa(fs(fm(cz, qy), fm(cy, qz)), fm(qx, cw)), fm(cx, qw));
    const __m128 ry = fa(fa(fs(fm(cx, qz), fm(qx, cz)), fm(cw, qy)), fm(qw, cy));
    const __m128 rz = fa(fa(fs(fm(qx, cy), fm(cx, qy)), fm(cw, qz)), fm(qw, cz));
    sts(out, rx);
    sts(out + 4, ry);
    sts(out + 8, rz);
    if (s_out) sts(out + 0x1c, fm(ss(c + 0x1c), ss(p + 0x1c)));
}

// 0x140d124d0 — recalcula AABB de nós {bbox, flags@0x18, prox@0x30, a@0x38, b@0x40, lista@0x48}
void n_d124d0(const char*, char* no) {
    while (no) {
        u32 fl = rd<u32>(no + 0x18);
        if (!(fl & 4)) {
            const char* a = rp(no + 0x38);
            const char* b = rp(no + 0x40);
            __m128 m[6];
            m[0] = _mm_min_ss(ss(b), ss(a));
            m[1] = _mm_max_ss(ss(a + 4), ss(b + 4));
            m[2] = _mm_min_ss(ss(a + 8), ss(b + 8));
            m[3] = _mm_max_ss(ss(a + 12), ss(b + 12));
            m[4] = _mm_min_ss(ss(a + 16), ss(b + 16));
            m[5] = _mm_max_ss(ss(a + 20), ss(b + 20));
            for (int k = 0; k < 6; k++) sts(no + 4 * k, m[k]);
            auto junta = [&](const char* l) {
                for (; l; l = rp(l + 0x48)) {
                    for (int k = 0; k < 6; k++) {
                        const __m128 v = ss(l + 4 * k);
                        const bool minimo = !(k & 1);
                        if (k == 0) m[k] = _mm_min_ss(m[k], v);
                        else m[k] = minimo ? _mm_min_ss(v, m[k]) : _mm_max_ss(v, m[k]);
                        sts(no + 4 * k, m[k]);
                    }
                }
            };
            junta(rp(no + 0x48));
            fl |= 8;
            wr<u32>(no + 0x18, fl);
            if (a[0x18] & 4) junta(rp(a + 0x48));
            if (b[0x18] & 4) junta(rp(b + 0x48));
        }
        no = rp(no + 0x30);
    }
}

// 0x140ccb040 — limitador de pico (ganho por bloco)
int n_ccb040(char* o, const char* in, char* out, u32 blocos, u32 tam) {
    const __m128 piso = ss(o + 0x220), gmax = ss(o + 0x224), rel = ss(o + 0x228);
    if (!in) return 0;
    for (u32 b = 0; b < blocos; b++) {
        __m128 pico = fs(ss(o + 0x210), rel);
        sts(o + 0x210, pico);
        if (!(fv(pico) >= fv(piso))) {
            sts(o + 0x210, piso);
            pico = piso;
        }
        const u32 ini = b * tam;
        for (u32 i = 0; i < tam; i++) {
            const __m128 v = _mm_set_ss(f32(rd<u32>(in + 4ull * (ini + i)) & 0x7fffffffu));
            if (fv(v) > fv(pico)) {
                sts(o + 0x210, v);
                pico = v;
            }
        }
        const __m128 g = _mm_min_ss(fd(_mm_set_ss(1.0f), pico), gmax);
        for (u32 i = 0; i < tam; i++) sts(out + 4ull * (ini + i), fm(g, ss(in + 4ull * (ini + i))));
    }
    return 0;
}

// 0x140cd0b80 — dois biquads em cascata com coeficientes em rampa
void n_cd0b80(const char* in, char* out, u32 n, const char* c, const char* st, char* z, i32 passo) {
    const __m128 c0 = ss(c), c1 = ss(c + 4), c2 = ss(c + 8), c3 = ss(c + 12), c4 = ss(c + 16);
    const __m128 s0 = ss(st), s1 = ss(st + 4), s2 = ss(st + 8), s3 = ss(st + 12), s4 = ss(st + 16);
    __m128 z0 = ss(z), z1 = ss(z + 4), z2 = ss(z + 8), z3 = ss(z + 12);
    __m128 a0 = _mm_setzero_ps(), a1 = a0, a2 = a0, a3 = a0, a4 = a0;
    const i64 d = static_cast<i64>(passo) * 4;
    for (i64 off = 0; n != 0; n--, off += d) {
        const __m128 x = ss(in + off);
        const __m128 k4 = fa(a4, c4), k1 = fa(a1, c1), k0 = fa(a0, c0), k2 = fa(a2, c2), k3 = fa(a3, c3);
        a1 = fa(a1, s1);
        a0 = fa(a0, s0);
        a2 = fa(a2, s2);
        a3 = fa(a3, s3);
        const __m128 y1 = fa(fm(k0, x), z0);
        z0 = fa(fs(fm(k1, x), fm(k3, y1)), z1);
        const __m128 y2 = fa(fm(k0, y1), z2);
        z1 = fs(fm(k2, x), fm(k4, y1));
        sts(out + off, y2);
        z2 = fa(fs(fm(k1, y1), fm(k3, y2)), z3);
        z3 = fs(fm(k2, y1), fm(k4, y2));
        a4 = fa(a4, s4);
    }
    sts(z, z0);
    sts(z + 4, z1);
    sts(z + 8, z2);
    sts(z + 12, z3);
}

void run(long N, u64 seed) {
// bloco padrão: orig e nossa reloca os ponteiros e devolve fecha()
#define CHAMA(expr_ret) [&](char* m) -> u64 { reloc(m); expr_ret; }
    {
        auto o = reinterpret_cast<void*(MS*)(char*, double)>(ar.at(0x140b55540));
        static double d;
        roda("b55540", N, seed,
             [](Rng& r, char*) { const u64 u = r.g(); std::memcpy(&d, &u, 8); },
             [&](char* m) { void* p = o(m, d); return fecha(m, p); },
             [&](char* m) { void* p = n_b55540(m, d); return fecha(m, p); });
    }
    {
        static i32 k;
        static double dd;
        static float df;
        auto arvore = [](Rng& r, char* m) {
            // head em R0; 5 nós de 0x30 em R1; filhos só p/ índices maiores (acíclico)
            wq(m, R0, 0);
            if (r.g() % 8) wp(m, R0, R1);
            for (int i = 0; i < 5; i++) {
                char* n = m + R1 + i * 0x30;
                for (int off : {0x8, 0x10}) {
                    const int j = i + 1 + static_cast<int>(r.g() % 4);
                    if (j < 5 && r.g() % 4) wp(n, off, R1 + j * 0x30);
                    else wq(n, off, 0);
                }
                wr<i32>(n + 0x18, static_cast<i32>(r.g() % 8) - 2);
                if (r.g() % 2) n[0x2a] = static_cast<char>(n[0x2a] & 0xf0);
            }
            k = static_cast<i32>(r.g() % 8) - 2;
            u64 u = r.g();
            std::memcpy(&dd, &u, 8);
            df = r.especial();
        };
        auto od = reinterpret_cast<double(MS*)(char*, i32, double)>(ar.at(0x140adbb00));
        roda("adbb00", N, seed, arvore,
             CHAMA(const u64 v = bitsd(od(m, k, dd)); return fecha(m) ^ v),
             CHAMA(const u64 v = bitsd(n_adbb00(m, k, dd)); return fecha(m) ^ v));
        auto of = reinterpret_cast<float(MS*)(char*, i32, float)>(ar.at(0x140adbba0));
        roda("adbba0", N, seed, arvore,
             CHAMA(const u64 v = bitsf(of(m, k, df)); return fecha(m) ^ v),
             CHAMA(const u64 v = bitsf(n_adbba0(m, k, df)); return fecha(m) ^ v));
    }
    {
        auto o = reinterpret_cast<float(MS*)(char*)>(ar.at(0x140361110));
        roda("361110", N, seed,
             [](Rng& r, char* m) {
                 wr<i32>(m + 0x30, static_cast<i32>(r.g() % 16) - 3);
                 wr<i32>(m + 0x34, static_cast<i32>(r.g() % 12) - 3);
                 wp(m, 0x28, R1);
                 for (int i = R1; i < kBuf; i++) m[i] = (r.g() % 3) ? static_cast<char>(0xff) : static_cast<char>(r.g());
             },
             CHAMA(const u64 v = bitsf(o(m)); return fecha(m) ^ v),
             CHAMA(const u64 v = bitsf(n_361110(m)); return fecha(m) ^ v));
    }
    {
        auto o = reinterpret_cast<u32(MS*)(char*, char*, char*, char*)>(ar.at(0x14089fc00));
        roda("89fc00", N, seed,
             [](Rng& r, char* m) {
                 wr<u32>(m + 0x78, static_cast<u32>(r.g() % 7));
                 for (int i = 0; i < 6; i++) wp(m, 0x80 + 8 * i, R1 + static_cast<int>(r.g() % 4) * 0x28);
                 auto peq = [&](int off) { wr<float>(m + off, static_cast<float>(static_cast<int>(r.g() % 7) - 3)); };
                 for (int b = 0; b < 4; b++)
                     for (int c = 0x18; c < 0x28; c += 4)
                         if (r.g() % 4) peq(R1 + b * 0x28 + c);
                 for (int off : {0x1d0, 0x1d4, 0x1e0, 0x1e4})
                     if (r.g() % 4) peq(off);
             },
             CHAMA(const u64 v = o(m, m + 0x1d0, m + 0x1e0, m + 0x1a0); return fecha(m) ^ v),
             CHAMA(const u64 v = n_89fc00(m, m + 0x1d0, m + 0x1e0, m + 0x1a0); return fecha(m) ^ v));
    }
    {
        static i64 top, hole;
        auto heap = [](Rng& r, char* m) {
            top = static_cast<i64>(r.g() % 3);
            hole = static_cast<i64>(r.g() % 13);
            for (int e = 0; e < 14; e++) {
                const int b = e == 13 ? R2 : e * 24;
                if (e == 13 || b + 24 <= R2) {
                    wr<i32>(m + b, static_cast<i32>(r.g() % 5) - 2);
                    wr<i64>(m + b + 8, static_cast<i64>(r.g() % 4) - 2);
                    wr<u32>(m + b + 0x10, static_cast<u32>(r.g() % 3) - 1);
                    wr<u32>(m + b + 0x14, static_cast<u32>(r.g() % 3) - 1);
                }
            }
        };
        // val em R2 = 0x180 (fora do heap: hole <= 12 -> até 0x138)
        using F = void(MS*)(char*, i64, i64, char*);
        auto o1 = reinterpret_cast<F>(ar.at(0x1403441c0));
        roda("3441c0", N, seed, heap,
             [&](char* m) { o1(m, top, hole, m + R2); return fecha(m); },
             [&](char* m) { n_3441c0(m, top, hole, m + R2); return fecha(m); });
        auto o2 = reinterpret_cast<F>(ar.at(0x140344120));
        roda("344120", N, seed, heap,
             [&](char* m) { o2(m, top, hole, m + R2); return fecha(m); },
             [&](char* m) { n_344120(m, top, hole, m + R2); return fecha(m); });
        auto ordena = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140343ca0));
        roda("343ca0", N, seed, heap,
             [&](char* m) { ordena(m, m + 24 * (1 + hole)); return fecha(m); },
             [&](char* m) { n_343ca0(m, m + 24 * (1 + hole)); return fecha(m); });
    }
    {
        // adjust-heap: hole < len <= 14
        static i64 hole, len;
        auto heap = [](Rng& r, char* m) {
            len = 1 + static_cast<i64>(r.g() % 14);
            hole = static_cast<i64>(r.g() % static_cast<u64>(len));
            for (int b : {0, 24, 48, 72, 96, 120, 144, 168, 192, 216, 240, 264, 288, 312, R2}) {
                wr<i64>(m + b, static_cast<i64>(r.g() % 7) - 3);
                wr<i64>(m + b + 8, static_cast<i64>(r.g() % 7) - 3);
            }
        };
        using F = void(MS*)(char*, i64, i64, char*);
        auto o1 = reinterpret_cast<F>(ar.at(0x140143470));
        roda("143470", N, seed, heap,
             [&](char* m) { o1(m, hole, len, m + R2); return fecha(m); },
             [&](char* m) { n_143470(m, hole, len, m + R2); return fecha(m); });
        auto o2 = reinterpret_cast<F>(ar.at(0x140143590));
        roda("143590", N, seed, heap,
             [&](char* m) { o2(m, hole, len, m + R2); return fecha(m); },
             [&](char* m) { n_143590(m, hole, len, m + R2); return fecha(m); });
    }
    {
        static i64 n;
        auto lista = [](Rng& r, char* m, int stride, int flag, int k1, int k2) {
            for (int b = 0; b + stride <= kBuf; b += stride) {
                m[b + flag] = static_cast<char>(r.g() % 2);
                wr<u32>(m + b + k1, static_cast<u32>(r.g() % 4) - 1);
                if (k2 >= 0) wr<u64>(m + b + k2, (r.g() % 4) - 1);
            }
        };
        using S = void(MS*)(char*, char*);
        using H = void(MS*)(char*, i64, i64, char*);
        auto s1 = reinterpret_cast<S>(ar.at(0x140bb70d0));
        roda("bb70d0", N, seed,
             [&](Rng& r, char* m) { n = 1 + static_cast<i64>(r.g() % 20); lista(r, m, 0x14, 0x10, 4, -1); },
             [&](char* m) { s1(m, m + 0x14 * n); return fecha(m); },
             [&](char* m) { n_bb70d0(m, m + 0x14 * n); return fecha(m); });
        auto s2 = reinterpret_cast<S>(ar.at(0x140bb72c0));
        roda("bb72c0", N, seed,
             [&](Rng& r, char* m) { n = 1 + static_cast<i64>(r.g() % 6); lista(r, m, 0x50, 8, 0x40, 0x48); },
             [&](char* m) { s2(m, m + 0x50 * n); return fecha(m); },
             [&](char* m) { n_bb72c0(m, m + 0x50 * n); return fecha(m); });
        static i64 top, hole;
        auto h1 = reinterpret_cast<H>(ar.at(0x140bb7f30));
        roda("bb7f30", N, seed,
             [&](Rng& r, char* m) {
                 top = static_cast<i64>(r.g() % 2);
                 hole = static_cast<i64>(r.g() % 5);
                 lista(r, m, 0x50, 8, 0x40, 0x48);
             },
             [&](char* m) { h1(m, top, hole, m + 5 * 0x50); return fecha(m); },
             [&](char* m) { n_bb7f30(m, top, hole, m + 5 * 0x50); return fecha(m); });
        auto h2 = reinterpret_cast<H>(ar.at(0x140bb7d50));
        roda("bb7d50", N, seed,
             [&](Rng& r, char* m) {
                 top = static_cast<i64>(r.g() % 3);
                 hole = static_cast<i64>(r.g() % 20);
                 lista(r, m, 0x14, 0x10, 4, -1);
             },
             [&](char* m) { h2(m, top, hole, m + 20 * 0x14); return fecha(m); },
             [&](char* m) { n_bb7d50(m, top, hole, m + 20 * 0x14); return fecha(m); });
    }
    {
        // iterador de hash: nós 0x20 em R1 (6), buckets em 0x40..0x70, it em 0x80
        auto o = reinterpret_cast<void*(MS*)(char*, char*, char*, i32*)>(ar.at(0x140665630));
        roda("665630", N, seed,
             [](Rng& r, char* m) {
                 int usados = 0;
                 int cadeia[6];
                 int nb = 0;
                 auto no = [](int i) { return R1 + i * 0x20; };
                 for (int b = 0; b < 6; b++) wq(m, 0x40 + 8 * b, 0);
                 auto lista = [&](int slot) {
                     int len = static_cast<int>(r.g() % 3);
                     int ant = slot;
                     for (int k = 0; k < len && usados < 6; k++) {
                         wp(m, ant, no(usados));
                         ant = no(usados);
                         cadeia[nb++] = usados++;
                     }
                     wq(m, ant, 0);
                 };
                 lista(0x80);  // cadeia do nó atual
                 const int nbk = static_cast<int>(r.g() % 6);
                 for (int b = 1; b < nbk; b++) lista(0x40 + 8 * b);
                 for (int i = 0; i < 6; i++) wr<i32>(m + no(i) + 0x14, static_cast<i32>(r.g() % 8));
                 wp(m, 0x88, 0x40);
                 wp(m, 0x90, 0x40 + 8 * nbk);
                 wq(m, 0x98, 0);  // end = null ou um nó alcançável
                 if (nb && rq(m, 0x80) && r.g() % 2) wp(m, 0x98, no(cadeia[r.g() % nb]));
                 wr<i32>(m + 0xa0, static_cast<i32>(r.g() % 8));
             },
             CHAMA(void* p = o(m + 0xc0, m + 0x80, m + 0x98, reinterpret_cast<i32*>(m + 0xa0)); return fecha(m, p)),
             CHAMA(void* p = n_665630(m + 0xc0, m + 0x80, m + 0x98, reinterpret_cast<i32*>(m + 0xa0)); return fecha(m, p)));
    }
    {
        auto o = reinterpret_cast<void*(MS*)(char*, char*)>(ar.at(0x1403e3820));
        roda("3e3820", N, seed,
             [](Rng& r, char* m) {
                 wq(m, 0, r.g() % 9);
                 wq(m, 8, 0);
                 if (r.g() % 4) wp(m, 8, R1);
                 for (int i = 0; i < 10; i++) wq(m, R1 + 8 * i, (r.g() % 3) ? 0 : 1 + r.g() % 100);
             },
             CHAMA(void* p = o(m, m + 0x40); return fecha(m, p)),
             CHAMA(void* p = n_3e3820(m, m + 0x40); return fecha(m, p)));
    }
    {
        auto o = reinterpret_cast<V1R>(ar.at(0x14053e180));
        roda("53e180", N, seed, [](Rng&, char*) {},
             [&](char* m) { void* p = o(m); return fecha(m, p); },
             [&](char* m) { void* p = n_53e180(m); return fecha(m, p); });
    }
    {
        static u64 a[8];
        auto set = [](Rng& r, char*) { for (u64& v : a) v = r.g(); };
        using F = void*(MS*)(char*, u64, char*, u8, u64, u32, u64*, u64*, char*, u8, u8, u32, u64, u64);
        auto bloco = [&](const char* nome, u64 va, u8 tipo, int n9) {
            auto o = reinterpret_cast<F>(ar.at(va));
            roda(nome, N, seed, set,
                 [&](char* m) {
                     void* p = o(m, a[0], m + 0x100, static_cast<u8>(a[1]), a[2], static_cast<u32>(a[3]),
                                 reinterpret_cast<u64*>(m + 0x110), reinterpret_cast<u64*>(m + 0x118), m + 0x120,
                                 static_cast<u8>(a[4]), static_cast<u8>(a[5]), static_cast<u32>(a[1] >> 32), a[6], a[7]);
                     return fecha(m, p);
                 },
                 [&](char* m) {
                     void* p = ctor_b7d(m, a[0], m + 0x100, static_cast<u8>(a[1]), a[2], static_cast<u32>(a[3]),
                                        reinterpret_cast<u64*>(m + 0x110), reinterpret_cast<u64*>(m + 0x118), m + 0x120,
                                        static_cast<u8>(a[4]), static_cast<u8>(a[5]), static_cast<u32>(a[1] >> 32), a[6],
                                        a[7], tipo, n9);
                     return fecha(m, p);
                 });
        };
        bloco("b7dc90", 0x140b7dc90, 2, 16);
        bloco("b7dd40", 0x140b7dd40, 3, 40);
        bloco("b7de00", 0x140b7de00, 4, 16);
        using G = void*(MS*)(char*, u64, char*, u8, u64, u32, u64, u64*, u64*, u64, u8, u8, u32, u64, u64, u64);
        auto o = reinterpret_cast<G>(ar.at(0x140b7deb0));
        roda("b7deb0", N, seed, set,
             [&](char* m) {
                 void* p = o(m, a[0], m + 0x100, static_cast<u8>(a[1]), a[2], static_cast<u32>(a[3]), a[1] ^ a[3],
                             reinterpret_cast<u64*>(m + 0x110), reinterpret_cast<u64*>(m + 0x118), a[4] ^ a[2],
                             static_cast<u8>(a[4]), static_cast<u8>(a[5]), static_cast<u32>(a[1] >> 32), a[6], a[7], a[5]);
                 return fecha(m, p);
             },
             [&](char* m) {
                 void* p = n_b7deb0(m, a[0], m + 0x100, static_cast<u8>(a[1]), a[2], static_cast<u32>(a[3]), a[1] ^ a[3],
                                    reinterpret_cast<u64*>(m + 0x110), reinterpret_cast<u64*>(m + 0x118), a[4] ^ a[2],
                                    static_cast<u8>(a[4]), static_cast<u8>(a[5]), static_cast<u32>(a[1] >> 32), a[6], a[7],
                                    a[5]);
                 return fecha(m, p);
             });
    }
    {
        auto o = reinterpret_cast<void*(MS*)(char*, char*)>(ar.at(0x14018ca00));
        roda("18ca00", N, seed, [](Rng&, char*) {},
             [&](char* m) { void* p = o(m, m + R1); return fecha(m, p); },
             [&](char* m) { void* p = n_18ca00(m, m + R1); return fecha(m, p); });
    }
    {
        auto o = reinterpret_cast<u64(MS*)(i32*, char*, u32*)>(ar.at(0x1404d3f50));
        roda("4d3f50", N, seed,
             [](Rng& r, char* m) {
                 wr<i32>(m, 1 + static_cast<i32>(r.g() % 10));
                 for (int i = 0; i < 10; i++) {
                     wr<i32>(m + R1 + i * 24 + 0xc, static_cast<i32>(r.g() % 3) - 1);
                     if (r.g() % 2) wr<float>(m + R1 + i * 24 + 0x10, static_cast<float>(r.g() % 4));
                 }
             },
             [&](char* m) { const u64 v = o(reinterpret_cast<i32*>(m), m + R1, reinterpret_cast<u32*>(m + 0x10)); return fecha(m) ^ v; },
             [&](char* m) { const u64 v = n_4d3f50(reinterpret_cast<i32*>(m), m + R1, reinterpret_cast<u32*>(m + 0x10)); return fecha(m) ^ v; });
    }
    {
        auto o = reinterpret_cast<void(MS*)(i32*, char*, i32*, i32*)>(ar.at(0x1408cd940));
        auto call = [](auto f, char* m) {
            f(reinterpret_cast<i32*>(m), m + R1, reinterpret_cast<i32*>(m + 0x40), reinterpret_cast<i32*>(m + 0x44));
            return fecha(m);
        };
        roda("8cd940", N, seed,
             [](Rng& r, char* m) {
                 for (int i = 0; i < 2; i++) {
                     i32 d = static_cast<i32>(r.g() % 64) - 32;
                     wr<i32>(m + 4 * i, d ? d : 7);
                 }
             },
             [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_8cd940, m); });
    }
    {
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140d12920));
        roda("d12920", N, seed,
             [](Rng& r, char* m) {
                 wq(m, 0, 0);
                 if (r.g() % 8) wp(m, 0, R1);
                 for (int i = 0; i < 3; i++) {
                     const int n = R1 + i * 0x50;
                     wq(m, n + 0x48, 0);
                     if (i < 2 && r.g() % 4) wp(m, n + 0x48, n + 0x50);
                 }
             },
             CHAMA(o(m, m + 0x40); return fecha(m)),
             CHAMA(n_d12920(m, m + 0x40); return fecha(m)));
    }
    {
        static i32 idx;
        auto o = reinterpret_cast<void(MS*)(char*, i32)>(ar.at(0x1407cf690));
        roda("7cf690", N, seed,
             [](Rng& r, char* m) {
                 const i32 cnt = 1 + static_cast<i32>(r.g() % 8);
                 idx = static_cast<i32>(r.g() % static_cast<u64>(cnt));
                 if (r.g() % 2) idx = 0;
                 wr<i32>(m + 4, cnt);
                 wp(m, 8, R1);
                 for (int i = 0; i < 8; i++) {
                     if (r.g() % 3) wr<float>(m + R1 + 16 * i, static_cast<float>(r.g() % 6));
                     wp(m, R1 + 16 * i + 8, R2 + 8 * i);
                 }
             },
             CHAMA(o(m, idx); return fecha(m)),
             CHAMA(n_7cf690(m, idx); return fecha(m)));
    }
    {
        static float off, z;
        using F = void(MS*)(char*, char*, char*, char*, char*, u8*, u8*, float, float);
        auto o = reinterpret_cast<F>(ar.at(0x14037cf20));
        auto call = [&](auto f, char* m) {
            f(m, m + 0x100, m + 0x120, m + 0x140, m + 0x160, reinterpret_cast<u8*>(m + 0x180),
              reinterpret_cast<u8*>(m + 0x188), off, z);
            for (int i = 0; i < 4; i++) {
                canon(m, i * 0x2c);
                canon(m, i * 0x2c + 4);
            }
            return fecha(m);
        };
        roda("37cf20", N, seed, [](Rng& r, char*) { off = r.especial(); z = r.especial(); },
             [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_37cf20, m); });
    }
    {
        using F = int(MS*)(char*, char*, char*, char*, char*);
        auto o = reinterpret_cast<F>(ar.at(0x1408f4d50));
        roda("8f4d50", N, seed,
             [](Rng& r, char* m) {
                 if (r.g() % 2)
                     for (int i = 0; i < 0x40; i += 4) wr<float>(m + i, r.uni(-10.0f, 10.0f));
             },
             [&](char* m) { const u64 v = static_cast<u32>(o(m, m + 0x10, m + 0x20, m + 0x30, m + 0x40)); canon(m, 0x40); return fecha(m) ^ v; },
             [&](char* m) { const u64 v = static_cast<u32>(n_8f4d50(m, m + 0x10, m + 0x20, m + 0x30, m + 0x40)); canon(m, 0x40); return fecha(m) ^ v; });
    }
    {
        using F = int(MS*)(char*, char*, char*, char*, char*);
        auto o = reinterpret_cast<F>(ar.at(0x140839af0));
        roda("839af0", N, seed,
             [](Rng& r, char* m) {
                 if (r.g() % 2) {
                     wr<float>(m + 0x5c, r.uni(0.0f, 20.0f));
                     wr<float>(m + 0x80, r.uni(0.0f, 10.0f));
                     for (int i = R1; i < R1 + 0x40; i += 4) wr<float>(m + i, r.uni(-10.0f, 10.0f));
                 }
             },
             [&](char* m) { const u64 v = static_cast<u32>(o(m, m + 0x100, m + 0x110, m + 0x120, m + 0x130)); return fecha(m) ^ v; },
             [&](char* m) { const u64 v = static_cast<u32>(n_839af0(m, m + 0x100, m + 0x110, m + 0x120, m + 0x130)); return fecha(m) ^ v; });
    }
    {
        // obj = m - 0x3d8 + 0x10: só lê +0x3d8/+0x3e0 (dentro do buffer)
        auto o = reinterpret_cast<u64(MS*)(char*)>(ar.at(0x140a68fe0));
        roda("a68fe0", N, seed,
             [](Rng& r, char* m) {
                 wq(m, 0x10, r.g() % 6);
                 wq(m, 0x18, 0);
                 if (r.g() % 8) wp(m, 0x18, 0x40);
                 int usados = 0;
                 auto no = [](int i) { return R1 + i * 0x10; };
                 for (int b = 0; b < 8; b++) {
                     int ant = 0x40 + 8 * b;
                     const int len = static_cast<int>(r.g() % 3);
                     for (int k = 0; k < len && usados < 8; k++) {
                         wp(m, ant, no(usados));
                         ant = no(usados++);
                     }
                     wq(m, ant, 0);
                 }
                 for (int i = 0; i < 8; i++) {
                     wq(m, no(i) + 8, 0);
                     if (r.g() % 4) wp(m, no(i) + 8, R2 + 8 * static_cast<int>(r.g() % 8));
                 }
             },
             CHAMA(const u64 v = o(m + 0x10 - 0x3d8); return fecha(m) ^ v),
             CHAMA(const u64 v = n_a68fe0(m + 0x10 - 0x3d8); return fecha(m) ^ v));
    }
    {
        // obj = m - 0x200: campos 0x228..0x3d0 caem no buffer
        auto o = reinterpret_cast<V1>(ar.at(0x140cdc240));
        roda("cdc240", N, seed,
             [](Rng& r, char* m) {
                 wr<i32>(m + 0x1d0, static_cast<i32>(r.g() % 14) - 2);
                 if (r.g() % 2) {
                     wr<float>(m + 0x28, r.uni(-100.0f, 100.0f));
                     wr<float>(m + 0x30, r.uni(-100.0f, 100.0f));
                     wr<float>(m + 0x54, r.uni(-100.0f, 100.0f));
                     wr<i32>(m + 0x58, static_cast<i32>(r.g() % 20000));
                 }
             },
             [&](char* m) { o(m - 0x200); return fecha(m); },
             [&](char* m) { n_cdc240(m - 0x200); return fecha(m); });
    }
    {
        static i32 n;
        static bool nulo;
        auto o = reinterpret_cast<int(MS*)(char*, char*, i32)>(ar.at(0x140c875f0));
        roda("c875f0", N, seed,
             [](Rng& r, char* m) {
                 n = static_cast<i32>(r.g() % 10) - 2;
                 nulo = r.g() % 16 == 0;
                 if (r.g() % 4) {
                     float x = r.uni(-5.0f, 5.0f);
                     for (int i = 0; i < 8; i++) {
                         x += r.uni(-0.05f, 1.0f);
                         wr<float>(m + R1 + 12 * i, x);
                         wr<float>(m + R1 + 12 * i + 4, r.uni(-0.02f, 1.02f));
                         wr<float>(m + R1 + 12 * i + 8, (r.g() % 32) ? r.uni(-1.0f, 1.0f) : r.especial());
                     }
                 }
             },
             [&](char* m) { const u64 v = static_cast<u32>(o(m, nulo ? nullptr : m + R1, n)); return fecha(m) ^ v; },
             [&](char* m) { const u64 v = static_cast<u32>(n_c875f0(m, nulo ? nullptr : m + R1, n)); return fecha(m) ^ v; });
    }
    {
        // cadeia h -> v -> s; s é enorme (0x11360) e só-leitura: buffer estático à parte
        alignas(16) static char S[0x12000];
        alignas(16) static char V[0x100];
        static u32 ver;
        static i32 modo;
        using F = int(MS*)(char*, i32*, char*);
        auto o = reinterpret_cast<F>(ar.at(0x140c94f70));
        roda("c94f70", N, seed,
             [](Rng& r, char*) {
                 modo = static_cast<i32>(r.g() % 16);
                 wq(V, 0xb0, modo == 14 ? 0 : end_de(S));
                 wq(V, 0xf0, end_de(&ver));
                 ver = static_cast<u32>(0x6b + r.g() % 4);
                 wr<i32>(S + 0x11358, static_cast<i32>(r.g() % 10) - 1);
                 S[0x48] = static_cast<char>(r.g());
                 for (int i = 0x10fd8; i < 0x10fd8 + 8 * 0x70; i += 4) wr<u32>(S + i, r.w());
             },
             [&](char* m) {
                 // h em 0x1c0, n em 0x1f0, saída em 0..0x180
                 wq(m, 0x1c0, modo == 2 ? 0 : end_de(V));
                 wr<i32>(m + 0x1f0, modo - 4);
                 const u64 v = static_cast<u32>(o(m + 0x1c0, reinterpret_cast<i32*>(m + 0x1f0), modo == 3 ? nullptr : m));
                 wq(m, 0x1c0, 0);
                 return fecha(m) ^ v;
             },
             [&](char* m) {
                 wq(m, 0x1c0, modo == 2 ? 0 : end_de(V));
                 wr<i32>(m + 0x1f0, modo - 4);
                 const u64 v = static_cast<u32>(n_c94f70(m + 0x1c0, reinterpret_cast<i32*>(m + 0x1f0), modo == 3 ? nullptr : m));
                 wq(m, 0x1c0, 0);
                 return fecha(m) ^ v;
             });
    }
    {
        static int k;
        auto o = reinterpret_cast<void*(MS*)(char*, char*, char*, char*)>(ar.at(0x140a9cb30));
        roda("a9cb30", N, seed, [](Rng& r, char*) { k = static_cast<int>(r.g() % 3); },
             [&](char* m) { void* p = o(m + 0x40, m, m + 0x100 * k, m + 0x80); return fecha(m, p); },
             [&](char* m) { void* p = n_a9cb30(m + 0x40, m, m + 0x100 * k, m + 0x80); return fecha(m, p); });
    }
    {
        auto o = reinterpret_cast<V1R>(ar.at(0x140bbb650));
        roda("bbb650", N, seed, [](Rng&, char*) {},
             [&](char* m) { void* p = o(m); return fecha(m, p); },
             [&](char* m) { void* p = n_bbb650(m); return fecha(m, p); });
    }
    {
        using F = float(MS*)(char*, char*, char*, char*, char*);
        auto o = reinterpret_cast<F>(ar.at(0x1401d24a0));
        auto set = [](Rng& r, char* m) {
            if (r.g() % 2)
                for (int i = 0; i < 0x50; i += 4) wr<float>(m + i, r.uni(-10.0f, 10.0f));
        };
        auto canonf = [](float f) { return f != f ? 0x7fc00000ull : bitsf(f); };
        roda("1d24a0", N, seed, set,
             [&](char* m) { const u64 v = canonf(o(m, m + 0x10, m + 0x20, m + 0x30, m + 0x40)); return fecha(m) ^ v; },
             [&](char* m) { const u64 v = canonf(n_1d24a0(m, m + 0x10, m + 0x20, m + 0x30, m + 0x40)); return fecha(m) ^ v; });
    }
    {
        // saída (0x500 bytes) fora do buffer: imagem estática, hash da cópia
        static u8 img[0x500];
        static float f;
        using F = void(MS*)(char*, u8*, float, u8*);
        auto set = [](Rng& r, char* m) {
            for (u8& b : img) b = static_cast<u8>(r.g());
            f = (r.g() % 8) ? r.uni(-0.5f, 1.5f) : r.especial();
            wq(m, 0x10, 0);
            if (r.g() % 8) wp(m, 0x10, R1);
            for (int i = 0; i < 6; i++) {
                char* n = m + R1 + i * 0x28;
                for (int off : {0x8, 0x10}) {
                    const int j = i + 1 + static_cast<int>(r.g() % 3);
                    wq(n, off, 0);
                    if (j < 6 && r.g() % 4) wp(n, off, R1 + j * 0x28);
                }
                wr<i32>(n + 0x18, (r.g() % 6) ? static_cast<i32>(r.g() % 12) : 0x9a);
                for (int off : {0x1c, 0x20})
                    wr<float>(n + off, (r.g() % 8) ? r.uni(-0.2f, 1.2f) : r.especial());
            }
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            u8 out[0x500];
            std::memcpy(out, img, sizeof out);
            fn(m, out, f, reinterpret_cast<u8*>(m + 0x40));
            u64 h = 0xcbf29ce484222325ull;
            for (u8 b : out) h = (h ^ b) * 0x100000001b3ull;
            return fecha(m) ^ h;
        };
        auto o1 = reinterpret_cast<F>(ar.at(0x1405d6540));
        roda("5d6540", N / 20, seed, set, [&](char* m) { return call(o1, m); },
             [&](char* m) { return call(n_5d6540, m); });
        auto o2 = reinterpret_cast<F>(ar.at(0x1405d63e0));
        roda("5d63e0", N / 20, seed, set, [&](char* m) { return call(o2, m); },
             [&](char* m) { return call(n_5d63e0, m); });
    }
    {
        auto o = reinterpret_cast<void*(MS*)(char*, char*)>(ar.at(0x1401b6390));
        roda("1b6390", N, seed, [](Rng&, char*) {},
             [&](char* m) { void* p = o(m, m + R1); return fecha(m, p); },
             [&](char* m) { void* p = n_1b6390(m, m + R1); return fecha(m, p); });
    }
    {
        static int n;
        auto o = reinterpret_cast<void(MS*)(char*, char*)>(ar.at(0x140142480));
        roda("142480", N, seed,
             [](Rng& r, char* m) {
                 n = static_cast<int>(r.g() % 24);
                 for (int i = 0; i < 24; i++) {
                     wr<i64>(m + 16 * i, static_cast<i64>(r.g() % 5) - 2);
                     wr<u32>(m + 16 * i + 8, static_cast<u32>(r.g() % 4) - 1);
                 }
             },
             [&](char* m) { o(m, m + 16 * n); return fecha(m); },
             [&](char* m) { n_142480(m, m + 16 * n); return fecha(m); });
    }
    {
        auto o = reinterpret_cast<V2>(ar.at(0x14018bc40));
        auto call = [](auto fn, char* m) {
            fn(m, m + 0x40);
            for (int i = 0; i < 9; i++) canon(m, 0x40 + 4 * i);
            return fecha(m);
        };
        roda("18bc40", N, seed, [](Rng&, char*) {}, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_18bc40, m); });
    }
    {
        static float t;
        using F = int(MS*)(char*, float, char*);
        auto o = reinterpret_cast<F>(ar.at(0x1401e88e0));
        auto set = [](Rng& r, char* m) {
            wr<u32>(m + 0x18, static_cast<u32>(r.g() % 8));
            const int n = 1 + static_cast<int>(r.g() % 4);
            float tk = r.uni(-2.0f, 2.0f);
            for (int i = 0; i < n; i++) {
                const int no = R1 + i * 0x20, key = R2 + i * 0x10;
                wp(m, no, key);
                wq(m, no + 8, 0);
                wq(m, no + 0x10, 0);
                if (i > 0) wp(m, no + 8, no - 0x20);
                if (i + 1 < n) wp(m, no + 0x10, no + 0x20);
                tk += (r.g() % 8) ? r.uni(0.0f, 1.0f) : 0.0f;
                wr<float>(m + key, (r.g() % 16) ? tk : r.especial());
                wr<u32>(m + key + 4, static_cast<u32>(r.g() % 4));
            }
            wp(m, 8, R1);
            wp(m, 0x10, R1 + (n - 1) * 0x20);
            t = (r.g() % 8) ? r.uni(-2.5f, 5.0f) : r.especial();
            if (r.g() % 8 == 0) t = rd<float>(m + R2 + 0x10 * (r.g() % n));
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            const u64 v = static_cast<u32>(fn(m, t, m + 0x40));
            canon(m, 0x40);
            canon(m, 0x44);
            return fecha(m) ^ v;
        };
        roda("1e88e0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_1e88e0, m); });
    }
    {
        auto o = reinterpret_cast<V2>(ar.at(0x1404d58d0));
        auto set = [](Rng& r, char* m) {
            wq(m, 0x48, 0);
            if (r.g() % 8) wp(m, 0x48, R1);
            const int n = 1 + static_cast<int>(r.g() % 5);
            for (int i = 0; i < n; i++) {
                const int no = R1 + i * 0x18;
                wp(m, no, R2 + i * 0x10);
                wq(m, no + 0x10, 0);
                if (i + 1 < n) wp(m, no + 0x10, no + 0x18);
                if (r.g() % 2)
                    for (int k = 4; k < 16; k += 4) wr<float>(m + R2 + i * 0x10 + k, r.uni(-100.0f, 100.0f));
            }
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            fn(m, m + 0x40);
            for (int i = 0; i < 4; i++) canon(m, 4 * i);
            return fecha(m);
        };
        roda("4d58d0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_4d58d0, m); });
    }
    {
        using F = void(MS*)(char*, char*, char*);
        auto set = [](Rng& r, char* m) {
            if (r.g() % 2)
                for (int i = 0; i < 0x60; i += 4) wr<float>(m + i, r.uni(-3.0f, 3.0f));
        };
        auto call = [](auto fn, char* m) {
            fn(m, m + 0x80, m + 0x40);
            for (int i = 0; i < 3; i++) canon(m, 0x80 + 4 * i);
            return fecha(m);
        };
        // (q=rcx, out=rdx, v=r8)
        auto o1 = reinterpret_cast<F>(ar.at(0x14018c7b0));
        roda("18c7b0", N, seed, set, [&](char* m) { return call(o1, m); },
             [&](char* m) { return call([](char* q, char* out, char* v) { rot_quat(q, v, out, false, false); }, m); });
        auto o2 = reinterpret_cast<F>(ar.at(0x1405ab8a0));
        roda("5ab8a0", N, seed, set, [&](char* m) { return call(o2, m); },
             [&](char* m) { return call([](char* q, char* out, char* v) { rot_quat(q, v, out, true, false); }, m); });
        auto o3 = reinterpret_cast<F>(ar.at(0x1404bf380));
        roda("4bf380", N, seed, set, [&](char* m) { return call(o3, m); },
             [&](char* m) { return call([](char* q, char* out, char* v) { rot_quat(q, v, out, false, true); }, m); });
    }
    {
        static i32 ua, ub;
        static int nul;
        using F = int(MS*)(char*, u32*, i32, u32*, i32);
        auto o = reinterpret_cast<F>(ar.at(0x140c83ac0));
        auto set = [](Rng& r, char* m) {
            ua = static_cast<i32>(r.g() % 7) - 1;
            ub = static_cast<i32>(r.g() % 7) - 1;
            nul = static_cast<int>(r.g() % 4);
            wr<u32>(m + 0x28, static_cast<u32>(r.g() % 8));
            if (r.g() % 2) {
                wr<u32>(m + 0x4c, static_cast<u32>(r.g() % 100000));
                wr<float>(m + 0x6c, r.uni(1.0f, 96000.0f));
            }
        };
        auto call = [](auto fn, char* m) {
            u32* p1 = (nul & 1) ? nullptr : reinterpret_cast<u32*>(m + 0x100);
            u32* p2 = (nul & 2) ? nullptr : reinterpret_cast<u32*>(m + 0x104);
            const u64 v = static_cast<u32>(fn(m, p1, ua, p2, ub));
            return fecha(m) ^ v;
        };
        roda("c83ac0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_c83ac0, m); });
    }
    {
        static u32 n;
        static i32 passo;
        using F = void(MS*)(char*, char*, u32, char*, char*, char*, i32);
        auto o = reinterpret_cast<F>(ar.at(0x140cd09c0));
        auto set = [](Rng& r, char* m) {
            n = static_cast<u32>(r.g() % 17);
            passo = 1 + static_cast<i32>(r.g() % 3);
            if (r.g() % 2) {
                for (int i = 0; i < 0xc0; i += 4) wr<float>(m + i, r.uni(-1.0f, 1.0f));
                for (int i = 0x1c0; i < 0x1f8; i += 4) wr<float>(m + i, r.uni(-0.9f, 0.9f));
            }
        };
        auto call = [](auto fn, char* m) {
            fn(m, m + 0x100, n, m + 0x1c0, m + 0x1d8, m + 0x1f0, passo);
            for (int i = 0x100; i < 0x1b8; i += 4) canon(m, i);
            canon(m, 0x1f0);
            canon(m, 0x1f4);
            return fecha(m);
        };
        roda("cd09c0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_cd09c0, m); });
    }
    {
        static u32 a, b;
        static bool nulo;
        using F = int(MS*)(char*, char*, char*, u32, i32);
        auto o = reinterpret_cast<F>(ar.at(0x140ca9650));
        auto set = [](Rng& r, char* m) {
            a = static_cast<u32>(r.g() % 9);
            b = static_cast<u32>(r.g() % 5);
            nulo = r.g() % 16 == 0;
            if (r.g() % 2) {
                wr<float>(m + 0x1c0, r.uni(-0.5f, 1.5f));
                wr<float>(m + 0x1c8, (r.g() % 2) ? rd<float>(m + 0x1c0) : r.uni(-0.5f, 1.5f));
            }
        };
        auto call = [](auto fn, char* m) {
            const u64 v = static_cast<u32>(fn(m - 0x50, nulo ? nullptr : m, m + 0x100, a, static_cast<i32>(b)));
            for (int i = 0x100; i < 0x180; i += 4) canon(m, i);
            return fecha(m) ^ v;
        };
        // obj = m - 0x50: campos +0x210/+0x218 caem em m+0x1c0/m+0x1c8
        roda("ca9650", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_ca9650, m); });
    }
    {
        using F = int(MS*)(char*, char*, char*, char*, char*, char*, char*);
        auto o = reinterpret_cast<F>(ar.at(0x1408a3bb0));
        auto set = [](Rng& r, char* m) {
            if (r.g() % 4)
                for (int i = 0; i < 0x50; i += 4) wr<float>(m + i, r.uni(-10.0f, 10.0f));
        };
        auto call = [](auto fn, char* m) {
            const u64 v = static_cast<u32>(fn(m, m + 0x10, m + 0x20, m + 0x30, m + 0x40, m + 0x60, m + 0x70));
            for (int i = 0x60; i < 0x80; i += 4) canon(m, i);
            return fecha(m) ^ v;
        };
        roda("8a3bb0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_8a3bb0, m); });
    }
    {
        static float mat[0x800];
        static i32 n, mm;
        using F = int(MS*)(void*, i32, i32, float*);
        auto o = reinterpret_cast<F>(ar.at(0x140c99ca0));
        auto set = [](Rng& r, char*) {
            const u64 s = r.g() % 4;
            n = s == 0 ? 2 : s == 1 ? 8 : static_cast<i32>(r.g() % 10) - 1;
            mm = static_cast<i32>(r.g() % 10) - 1;
            for (float& v : mat) v = 0.0f;
            for (int i = 0; i < 8; i++) mat[i * 32 + i] = (r.g() % 4) ? 1.0f : r.especial();
            const int ruido = static_cast<int>(r.g() % 3);
            for (int k = 0; k < ruido; k++)
                mat[(r.g() % 10) * 32 + r.g() % 10] = (r.g() % 3) ? r.uni(-4e-5f, 4e-5f) : r.especial();
        };
        roda("c99ca0", N, seed, set,
             [&](char* m) { return fecha(m) ^ static_cast<u32>(o(m, n, mm, mat)); },
             [&](char* m) { return fecha(m) ^ static_cast<u32>(n_c99ca0(n, mm, reinterpret_cast<char*>(mat))); });
    }
    {
        static i32 ch, total, per, rest;
        using F = void(MS*)(char*, i32, i32, i32, i32);
        auto o = reinterpret_cast<F>(ar.at(0x140ca9be0));
        auto set = [](Rng& r, char*) {
            ch = static_cast<i32>(r.g() % 7);
            total = 1 + static_cast<i32>(r.g() % 16);
            per = static_cast<i32>(r.g() % static_cast<u64>(total));
            rest = static_cast<i32>(r.g() % 40);
        };
        roda("ca9be0", N, seed, set,
             [&](char* m) { o(m, ch, total, per, rest); return fecha(m); },
             [&](char* m) { n_ca9be0(m, ch, total, per, rest); return fecha(m); });
    }
    {
        static i32 idx, i;
        static float t;
        using F = void(MS*)(char*, i32, i32, float);
        auto o = reinterpret_cast<F>(ar.at(0x1405d6eb0));
        auto set = [](Rng& r, char* m) {
            const i32 n = 1 + static_cast<i32>(r.g() % 8);
            wr<i32>(m + 4, n);
            i = static_cast<i32>(r.g() % static_cast<u64>(n));
            idx = static_cast<i32>(r.g() % 4);
            t = (r.g() % 4) ? r.uni(0.0f, 1.0f) : r.especial();
            wp(m, 0x28, 0x40);
            wp(m, 0x30, R1);
            if (r.g() % 2)
                for (int k = R1; k < R1 + 0xc0; k += 4) wr<float>(m + k, r.uni(-100.0f, 100.0f));
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            fn(m, idx, i, t);
            for (int k = 0x40; k < 0xc0; k += 4) canon(m, k);
            return fecha(m);
        };
        roda("5d6eb0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_5d6eb0, m); });
    }
    {
        static u32 frames;
        static i32 nch;
        using F = int(MS*)(char*, char*, char*, u32, i32, i32*);
        auto o = reinterpret_cast<F>(ar.at(0x1406c71d0));
        auto set = [](Rng& r, char* m) {
            frames = static_cast<u32>(r.g() % 5);
            const i32 n = static_cast<i32>(r.g() % 4);
            nch = (r.g() % 8) ? n : n + 1;
            if (r.g() % 4) {
                for (int c = 0; c < 3; c++) {
                    for (int k = 0; k < 0x5c; k += 4) wr<float>(m + c * 0x5c + k, r.uni(-1.0f, 1.0f));
                    wr<float>(m + c * 0x5c, (r.g() % 2) ? r.uni(0.0f, 1.0f) : 0.00005f);
                }
                for (int k = 0x120; k < 0x150; k += 4) wr<float>(m + k, r.uni(-1.5f, 1.5f));
            }
            wr<i32>(m + 0x1d0, n);
            wp(m, 0x1f0, 0);
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            const u64 v = static_cast<u32>(fn(m + 0x1e8, m + 0x120, m + 0x160, frames, nch, reinterpret_cast<i32*>(m + 0x1d0)));
            for (int c = 0; c < 3; c++)
                for (int k = 0x38; k <= 0x4c; k += 4) canon(m, c * 0x5c + k);
            for (int k = 0x160; k < 0x190; k += 4) canon(m, k);
            return fecha(m) ^ v;
        };
        roda("6c71d0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_6c71d0, m); });
    }
    {
        static u32 off, n;
        using F = void(MS*)(char*, u32, u32, char*);
        auto o = reinterpret_cast<F>(ar.at(0x140a1ef10));
        auto set = [](Rng& r, char* m) {
            off = static_cast<u32>(r.g() % 24);
            n = (r.g() % 8) ? static_cast<u32>(r.g() % 0x91) : 0x20;
            wp(m, 0x1f0, R1);
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            fn(m, off, n, m + 0x1e0);
            return fecha(m);
        };
        roda("a1ef10", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_a1ef10, m); });
    }
    {
        auto set = [](Rng& r, char* m) {
            if (r.g() % 2)
                for (int i = 0; i < 0xa0; i += 4) wr<float>(m + i, r.uni(-3.0f, 3.0f));
        };
        auto call = [](auto fn, char* m) {
            fn(m, m + 0x100, m + 0x80);
            for (int i = 0x100; i < 0x120; i += 4) canon(m, i);
            return fecha(m);
        };
        using F = void(MS*)(char*, char*, char*);
        auto o1 = reinterpret_cast<F>(ar.at(0x1404a6e20));
        roda("4a6e20", N, seed, set, [&](char* m) { return call(o1, m); },
             [&](char* m) { return call([](char* p, char* out, char* c) { compoe(p, out, c, false, false, false); }, m); });
        auto o2 = reinterpret_cast<F>(ar.at(0x1404ad7a0));
        roda("4ad7a0", N, seed, set, [&](char* m) { return call(o2, m); },
             [&](char* m) { return call([](char* p, char* out, char* c) { compoe(p, out, c, true, true, false); }, m); });
        auto o3 = reinterpret_cast<F>(ar.at(0x1404dcd10));
        roda("4dcd10", N, seed, set, [&](char* m) { return call(o3, m); },
             [&](char* m) { return call([](char* p, char* out, char* c) { compoe(p, out, c, true, true, true); }, m); });
    }
    {
        // nós 0x50: 0,1 cadeia; 2,3 filhos a/b; 4,5 lista extra
        auto o = reinterpret_cast<V2>(ar.at(0x140d124d0));
        auto set = [](Rng& r, char* m) {
            auto no = [](int i) { return i * 0x50; };
            if (r.g() % 2)
                for (int i = 0; i < 6; i++)
                    for (int k = 0; k < 24; k += 4) wr<float>(m + no(i) + k, r.uni(-100.0f, 100.0f));
            for (int i = 0; i < 6; i++) {
                wr<u32>(m + no(i) + 0x18, static_cast<u32>(r.g() % 16));
                wq(m, no(i) + 0x30, 0);
                wq(m, no(i) + 0x48, 0);
            }
            if (r.g() % 2) wp(m, no(0) + 0x30, no(1));
            for (int i = 0; i < 2; i++) {
                wp(m, no(i) + 0x38, no(2 + static_cast<int>(r.g() % 2)));
                wp(m, no(i) + 0x40, no(2 + static_cast<int>(r.g() % 2)));
            }
            for (int i = 0; i < 4; i++)
                if (r.g() % 2) wp(m, no(i) + 0x48, no(4 + static_cast<int>(r.g() % 2)));
            if (r.g() % 2) wp(m, no(4) + 0x48, no(5));
        };
        auto call = [](auto fn, char* m) {
            reloc(m);
            fn(m + 0x1e0, m);
            for (int i = 0; i < 2; i++)
                for (int k = 0; k < 24; k += 4) canon(m, i * 0x50 + k);
            return fecha(m);
        };
        roda("d124d0", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call([](char* a, char* b) { n_d124d0(a, b); }, m); });
    }
    {
        static u32 nb, tam;
        static bool nulo;
        using F = int(MS*)(char*, char*, char*, u32, u32);
        auto o = reinterpret_cast<F>(ar.at(0x140ccb040));
        auto set = [](Rng& r, char* m) {
            nb = static_cast<u32>(r.g() % 5);
            tam = static_cast<u32>(r.g() % 10);
            nulo = r.g() % 16 == 0;
            if (r.g() % 2) {
                for (int i = 0; i < 0x90; i += 4) wr<float>(m + i, r.uni(-3.0f, 3.0f));
                for (int i : {0x1c0, 0x1d0, 0x1d4}) wr<float>(m + i, r.uni(0.0f, 2.0f));
                wr<float>(m + 0x1d8, r.uni(0.0f, 0.5f));
            }
        };
        // obj = m - 0x50: campos +0x210..+0x228 caem em m+0x1c0..m+0x1d8
        auto call = [](auto fn, char* m) {
            const u64 v = static_cast<u32>(fn(m - 0x50, nulo ? nullptr : m, m + 0x100, nb, tam));
            for (int i = 0x100; i < 0x190; i += 4) canon(m, i);
            canon(m, 0x1c0);
            return fecha(m) ^ v;
        };
        roda("ccb040", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_ccb040, m); });
    }
    {
        static u32 n;
        static i32 passo;
        using F = void(MS*)(char*, char*, u32, char*, char*, char*, i32);
        auto o = reinterpret_cast<F>(ar.at(0x140cd0b80));
        auto set = [](Rng& r, char* m) {
            n = static_cast<u32>(r.g() % 17);
            passo = 1 + static_cast<i32>(r.g() % 3);
            if (r.g() % 2) {
                for (int i = 0; i < 0xc0; i += 4) wr<float>(m + i, r.uni(-1.0f, 1.0f));
                for (int i = 0x1c0; i < 0x1f8; i += 4) wr<float>(m + i, r.uni(-0.9f, 0.9f));
            }
        };
        // coef 0x1c0..0x1d4, passo 0x1d8..0x1ec, estado (4 floats) em 0x1ec+4
        auto call = [](auto fn, char* m) {
            fn(m, m + 0x100, n, m + 0x1c0, m + 0x1d4, m + 0x1e8, passo);
            for (int i = 0x100; i < 0x1b8; i += 4) canon(m, i);
            for (int i = 0x1e8; i < 0x1f8; i += 4) canon(m, i);
            return fecha(m);
        };
        roda("cd0b80", N, seed, set, [&](char* m) { return call(o, m); },
             [&](char* m) { return call(n_cd0b80, m); });
    }
#undef CHAMA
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
    std::printf("\n=== F4BC float A: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

// F4BC runner — TIER B ENCADEADO int, frente A. Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4bc-int-a.csv.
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
//   uso: f4bc_int_a_runner <exe> [N]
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

inline u32 rd(const char* p, long off) { u32 v; std::memcpy(&v, p + off, 4); return v; }
inline void wd(char* p, long off, u32 v) { std::memcpy(p + off, &v, 4); }
inline void ww(char* p, long off, std::uint16_t v) { std::memcpy(p + off, &v, 2); }
inline void wb(char* p, long off, u8 v) { p[off] = static_cast<char>(v); }
inline u64 rqa(u64 a) { return rq(reinterpret_cast<const char*>(a), 0); }
inline u32 rda(u64 a) { return rd(reinterpret_cast<const char*>(a), 0); }
inline u8 rba(u64 a) { return *reinterpret_cast<const u8*>(a); }
inline char* ptr(u64 a) { return reinterpret_cast<char*>(a); }
inline u64 sx(u32 v) { return static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v))); }
constexpr u64 kEstat = 0x800000000000000full;

// ---- harness de buffer FIXO ----
// Os dois lados rodam em sequência sobre o MESMO buffer estático (re-semeado a
// cada lado a partir de m), então ponteiros armados/gravados são idênticos e a
// comparação é estrita sem normalizar. O hash cobre margem antes/depois.
constexpr int kMargem = 0x100;
constexpr int kObjMax = 0x33000;
alignas(16) char g_mem[kMargem + kObjMax + kMargem];

template <class Arm, class Call>
u64 lado(const char* m, int tam, Arm arm, Call call) {
    Rng r(rq(m, 0));
    const int total = kMargem + tam + kMargem;
    for (int i = 0; i < total; i += 8) {
        u64 v = r.g();
        if ((v & 7) == 0) v = 0;
        else if ((v & 7) == 1) v &= 0x0000000f0000000full;
        wq(g_mem, i, v);
    }
    char* B = g_mem + kMargem;
    arm(r, B);
    u64 h = 0xcbf29ce484222325ull ^ static_cast<u64>(call(B));
    h *= 0x100000001b3ull;
    for (int i = 0; i < total; i += 8) h = (h ^ rq(g_mem, i)) * 0x100000001b3ull;
    return h;
}
template <class Arm, class Orig, class Nossa>
void caso(const char* nome, long N, u64 seed, int tam, Arm arm, Orig o, Nossa nv) {
    roda(
        nome, N, seed, [](Rng& r, char* m) { wq(m, 0, r.g()); },
        [&](char* m) { return lado(m, tam, arm, o); },
        [&](char* m) { return lado(m, tam, arm, nv); });
}
template <class R, class... A>
auto orig(u64 va) { return reinterpret_cast<R(MS*)(A...)>(ar.at(va)); }

// return (*(u64**)obj)[(int)i]
u64 n_1401bf7c0(char* o, int i) { return rqa(rq(o, 0) + sx(i) * 8); }
u32 n_1404f17a0(char* o, int i) {
    const u64 p = rq(o, 0x18);
    if (p && i < static_cast<int>(rda(p + 0x50))) return rda(rqa(p + 0x48) + sx(i) * 4);
    return 0;
}
u64 n_14051b600(char* o) {
    wq(o, 0, 0x14105ed98ull);
    wq(o, 0x20, 0);
    wq(o, 0x20, 0);
    wd(o, 0x28, 0);
    return end_de(o);
}
void n_1408c2880(char* p, char* fim) {
    if (p == fim) return;
    do {
        wq(p, 0, 8);
        wq(p, 0x10, 0);
        wq(p, 8, 0);
        wd(p, 0x18, 0x3f800000);
        p += 0x20;
    } while (p != fim);
}
u64 n_1408f39f0(char* o) {
    wq(o, 8, end_de(o + 0x10));
    wq(o, 0, 0x400);
    wq(o, 0x410, 0);
    *ptr(rq(o, 8)) = 0;
    wd(o, 0x418, 0);
    wq(o, 0x420, 0);
    return end_de(o);
}
u64 n_14090c8d0(char* o, u32 v) {
    wd(o, 0, v);
    wq(o, 0x10, 0);
    wq(o, 8, end_de(o + 0x20));
    wq(o, 0x18, kEstat);
    wb(o, 0x20, 0);
    return end_de(o);
}
u64 n_14091bde0(char* o) { return n_14090c8d0(o, 0); }
// std::map/list vazio: {8, 0, 0, 1.0f}
inline void mapa_vazio(char* p) {
    wq(p, 0, 8);
    wq(p, 0x10, 0);
    wq(p, 8, 0);
    wd(p, 0x18, 0x3f800000);
}
u64 n_140921360(char* o) {
    wq(o, 0, 0x141125ab8ull);
    mapa_vazio(o + 8);
    return end_de(o);
}
u64 n_140a92130(char* o, u64 v) {
    wq(o, 0, v);
    char* p = o + 8;
    wq(p, 0, 0);
    wq(p, 8, end_de(p));
    wq(p, 0x10, end_de(p));
    wq(p, 0x18, 0);
    return end_de(o);
}
u64 n_140ad10f0(char* o, u32 a, u64 b, u32 c) {
    wd(o, 0, a);
    wq(o, 8, b);
    wd(o, 0x10, c);
    wq(o, 0x20, 0);
    wq(o, 0x18, end_de(o + 0x30));
    wq(o, 0x28, kEstat);
    wb(o, 0x30, 0);
    return end_de(o);
}
u64 n_140ad3980(char* o) {
    wq(o, 0, 0);
    wq(o, 8, end_de(o));
    wq(o, 0x10, end_de(o));
    wq(o, 0x18, 0);
    char* p = o + 0x20;
    wq(p, 0, 0);
    wq(p, 8, end_de(p));
    wq(p, 0x10, end_de(p));
    wq(p, 0x18, 0);
    return end_de(o);
}
u64 n_140ada160(char* o) {
    const std::int64_t n = static_cast<std::int32_t>(rd(o, 8));
    const u64 base = rq(o, 0);
    const std::int64_t m = static_cast<std::int32_t>(rd(o, 0xc));
    const int ult = static_cast<int>(n) - 1;
    wd(o, 8, static_cast<u32>(ult));
    const u64 ret = rqa(base + n * 8 - 8);
    const int outro = static_cast<int>(m) - 1;
    wd(o, 0xc, static_cast<u32>(outro));
    if (ult < outro) wq(ptr(base + n * 8), -8, rqa(base + m * 8 - 8));
    return ret;
}
u64 n_140ada1a0(char* o) {
    const std::int64_t n = static_cast<std::int32_t>(rd(o, 8));
    wd(o, 8, static_cast<u32>(n - 1));
    char* e = ptr(rqa(rq(o, 0) + n * 8 - 8));
    const u64 s = rq(e, 0);
    *ptr(s) = 0;
    wq(e, 8, 0);
    return s;
}
u64 n_14014e460(char* o, char* a, char* b, char* c) {
    const u32 i = rd(o, 0x40);
    const u64 tab = rq(o, 0x28);
    const u32 r11 = i * 4;
    if (rda(tab) - r11 - 4 < 4) {
        wd(a, 0, 0);
        wd(b, 0, 0);
        wd(c, 0, 0);
        return 0;
    }
    wd(a, 0, rda(tab + static_cast<u64>(i) * 4));
    wd(c, 0, r11);
    const u32 j = rd(o, 0x40) + 1;
    const u64 tab2 = rq(o, 0x28);
    wd(b, 0, rda(tab2 + static_cast<u64>(j) * 4) - rd(a, 0));
    return tab2;
}
u64 n_140177b90(char* o, u64 end) {
    const u32 n = rd(o, 0);
    for (u32 i = 0; i < n; i++) {
        char* e = o + static_cast<u64>(i) * 0x230;
        const u64 ini = rq(e, 8);
        if (end >= ini && end < ini + rd(e, 0x10)) return end_de(e + 8);
    }
    return 0;
}
u32 n_140178b00(char* dst, char* src, char* outro) {
    u32 n = 0;
    if (*src != 0) {
        const std::ptrdiff_t dif = outro - dst;
        const std::ptrdiff_t des = dst - src;
        do {
            char* d = src + des;
            const u8 x = static_cast<u8>(d[dif]);
            if (x == 0) break;
            const u8 c = static_cast<u8>(*src);
            if (c != x) break;
            src++;
            *d = static_cast<char>(c);
            n++;
        } while (*src != 0);
    }
    dst[static_cast<std::int32_t>(n)] = 0;
    return n;
}
void n_140179810(char* h) {
    u64 p = rq(h, 0);
    while (p != end_de(h)) {
        const u64 prox = rqa(p);
        wq(ptr(p), 8, 0);
        wq(ptr(p), 0, 0);
        p = prox;
    }
    wq(h, 8, end_de(h));
    wq(h, 0, end_de(h));
    const u64 c = rq(h, 0);
    if (c) wq(ptr(rq(h, 8)), 0, c);
    const u64 d = rq(h, 0);
    wq(ptr(d), 8, rq(h, 8));
    wq(h, 0, 0);
    wq(h, 8, 0);
}
u32 n_1401b6930(char* o, const char* nome) {
    const int n = static_cast<int>(rd(o, 0x1a4));
    if (n > 0) {
        const u64 base = rq(o, 0x1b0);
        for (int i = 0; i < n; i++) {
            const u8* a = reinterpret_cast<const u8*>(base + static_cast<u64>(i) * 0x90);
            const u8* b = reinterpret_cast<const u8*>(nome);
            int d;
            u8 y;
            do {
                const u8 x = *a;
                y = *b;
                d = static_cast<int>(x) - static_cast<int>(y);
                if (d) break;
                a++;
                b++;
            } while (y);
            if (d == 0) return static_cast<u32>(i);
        }
    }
    return 0xffffffffu;
}
u32 n_1401f15d0(char* o, u32 pos, u32 masc) {
    const u64 n = rq(o, 0x30);
    if (n) {
        const u64 arr = rq(o, 0x28);
        u32 i = 0;
        do {
            const u64 e = rqa(arr + static_cast<u64>(i) * 8);
            if (static_cast<int>(rda(e + 4)) > static_cast<int>(pos)) break;
            if (!((masc >> (rda(e) & 31)) & 1)) pos += rda(e + 0xc);
            i++;
        } while (i < n);
    }
    return pos;
}
u32 n_1401f1620(char* o, u32 pos, u32 masc) {
    const u64 n = rq(o, 0x30);
    u32 r = pos, i = 0;
    if (n) {
        const u64 arr = rq(o, 0x28);
        do {
            const u64 e = rqa(arr + static_cast<u64>(i) * 8);
            if (static_cast<int>(rda(e + 4)) >= static_cast<int>(pos)) break;
            if (!((masc >> (rda(e) & 31)) & 1)) {
                r -= rda(e + 0xc);
                if (static_cast<int>(r) < 0) r = 0;
            }
            i++;
        } while (i < n);
    }
    return r;
}
u32 n_1401f1e80(char* o, char* k) {
    const std::int64_t n = static_cast<std::int32_t>(rd(o, 0x30));
    u32 c = 0;
    if (n > 0) {
        const u32 k1 = rd(k, 4);
        const u64 arr = rq(o, 0x28);
        for (std::int64_t i = 0; i < n; i++) {
            const u64 e = rqa(arr + i * 8);
            const u32 e1 = rda(e + 4);
            if (!(k1 > e1)) {
                if (k1 != e1) break;
                if (!(rd(k, 8) > rda(e + 8))) {
                    if (rd(k, 0xc) == 0) break;
                    if (rda(e + 0xc) != 0) break;
                }
            }
            c++;
        }
    }
    return c;
}
u32 n_1401f2610(char* o, u32 pos) {
    const u64 n = rq(o, 0x30);
    u32 soma = 0, i = 0;
    if (n) {
        const u64 arr = rq(o, 0x28);
        do {
            const u64 e = rqa(arr + static_cast<u64>(i) * 8);
            u32 d = rda(e + 4);
            u32 t = rda(e + 0xc);
            d += t;
            if (!(pos < d)) soma += t - rda(e + 0x10);
            i++;
        } while (i < n);
    }
    return pos - soma;
}
u32 n_1401f2670(char* o, u32 pos) {
    const u64 n = rq(o, 0x30);
    u32 soma = 0, i = 0;
    if (n) {
        const u64 arr = rq(o, 0x28);
        do {
            const u64 e = rqa(arr + static_cast<u64>(i) * 8);
            u32 c = rda(e + 8);
            const u32 b = rda(e + 0x10);
            c += b;
            if (!(pos < c)) soma += rda(e + 0xc) - b;
            i++;
        } while (i < n);
    }
    return soma + pos;
}
// bloco alocador embutido (ctor): K = tamanho do elemento
inline void bloco_ctor(char* o, u32 k) {
    wq(o, 0, 0);
    wq(o, 8, 0);
    wd(o, 0x10, 0);
    wq(o, 0x18, 0);
    char* b = o + 0x20;
    wd(b, 4, 0xa);
    wd(b, 0, k);
    wd(b, 8, 0);
    wq(b, 0x10, 0);
    wd(b, 0x18, 0x20200);
    wq(b, 0x20, 0);
    wd(b, 0x28, 0x600df00d);
    wq(o, 0x18, end_de(b));
    wd(o, 0x50, 1);
}
template <u32 K>
u64 n_ctor(char* o) {
    bloco_ctor(o, K);
    return end_de(o);
}
u64 n_14026d760(char* o) {
    bloco_ctor(o, 0x18);
    wd(o, 0x58, 0);
    return end_de(o);
}
u64 n_1404fe590(char* o) {
    wd(o, 0, 0);
    bloco_ctor(o + 8, 0x18);
    return end_de(o);
}
u32 n_140525bc0(char* o, char* k) {
    const std::int64_t n = static_cast<std::int32_t>(rd(o, 0xe8));
    if (n > 0) {
        const u64 v = rq(k, 0);
        const u64 arr = rq(o, 0xe0);
        for (std::int64_t i = 0; i < n; i++)
            if (rqa(arr + i * 8) == v) return 1;
    }
    return 0;
}
u32 n_14058df50(const char* s, int len) {
    const std::int64_t lim = len;
    int chars = 0, bytes = 0;
    if (s[0] != 0) {
        const u8* tab = static_cast<const u8*>(ar.at(0x1416dcb40ull));
        std::int64_t i = 0;
        do {
            if (i >= lim) break;
            const u8 c = static_cast<u8>(s[i]);
            chars++;
            const bool duplo = tab[c] != 0;
            bytes += duplo ? 2 : 1;
            const std::int64_t prox = duplo ? i + 1 : i;
            i = prox + 1;
        } while (s[i] != 0);
    }
    return static_cast<u32>(bytes == len ? chars : -chars);
}
u64 n_1405fb340(char* o, const char* nome) {
    u64 p = rq(o, 0);
    const u64 fim = p + rq(o, 8) * 0x38;
    for (; p != fim; p += 0x38) {
        const u8* a = reinterpret_cast<const u8*>(rqa(p));
        const u8* b = reinterpret_cast<const u8*>(nome);
        while (*a == *b) {
            if (*a == 0) return p;
            a++;
            b++;
        }
    }
    return 0;
}
u64 n_1406b9ea0(char* o) {
    mapa_vazio(o);
    mapa_vazio(o + 0x20);
    wq(o, 0x40, 0);
    wq(o, 0x48, 0x140fce128ull);
    wq(o, 0x60, 0);
    wb(o, 0x68, 0);
    wb(o, 0x6c, 0);
    return end_de(o);
}
u64 n_1406d8120(char* o, u32 a, u32 b, u64 p) {
    wq(o, 0, p);
    wd(o, 8, 1);
    ww(o, 0xc, 0);
    mapa_vazio(o + 0x10);
    wd(o, 0x30, a);
    wd(o, 0x34, b);
    return end_de(o);
}
u64 n_1407793f0(char* o) {
    for (char* p : {o, o + 0x28}) {
        wq(p, 0, 0);
        wq(p, 8, 0);
        wd(p, 0x10, 0);
        wq(p, 0x18, 0);
        wd(p, 0x20, 1);
    }
    return end_de(o);
}
u64 n_1408c7ac0(char* o) {
    mapa_vazio(o);
    mapa_vazio(o + 0x20);
    mapa_vazio(o + 0x40);
    return end_de(o);
}
u64 n_140924400(char* o) {
    n_14090c8d0(o, 0);
    mapa_vazio(o + 0x30);
    return end_de(o);
}
u64 n_140925560(char* o) {
    wq(o, 8, 0);
    wq(o, 0, end_de(o + 0x18));
    wq(o, 0x10, (rq(o, 0x10) & kEstat) | 0xf | 0x8000000000000000ull);
    wb(o, 0x18, 0);
    wq(o, 0x30, 0);
    wq(o, 0x28, end_de(o + 0x40));
    wq(o, 0x38, kEstat);
    wb(o, 0x40, 0);
    for (int k = 0x50; k <= 0x70; k += 8) wq(o, k, 0);
    return end_de(o);
}
u64 n_140a5f2b0(char* ini, char* fim, char* dst) {
    for (; ini != fim; ini += 0x20, dst += 0x20) {
        wq(dst, 0, rq(ini, 0));
        wq(dst, 8, rq(ini, 8));
        wq(ini, 0, 0);
        wq(ini, 8, 0);
        wq(dst, 0x10, rq(ini, 0x10));
        wq(dst, 0x18, rq(ini, 0x18));
        wq(ini, 0x18, 0);
    }
    return end_de(dst);
}
// thunk de destrutor com base virtual: regrava 3 vptrs via vbtable
template <u64 A, u64 B, u64 C>
void n_vbase(char* o) {
    wq(o + static_cast<std::int32_t>(rda(rq(o, -0x18) + 4)), -0x18, A);
    wq(o + static_cast<std::int32_t>(rda(rq(o, -0x8) + 4)), -0x8, B);
    wq(o + static_cast<std::int32_t>(rda(rq(o, -0x18) + 4)), -0x18, C);
}

// tabelas/globais da imagem usados por algumas funções: abre RW p/ armar.
char* global_rw(u64 va, std::size_t len) {
    const u64 ini = va & ~0xfffull, fim = (va + len + 0xfff) & ~0xfffull;
    if (mprotect(ar.at(ini), fim - ini, PROT_READ | PROT_WRITE) != 0) std::abort();
    return static_cast<char*>(ar.at(va));
}
// path copy trocando o separador A por B
template <u8 A, u8 B>
u64 n_caminho(const char* src, char* dst, int max) {
    if (!dst || max <= 0) return end_de(dst);
    if (!src) {
        *dst = 0;
        return end_de(dst);
    }
    char* d = dst;
    char* ult;
    do {
        const u8 c = static_cast<u8>(*src++);
        max--;
        ult = d;
        if (c == 0) {
            *d = 0;
            return end_de(dst);
        }
        *d = static_cast<char>(c == A ? B : c);
        d++;
    } while (max != 0);
    *ult = 0;
    return end_de(dst);
}
u64 n_140115d80(char* o) {
    const u8* p = reinterpret_cast<const u8*>(rq(o, 0));
    const std::int64_t len = static_cast<std::int32_t>(rd(o, 0xc));
    const u8* tab = static_cast<const u8*>(ar.at(0x140fc7130ull));
    u64 a = 0, b = 0, c = 0;
    const u64 fim = static_cast<u64>(len) + end_de(p);
    u64 at = end_de(p);
    if (!(at < fim)) return a;
    if (static_cast<u64>(len) >= 2) {
        do {
            a += tab[rba(at)];
            b += tab[rba(at + 1)];
            at += 2;
        } while (at < fim - 1);
    }
    if (at < fim) c = tab[rba(at)];
    return b + a + c;
}
void n_140131370(char* o, char* r) {
    const u64 v = rq(r, 8);
    if (v == 0) {
        wd(r, 0x10, 0);
        return;
    }
    const std::int64_t n = static_cast<std::int32_t>(rd(o, 0x18));
    const u64 a = rq(r, 0);
    const u64 dec = sx(static_cast<u32>(n - 1));
    std::int64_t t = static_cast<std::int64_t>(dec + a + v);
    t -= t % n;
    const std::int64_t q = static_cast<std::int64_t>(a) - static_cast<std::int64_t>(a) % n;
    const std::int64_t lim = static_cast<std::int64_t>(rq(o, 0x10));
    if (lim < t) t = lim;
    wq(r, 0, static_cast<u64>(q));
    t -= q;
    wq(r, 8, static_cast<u64>(t));
    const std::int64_t n2 = static_cast<std::int32_t>(rd(o, 0x18));
    wd(r, 0x10, static_cast<u32>((n2 - 1 + t) / n2));
}
u64 n_140134220(char* o, char* out, int max, int i) {
    const int n = static_cast<int>(rd(o, 0x40));
    int c = 0;
    wd(out, 0, 0);
    if (i < n) {
        const u8* p = reinterpret_cast<const u8*>(rq(o, 0x38) + static_cast<std::int64_t>(i));
        do {
            if (*p == 0) {
                if (c == 0) wd(out, 0, rd(out, 0) ^ ((rd(out, 0) ^ static_cast<u32>(i)) & 0x7f));
                c++;
                if (c == max) break;
            } else if (c != 0) {
                break;
            }
            i++;
            p++;
        } while (i < n);
    }
    const int teto = static_cast<int>(static_cast<u32>(n) - 2);
    if (teto < c) c = teto;
    const u32 x = ((static_cast<u32>(c) << 7) ^ rd(out, 0)) & 0x3f80;
    wd(out, 0, rd(out, 0) ^ x);
    return end_de(out);
}
u32 n_1401345b0(char* a, char* b, int gran, u64 lim) {
    const std::int64_t r11 = gran;
    const std::int64_t v = static_cast<std::int64_t>(rq(a, 0));
    std::int64_t base = v - v % r11;
    std::int64_t x = static_cast<std::int64_t>(rq(b, 0) + static_cast<u64>(r11));
    const std::int64_t q = base / r11;
    x -= x % r11;
    u32 r9 = static_cast<u32>(q) << 5;
    base += static_cast<std::int32_t>(r9);
    std::int64_t teto = static_cast<std::int64_t>(lim);
    wq(a, 0, static_cast<u64>(base));
    if (x - 1 <= teto) teto = x;
    r9 -= static_cast<u32>(base);
    const std::int64_t q2 = x / r11;
    const std::int64_t fim = teto - 1 + static_cast<std::int32_t>(static_cast<u32>(q2) << 5);
    const u32 ret = static_cast<u32>(v) + r9;
    wq(b, 0, static_cast<u64>(fim));
    return ret;
}
// troca se y < x (chave i64 + desempate u32); devolve se trocou
inline bool ordena_par(char* x, char* y) {
    const std::int64_t ky = static_cast<std::int64_t>(rq(y, 0)), kx = static_cast<std::int64_t>(rq(x, 0));
    if (!(ky < kx)) {
        if (ky > kx) return false;
        if (rd(y, 8) >= rd(x, 8)) return false;
    }
    wq(y, 0, static_cast<u64>(kx));
    const u32 sx_ = rd(x, 8);
    wq(x, 0, static_cast<u64>(ky));
    const u32 sy = rd(y, 8);
    wd(y, 8, sx_);
    wd(x, 8, sy);
    return true;
}
void n_1401425e0(char* a, char* b, char* c) {
    ordena_par(a, b);
    if (ordena_par(b, c)) ordena_par(a, b);
}
// copia r8d bits a partir do bit edx de *obj p/ dst
void n_140156a10(char* o, u32 bit, u32 nbits, u8* dst) {
    u32 i = bit >> 3;
    const u32 sh = bit & 7, n = nbits >> 3;
    const u32 esq = 8 - sh;
    if (n != 0) {
        if (sh == 0) {
            for (u32 k = 0; k < n; k++) *dst++ = rba(rq(o, 0) + i++);
        } else {
            for (u32 k = 0; k < n; k++) {
                const u64 p = rq(o, 0);
                const u8 alto = static_cast<u8>(rba(p + static_cast<u32>(i + 1)) << esq);
                const u8 baixo = static_cast<u8>(rba(p + i) >> sh);
                i++;
                *dst++ = alto | baixo;
            }
        }
    }
    const u32 resto = nbits & 7;
    if (resto == 0) return;
    const u64 p = rq(o, 0);
    u8 v = static_cast<u8>(rba(p + i) >> sh);
    if (esq < resto) {
        i++;
        v |= static_cast<u8>(rba(p + i) << esq);
    }
    *dst = v & static_cast<u8>((1u << resto) - 1);
}
u32 n_14016da20(char* s, char* a, char* b) {
    auto at = [s](int i) { std::uint16_t v; std::memcpy(&v, s + 2 * i, 2); return v; };
    auto up = [](std::uint16_t c) {
        return static_cast<std::uint16_t>(static_cast<std::uint16_t>(c - 0x61) > 0x19 ? c : c - 0x20);
    };
    const std::uint16_t c0 = up(at(0));
    if (c0 == 'H') {
        if (up(at(1)) != 'C') return 0;
        const u32 d = static_cast<u32>(at(2)) - 0x30;
        const u32 z = d - 4;
        if (z != 0) return 0;
        if (at(3) != static_cast<std::uint16_t>(z)) return 0;
        wd(a, 0, z);
        wd(b, 0, d);
        return 1;
    }
    if (c0 != 'B') return 0;
    if (up(at(1)) != 'T') return 0;
    const u32 d = static_cast<u32>(at(2)) - 0x30;
    if (d - 2 > 2) return 0;
    if (up(at(3)) != 0) return 0;
    wd(a, 0, 1);
    wd(b, 0, d);
    return 1;
}
// busca de matches LZ encadeada (hash chain)
u64 n_14016f740(u32 lim, u32 pos, u32 cur_match, const u8* cur, u32* ring, u32 idx, u32 janela_,
                u32 passos, char* out, u32 melhor) {
    u32 delta = cur_match - pos;
    ring[idx] = pos;
    if (passos != 0) {
        do {
            passos--;
            if (delta >= janela_) break;
            const u8* cand = cur - delta;
            u32 j = (delta > idx ? janela_ : 0) - delta + idx;
            const u32 prox = ring[j];
            if (cand[melhor] == cur[melhor] && cand[0] == cur[0]) {
                u32 n = 1;
                if (lim != 1) {
                    do {
                        if (cand[n] != cur[n]) break;
                        n++;
                    } while (n != lim);
                }
                if (melhor < n) {
                    wd(out, 0, n);
                    wd(out, 4, delta - 1);
                    melhor = n;
                    out += 8;
                    if (n == lim) break;
                }
            }
            delta = cur_match - prox;
        } while (passos != 0);
    }
    return end_de(out);
}
// basic_string::find(needle, pos, n)
template <class C>
u64 n_find(const C* hay, u64 tam, const C* ag, u64 pos, u64 n) {
    if (pos > tam) return ~0ull;
    if (n == 0) return pos;
    for (u64 fim = pos + n; fim <= tam; fim++, pos++) {
        u64 k = 0;
        while (k < n && hay[pos + k] == ag[k]) k++;
        if (k >= n) return pos;
    }
    return ~0ull;
}
u32 n_140189990(char* mn, char* mx, char* e) {
    if (!e) return 0;
    wd(mn, 0, 0x7fffffff);
    wd(mx, 0, 0x80000000u);
    int eax = static_cast<int>(0x80000000u);
    if (rq(e, 8) != 0) {
        u64 i = 0;
        char* p = e;
        do {
            int c = static_cast<int>(rd(p, 0));
            if (static_cast<int>(rd(mn, 0)) < c) c = static_cast<int>(rd(mn, 0));
            wd(mn, 0, static_cast<u32>(c));
            eax = static_cast<int>(rd(p, 0));
            if (static_cast<int>(rd(mx, 0)) > eax) eax = static_cast<int>(rd(mx, 0));
            i++;
            p = e + (i << 4);
            wd(mx, 0, static_cast<u32>(eax));
        } while (rq(p, 8) != 0);
    }
    return static_cast<int>(rd(mn, 0)) <= eax ? 1 : 0;
}
u32 n_1401b1b00(char* o, u32 k1, u32 k2, u32 n, const u32* chaves, char* out) {
    u64 no = rq(o, 0);
    while (no) {
        const u64 e = rqa(no);
        no = rqa(no + 0x10);
        if (k1 != rda(e) || k2 != rda(e + 4)) continue;
        u32 i = 0;
        if (n != 0) {
            while (i != n && chaves[i] == rda(e + 8 + static_cast<u64>(i) * 4)) i++;
            if (i != n) continue;
        }
        wd(ptr(e), 0x104, rda(e + 0x104) + 1);
        wq(out, 0, e);
        return 1;
    }
    return 0;
}
u32 n_1401f20f0(char* o, int pos, u32 masc) {
    if (pos < 0) return 0;
    if (rq(o, 0x30) == 0) return 0;
    const u64 arr = rq(o, 0x28);
    u32 i = 0;
    do {
        const u64 e = rqa(arr + static_cast<u64>(i) * 8);
        const u32 larg = rda(e + 0x18);
        const int ini = static_cast<int>(rda(e + 0x14));
        const bool ok = larg ? pos > ini : pos >= ini;
        if (ok && pos < static_cast<int>(larg + static_cast<u32>(ini)) && ((masc >> (rda(e) & 31)) & 1))
            return 1;
        i++;
    } while (i < rq(o, 0x30));
    return 0;
}
u32 n_1401fa660(char* o, int v, u32 incl_lo, u32 incl_hi) {
    if (!(o[0xc58] & 0x10)) return 0xffffffffu;
    const u64 n = rq(o, 0xa90);
    if (n) {
        const u64 arr = rq(o, 0xa88);
        u32 i = 0;
        do {
            const u64 e = rqa(arr + static_cast<u64>(i) * 8);
            if (rda(e) == 4) {
                const int lo = static_cast<int>(rda(e + 8));
                const bool a = incl_lo ? v >= lo : v > lo;
                const int hi = static_cast<int>(rda(e + 0x10) + static_cast<u32>(lo));
                const bool b = incl_hi ? v <= hi : v < hi;
                if (a && b) return i;
            }
            i++;
        } while (i < n);
    }
    return 0xffffffffu;
}
// inserção com passo 4 e depois 1: ordena índices pela chave u32
void n_1409eeae0(u32* idx, const u32* chave, int lo, int hi) {
    if (lo == hi) return;
    const std::int64_t l = lo;
    auto passada = [&](int passo) {
        for (std::int64_t i = static_cast<std::int32_t>(hi - passo); i >= l; i--) {
            const std::int64_t v = static_cast<std::int32_t>(idx[i]);
            const u32 k = chave[v];
            std::int64_t j = i + passo;
            while (j <= hi && k > chave[idx[j]]) {
                idx[j - passo] = idx[j];
                j += passo;
            }
            idx[j - passo] = static_cast<u32>(v);
        }
    };
    if (static_cast<int>(static_cast<u32>(hi) - static_cast<u32>(lo)) > 3) passada(4);
    passada(1);
}
u32 n_1409fa060(char* a, char* b) {
    const u64 n = rq(a, 8);
    if (rq(b, 8) < n) return 0;
    auto baixa = [](int c) { return static_cast<u8>(c - 0x41) > 0x19 ? c : c + 0x20; };
    if (n) {
        const signed char* p = reinterpret_cast<const signed char*>(rq(a, 0));
        for (u64 i = 0; i < n; i++) {
            const int c = p[i];
            if (c == 0x2a) break;
            const int d = reinterpret_cast<const signed char*>(rq(b, 0))[i];
            if (baixa(c) != baixa(d)) return 0;
        }
    }
    return 1;
}
u32 n_140a5f630(const u8* a, const u8* fim, const u8* b) {
    auto alta = [](u8 c) { return static_cast<u8>(c - 0x61) > 0x19 ? c : static_cast<u8>(c - 0x20); };
    const std::ptrdiff_t dif = b - a;
    for (; a != fim; a++)
        if (alta(*a) != alta(a[dif])) return 0;
    return 1;
}
u64 n_14041c860(int id) {
    if (id != -1) {
        for (u64 t = 0x1416c59e0ull; static_cast<std::int64_t>(t) < 0x1416c5aa0ll; t += 0x20) {
            const u64 n = rq(static_cast<char*>(ar.at(t)), 8);
            if (!n) continue;
            const u64 base = rq(static_cast<char*>(ar.at(t)), 0);
            u32 i = 0;
            do {
                const u64 e = base + static_cast<u64>(i) * 0x54;
                if (static_cast<u32>(id) == rda(e + 0x4c)) return e;
                i++;
            } while (i < n);
        }
    }
    return 0;
}
u32 n_1402550c0(int reg, int modo, u32 linha, u32 col) {
    const std::int64_t m = modo, r = reg;
    u32 bit = linha * 0x46 + col;
    const u32 c2 = col >> 5, sh2 = col & 0x1f, sh1 = bit & 0x1f;
    const std::int64_t o1 = static_cast<std::int64_t>(static_cast<u64>(bit >> 5) * 4);
    const char* base = static_cast<const char*>(ar.at(0x14162ae80ull));
    auto t = [](const char* p, u32 sh) { return (rd(p, 0) >> sh) & 1; };
    if (m == 2) {
        const char* p = base + r * 0x4d0;
        if (t(p + o1, sh1) || t(p + o1 + 0x268, sh1) || t(p + c2 * 4ull, sh2) || t(p + c2 * 4ull + 0x268, sh2))
            return 1;
        return 0;
    }
    const char* p = base + (m + r * 2) * 0x268;
    return (t(p + o1, sh1) || t(p + c2 * 4ull, sh2)) ? 1 : 0;
}
// nó sentinela de árvore/lista: {0, self, self, 0, 0}
inline void no_vazio(char* p) {
    wq(p, 0, 0);
    wq(p, 8, end_de(p));
    wq(p, 0x10, end_de(p));
    wq(p, 0x18, 0);
    wq(p, 0x20, 0);
}
u64 n_1402649f0(char* o) {
    wq(o, 0, 0x14103bb70ull);
    mapa_vazio(o + 8);
    mapa_vazio(o + 0x28);
    no_vazio(o + 0x48);
    mapa_vazio(o + 0x70);
    return end_de(o);
}
u64 n_14052b250(char* o, u64 v) {
    wq(o, 0, 0x1410600d8ull);
    wq(o, 8, v);
    for (int k = 0x10; k <= 0xd8; k += 0x28) no_vazio(o + k);
    return end_de(o);
}
u64 n_140325300(char* o) {
    wd(o, 0, 0xffffffffu);
    for (int k = 8; k <= 0x70; k += 8) wq(o, k, 0);
    wq(o, 0x80, 0);
    wq(o, 0x78, end_de(o + 0x90));
    wq(o, 0x88, kEstat);
    wb(o, 0x90, 0);
    wd(o, 0xa0, 0);
    wb(o, 0xa8, 0);
    wb(o, 0xb0, 0);
    wb(o, 0xb8, 0);
    wd(o, 0xc0, 0xffffffffu);
    wd(o, 0xc4, 0);
    wq(o, 0xc8, 0);
    wq(o, 0xd0, 0);
    wq(o, 0xd8, 0);
    return end_de(o);
}
u64 n_140563a30(char* o) {
    wq(o, 0, 0x141063060ull);
    bloco_ctor(o + 8, 0x40);
    bloco_ctor(o + 0x60, 0x20);
    wq(o, 0xb8, 0);
    wq(o, 0xc0, 0);
    wq(o, 0xcc, 0);
    wd(o, 0xc8, 0);
    wq(o, 0xd4, 0);
    return end_de(o);
}
u64 n_1406cdfd0(char* o, u64 nome, u32 bits, u64 x) {
    wq(o, 0, 0x1410770c8ull);
    wq(o, 8, nome ? nome : 0x140fc6eadull);
    wq(o, 0x10, x);
    wq(o, 0x18, 0);
    wd(o, 0x20, 1u << (bits & 31));
    wq(o, 0x24, 0);
    wd(o, 0x2c, 1);
    mapa_vazio(o + 0x30);
    wd(o, 0x50, 0);
    wq(o, 0x58, 0);
    wq(o, 0x60, 0);
    wd(o, 0x74, 0);
    return end_de(o);
}
u64 n_1406da200(char* o, u64 v) {
    wq(o, 0, 0x1410780c8ull);
    wq(o, 8, v);
    wq(o, 0x10, 0);
    wq(o, 0x18, 0);
    wq(o, 0x20, 0);
    mapa_vazio(o + 0x28);
    mapa_vazio(o + 0x48);
    wb(o, 0x68, 1);
    wq(o, 0x6c, 0);
    for (int k = 0x78; k <= 0x90; k += 8) wq(o, k, 0);
    return end_de(o);
}
u64 n_1409029e0(char* o) {
    wq(o, 0, 0);
    wq(o, 8, 0x140fce128ull);
    wd(o, 0x20, 0);
    wq(o, 0x30, 0);
    wq(o, 0x28, end_de(o + 0x40));
    wq(o, 0x38, kEstat);
    wb(o, 0x40, 0);
    wq(o, 0x58, 0);
    wq(o, 0x50, end_de(o + 0x68));
    wq(o, 0x60, kEstat);
    wb(o, 0x68, 0);
    wq(o, 0x80, 0);
    wq(o, 0x78, end_de(o + 0x90));
    wq(o, 0x88, kEstat);
    wb(o, 0x90, 0);
    wq(o, 0xa0, 0);
    wq(o, 0xa8, 0);
    wq(o, 0xb0, 0);
    wb(o, 0xb8, 0);
    wd(o, 0xbc, 0);
    return end_de(o);
}
void n_1406ecb30(char* o, u32 agora, char* out2, char* out1, u32 taxa) {
    int d = static_cast<int>(agora - rd(o, 0));
    if (d < 0) d = 0;
    else if (d > 10000) d = 10000;
    wd(o, 0, agora);
    const u32 total = rd(o, 4) + static_cast<u32>(d);
    wd(o, 4, total);
    if (taxa != rd(o, 0x10)) {
        wd(out1, 0, taxa / 60);
        wd(out2, 0, taxa * 3000u / 3600);
        return;
    }
    const u32 seg = (total - rd(o, 8)) * taxa / 60;
    wd(out2, 0, seg);
    if (seg == 0) {
        wd(out1, 0, 0);
        return;
    }
    u32 c = seg * 60u / taxa;
    c -= rd(o, 0xc);
    c += rd(o, 8);
    c *= taxa;
    wd(out1, 0, static_cast<u32>((static_cast<u64>(c) * 0x57619f1ull) >> 38));
}
u32 n_140770bb0(char* o) {
    const u64 n = rd(o, 0x8c) / 24ull;
    const std::int64_t q = static_cast<std::int32_t>(n);
    u32 a = 0, b = 0, c = 0;
    std::int64_t i = 0;
    if (q >= 2) {
        const u64 base = rq(o, 0x80);
        for (; i + 1 < q; i += 2) {
            a += rda(base + i * 24 + 0x14) / 88;
            b += rda(base + i * 24 + 0x2c) / 88;
        }
    }
    if (i < q) c = rda(rq(o, 0x80) + i * 24 + 0x14) / 88;
    return b + a + c;
}
u32 n_14082e7a0(char* ctx, char* pp, u64 err) {
    u32 v = 0;
    int i = 0;
    do {
        const u64 p = rq(pp, 0);
        v <<= 4;
        const int c = static_cast<signed char>(rba(p));
        v += static_cast<u32>(c);
        if (static_cast<u8>(c - 0x30) <= 9) v -= 0x30;
        else if (static_cast<u8>(c - 0x41) <= 5) v -= 0x37;
        else if (static_cast<u8>(c - 0x61) <= 5) v -= 0x57;
        else {
            wq(ctx, 0x38, err);
            wd(ctx, 0x30, 8);
            return 0;
        }
        i++;
        wq(pp, 0, p + 1);
    } while (i < 4);
    return v;
}
void n_1408a3ae0(char* o, char* desc, std::uint16_t ma, std::uint16_t mb, u32 flags, u32* mapa,
                 char* cont, char* flag) {
    auto w = [desc](int off) { std::uint16_t v; std::memcpy(&v, desc + off, 2); return v; };
    if (desc[0] & 0x20) wd(flag, 0, 1);
    const std::uint16_t f = w(0);
    if ((f & ma) && !(f & mb)) return;
    const u64 base = rq(o, 0x60) + static_cast<u64>(w(4)) * 4;
    for (std::uint16_t i = 0; i < w(2); i++) {
        const u32 e = rda(base + static_cast<u64>(i) * 4);
        const std::uint16_t lo = static_cast<std::uint16_t>(e);
        bool pega;
        if (!(flags & 0x10) && !(lo & ma)) pega = true;
        else pega = (lo & mb) != 0;
        if (!pega) continue;
        const u32 hi = e >> 16;
        mapa[hi >> 5] |= 1u << (hi & 31);
        wd(cont, 0, rd(cont, 0) + 1);
    }
}
void n_140389c20(char* o, char* out, char* cont, std::uint16_t id, int k) {
    u64 p = rqa(rqa(rq(o, 0x1200) + static_cast<std::int64_t>(k) * 16 + 8));
    while (p) {
        const u64 e = p;
        const bool pula = rba(p + 8) == 0xff;
        p = rqa(p + 0x20);
        if (pula) continue;
        const std::int64_t c = static_cast<std::int32_t>(rd(cont, 0));
        char* d = out + c * 8;
        wd(cont, 0, static_cast<u32>(c + 1));
        ww(d, 0, id);
        ww(d, 2, static_cast<std::uint16_t>(rda(e)));
        wb(d, 4, rba(e + 4));
        wb(d, 5, 0);
        wb(d, 6, rba(e + 8));
        wb(d, 7, rba(e + 9));
    }
}
void n_140393990(char* o, char* out, char* cont, std::uint16_t id, int k) {
    u64 p = rqa(rqa(rq(o, 0x210) + static_cast<std::int64_t>(k) * 16 + 8));
    while (p) {
        const u64 e = p;
        const bool pula = rba(p + 8) == 0xff;
        p = rqa(p + 0x20);
        if (pula) continue;
        const std::int64_t c = static_cast<std::int32_t>(rd(cont, 0));
        char* d = out + (c << 5);
        wd(cont, 0, static_cast<u32>(c + 1));
        wq(d, 0, rqa(e + 0x10));
        wd(d, 8, rba(e + 9));
        wd(d, 0xc, rda(e + 4));
        wd(d, 0x10, id);
        wd(d, 0x14, rda(e) & 0xffff);
        wq(d, 0x18, 0);
    }
}
inline u64 fmix(u64 k) {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}
// unordered_map::find -> iterador {nó, bucket, fim}
template <class K>
u64 n_hfind(char* mapa, char* res, const char* chave) {
    const u64 b = rq(mapa, 8);
    if (!b) {
        const u64 f = rq(mapa, 0) << 3;
        wq(res, 8, f);
        wq(res, 0x10, f);
        wq(res, 0, 0);
        return end_de(res);
    }
    K k;
    std::memcpy(&k, chave, sizeof k);
    const u64 n = rq(mapa, 0);
    u64 bucket = b + (fmix(k) & (n - 1)) * 8;
    u64 ant = bucket;
    u64 no = rqa(bucket);
    while (no) {
        K x;
        std::memcpy(&x, ptr(no + 8), sizeof x);
        if (x == k) break;
        ant = no;
        no = rqa(no);
    }
    const u64 achou = rqa(ant);
    if (!achou) bucket = b + n * 8;
    wq(res, 0, achou);
    wq(res, 0x10, b + n * 8);
    wq(res, 8, bucket);
    return end_de(res);
}
u32 n_1404f1c50(char* o, u64 k) {
    const u64 b = rq(o, 0x60);
    if (!b) return 0;
    u64 no = rqa(b + (fmix(k) & (rq(o, 0x58) - 1)) * 8);
    while (no) {
        if (k == rqa(no + 8)) return 1;
        no = rqa(no);
    }
    return 0;
}
inline u64 fmix_meio(u64 a, u32 k2) {
    auto meio = [](u64 v) {
        v ^= v >> 33;
        v *= 0xff51afd7ed558ccdull;
        v ^= v >> 33;
        return v * 0xc4ceb9fe1a85ec53ull;
    };
    const u64 h = meio(a) ^ meio(sx(k2));
    return h ^ (h >> 33);
}
u8 n_14069d810(char* o, char* k, int k2) {
    const u64 b = rq(o, 0x628);
    const u64 a = rq(k, 0);
    if (!b) return 0;
    const u64 h = fmix_meio(a, static_cast<u32>(k2));
    u64 no = rqa(b + (h & (rq(o, 0x620) - 1)) * 8);
    while (no) {
        if (a == rqa(no + 8) && static_cast<u32>(k2) == rda(no + 0x10)) break;
        no = rqa(no);
    }
    return no != 0;
}

// ---- ctors de stream com base virtual (ramo most-derived + comum) ----
inline char* vb(char* o, int em) { return o + static_cast<std::int32_t>(rda(rq(o, em) + 4)); }
inline void base_ios(char* o, int off) {
    char* v = o + off;
    wq(v, 0, 0x140fe5c18ull);
    wq(v, 0, 0x140fe5c58ull);
    wq(v, 0x10, 0);
    wd(v, 0x18, 0);
}
// stringbuf embutido (até o campo de modo)
inline void buf_str(char* b, u64 vft) {
    wq(b, 0, 0x140fe5c78ull);
    for (int k = 8; k <= 0x30; k += 8) wq(b, k, 0);
    wq(b, 0, vft);
    wq(b, 0x40, 0);
    wq(b, 0x38, end_de(b + 0x50));
    wq(b, 0x48, kEstat);
}
// lado único (istream/ostream): ctor comum
template <u64 VBT, u64 VFT, int VOFF>
u64 n_sstream1(char* o, u32 modo, u32 extra8, u32 extra9, bool derivado, int tipo) {
    if (derivado) {
        wq(o, 0, VBT);
        base_ios(o, VOFF);
    }
    char* b = o + 8;
    wq(vb(o, 0), 0, 0x140fe5c68ull);
    wd(vb(o, 0), 8, 0);
    wq(vb(o, 0), 0x10, end_de(b));
    wd(vb(o, 0), 0x18, 0);
    wq(vb(o, 0), 0, VFT);
    buf_str(b, 0x140fe5ce0ull);
    wb(b, 0x50, 0);
    if (tipo == 0) {
        wd(b, 0x60, 0x10);
        wq(vb(o, 0), 0, 0x140fe5d60ull);
        wd(o, 0x70, modo);
        wd(o, 0x74, extra8);
        wd(o, 0x78, extra9);
    } else {
        wd(b, 0x60, modo | 0x10);
    }
    return end_de(o);
}
// iostream (duas vbtables em +0 e +0x10)
struct VtIo { u64 vbt0, vbt1, ios2, ofs, os, ofs2a, ofs2b, sbuf, sfinal; };
template <class P>
u64 n_iostream(char* o, u32 modo, u32 derivado, const VtIo& t, int voff, P fim_buf) {
    if (derivado) {
        wq(o, 0, t.vbt0);
        wq(o, 0x10, t.vbt1);
        char* v = o + voff;
        wq(v, 0, 0x140fe5c18ull);
        wq(v, 0, t.ios2);
        wq(v, 0x10, 0);
        wd(v, 0x18, 0);
    }
    char* b = o + 0x18;
    wq(vb(o, 0), 0, t.ofs);
    wq(o, 8, 0);
    wd(vb(o, 0), 8, 0);
    wq(vb(o, 0), 0x10, end_de(b));
    wd(vb(o, 0), 0x18, 0);
    wq(vb(o, 0x10), 0x10, t.os);
    wd(vb(o, 0x10), 0x18, 0);
    wq(vb(o, 0x10), 0x20, end_de(b));
    wd(vb(o, 0x10), 0x28, 0);
    wq(vb(o, 0), 0, t.ofs2a);
    wq(vb(o, 0), 0, t.ofs2b);
    wq(b, 0, t.sbuf);
    for (int k = 8; k <= 0x30; k += 8) wq(b, k, 0);
    wq(b, 0, t.sfinal);
    wq(b, 0x40, 0);
    wq(b, 0x38, end_de(b + 0x50));
    wq(b, 0x48, kEstat);
    fim_buf(b, modo);
    return end_de(o);
}
u64 n_140538260(char* o, u32 modo, u32 derivado) {
    static const VtIo t{0x141060ae0ull, 0x141060ae8ull, 0x140fe5c58ull, 0x141060ab8ull, 0x140fe5c68ull,
                        0x141060ac8ull, 0x141060ad8ull, 0x140fe5c78ull, 0x140fe5ce0ull};
    return n_iostream(o, modo, derivado, t, 0x80, [](char* b, u32 m) {
        wb(b, 0x50, 0);
        wd(b, 0x60, m);
    });
}
u64 n_140ab7ec0(char* o, u32 modo, u32 derivado) {
    static const VtIo t{0x14115c4d0ull, 0x14115c4d8ull, 0x141142768ull, 0x14115c4a8ull, 0x141142778ull,
                        0x14115c4b8ull, 0x14115c4c8ull, 0x141142788ull, 0x1411427f0ull};
    return n_iostream(o, modo, derivado, t, 0x90, [](char* b, u32 m) {
        ww(b, 0x50, 0);
        wd(b, 0x70, m);
    });
}
u64 n_140916160(char* o, u64 v) {
    wq(o, 0, 0x141125050ull);
    mapa_vazio(o + 8);
    char* p = o + 0x28;
    for (int k : {0, 0x28, 0x50, 0x78}) {
        wq(p, k, 0);
        mapa_vazio(p + k + 8);
    }
    wq(o, 0xc8, 0);
    wq(o, 0xd0, v);
    return end_de(o);
}
u64 n_14083aed0(char* o) {
    const u32 tam[5] = {0x28, 0x178, 0x18, 0x118, 0x40};
    for (int i = 0; i < 5; i++) {
        char* b = o + i * 0x30;
        wd(b, 0, tam[i]);
        wq(b, 4, 0x80);
        wq(b, 0x10, 0);
        wd(b, 0x18, 0x20200);
        wq(b, 0x20, 0);
        wd(b, 0x28, 0x600df00d);
    }
    return end_de(o);
}
u64 n_14055f880(char* o, u64 v) {
    wq(o, 0, 0x1410629b0ull);
    wq(o, 8, v);
    wq(o, 0x10, 0);
    wq(o, 0x18, 0);
    wq(o, 0x20, 0);
    mapa_vazio(o + 0x28);
    for (int k = 0x48; k <= 0x160; k += 0x28) no_vazio(o + k);
    return end_de(o);
}
u64 n_140527a40(char* o, u64 v) {
    wq(o, 0, 0x14105fe58ull);
    wq(o, 8, v);
    for (int k = 0x10; k <= 0xd0; k += 0x20) mapa_vazio(o + k);
    auto no4 = [](char* p) {  // sentinela de 0x20 bytes
        wq(p, 0, 0);
        wq(p, 8, end_de(p));
        wq(p, 0x10, end_de(p));
        wq(p, 0x18, 0);
    };
    for (int k : {0xf0, 0x1d8, 0x240, 0x3e8}) no_vazio(o + k);
    for (int k : {0x118, 0x158, 0x198, 0x200, 0x268, 0x2a8, 0x2e8, 0x328, 0x368, 0x3a8, 0x410, 0x450,
                  0x490, 0x4d0, 0x510, 0x550, 0x590, 0x5d0}) {
        no4(o + k);
        no4(o + k + 0x20);
    }
    return end_de(o);
}
// soma de 3 faixas sobre árvores implícitas; tabela global de log
void n_14016e300(char* o, u32 idx, u32 n, u32* out) {
    const u32* T = static_cast<const u32*>(ar.at(0x14146a850ull));
    const u32 a = rd(o, 0), c = rd(o, 4);
    const u32 base0 = T[a >> 2];
    const u32 na = 0x800 - a;
    const u32 base1 = T[c >> 2] + T[na >> 2];
    const u32 base2 = T[(0x800 - c) >> 2] + T[na >> 2];
    auto soma = [T](const char* probs, u32 k) {
        u32 s = 0;
        do {
            const u32 i = k >> 1, bit = k & 1;
            k >>= 1;
            const u32 p = rd(probs, static_cast<long>(i) * 4) - bit;
            const u32 m = 0u - bit;
            s += T[((p ^ m) >> 2) & 0x1ff];
        } while (k != 1);
        return s;
    };
    const char* bloco = o + (static_cast<u64>(idx) << 5);
    u32 i = 0;
    for (; i < 8; i++) {
        if (i >= n) return;
        out[i] = soma(bloco + 8, i | 8) + base0;
    }
    for (; i < 16; i++) {
        if (i >= n) return;
        out[i] = soma(bloco + 0x208, (i - 8) | 8) + base1;
    }
    for (; i < n; i++) out[i] = soma(o + 0x408, (i - 16) | 0x100) + base2;
}

// bytes UTF-8 necessários p/ uma string UTF-16 (inclui o NUL)
u32 n_14010f800(const char* src, int n, char* lidos) {
    if (n == 0 || !src) {
        if (lidos) wd(lidos, 0, 0);
        return 0xffffffffu;
    }
    const u64 ini = end_de(src);
    const u64 fim = n < 0 ? ~0ull : ini + 2ull * static_cast<u32>(n);
    u64 p = ini;
    u32 total = 0;
    auto w = [](u64 a) { std::uint16_t v; std::memcpy(&v, ptr(a), 2); return static_cast<u32>(v); };
    bool nul = false;
    while (p < fim) {
        u32 c = w(p);
        p += 2;
        if (c - 0xd800 <= 0x3ff) {
            if (p >= fim) break;
            const u32 lo = w(p);
            if (lo - 0xdc00 <= 0x3ff) {
                c = (c << 10) + 0xfca02400u + lo;
                p += 2;
            }
        }
        if (c < 0x80) {
            total++;
            if (c == 0) {
                nul = true;
                break;
            }
        } else if (c < 0x800) total += 2;
        else if (c < 0x10000) total += 3;
        else if (c < 0x200000) total += 4;
        else if (c < 0x4000000) total += 5;
        else if (c <= 0x7fffffff) total += 6;
        else total += 2;
    }
    if (!nul) total = 0xffffffffu;
    if (lidos) wd(lidos, 0, static_cast<u32>(static_cast<std::int64_t>(p - ini) >> 1));
    return total;
}
// cópia de caminho: o 1o separador visto define o estilo do resto
u64 n_1401105a0(const char* src, char* dst, int max) {
    if (!dst || max <= 0) return 0;
    if (!src || max == 1) {
        *dst = 0;
        return end_de(dst);
    }
    char* d = dst;
    for (;;) {
        char* atual = d;
        const u8 c = static_cast<u8>(*src++);
        max--;
        if (c == 0) {
            *d = 0;
            return end_de(dst);
        }
        if (c == '/' || c == '\\') {
            const u8 estilo = c;
            const u8 outro = c == '/' ? '\\' : '/';
            *d = static_cast<char>(estilo);
            char* q = d + 1;
            if (max <= 0) return end_de(dst);
            for (;;) {
                const u8 x = static_cast<u8>(*src++);
                max--;
                char* ult = q;
                if (x == 0) {
                    *q = 0;
                    return end_de(dst);
                }
                *q++ = static_cast<char>(x == outro ? estilo : x);
                if (max == 0) {
                    *ult = 0;
                    return end_de(dst);
                }
            }
        }
        *d++ = static_cast<char>(c);
        if (max == 0) {
            *atual = 0;
            return end_de(dst);
        }
    }
}
// taxa (x1000) sobre anel de 0x33 amostras {u64 total, u32 tempo}
u32 n_140134c00(char* o) {
    auto tempo = [o](u32 k) { return rd(o, 0x28 + 16l * k); };
    auto total = [o](u32 k) { return rq(o, 0x20 + 16 * static_cast<int>(k)); };
    const u32 cur = rd(o, 0x350);
    u32 velho = cur != 0x32 ? cur + 1 : 0;
    u32 novo = (cur == 0 ? 0x33 : cur) - 1;
    while (tempo(velho) == 0 && velho != novo) velho = velho + 1 <= 0x32 ? velho + 1 : 0;
    while (tempo(novo) == 0 && velho != novo) novo = (novo == 0 ? 0x33 : novo) - 1;
    std::int64_t d = static_cast<std::int64_t>(total(novo) - total(velho));
    u32 dt = tempo(novo) - tempo(velho);
    if (velho == novo) {
        const u32 prox = novo != 0x32 ? novo + 1 : 0;
        const u32 t = tempo(prox);
        if (t != 0) {
            dt = t - rd(o, 0x18);
            d = static_cast<std::int64_t>(total(prox));
        }
    }
    if (d <= 0 || dt == 0) return 0;
    return static_cast<u32>(d / static_cast<std::int64_t>(dt)) * 1000u;
}
// pivô (mediana de 3 / ninther) sobre u64 sem sinal, ordem decrescente
inline void ord2(u64* a, u64* b) {
    if (*b > *a) {
        const u64 t = *b;
        *b = *a;
        *a = t;
    }
}
inline void med3(u64* a, u64* b, u64* c) {
    ord2(a, b);
    if (*c > *b) {
        ord2(b, c);
        ord2(a, b);
    }
}
void n_1401420f0(u64* ini, u64* meio, u64* ult) {
    const std::int64_t n = ult - ini;
    if (n <= 0x28) {
        med3(ini, meio, ult);
        return;
    }
    const std::int64_t s = (n + 1) >> 3;
    med3(ini, ini + s, ini + 2 * s);
    med3(meio - s, meio, meio + s);
    med3(ult - 2 * s, ult - s, ult);
    med3(ini + s, meio, ult - s);
}
// std::_Adjust_heap p/ (chave i64, desempate u32), 16 bytes
void n_140143350(char* v, std::int64_t buraco, std::int64_t fundo, const char* val) {
    auto chave = [](const char* p) { return static_cast<std::int64_t>(rq(p, 0)); };
    auto menor = [chave](const char* a, const char* b) {
        if (chave(a) < chave(b)) return true;
        if (chave(a) > chave(b)) return false;
        return rd(a, 8) < rd(b, 8);
    };
    auto copia = [v](std::int64_t para, const char* de) {
        wq(v + para * 16, 0, rq(de, 0));
        wd(v + para * 16, 8, rd(de, 8));
    };
    const std::int64_t lim = (fundo - 1) >> 1;
    std::int64_t i = buraco;
    while (i < lim) {
        std::int64_t f = i * 2 + 2;
        if (menor(v + f * 16, v + (f - 1) * 16)) f--;
        copia(i, v + f * 16);
        i = f;
    }
    if (i == lim && !(fundo & 1)) {
        copia(i, v + (fundo - 1) * 16);
        i = fundo - 1;
    }
    while (buraco < i) {
        const std::int64_t pai = (i - 1) >> 1;
        if (!menor(v + pai * 16, val)) break;
        copia(i, v + pai * 16);
        i = pai;
    }
    copia(i, val);
}
// compara dois inteiros grandes deslocados (limbs u32 + offset)
u32 n_14014a100(char* a, char* b) {
    const u64 pa = rq(a, 0), pb = rq(b, 0);
    const u64 na = static_cast<u64>(static_cast<std::int64_t>(rq(a, 8) - pa) >> 2);
    const u64 nb = static_cast<u64>(static_cast<std::int64_t>(rq(b, 8) - pb) >> 2);
    u32 i = rd(a, 0x18);
    const u32 dif = rd(b, 0x18) - i;
    u32 res = 0;
    for (;; i++) {
        if (!(i < na) && static_cast<u32>(dif + i) >= nb) break;
        const u32 j = dif + i;
        const u32 x = i < na ? rda(pa + i * 4ull) : 0;
        const u32 y = j < nb ? rda(pb + j * 4ull) : 0;
        if (x != y) res = x > y ? 1u : 0xffffffffu;
    }
    return res;
}
// escreve nbits de src no bit `pos` do buffer
u8 n_14015ec80(char* o, u32 pos, u32 nbits, const u8* src) {
    if (pos + nbits > rd(o, 8)) return 0;
    u32 i = pos >> 3;
    const u32 sh = pos & 7;
    const u8 mask = static_cast<u8>((1u << sh) - 1);
    auto buf = [o](u32 k) { return reinterpret_cast<u8*>(rq(o, 0)) + k; };
    const u32 n = nbits >> 3;
    for (u32 k = 0; k < n; k++) {
        if (sh == 0) {
            const u8 v = *src++;
            *buf(i++) = v;
        } else {
            const u8 v = *src++;
            *buf(i) &= mask;
            *buf(i) |= static_cast<u8>(v << sh);
            i++;
            *buf(i) &= static_cast<u8>(~mask);
            *buf(i) |= static_cast<u8>(v >> (8 - sh));
        }
    }
    const u32 resto = nbits & 7;
    if (resto) {
        const u8 v = *src;
        const u32 fim = resto + sh;
        const u8 desl = static_cast<u8>(v << sh);
        u8 d = *buf(i);
        if (fim <= 8) {
            const u8 m = static_cast<u8>((0xffu << fim) | mask);
            *buf(i) = d & m;
            *buf(i) |= static_cast<u8>(~m) & desl;
        } else {
            *buf(i) = d & mask;
            *buf(i) |= desl;
            *buf(i + 1) &= static_cast<u8>(0xffu << (fim - 8));
            *buf(i + 1) |= static_cast<u8>(v >> (8 - sh));
        }
    }
    return 1;
}
// inverte a cadeia idx -> 0 num vetor de nós de 0x28 bytes
void n_1401686f0(char* o, char* out, u32 idx) {
    auto no = [o](u32 k) { return o + static_cast<u64>(k) * 0x28; };
    wd(o, 0x32f68, idx);
    u32 atual = idx;
    u32 prox = rd(no(idx), 0x158), extra = rd(no(idx), 0x15c);
    u32 ant;
    do {
        if (no(atual)[0x149] != 0) {
            wd(no(prox), 0x15c, 0xffffffffu);
            const u32 m1 = prox - 1;
            wb(no(prox), 0x149, 0);
            wd(no(prox), 0x158, m1);
            if (no(atual)[0x14a] != 0) {
                wb(no(m1), 0x149, 0);
                wd(no(m1), 0x158, rd(no(atual), 0x14c));
                wd(no(m1), 0x15c, rd(no(atual), 0x150));
            }
        }
        ant = prox;
        const u32 leva = extra;
        char* p = no(prox);
        prox = rd(p, 0x158);
        extra = rd(p, 0x15c);
        wd(p, 0x158, atual);
        wd(p, 0x15c, leva);
        atual = ant;
    } while (ant != 0);
    wd(out, 0, rd(o, 0x15c));
    wd(o, 0x32f6c, rd(o, 0x158));
}

// ---- fixup de inserção rubro-negra (cor no bit 0 do ponteiro pai; 1 = preto) ----
// nó: {pai|cor, esq@8, dir@0x10}
void n_140176a70(char* raiz, u64 x) {
    auto M = [](u64 a, int off) -> u64 { return rq(ptr(a), off); };
    auto W = [](u64 a, int off, u64 v) { wq(ptr(a), off, v); };
    auto pai_de = [](u64 v) { return v & ~1ull; };
    // troca só a parte ponteiro, mantendo a cor do destino
    auto muda_pai = [M, W](u64 no, u64 novo) { W(no, 0, ((M(no, 0) ^ novo) & ~1ull) ^ M(no, 0)); };
    if (x != rq(raiz, 0)) {
        do {
            u64 r8 = M(x, 0);
            const u64 p = pai_de(r8);
            const u64 r9 = M(p, 0);
            if (r9 & 1) break;
            const u64 g = pai_de(r9);
            const bool esq = p == M(g, 8);
            const u64 tio = esq ? M(g, 0x10) : M(g, 8);
            if (tio && !(M(tio, 0) & 1)) {
                W(p, 0, r9 | 1);
                W(tio, 0, M(tio, 0) | 1);
                W(g, 0, M(g, 0) & ~1ull);
                x = g;
                continue;
            }
            const int interno = esq ? 0x10 : 8;
            const int externo = esq ? 8 : 0x10;
            if (x == M(p, interno)) {
                // rotação interna em p: x sobe
                const u64 f = M(p, interno);
                W(p, interno, M(f, externo));
                const u64 neto = M(f, externo);
                if (neto) W(neto, 0, ((M(neto, 0) ^ r8) & ~1ull) ^ M(neto, 0));
                muda_pai(f, M(p, 0));
                if (p == rq(raiz, 0)) wq(raiz, 0, f);
                else {
                    const u64 pp = pai_de(M(p, 0));
                    if (p == M(pp, externo)) W(pp, externo, f);
                    else W(pp, interno, f);
                }
                W(f, externo, p);
                r8 = (M(p, 0) & 1) | f;
                W(p, 0, r8);
                x = p;
            }
            {
                const u64 q = pai_de(r8);
                W(q, 0, M(q, 0) | 1);
            }
            // rotação externa em g
            const u64 s = M(g, externo);
            W(g, 0, M(g, 0) & ~1ull);
            W(g, externo, M(s, interno));
            const u64 neto = M(s, interno);
            if (neto) W(neto, 0, ((M(neto, 0) ^ r9) & ~1ull) ^ M(neto, 0));
            muda_pai(s, M(g, 0));
            if (g == rq(raiz, 0)) wq(raiz, 0, s);
            else {
                const u64 pp = pai_de(M(g, 0));
                if (g == M(pp, interno)) W(pp, interno, s);
                else W(pp, externo, s);
            }
            W(s, interno, g);
            W(g, 0, (M(g, 0) & 1) | s);
        } while (x != rq(raiz, 0));
    }
    const u64 r = rq(raiz, 0);
    W(r, 0, M(r, 0) | 1);
}
// std::mt19937 (layout MSVC: idx + 1248 palavras + dmax)
u32 n_1401c0120(char* o) {
    auto mt = [o](u32 k) { return rd(o, 4 + 4l * k); };
    auto set = [o](u32 k, u32 v) { wd(o, 4 + 4l * k, v); };
    auto mistura = [](u32 a, u32 b) {
        const u32 y = (a & 0x80000000u) | (b & 0x7fffffffu);
        return (y >> 1) ^ ((y & 1) ? 0x9908b0dfu : 0u);
    };
    u32 idx = rd(o, 0);
    if (idx == 0x270) {
        for (u32 k = 0; k < 624; k++) set(624 + k, mistura(mt(k), mt(k + 1)) ^ mt(k + 397));
        idx = rd(o, 0);
    } else if (idx >= 0x4e0) {
        for (u32 k = 0; k < 227; k++) set(k, mistura(mt(624 + k), mt(625 + k)) ^ mt(1021 + k));
        for (u32 k = 227; k < 623; k++) set(k, mistura(mt(624 + k), mt(625 + k)) ^ mt(k - 227));
        set(623, mistura(mt(1247), mt(0)) ^ mt(396));
        idx = 0;
        wd(o, 0, 0);
    }
    u32 y = mt(idx);
    wd(o, 0, idx + 1);
    y ^= (y >> 11) & rd(o, 0x1384);
    y ^= (y & 0xff3a58adu) << 7;
    y ^= (y & 0xffffdf8cu) << 15;
    return y ^ (y >> 18);
}
inline void bloco_cab(char* b, u32 k) {
    wd(b, 4, 0xa);
    wd(b, 0, k);
    wd(b, 8, 0);
    wq(b, 0x10, 0);
    wd(b, 0x18, 0x20200);
    wq(b, 0x20, 0);
    wd(b, 0x28, 0x600df00d);
}
u64 n_140363860(char* o) {
    wd(o, 0, 0xffffffffu);
    wd(o, 4, 3);
    wq(o, 8, ~0ull);
    wq(o, 0x10, ~0ull);
    bloco_ctor(o + 0x20, 0x38);
    char* p = o + 0x78;
    bloco_ctor(p + 0x10, 0x50);
    wq(p, 8, 0);
    wd(p, 0, 1);
    bloco_cab(o + 0xe0, 0x180);
    bloco_ctor(o + 0x110, 0x18);
    return end_de(o);
}
void n_14037bf10(char* o, u32 chave, int ini, int fim, u32* out, u32 base) {
    u32 n = 0;
    for (int i = ini; i < fim; i++) {
        const u64 desl = static_cast<u64>(static_cast<std::int64_t>(i) * 0x28);
        const u64 e = rq(o, 0) + desl;
        if (rda(e + 8) != 0 || rda(e + 0xc) != chave) continue;
        const u64 lista = rqa(e + 0x10);
        wd(ptr(e), 0x18, base + n * 2);
        u32 menor = 0xffff, maior = 0;
        u64 no = rqa(lista);
        while (no) {
            const u64 item = rqa(no);
            no = rqa(no + 0x10);
            std::uint16_t v16;
            std::memcpy(&v16, ptr(item + 0x14), 2);
            const u32 v = v16;
            out[n] = ((v + 1) << 16) | v;
            out[n + 1] = ((v + 2) << 16) | (v + 2);
            out[n + 2] = ((v + 3) << 16) | (v + 1);
            n += 3;
            if (v < menor) menor = v;
            if (v + 3 > maior) maior = v + 3;
        }
        wd(ptr(rq(o, 0) + desl), 0x1c, menor);
        wd(ptr(rq(o, 0) + desl), 0x20, maior);
    }
}
u32 n_1403a0820(char* a, char* b) {
    std::uint16_t a8, b8;
    std::memcpy(&a8, a + 8, 2);
    std::memcpy(&b8, b + 8, 2);
    const std::uint16_t wa = static_cast<std::uint16_t>(a8 << 4), wb = static_cast<std::uint16_t>(b8 << 4);
    if ((wa ^ wb) & 0xfff0)
        return static_cast<u32>((static_cast<std::int16_t>(wa) >> 4) - (static_cast<std::int16_t>(wb) >> 4));
    auto i = [](const char* p, int off) { return static_cast<int>(rd(p, off)); };
    auto desempata = [a, b]() { return rq(a, 0x10) > rq(b, 0x10) ? 0xffffffffu : 1u; };
    if (!(a8 & 0x2000) && !(b8 & 0x2000)) {
        const int d = static_cast<int>(rd(b, 0x18) - rd(a, 0x18));
        if (d > 0) return 1;
        if (d < 0) return 0xffffffffu;
        return desempata();
    }
    const int alt = i(a, 0x1c);
    u64 tab = 0x1413efbb0ull;
    if (alt < i(b, 0x24)) tab = i(b, 0x1c) >= i(a, 0x24) ? 0x1413efbb8ull : 0x1413efbb4ull;
    const int larg = i(a, 0x20);
    int col = 0;
    if (larg < i(b, 0x28)) col = i(b, 0x20) < i(a, 0x28) ? 0xc : 0x18;
    const u32 v = rd(static_cast<const char*>(ar.at(tab)), col);
    if (v == 0) return 1;
    if (v == 2) return 0xffffffffu;
    const int l = static_cast<int>(static_cast<u32>(larg) + static_cast<u32>(alt));
    const int r = static_cast<int>(rd(b, 0x20) + rd(b, 0x1c));
    if (l > r) return 1;
    if (l < r) return 0xffffffffu;
    return desempata();
}

// classificação "há quanto tempo" entre duas datas {ano, mês, dia, .., diaSemana@0x1c, diaAno@0x20}
u32 n_1404b8e40(char* a, char* b, char* meses, char* dias) {
    auto v = [](const char* p, int off) { return static_cast<int>(rd(p, off)); };
    auto menos = [](int x, int y) { return static_cast<int>(static_cast<u32>(x) - static_cast<u32>(y)); };
    auto modulo = [](int x) { return x < 0 ? static_cast<int>(0u - static_cast<u32>(x)) : x; };
    if (v(a, 0) == v(b, 0) && v(a, 4) == v(b, 4) && v(a, 8) == v(b, 8)) {
        if (meses) wd(meses, 0, 0);
        if (dias) wd(dias, 0, 0);
        return 0;
    }
    bool depois;
    if (v(a, 0) != v(b, 0)) depois = v(a, 0) > v(b, 0);
    else if (v(a, 4) != v(b, 4)) depois = v(a, 4) > v(b, 4);
    else depois = v(a, 8) > v(b, 8);
    const int da = menos(v(b, 0), v(a, 0));
    const int aa = modulo(da);
    const int m = static_cast<int>(static_cast<u32>(da) * 12u - static_cast<u32>(v(a, 4)) +
                                   static_cast<u32>(v(b, 4)));
    const int m_abs = modulo(m);
    const int ebp = depois ? -m_abs : m_abs;
    if (meses) wd(meses, 0, static_cast<u32>(ebp));
    u32 n;
    if (aa == 0) n = static_cast<u32>(modulo(menos(v(b, 0x20), v(a, 0x20))));
    else {
        n = static_cast<u32>(aa) * 365u;
        if (v(b, 0) <= v(a, 0)) n = n - static_cast<u32>(v(b, 0x20)) + static_cast<u32>(v(a, 0x20));
        else n = n - static_cast<u32>(v(a, 0x20)) + static_cast<u32>(v(b, 0x20));
    }
    const int alto = v(a, 0) > v(b, 0) ? v(a, 0) : v(b, 0);
    const int baixo = v(a, 0) < v(b, 0) ? v(a, 0) : v(b, 0);
    u32 bis = 0;
    for (int y = alto - 1; y >= baixo; y--)
        if (y % 4 == 0) bis++;
    const u32 total = bis + n;
    const int d = static_cast<int>(depois ? 0u - total : total);
    if (dias) wd(dias, 0, static_cast<u32>(d));
    if (depois) return 0xc;
    const int anos = menos(v(b, 0), v(a, 0));
    if (anos > 1) return 0xb;
    if (ebp > 1) return 9 + (anos == 1);
    if (d < 1) return 0;
    if (d <= 2) return static_cast<u32>(d);
    if (d == 3 && v(a, 0x1c) < v(b, 0x1c)) return 3;
    if (d <= 7) return menos(d, v(b, 0x1c)) > 0 ? 5 : 4;
    if (d <= 14) {
        const int sem = v(b, 0x1c);
        if (menos(d, sem) <= 7) return 5;
        return v(a, 0x1c) > sem ? 6 : 5;
    }
    if (d <= 21) return 6;
    return 7 + (ebp != 0);
}
void n_1404c9d30(char* o) {
    const std::int64_t n = static_cast<std::int32_t>(rd(o, 0x58));
    const u64 dst = rq(o, 0x298);
    for (std::int64_t i = 0; i < n; i++) {
        const u64 src = rq(o, 0x2c8) + i * 12;
        const std::int64_t k = static_cast<std::int32_t>(rda(rq(o, 0x2c0) + i * 0x1c));
        char* d = ptr(dst + k * 0x54);
        wd(d, 0xc, rda(src));
        wd(d, 0x10, rda(src + 4));
        wd(d, 0x14, rda(src + 8));
    }
}
// unordered_map<u32, unordered_map<u32, T>>::find
u64 n_14092a510(char* o, u32 k1, u32 k2) {
    auto pred = [](u64 buckets, u64 nb, u32 k) {
        u64 p = buckets + (fmix(k) & (nb - 1)) * 8;
        u64 no = rqa(p);
        while (no && rda(no + 8) != k) {
            p = no;
            no = rqa(no);
        }
        return rqa(p);
    };
    const u64 b = rq(o, 0x88);
    if (!b) return 0;
    const u64 e = pred(b, rq(o, 0x80), k1);
    if (!e) return 0;
    const u64 b2 = rqa(e + 0x18);
    if (!b2) return 0;
    const u64 f = pred(b2, rqa(e + 0x10), k2);
    return f ? f + 0x10 : 0;
}

// "#[0x????????]" -> hex; senão hash h*33 (minúsculo), recursivo após ':'
u32 n_1407d38c0(const char* s) {
    if (s[0] == '#' && static_cast<u32>(std::strlen(s)) == 13 && s[1] == '[' && s[2] == '0' &&
        s[3] == 'x' && s[12] == ']') {
        u32 v = 0;
        for (int i = 4; i < 12; i++) {
            const u8 c = static_cast<u8>(s[i]);
            const u8 off = static_cast<signed char>(c) < 0x61 ? 0x30 : 0x57;
            const u32 d = static_cast<u32>(static_cast<std::int32_t>(static_cast<signed char>(
                static_cast<u8>(c - off))));
            v = i == 4 ? d : (v << 4) + d;
        }
        return v;
    }
    u32 h = 0;
    while (*s) {
        const u8 c = static_cast<u8>(*s);
        const u8 l = static_cast<u8>(c - 0x41) > 0x19 ? c : static_cast<u8>(c + 0x20);
        h = h * 0x21 + static_cast<u32>(static_cast<std::int32_t>(static_cast<signed char>(l)));
        if (l == 0x3a) break;
        s++;
    }
    if (*s == ':') h += n_1407d38c0(s + 1);
    return h;
}
// bzip2 mainGtU
u8 n_1409ef4d0(u32 i1, u32 i2, const u8* bloco, const char* quad, u32 n, u32* orcamento) {
    for (int k = 0; k < 12; k++) {
        const u8 a = bloco[i1], b = bloco[i2];
        if (a != b) return a > b;
        i1++;
        i2++;
    }
    auto q = [quad](u32 i) {
        std::uint16_t v;
        std::memcpy(&v, quad + 2ull * i, 2);
        return v;
    };
    int k = static_cast<int>(n + 8);
    do {
        for (int j = 0; j < 8; j++) {
            const u8 a = bloco[i1], b = bloco[i2];
            if (a != b) return a > b;
            const std::uint16_t x = q(i1), y = q(i2);
            if (x != y) return x > y;
            i1++;
            i2++;
        }
        if (i1 >= n) i1 -= n;
        if (i2 >= n) i2 -= n;
        k -= 8;
        --*orcamento;
    } while (k >= 0);
    return 0;
}
u8 n_140a04390(u8* out, u64* tam, const u8* in, u64 len) {
    if (len & 3) return 0;
    if (*tam < (len * 3) >> 2) return 0;
    *tam = 0;
    const u8* T = static_cast<const u8*>(ar.at(0x1411435f0ull));
    while (len >= 4) {
        const u32 a = T[in[0]];
        if (a == 0xff) return 0;
        const u32 b = T[in[1]];
        if (b == 0xff) return 0;
        u32 v = ((a << 6) | b) << 12;
        const u8 c = in[2];
        if (c == '=') {
            if (in[3] != '=') return 0;
            *out = static_cast<u8>(v >> 16);
            ++*tam;
            return 1;
        }
        const u32 cv = T[c];
        if (cv == 0xff) return 0;
        v |= cv << 6;
        const u8 d = in[3];
        if (d == '=') {
            out[0] = static_cast<u8>(v >> 16);
            out[1] = static_cast<u8>(v >> 8);
            *tam += 2;
            return 1;
        }
        const u32 dv = T[d];
        if (dv == 0xff) return 0;
        v |= dv;
        in += 4;
        len -= 4;
        out[0] = static_cast<u8>(v >> 16);
        out[1] = static_cast<u8>(v >> 8);
        out[2] = static_cast<u8>(v);
        out += 3;
        *tam += 3;
    }
    return 1;
}
u8 n_140a044b0(u8* out, u64* tam, const u8* in, u64 len) {
    const u64 precisa = ((len + 2) / 3) * 4;
    if (!(*tam >= precisa)) return 0;
    *tam = 0;
    const u8* T = static_cast<const u8*>(ar.at(0x1411435a0ull));
    auto poe = [out, tam](u8 c) {
        out[*tam] = c;
        ++*tam;
    };
    if (len >= 3) {
        u64 q = len / 3;
        len -= q * 3;
        do {
            const u64 v = (((static_cast<u64>(in[0]) << 8) | in[1]) << 8) | in[2];
            in += 3;
            poe(T[v >> 18]);
            poe(T[(v >> 12) & 0x3f]);
            poe(T[(v >> 6) & 0x3f]);
            poe(T[v & 0x3f]);
        } while (--q);
    }
    if (len == 1) {
        const u64 v = static_cast<u64>(in[0]) << 16;
        poe(T[v >> 18]);
        poe(T[(v >> 12) & 0x3f]);
        poe('=');
        poe('=');
    } else if (len == 2) {
        const u64 v = ((static_cast<u64>(in[0]) << 8) | in[1]) << 8;
        poe(T[v >> 18]);
        poe(T[(v >> 12) & 0x3f]);
        poe(T[(v >> 6) & 0x3f]);
        poe('=');
    }
    return 1;
}
// próximo intervalo contíguo do mapa de caixa Unicode (tabelas em 2 níveis na imagem)
u32 n_140a0db50(u32* ch, u32 ult, u32* prim, u32* fim) {
    const u8* img = static_cast<const u8*>(ar.at(0x140000000ull));
    auto rec = [img](u32 c) {
        const std::int32_t s = static_cast<std::int32_t>(c);
        const std::int32_t resto = s % 128, pag = s / 128;
        const u32 idx = (static_cast<u32>(img[0x11475e0 + static_cast<std::int64_t>(pag)]) << 7) +
                        static_cast<u32>(resto);
        std::uint16_t r;
        std::memcpy(&r, img + 0x11497e0 + 2ll * static_cast<std::int32_t>(idx), 2);
        return img + 0x1145f63 + 8ull * r;
    };
    auto delta = [](const u8* r) {
        u32 d;
        std::memcpy(&d, r + 1, 4);
        return d;
    };
    u32 c = *ch;
    if (c > ult) return 0xffffffffu;
    u32 m;
    for (;;) {
        const u8* r = rec(c);
        if (r[0] != 0) {
            *prim = c;
            *ch = c + 1;
            return r[0];
        }
        m = delta(r) + c;
        if (m != c) break;
        c++;
        if (!(c <= ult)) return 0xffffffffu;
    }
    if (c > ult) return 0xffffffffu;
    *prim = m;
    c++;
    m++;
    while (c <= ult) {
        const u8* r = rec(c);
        if (r[0] != 0 || delta(r) + c != m) break;
        m++;
        c++;
    }
    *fim = m - 1;
    *ch = c;
    return 0;
}
// quebra de linha (PCRE is_newline) com decodificação UTF-8
u32 n_140a1fcc0(const u8* p, int modo, const u8* fim, u32* len, int utf) {
    u32 c = p[0];
    if (utf && c >= 0xc0) {
        auto s = [p](int i) { return static_cast<u32>(p[i] & 0x3f); };
        if (!(c & 0x20)) c = ((c & 0x1f) << 6) | s(1);
        else if (!(c & 0x10)) c = ((c & 0xf) << 12) | (s(1) << 6) | s(2);
        else if (!(c & 0x8)) c = ((c & 7) << 18) | (((s(1) << 6) | s(2)) << 6) | s(3);
        else {
            const u32 d = (((((s(1) << 6) | s(2)) << 6) | s(3)) << 6) | s(4);
            if (!(c & 4)) c = ((c & 3) << 24) | d;
            else c = ((d << 6) | s(5)) | ((c & 1) << 30);
        }
    }
    auto um = [len](u32 n) {
        *len = n;
        return 1u;
    };
    auto cr = [&] { return um(p < fim - 1 && p[1] == 0xa ? 2u : 1u); };
    if (modo == 2) {
        if (c == 0xa) return um(1);
        if (c != 0xd) return 0;
        return cr();
    }
    if (c <= 0xd) {
        if (c == 0xd) return cr();
        if (c >= 0xa) return um(1);
        return 0;
    }
    if (c == 0x85) return um(utf ? 2u : 1u);
    if (c == 0x2028 || c == 0x2029) return um(3);
    return 0;
}

// ---- PCRE (UTF-8 + tabelas UCD constantes da imagem) ----
inline const u8* img_rva(u64 rva) { return static_cast<const u8*>(ar.at(0x140000000ull)) + rva; }
// decodifica um caractere (formato de até 6 bytes) e avança p
inline u32 utf8_le(const u8*& p) {
    const u32 c = *p++;
    if (c < 0xc0) return c;
    auto s = [&p](int i) { return static_cast<u32>(p[i] & 0x3f); };
    u32 r;
    int k;
    if (!(c & 0x20)) r = ((c & 0x1f) << 6) | s(0), k = 1;
    else if (!(c & 0x10)) r = ((c & 0xf) << 12) | (s(0) << 6) | s(1), k = 2;
    else if (!(c & 0x8)) r = ((c & 7) << 18) | (s(0) << 12) | (s(1) << 6) | s(2), k = 3;
    else {
        const u32 d = (s(0) << 18) | (s(1) << 12) | (s(2) << 6) | s(3);
        if (!(c & 4)) r = ((c & 3) << 24) | d, k = 4;
        else r = ((d << 6) | s(4)) | ((c & 1) << 30), k = 5;
    }
    p += k;
    return r;
}
// registro UCD {.., caseset@3, other_case_delta@4}
inline const u8* ucd(u32 c) {
    const u32 idx = (static_cast<u32>(img_rva(0x11475e0)[c >> 7]) << 7) + (c & 0x7f);
    std::uint16_t r;
    std::memcpy(&r, img_rva(0x11497e0) + 2ll * static_cast<std::int32_t>(idx), 2);
    return img_rva(0x1145f60) + 8ull * r;
}
inline bool igual_sem_caixa(u32 a, u32 d) {
    const u8* r = ucd(d);
    if (a == d) return true;
    if (a == rd(reinterpret_cast<const char*>(r), 4) + d) return true;
    const u8* set = img_rva(0x1145e20) + 4ull * r[3];
    for (;;) {
        const u32 v = rd(reinterpret_cast<const char*>(set), 0);
        if (a < v) return false;
        set += 4;
        if (a == v) return true;
    }
}
// match_ref: -1 falha, -2 parcial, senão bytes consumidos
u32 n_140a1d160(int ovi, const u8* eptr, int len, char* md, int caseless) {
    const u64 ov = rq(md, 0x10);
    const std::int64_t off = static_cast<std::int32_t>(rda(ov + static_cast<std::int64_t>(ovi) * 4));
    const u8* ref = reinterpret_cast<const u8*>(static_cast<u64>(off) + rq(md, 0x98));
    const u8* ini = eptr;
    if (len < 0) return 0xffffffffu;
    const u8* fim = reinterpret_cast<const u8*>(rq(md, 0xa0));
    int resta = len;
    if (caseless && rd(md, 0x68)) {
        const u8* rfim = ref + static_cast<std::int64_t>(len);
        while (ref < rfim) {
            if (eptr >= fim) return 0xfffffffeu;
            const u32 c = utf8_le(eptr);
            const u32 d = utf8_le(ref);
            if (!igual_sem_caixa(c, d)) return 0xffffffffu;
        }
    } else if (caseless) {
        const u8* lcc = reinterpret_cast<const u8*>(rq(md, 0x48));
        while (resta > 0) {
            resta--;
            if (eptr >= fim) return 0xfffffffeu;
            if (lcc[*ref] != lcc[*eptr]) return 0xffffffffu;
            ref++;
            eptr++;
        }
    } else {
        while (resta > 0) {
            resta--;
            if (eptr >= fim) return 0xfffffffeu;
            if (*ref++ != *eptr++) return 0xffffffffu;
        }
    }
    return static_cast<u32>(eptr - ini);
}
// quebra de linha olhando para trás (PCRE was_newline)
u32 n_140a1fe70(const u8* ptr_, int modo, const u8* inicio, u32* len, int utf) {
    const u8* q = ptr_ - 1;
    u32 c = *q;
    if (utf) {
        while ((c & 0xc0) == 0x80) c = *--q;
        const u8* t = q;
        c = utf8_le(t);
    }
    auto um = [len](u32 n) {
        *len = n;
        return 1u;
    };
    auto lf = [&] { return um(q > inicio && q[-1] == 0xd ? 2u : 1u); };
    if (modo == 2) {
        if (c == 0xa) return lf();
        return c == 0xd ? um(1) : 0;
    }
    if (c <= 0xd) {
        if (c == 0xa) return lf();
        return c >= 0xb ? um(1) : 0;
    }
    if (c == 0x85) return um(utf ? 2u : 1u);
    if (c == 0x2028 || c == 0x2029) return um(3);
    return 0;
}
// PCRE valid_utf8: 0 = ok, senão código de erro + offset
u32 n_140a200b0(const u8* str, int tam, u32* erro) {
    if (tam < 0) tam = static_cast<int>(std::strlen(reinterpret_cast<const char*>(str)));
    const u8* extra = img_rva(0x1144e80);
    const u8* p = str;
    auto sai = [&](const u8* onde, u32 cod) {
        *erro = static_cast<u32>(onde - str);
        return cod;
    };
    for (; tam > 0; p++) {
        const u8 c = *p;
        tam--;
        if (c < 0x80) continue;
        if (c < 0xc0) return sai(p, 0x14);
        if (c >= 0xfe) return sai(p, 0x15);
        const u32 ab = extra[c & 0x3f];
        if (tam < static_cast<int>(ab)) return sai(p, ab - static_cast<u32>(tam));
        const u8 d = *++p;
        tam -= static_cast<int>(ab);
        if ((d & 0xc0) != 0x80) return sai(p - 1, 6);
        if (ab == 1) {
            if (!(c & 0x3e)) return sai(p - 1, 0xf);
        } else {
            if ((*++p & 0xc0) != 0x80) return sai(p - 2, 7);
            if (ab == 2) {
                if (c == 0xe0) {
                    if (!(d & 0x20)) return sai(p - 2, 0x10);
                } else if (c == 0xed && d >= 0xa0) return sai(p - 2, 0xe);
            } else {
                if ((*++p & 0xc0) != 0x80) return sai(p - 3, 8);
                if (ab == 3) {
                    if (c == 0xf0) {
                        if (!(d & 0x30)) return sai(p - 3, 0x11);
                    } else if (c > 0xf4 || (c == 0xf4 && d > 0x8f)) return sai(p - 3, 0xd);
                } else {
                    if ((*++p & 0xc0) != 0x80) return sai(p - 4, 9);
                    if (ab == 4) {
                        if (c == 0xf8 && !(d & 0x38)) return sai(p - 4, 0x12);
                    } else {
                        if ((*++p & 0xc0) != 0x80) return sai(p - 5, 0xa);
                        if (c == 0xfc && !(d & 0x3c)) return sai(p - 5, 0x13);
                    }
                }
            }
        }
        if (ab > 3) return sai(p - ab, ab != 4 ? 0xcu : 0xbu);
    }
    return 0;
}
// bit de caixa do 1o caractere (0 = não é um único bit)
u32 n_140a22d10(char* md, const u8* p) {
    const u32 utf = rd(md, 0x1ac);
    const u32 lider = p[0];
    const u8* fcc = reinterpret_cast<const u8*>(rq(md, 0x78));
    u32 c = lider, x;
    bool ascii;
    if (utf) {
        const u8* t = p;
        c = utf8_le(t);
        ascii = c <= 0x7f;
        if (ascii) x = c ^ fcc[c];
        else x = c ^ (c + rd(reinterpret_cast<const char*>(ucd(c)), 4));
    } else {
        x = fcc[lider] ^ lider;
        ascii = lider <= 0x7f;
    }
    if (ascii && x == 0x20) return x;
    if (x & (x - 1)) return 0;
    if (utf && c > 0x7f) {
        u32 v = img_rva(0x1144e80)[lider & 0x3f];
        while (!(x & 0x3f)) {
            v--;
            x >>= 6;
        }
        return (v << 8) | x;
    }
    return x;
}
// comparação UTF-8 sem caixa contra md{ref@0x28, fimref@0x18}
u64 n_140a36b50(const u8* p, char* md, const u8* pfim) {
    const u8* ref = reinterpret_cast<const u8*>(rq(md, 0x28));
    const u8* rfim = reinterpret_cast<const u8*>(rq(md, 0x18));
    while (p < pfim) {
        if (ref >= rfim) return 1;
        const u32 a = utf8_le(p);
        const u32 d = utf8_le(ref);
        if (!igual_sem_caixa(a, d)) return 0;
    }
    return end_de(ref);
}
// chave = (nó - base) / 0x88
inline int chave_no(u64 no) {
    std::int64_t dif;
    if (rba(no + 0x34) == 0) dif = static_cast<std::int64_t>(no - rqa(rqa(no + 0x40) + 0x30));
    else {
        u64 h = rqa(no + 0x50);
        if (!h) h = rqa(no + 0x20);
        dif = static_cast<std::int64_t>(no - rqa(h + 0x80));
    }
    return static_cast<int>(dif / 136);
}
void n_140ad3300(u64* ini, u64* fim) {
    for (u64* i = ini + 1; ini + 1 != fim && i != fim; i++) {
        const u64 v = *i;
        u64* j = i;
        while (j != ini) {
            const u64 a = j[-1];
            if (chave_no(v) >= chave_no(a)) break;
            *j = a;
            j--;
        }
        *j = v;
    }
}
void n_140ad3590(u64* v, std::int64_t topo, std::int64_t i, const u64* val) {
    while (i > topo) {
        const std::int64_t pai = (i - 1) >> 1;
        const u64 a = v[pai];
        if (chave_no(a) >= chave_no(*val)) break;
        v[i] = a;
        i = pai;
    }
    v[i] = *val;
}
// grava um code point aleatório (UTF-8) e devolve o nº de bytes
inline int poe_utf8(char* d, u32 c) {
    if (c < 0x80) {
        d[0] = static_cast<char>(c);
        return 1;
    }
    if (c < 0x800) {
        d[0] = static_cast<char>(0xc0 | (c >> 6));
        d[1] = static_cast<char>(0x80 | (c & 0x3f));
        return 2;
    }
    if (c < 0x10000) {
        d[0] = static_cast<char>(0xe0 | (c >> 12));
        d[1] = static_cast<char>(0x80 | ((c >> 6) & 0x3f));
        d[2] = static_cast<char>(0x80 | (c & 0x3f));
        return 3;
    }
    d[0] = static_cast<char>(0xf0 | (c >> 18));
    d[1] = static_cast<char>(0x80 | ((c >> 12) & 0x3f));
    d[2] = static_cast<char>(0x80 | ((c >> 6) & 0x3f));
    d[3] = static_cast<char>(0x80 | (c & 0x3f));
    return 4;
}
inline u32 sorteia_cp(Rng& r) {
    static const u32 fixos[] = {'a', 'A', 'k', 'K', 0x212a, 's', 'S', 0x17f, 0xb5, 0x3bc, 0x39c, 0xe9, 0xc9, 0x10400, 0x10428};
    switch (r.g() % 4) {
        case 0: return 1 + r.g() % 0x7f;
        case 1: return 0x80 + r.g() % 0x600;
        case 2: return 0x800 + r.g() % 0x3000;
        default: return fixos[r.g() % 15];
    }
}
// par de strings quase iguais sem caixa; devolve tamanhos em bytes
inline void par_utf8(Rng& r, char* a, char* b, int n, int& na, int& nb) {
    na = nb = 0;
    for (int i = 0; i < n; i++) {
        const u32 c = sorteia_cp(r);
        u32 d = c;
        const u32 k = r.g() % 8;
        if (k < 4) d = c + rd(reinterpret_cast<const char*>(ucd(c)), 4);
        else if (k == 4) d = sorteia_cp(r);
        na += poe_utf8(a + na, c);
        nb += poe_utf8(b + nb, d);
    }
}

u32 n_140582680(char* o, char* h, u32 chave) {
    const u32 n = rd(h, 0x14);
    if (n != 0) {
        const u64 itens = rq(h, 0x20);
        for (u32 i = 0; i < n; i++) {
            if (rda(itens + i * 36ull + 0x20) != chave) continue;
            if (rda(rq(o, 0x28) + i * 40ull) != 0) return 1;
        }
    }
    return 0;
}
// preenche a tabela global de custo por faixa de potência de 2
void n_14016d3b0() {
    u32* T = static_cast<u32*>(ar.at(0x14146a850ull));
    for (int k = 8; k >= 0; k--) {
        const u32 alto = 1u << (9 - k), sh = 8 - k;
        for (u32 i = 1u << sh; i < alto; i++) T[i] = (((alto - i) << 6) >> sh) + (static_cast<u32>(k) << 6);
    }
}
// bzip2 unRLE_obuf_to_output_FAST (tabelas CRC / rNums constantes da imagem)
u8 n_1409e88b0(char* s) {
    const char* crcT = static_cast<const char*>(ar.at(0x14140e900ull));
    const char* rnd = static_cast<const char*>(ar.at(0x14140e100ull));
    auto strm = [s] { return ptr(rq(s, 0)); };
    auto crc_de = [crcT](u32 crc, u8 ch) { return (crc << 8) ^ rd(crcT, 4l * ((crc >> 24) ^ ch)); };
    if (s[0x14] != 0) {
        for (;;) {
            for (;;) {
                if (rd(strm(), 0x20) == 0) return 0;
                if (rd(s, 0x10) == 0) break;
                *ptr(rq(strm(), 0x18)) = s[0xc];
                wd(s, 0xc70, crc_de(rd(s, 0xc70), static_cast<u8>(s[0xc])));
                wd(s, 0x10, rd(s, 0x10) - 1);
                wq(strm(), 0x18, rq(strm(), 0x18) + 1);
                wd(strm(), 0x20, rd(strm(), 0x20) - 1);
                wd(strm(), 0x24, rd(strm(), 0x24) + 1);
                if (rd(strm(), 0x24) == 0) wd(strm(), 0x28, rd(strm(), 0x28) + 1);
            }
            const int fim = static_cast<int>(rd(s, 0xfa50) + 1);
            int usados = static_cast<int>(rd(s, 0x444));
            if (fim == usados) return 0;
            if (usados > fim) return 1;
            s[0xc] = s[0x40];
            const u32 lim = rd(s, 0x28) * 100000u;
            u32 tpos = rd(s, 0x3c);
            wd(s, 0x10, 1);
            u32 togo = rd(s, 0x18);
            const int k0 = static_cast<int>(rd(s, 0x40));
            // um BZ_GET_FAST + BZ_RAND_UPD_MASK; false = tPos fora do bloco
            auto pega = [&](u32& k1) {
                if (tpos >= lim) return false;
                const u32 e = rda(rq(s, 0xc50) + tpos * 4ull);
                tpos = e >> 8;
                wd(s, 0x3c, tpos);
                if (togo == 0) {
                    const std::int64_t t = static_cast<std::int32_t>(rd(s, 0x1c));
                    togo = rd(rnd, 4 * t);
                    wd(s, 0x1c, static_cast<u32>(t + 1));
                    if (t + 1 == 0x200) wd(s, 0x1c, 0);
                }
                togo--;
                wd(s, 0x18, togo);
                k1 = (e & 0xff) ^ (togo == 1 ? 1u : 0u);
                wd(s, 0x444, static_cast<u32>(++usados));
                return true;
            };
            u32 k1;
            bool proximo = false;
            for (u32 rep = 2; rep <= 3 && !proximo; rep++) {
                if (!pega(k1)) return 1;
                if (usados == fim) proximo = true;
                else if (k1 != static_cast<u32>(k0)) {
                    wd(s, 0x40, k1);
                    proximo = true;
                } else wd(s, 0x10, rep);
            }
            if (proximo) continue;
            // 3a leitura (vezes == 3)
            if (!pega(k1)) return 1;
            if (usados == fim) continue;
            if (k1 != static_cast<u32>(k0)) {
                wd(s, 0x40, k1);
                continue;
            }
            if (!pega(k1)) return 1;
            wd(s, 0x10, k1 + 4);
            if (!pega(k1)) return 1;
            wd(s, 0x40, k1);
        }
    }
    u8 ch = static_cast<u8>(s[0xc]);
    u32 usados = rd(s, 0x444), crc = rd(s, 0xc70), len = rd(s, 0x10), k0 = rd(s, 0x40);
    const u64 tt = rq(s, 0xc50);
    u32 tpos = rd(s, 0x3c);
    const u32 fim = rd(s, 0xfa50) + 1, bs = rd(s, 0x28);
    u32 livre = rd(strm(), 0x20);
    u64 out = rq(strm(), 0x18);
    const u32 livre0 = livre;
    bool escrever = static_cast<int>(len) > 0;
    auto poe = [&] {
        crc = crc_de(crc, ch);
        *ptr(out++) = static_cast<char>(ch);
        livre--;
    };
    auto pega = [&](u32& k1) {
        if (tpos >= bs * 100000u) return false;
        const u32 e = rda(tt + tpos * 4ull);
        k1 = e & 0xff;
        tpos = e >> 8;
        return true;
    };
    for (;;) {
        if (escrever) {  // escreve len cópias de ch
            while (livre != 0 && len != 1) {
                poe();
                len--;
            }
            if (livre == 0) break;
            poe();
        }
        escrever = true;
        if (static_cast<int>(usados) > static_cast<int>(fim)) return 1;
        if (usados == fim) {
            len = 0;
            break;
        }
        ch = static_cast<u8>(k0);
        u32 k1;
        if (!pega(k1)) return 1;
        usados++;
        if (k1 != k0 || usados == fim) {
            if (k1 != k0) k0 = k1;
            if (livre == 0) {
                len = 1;
                break;
            }
            len = 1;
            continue;
        }
        len = 2;
        if (!pega(k1)) return 1;
        usados++;
        if (usados == fim) continue;
        if (k1 != k0) {
            k0 = k1;
            continue;
        }
        len = 3;
        if (!pega(k1)) return 1;
        usados++;
        if (usados == fim) continue;
        if (k1 != k0) {
            k0 = k1;
            continue;
        }
        if (!pega(k1)) return 1;
        len = k1 + 4;
        if (!pega(k0)) return 1;
        usados += 2;
    }
    const u32 antes = rd(strm(), 0x24);
    wd(strm(), 0x24, antes - livre + livre0);
    if (!(rd(strm(), 0x24) >= antes)) wd(strm(), 0x28, rd(strm(), 0x28) + 1);
    wd(s, 0x3c, tpos);
    wd(s, 0xc70, crc);
    s[0xc] = static_cast<char>(ch);
    wd(s, 0x10, len);
    wd(s, 0x444, usados);
    wd(s, 0x40, k0);
    wq(s, 0xc50, tt);
    wq(strm(), 0x18, out);
    wd(strm(), 0x20, livre);
    return 0;
}

//@REIMPLS
void run(long N, u64 seed) {
    {  // obj=B, [B]=tabela
        caso("1401bf7c0", N, seed, 0x200,
             [](Rng& r, char* B) { wq(B, 0, end_de(B + 0x100)); wq(B, 0x80, (r.g() % 32) - 16); },
             [](char* B) { return orig<u64, char*, int>(0x1401bf7c0)(B, (int)rq(B, 0x80)); },
             [](char* B) { return n_1401bf7c0(B, (int)rq(B, 0x80)); });
    }
    caso("1404f17a0", N, seed, 0x200,
         [](Rng& r, char* B) {
             wq(B, 0x18, r.g() % 4 ? end_de(B + 0x40) : 0);
             wq(B, 0x88, end_de(B + 0x180));
             wd(B, 0x90, (u32)((int)(r.g() % 16) - 8));
             wd(B, 8, (u32)((int)(r.g() % 16) - 8));
         },
         [](char* B) { return orig<u32, char*, int>(0x1404f17a0)(B, (int)rd(B, 8)); },
         [](char* B) { return n_1404f17a0(B, (int)rd(B, 8)); });
    auto nada = [](Rng&, char*) {};
#define C1(va, tam, fn)                                                                 \
    caso(#va, N, seed, tam, nada, [](char* B) { return orig<u64, char*>(0x##va)(B); }, \
         [](char* B) { return fn(B); })
    C1(14051b600, 0x200, n_14051b600);
    caso("1408c2880", N, seed, 0x200,
         [](Rng& r, char* B) { wq(B, 0x1f8, end_de(B + (r.g() % 8) * 0x20)); },
         [](char* B) { orig<void, char*, char*>(0x1408c2880)(B, ptr(rq(B, 0x1f8))); return 0; },
         [](char* B) { n_1408c2880(B, ptr(rq(B, 0x1f8))); return 0; });
    C1(1408f39f0, 0x500, n_1408f39f0);
    caso("14090c8d0", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u32>(0x14090c8d0)(B, rd(B, 0x100)); },
         [](char* B) { return n_14090c8d0(B, rd(B, 0x100)); });
    C1(14091bde0, 0x200, n_14091bde0);
    C1(140921360, 0x200, n_140921360);
    caso("140a92130", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u64>(0x140a92130)(B, rq(B, 0x100)); },
         [](char* B) { return n_140a92130(B, rq(B, 0x100)); });
    caso("140ad10f0", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u32, u64, u32>(0x140ad10f0)(B, rd(B, 0x100), rq(B, 0x108), rd(B, 0x110)); },
         [](char* B) { return n_140ad10f0(B, rd(B, 0x100), rq(B, 0x108), rd(B, 0x110)); });
    C1(140ad3980, 0x200, n_140ad3980);
    {
        auto arm = [](Rng& r, char* B) {
            wq(B, 0, end_de(B + 0x100));
            wd(B, 8, 1 + r.g() % 8);
            wd(B, 0xc, 1 + r.g() % 8);
        };
        caso("140ada160", N, seed, 0x200, arm,
             [](char* B) { return orig<u64, char*>(0x140ada160)(B); },
             [](char* B) { return n_140ada160(B); });
        caso("140ada1a0", N, seed, 0x400,
             [](Rng& r, char* B) {
                 wq(B, 0, end_de(B + 0x100));
                 wd(B, 8, 1 + r.g() % 8);
                 for (int i = 0; i < 8; i++) {
                     wq(B, 0x100 + i * 8, end_de(B + 0x200 + i * 0x10));
                     wq(B, 0x200 + i * 0x10, end_de(B + 0x300 + r.g() % 0xf0));
                 }
             },
             [](char* B) { return orig<u64, char*>(0x140ada1a0)(B); },
             [](char* B) { return n_140ada1a0(B); });
    }
    caso("14014e460", N, seed, 0x400,
         [](Rng& r, char* B) {
             const u32 i = r.g() % 16;
             wd(B, 0x40, i);
             wq(B, 0x28, end_de(B + 0x100));
             if (r.g() % 3 == 0) wd(B, 0x100, i * 4 + 4 + r.g() % 6);
         },
         [](char* B) { return orig<u64, char*, char*, char*, char*>(0x14014e460)(B, B + 0x200, B + 0x208, B + 0x210); },
         [](char* B) { return n_14014e460(B, B + 0x200, B + 0x208, B + 0x210); });
    caso("140177b90", N, seed, 0x1000,
         [](Rng& r, char* B) {
             const u32 n = r.g() % 6;
             wd(B, 0, n);
             for (u32 i = 0; i < 6; i++) {
                 wq(B, i * 0x230 + 8, 0x1000 + r.g() % 256);
                 wd(B, i * 0x230 + 0x10, r.g() % 64);
             }
             wq(B, 0xff8, 0x1000 + r.g() % 320);
         },
         [](char* B) { return orig<u64, char*, u64>(0x140177b90)(B, rq(B, 0xff8)); },
         [](char* B) { return n_140177b90(B, rq(B, 0xff8)); });
    {  // strings curtas em alfabeto pequeno, terminadas em NUL
        auto str = [](Rng& r, char* p, int max) {
            const int n = r.g() % max;
            for (int i = 0; i < n; i++) p[i] = static_cast<char>("ab\x81"[r.g() % 3]);
            p[n] = 0;
        };
        caso("140178b00", N, seed, 0x200,
             [str](Rng& r, char* B) { str(r, B + 0x80, 8); str(r, B + 0x100, 8); },
             [](char* B) { return orig<u32, char*, char*, char*>(0x140178b00)(B, B + 0x80, B + 0x100); },
             [](char* B) { return n_140178b00(B, B + 0x80, B + 0x100); });
        caso("1401b6930", N, seed, 0x600,
             [str](Rng& r, char* B) {
                 wd(B, 0x1a4, (u32)((int)(r.g() % 8) - 2));
                 wq(B, 0x1b0, end_de(B + 0x200));
                 for (int i = 0; i < 6; i++) str(r, B + 0x200 + i * 0x90, 4);
                 str(r, B + 0x100, 4);
             },
             [](char* B) { return orig<u32, char*, char*>(0x1401b6930)(B, B + 0x100); },
             [](char* B) { return n_1401b6930(B, B + 0x100); });
        caso("14058df50", N, seed, 0x200,
             [str](Rng& r, char* B) {
                 str(r, B, 12);
                 B[std::strlen(B) + 1] = 0;
                 wd(B, 0x100, (u32)((int)(r.g() % 16) - 2));
             },
             [](char* B) { return orig<u32, char*, int>(0x14058df50)(B, (int)rd(B, 0x100)); },
             [](char* B) { return n_14058df50(B, (int)rd(B, 0x100)); });
        caso("1405fb340", N, seed, 0x400,
             [str](Rng& r, char* B) {
                 wq(B, 0, end_de(B + 0x40));
                 wq(B, 8, r.g() % 5);
                 for (int i = 0; i < 4; i++) {
                     wq(B, 0x40 + i * 0x38, end_de(B + 0x200 + i * 0x10));
                     str(r, B + 0x200 + i * 0x10, 4);
                 }
                 str(r, B + 0x300, 4);
             },
             [](char* B) { return orig<u64, char*, char*>(0x1405fb340)(B, B + 0x300); },
             [](char* B) { return n_1405fb340(B, B + 0x300); });
    }
    caso("140179810", N, seed, 0x200,
         [](Rng& r, char* B) {
             const int n = r.g() % 6;
             char* ant = B;
             for (int i = 1; i <= n; i++) {
                 wq(ant, 0, end_de(B + i * 0x20));
                 ant = B + i * 0x20;
             }
             wq(ant, 0, end_de(B));
             wq(B, 8, end_de(ant));
         },
         [](char* B) { orig<void, char*>(0x140179810)(B); return 0; },
         [](char* B) { n_140179810(B); return 0; });
    {  // vetor de 8 ponteiros p/ registros {id, pos, x, tam, y}
        auto arm = [](Rng& r, char* B) {
            const u64 n = r.g() % 9;
            wq(B, 0x28, end_de(B + 0x100));
            wq(B, 0x30, n);
            for (int i = 0; i < 8; i++) {
                char* e = B + 0x200 + i * 0x20;
                wq(B, 0x100 + i * 8, end_de(e));
                wd(e, 0, r.g() % 40);
                wd(e, 4, i * 10 + r.g() % 10);
                wd(e, 8, i * 10 + r.g() % 10);
                wd(e, 0xc, r.g() % 12);
                wd(e, 0x10, r.g() % 12);
            }
            wd(B, 0x80, (u32)((int)(r.g() % 110) - 8));
            wd(B, 0x84, r.w());
        };
#define C3(va, fn)                                                                                      \
    caso(#va, N, seed, 0x400, arm,                                                                      \
         [](char* B) { return orig<u32, char*, u32, u32>(0x##va)(B, rd(B, 0x80), rd(B, 0x84)); },      \
         [](char* B) { return fn(B, rd(B, 0x80), rd(B, 0x84)); })
        C3(1401f15d0, n_1401f15d0);
        C3(1401f1620, n_1401f1620);
#define C2(va, fn)                                                                   \
    caso(#va, N, seed, 0x400, arm,                                                   \
         [](char* B) { return orig<u32, char*, u32>(0x##va)(B, rd(B, 0x80)); },     \
         [](char* B) { return fn(B, rd(B, 0x80)); })
        C2(1401f2610, n_1401f2610);
        C2(1401f2670, n_1401f2670);
    }
    caso("1401f1e80", N, seed, 0x400,
         [](Rng& r, char* B) {
             wq(B, 0x28, end_de(B + 0x100));
             wd(B, 0x30, (u32)((int)(r.g() % 11) - 2));
             for (int i = 0; i < 8; i++) {
                 char* e = B + 0x200 + i * 0x20;
                 wq(B, 0x100 + i * 8, end_de(e));
                 wd(e, 4, i / 2 + r.g() % 2);
                 wd(e, 8, r.g() % 3);
                 wd(e, 0xc, r.g() % 2);
             }
             wd(B, 0x84, r.g() % 6);
             wd(B, 0x88, r.g() % 3);
             wd(B, 0x8c, r.g() % 2);
         },
         [](char* B) { return orig<u32, char*, char*>(0x1401f1e80)(B, B + 0x80); },
         [](char* B) { return n_1401f1e80(B, B + 0x80); });
    C1(14026d760, 0x200, n_14026d760);
    C1(140371710, 0x200, n_ctor<0x218>);
    C1(14037df40, 0x200, n_ctor<0x18>);
    C1(1406dbfe0, 0x200, n_ctor<0x28>);
    C1(1408321b0, 0x200, n_ctor<0x48>);
    C1(140832210, 0x200, n_ctor<0x28>);
    C1(1404fe590, 0x200, n_1404fe590);
    caso("140525bc0", N, seed, 0x400,
         [](Rng& r, char* B) {
             wq(B, 0xe0, end_de(B + 0x200));
             wd(B, 0xe8, (u32)((int)(r.g() % 10) - 2));
             for (int i = 0; i < 8; i++) wq(B, 0x200 + i * 8, r.g() % 12);
             wq(B, 0x100, r.g() % 12);
         },
         [](char* B) { return orig<u32, char*, char*>(0x140525bc0)(B, B + 0x100); },
         [](char* B) { return n_140525bc0(B, B + 0x100); });
    C1(1406b9ea0, 0x200, n_1406b9ea0);
    caso("1406d8120", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u32, u32, u64>(0x1406d8120)(B, rd(B, 0x100), rd(B, 0x104), rq(B, 0x108)); },
         [](char* B) { return n_1406d8120(B, rd(B, 0x100), rd(B, 0x104), rq(B, 0x108)); });
    C1(1407793f0, 0x200, n_1407793f0);
    C1(1408c7ac0, 0x200, n_1408c7ac0);
    C1(140924400, 0x200, n_140924400);
    C1(140925560, 0x200, n_140925560);
    caso("140a5f2b0", N, seed, 0x400,
         [](Rng& r, char* B) { wq(B, 0x3f8, end_de(B + (r.g() % 8) * 0x20)); },
         [](char* B) { return orig<u64, char*, char*, char*>(0x140a5f2b0)(B, ptr(rq(B, 0x3f8)), B + 0x200); },
         [](char* B) { return n_140a5f2b0(B, ptr(rq(B, 0x3f8)), B + 0x200); });
    {  // obj=B+0x40; vbtables em B+0x180/0x190
        auto arm = [](Rng& r, char* B) {
            wq(B, 0x40 - 0x18, end_de(B + 0x180));
            wq(B, 0x40 - 0x8, end_de(B + 0x190));
            wd(B, 0x184, 0x30 + 8 * (r.g() % 24));
            wd(B, 0x194, 0x30 + 8 * (r.g() % 24));
        };
        caso("1405383a0", N, seed, 0x200, arm,
             [](char* B) { orig<void, char*>(0x1405383a0)(B + 0x40); return 0; },
             [](char* B) { n_vbase<0x141060ac8ull, 0x140fe5c68ull, 0x141060ab8ull>(B + 0x40); return 0; });
        caso("140a823a0", N, seed, 0x200, arm,
             [](char* B) { orig<void, char*>(0x140a823a0)(B + 0x40); return 0; },
             [](char* B) { n_vbase<0x14115c4b8ull, 0x141142778ull, 0x14115c4a8ull>(B + 0x40); return 0; });
    }
    {  // cópia de caminho
        auto arm = [](Rng& r, char* B) {
            const int n = r.g() % 24;
            for (int i = 0; i < n; i++) B[i] = "a/\\b"[r.g() % 4];
            B[n] = 0;
            wd(B, 0x1f0, (u32)((int)(r.g() % 32) - 3));
            wq(B, 0x1e0, r.g() % 8 ? end_de(B) : 0);
            wq(B, 0x1e8, r.g() % 8 ? end_de(B + 0x100) : 0);
        };
#define PATH(va, a, b)                                                                                     \
    caso(#va, N, seed, 0x200, arm,                                                                         \
         [](char* B) { return orig<u64, char*, char*, int>(0x##va)(ptr(rq(B, 0x1e0)), ptr(rq(B, 0x1e8)),   \
                                                                   (int)rd(B, 0x1f0)); },                  \
         [](char* B) { return n_caminho<a, b>(ptr(rq(B, 0x1e0)), ptr(rq(B, 0x1e8)), (int)rd(B, 0x1f0)); })
        PATH(140110520, '/', '\\');
        PATH(1401108c0, '\\', '/');
    }
    caso("140115d80", N, seed, 0x200,
         [](Rng& r, char* B) {
             wq(B, 0, end_de(B + 0x100));
             wd(B, 0xc, (u32)((int)(r.g() % 40) - 3));
         },
         [](char* B) { return orig<u64, char*>(0x140115d80)(B); },
         [](char* B) { return n_140115d80(B); });
    caso("140131370", N, seed, 0x200,
         [](Rng& r, char* B) {
             const int n = 1 + r.g() % 200;
             wd(B, 0x18, r.g() % 4 ? n : -n);
             wq(B, 0x10, r.g() % 5000);
             wq(B, 0x100, (u64)((long long)(r.g() % 4000) - 500));
             wq(B, 0x108, r.g() % 4 ? r.g() % 3000 : 0);
         },
         [](char* B) { orig<void, char*, char*>(0x140131370)(B, B + 0x100); return 0; },
         [](char* B) { n_140131370(B, B + 0x100); return 0; });
    caso("140134220", N, seed, 0x200,
         [](Rng& r, char* B) {
             const int n = r.g() % 48;
             wd(B, 0x40, n);
             wq(B, 0x38, end_de(B + 0x100));
             for (int i = 0; i < 64; i++) wb(B, 0x100 + i, r.g() % 3 == 0);
             wd(B, 0x80, r.g() % 12);
             wd(B, 0x84, r.g() % (n + 3));
         },
         [](char* B) { return orig<u64, char*, char*, int, int>(0x140134220)(B, B + 0x90, (int)rd(B, 0x80), (int)rd(B, 0x84)); },
         [](char* B) { return n_140134220(B, B + 0x90, (int)rd(B, 0x80), (int)rd(B, 0x84)); });
    caso("1401345b0", N, seed, 0x200,
         [](Rng& r, char* B) {
             wq(B, 0, r.g() % (r.g() & 1 ? 100000 : 1ull << 40));
             wq(B, 8, r.g() % (r.g() & 1 ? 100000 : 1ull << 40));
             wd(B, 0x10, 1 + r.g() % (r.g() & 1 ? 8 : 100000));
             wq(B, 0x18, r.g() % (r.g() & 1 ? 100000 : 1ull << 40));
         },
         [](char* B) { return orig<u32, char*, char*, int, u64>(0x1401345b0)(B, B + 8, (int)rd(B, 0x10), rq(B, 0x18)); },
         [](char* B) { return n_1401345b0(B, B + 8, (int)rd(B, 0x10), rq(B, 0x18)); });
    caso("1401425e0", N, seed, 0x200,
         [](Rng& r, char* B) {
             for (int i = 0; i < 3; i++) {
                 wq(B, i * 0x20, (u64)((long long)(r.g() % 4) - 2));
                 wd(B, i * 0x20 + 8, (u32)((int)(r.g() % 4) - 2));
             }
         },
         [](char* B) { orig<void, char*, char*, char*>(0x1401425e0)(B, B + 0x20, B + 0x40); return 0; },
         [](char* B) { n_1401425e0(B, B + 0x20, B + 0x40); return 0; });
    caso("140156a10", N, seed, 0x300,
         [](Rng& r, char* B) {
             wq(B, 0, end_de(B + 0x100));
             wd(B, 8, r.g() % 128);
             wd(B, 0xc, r.g() % 256);
         },
         [](char* B) { orig<void, char*, u32, u32, u8*>(0x140156a10)(B, rd(B, 8), rd(B, 0xc), (u8*)B + 0x200); return 0; },
         [](char* B) { n_140156a10(B, rd(B, 8), rd(B, 0xc), (u8*)B + 0x200); return 0; });
    caso("14016da20", N, seed, 0x200,
         [](Rng& r, char* B) {
             const char* ab[5] = {"Hh", "CcTt", "0123456", "", ""};
             const bool bt = r.g() & 1;
             auto pon = [&](int i, int c) { ww(B, 2 * i, (std::uint16_t)c); };
             pon(0, bt ? "Bb"[r.g() % 2] : ab[0][r.g() % 2]);
             pon(1, bt ? "Tt"[r.g() % 2] : "Cc"[r.g() % 2]);
             pon(2, '0' + r.g() % 7);
             pon(3, r.g() % 4 ? 0 : 'a' + r.g() % 3);
             if (r.g() % 5 == 0) pon(r.g() % 4, r.g() & 0xffff);
         },
         [](char* B) { return orig<u32, char*, char*, char*>(0x14016da20)(B, B + 0x40, B + 0x44); },
         [](char* B) { return n_14016da20(B, B + 0x40, B + 0x44); });
    {
        auto arm = [](Rng& r, char* B) {
            for (int i = 0; i < 0x200; i++) B[0x100 + i] = "ab"[r.g() % 8 == 0];
            const u32 janela_ = 2 + r.g() % 30;
            const u32 idx = r.g() % janela_;
            const u32 cm = 1000 + r.g() % 100;
            for (int i = 0; i < 32; i++) wd(B, i * 4, cm - r.g() % 40);
            const u32 lim = 1 + r.g() % 16;
            wd(B, 0x400, lim);
            wd(B, 0x404, cm - r.g() % 40);
            wd(B, 0x408, cm);
            wd(B, 0x40c, idx);
            wd(B, 0x410, janela_);
            wd(B, 0x414, r.g() % 9);
            wd(B, 0x418, r.g() % lim);
        };
        caso("14016f740", N, seed, 0x500, arm,
             [](char* B) {
                 return orig<u64, u32, u32, u32, const u8*, u32*, u32, u32, u32, char*, u32>(0x14016f740)(
                     rd(B, 0x400), rd(B, 0x404), rd(B, 0x408), (const u8*)B + 0x200, (u32*)B, rd(B, 0x40c),
                     rd(B, 0x410), rd(B, 0x414), B + 0x300, rd(B, 0x418));
             },
             [](char* B) {
                 return n_14016f740(rd(B, 0x400), rd(B, 0x404), rd(B, 0x408), (const u8*)B + 0x200, (u32*)B,
                                    rd(B, 0x40c), rd(B, 0x410), rd(B, 0x414), B + 0x300, rd(B, 0x418));
             });
    }
    {  // find: hay@0, needle@0x100
        auto arm = [](Rng& r, char* B) {
            for (int i = 0; i < 0x80; i++) {
                ww(B, i * 2, r.g() % 2 ? 0x101 : 0);
                ww(B, 0x100 + i * 2, r.g() % 2 ? 0x101 : 0);
            }
            wq(B, 0x1e0, r.g() % 20);
            wq(B, 0x1e8, r.g() % 22);
            wq(B, 0x1f0, r.g() % 5);
        };
        caso("140175cd0", N, seed, 0x200, arm,
             [](char* B) { return orig<u64, const u8*, u64, const u8*, u64, u64>(0x140175cd0)((u8*)B, rq(B, 0x1e0), (u8*)B + 0x100, rq(B, 0x1e8), rq(B, 0x1f0)); },
             [](char* B) { return n_find<u8>((u8*)B, rq(B, 0x1e0), (u8*)B + 0x100, rq(B, 0x1e8), rq(B, 0x1f0)); });
        using W = std::uint16_t;
        caso("14091d330", N, seed, 0x200, arm,
             [](char* B) { return orig<u64, const W*, u64, const W*, u64, u64>(0x14091d330)((W*)B, rq(B, 0x1e0), (W*)(B + 0x100), rq(B, 0x1e8), rq(B, 0x1f0)); },
             [](char* B) { return n_find<W>((W*)B, rq(B, 0x1e0), (W*)(B + 0x100), rq(B, 0x1e8), rq(B, 0x1f0)); });
    }
    caso("140189990", N, seed, 0x200,
         [](Rng& r, char* B) {
             const int n = r.g() % 8;
             for (int i = 0; i < 9; i++) wq(B, 0x40 + i * 16 + 8, i < n ? 1 + r.g() % 5 : 0);
             wq(B, 0x1f8, r.g() % 8 ? end_de(B + 0x40) : 0);
         },
         [](char* B) { return orig<u32, char*, char*, char*>(0x140189990)(B, B + 4, ptr(rq(B, 0x1f8))); },
         [](char* B) { return n_140189990(B, B + 4, ptr(rq(B, 0x1f8))); });
    caso("1401b1b00", N, seed, 0xa00,
         [](Rng& r, char* B) {
             const int n = r.g() % 4;
             wq(B, 0, n ? end_de(B + 0x40) : 0);
             for (int i = 0; i < n; i++) {
                 char* no = B + 0x40 + i * 0x18;
                 char* e = B + 0x200 + i * 0x200;
                 wq(no, 0, end_de(e));
                 wq(no, 0x10, i + 1 < n ? end_de(no + 0x18) : 0);
                 wd(e, 0, r.g() % 2);
                 wd(e, 4, r.g() % 2);
                 for (int k = 0; k < 4; k++) wd(e, 8 + 4 * k, r.g() % 4 == 0);
             }
             for (int k = 0; k < 4; k++) wd(B, 0x100 + 4 * k, r.g() % 4 == 0);
             wd(B, 0x140, r.g() % 2);
             wd(B, 0x144, r.g() % 2);
             wd(B, 0x148, r.g() % 4);
         },
         [](char* B) { return orig<u32, char*, u32, u32, u32, const u32*, char*>(0x1401b1b00)(B, rd(B, 0x140), rd(B, 0x144), rd(B, 0x148), (u32*)(B + 0x100), B + 0x150); },
         [](char* B) { return n_1401b1b00(B, rd(B, 0x140), rd(B, 0x144), rd(B, 0x148), (u32*)(B + 0x100), B + 0x150); });
    caso("1401f20f0", N, seed, 0x400,
         [](Rng& r, char* B) {
             wq(B, 0x28, end_de(B + 0x100));
             wq(B, 0x30, r.g() % 9);
             for (int i = 0; i < 8; i++) {
                 char* e = B + 0x200 + i * 0x20;
                 wq(B, 0x100 + i * 8, end_de(e));
                 wd(e, 0, r.g() % 40);
                 wd(e, 0x14, r.g() % 40);
                 wd(e, 0x18, r.g() % 12);
             }
             wd(B, 0x80, (u32)((int)(r.g() % 56) - 8));
             wd(B, 0x84, r.w());
         },
         [](char* B) { return orig<u32, char*, int, u32>(0x1401f20f0)(B, (int)rd(B, 0x80), rd(B, 0x84)); },
         [](char* B) { return n_1401f20f0(B, (int)rd(B, 0x80), rd(B, 0x84)); });
    caso("1401fa660", N, seed, 0x1000,
         [](Rng& r, char* B) {
             wb(B, 0xc58, r.g() % 8 ? 0x10 | (r.g() & 0xef) : r.g() & 0xef);
             wq(B, 0xa88, end_de(B + 0x100));
             wq(B, 0xa90, r.g() % 7);
             for (int i = 0; i < 6; i++) {
                 char* e = B + 0x200 + i * 0x20;
                 wq(B, 0x100 + i * 8, end_de(e));
                 wd(e, 0, r.g() % 3 ? 4 : r.g() % 8);
                 wd(e, 8, i * 5 + r.g() % 5);
                 wd(e, 0x10, r.g() % 8);
             }
             wd(B, 0x80, r.g() % 40);
             wd(B, 0x84, r.g() % 2);
             wd(B, 0x88, r.g() % 2);
         },
         [](char* B) { return orig<u32, char*, int, u32, u32>(0x1401fa660)(B, (int)rd(B, 0x80), rd(B, 0x84), rd(B, 0x88)); },
         [](char* B) { return n_1401fa660(B, (int)rd(B, 0x80), rd(B, 0x84), rd(B, 0x88)); });
    caso("1409eeae0", N, seed, 0x200,
         [](Rng& r, char* B) {
             for (int i = 0; i < 16; i++) {
                 wd(B, i * 4, r.g() % 16);
                 wd(B, 0x100 + i * 4, r.g() & 1 ? r.g() % 8 : r.w());
             }
             const int lo = r.g() % 6;
             wd(B, 0x180, lo);
             wd(B, 0x184, lo + r.g() % (16 - lo));
         },
         [](char* B) { orig<void, u32*, const u32*, int, int>(0x1409eeae0)((u32*)B, (u32*)(B + 0x100), (int)rd(B, 0x180), (int)rd(B, 0x184)); return 0; },
         [](char* B) { n_1409eeae0((u32*)B, (u32*)(B + 0x100), (int)rd(B, 0x180), (int)rd(B, 0x184)); return 0; });
    caso("1409fa060", N, seed, 0x200,
         [](Rng& r, char* B) {
             const char* al = "aAzZ*@[\x81";
             for (int i = 0; i < 16; i++) {
                 B[0x100 + i] = al[r.g() % 8];
                 B[0x140 + i] = r.g() % 6 ? (r.g() % 2 ? B[0x100 + i] : (char)(B[0x100 + i] ^ 0x20)) : al[r.g() % 8];
             }
             wq(B, 0, end_de(B + 0x100));
             wq(B, 8, r.g() % 8);
             wq(B, 0x10, end_de(B + 0x140));
             wq(B, 0x18, r.g() % 12);
         },
         [](char* B) { return orig<u8, char*, char*>(0x1409fa060)(B, B + 0x10); },
         [](char* B) { return static_cast<u8>(n_1409fa060(B, B + 0x10)); });
    caso("140a5f630", N, seed, 0x200,
         [](Rng& r, char* B) {
             const char* al = "aAzZ`{@\x81";
             for (int i = 0; i < 16; i++) {
                 B[i] = al[r.g() % 8];
                 B[0x40 + i] = r.g() % 8 ? (r.g() % 2 ? B[i] : (char)(B[i] ^ 0x20)) : al[r.g() % 8];
             }
             wq(B, 0x100, end_de(B + r.g() % 10));
         },
         [](char* B) { return orig<u8, const u8*, const u8*, const u8*>(0x140a5f630)((u8*)B, (u8*)rq(B, 0x100), (u8*)B + 0x40); },
         [](char* B) { return static_cast<u8>(n_140a5f630((u8*)B, (u8*)rq(B, 0x100), (u8*)B + 0x40)); });
    {  // tabela global de 6 {ptr,count} armada a cada caso
        char* g = global_rw(0x1416c59e0ull, 0xc0);
        caso("14041c860", N, seed, 0x800,
             [g](Rng& r, char* B) {
                 for (int t = 0; t < 6; t++) {
                     char* e = B + 0x100 + t * 0x100;
                     wq(g, t * 0x20, end_de(e));
                     wq(g, t * 0x20 + 8, r.g() % 3);
                     for (int i = 0; i < 2; i++) wd(e, i * 0x54 + 0x4c, r.g() % 16);
                 }
                 wd(B, 0, r.g() % 16 ? r.g() % 20 : 0xffffffffu);
             },
             [](char* B) { return orig<u64, int>(0x14041c860)((int)rd(B, 0)); },
             [](char* B) { return n_14041c860((int)rd(B, 0)); });
    }
    {  // bitmaps globais por (registro, modo)
        char* g = global_rw(0x14162ae80ull, 0x268 * 10);
        caso("1402550c0", N, seed, 0x200,
             [g](Rng& r, char* B) {
                 wd(B, 0, r.g() % 4);
                 wd(B, 4, r.g() % 3);
                 wd(B, 8, r.g() % 4);
                 wd(B, 0xc, r.g() % 70);
                 for (int i = 0; i < 0x268 * 10; i += 8) wq(g, i, r.g() & r.g() & r.g());
             },
             [](char* B) { return orig<u32, int, int, u32, u32>(0x1402550c0)((int)rd(B, 0), (int)rd(B, 4), rd(B, 8), rd(B, 0xc)); },
             [](char* B) { return n_1402550c0((int)rd(B, 0), (int)rd(B, 4), rd(B, 8), rd(B, 0xc)); });
    }
    C1(1402649f0, 0x200, n_1402649f0);
    caso("14052b250", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u64>(0x14052b250)(B, rq(B, 0x180)); },
         [](char* B) { return n_14052b250(B, rq(B, 0x180)); });
    C1(140325300, 0x200, n_140325300);
    C1(140563a30, 0x200, n_140563a30);
    caso("1406cdfd0", N, seed, 0x200, [](Rng& r, char* B) { if (r.g() % 3 == 0) wq(B, 0x100, 0); },
         [](char* B) { return orig<u64, char*, u64, u32, u64>(0x1406cdfd0)(B, rq(B, 0x100), rd(B, 0x108), rq(B, 0x110)); },
         [](char* B) { return n_1406cdfd0(B, rq(B, 0x100), rd(B, 0x108), rq(B, 0x110)); });
    caso("1406da200", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u64>(0x1406da200)(B, rq(B, 0x100)); },
         [](char* B) { return n_1406da200(B, rq(B, 0x100)); });
    C1(1409029e0, 0x200, n_1409029e0);
    caso("1406ecb30", N, seed, 0x200,
         [](Rng& r, char* B) {
             if (r.g() & 1) {
                 wd(B, 0, r.g() % 30000);
                 wd(B, 4, r.g() % 30000);
                 wd(B, 8, r.g() % 30000);
                 wd(B, 0xc, r.g() % 300);
             }
             const u32 t = r.g() % 4 ? 1 + r.g() % 200 : (r.g() % 3 ? r.w() : 0);
             wd(B, 0x100, t);
             if (r.g() & 1) wd(B, 0x10, t);
             wd(B, 0x104, r.g() & 1 ? r.g() % 40000 : r.w());
         },
         [](char* B) { orig<void, char*, u32, char*, char*, u32>(0x1406ecb30)(B, rd(B, 0x104), B + 0x40, B + 0x44, rd(B, 0x100)); return 0; },
         [](char* B) { n_1406ecb30(B, rd(B, 0x104), B + 0x40, B + 0x44, rd(B, 0x100)); return 0; });
    caso("140770bb0", N, seed, 0x600,
         [](Rng& r, char* B) {
             wd(B, 0x8c, r.g() % (24 * 12));
             wq(B, 0x80, end_de(B + 0x100));
             for (int i = 0; i < 12; i++) wd(B, 0x100 + i * 24 + 0x14, r.g() & 1 ? r.g() % 1000 : r.w());
         },
         [](char* B) { return orig<u32, char*>(0x140770bb0)(B); },
         [](char* B) { return n_140770bb0(B); });
    caso("14082e7a0", N, seed, 0x200,
         [](Rng& r, char* B) {
             for (int i = 0; i < 8; i++) B[0x100 + i] = "0123456789abcdefABCDEF/:@G`g\x81"[r.g() % (r.g() % 4 ? 22 : 29)];
             wq(B, 0x40, end_de(B + 0x100));
         },
         [](char* B) { return orig<u32, char*, char*, u64>(0x14082e7a0)(B, B + 0x40, rq(B, 0x48)); },
         [](char* B) { return n_14082e7a0(B, B + 0x40, rq(B, 0x48)); });
    caso("1408a3ae0", N, seed, 0x400,
         [](Rng& r, char* B) {
             wq(B, 0x60, end_de(B + 0x100));
             ww(B, 0x82, r.g() % 10);
             ww(B, 0x84, r.g() % 8);
             for (int i = 0; i < 32; i++) wd(B, 0x100 + i * 4, (r.w() & 0xffff) | ((r.g() % 256) << 16));
         },
         [](char* B) {
             orig<void, char*, char*, std::uint16_t, std::uint16_t, u32, u32*, char*, char*>(0x1408a3ae0)(
                 B, B + 0x80, rd(B, 0x90), rd(B, 0x94), rd(B, 0x98), (u32*)(B + 0x200), B + 0x300, B + 0x304);
             return 0;
         },
         [](char* B) {
             n_1408a3ae0(B, B + 0x80, rd(B, 0x90), rd(B, 0x94), rd(B, 0x98), (u32*)(B + 0x200), B + 0x300, B + 0x304);
             return 0;
         });
    {  // lista de registros em obj+OFF -> tabela[k] -> cabeça
        auto arm = [](int off) {
            return [off](Rng& r, char* B) {
                const int k = r.g() % 4, n = r.g() % 6;
                wd(B, 0x40, k);
                wd(B, 0x44, r.g() % 4);
                wq(B, off, end_de(B + 0x1300));
                wq(B, 0x1300 + k * 16 + 8, end_de(B + 0x1380));
                wq(B, 0x1380, n ? end_de(B + 0x1400) : 0);
                for (int i = 0; i < n; i++) {
                    char* e = B + 0x1400 + i * 0x28;
                    if (r.g() % 3 == 0) wb(e, 8, 0xff);
                    wq(e, 0x20, i + 1 < n ? end_de(e + 0x28) : 0);
                }
            };
        };
#define LISTA(va, off, fn)                                                                                   \
    caso(#va, N / 4, seed, 0x1800, arm(off),                                                                 \
         [](char* B) {                                                                                       \
             orig<void, char*, char*, char*, std::uint16_t, int>(0x##va)(B, B + 0x1600, B + 0x44,            \
                                                                         rd(B, 0x48), (int)rd(B, 0x40));     \
             return 0;                                                                                       \
         },                                                                                                  \
         [](char* B) {                                                                                       \
             fn(B, B + 0x1600, B + 0x44, rd(B, 0x48), (int)rd(B, 0x40));                                     \
             return 0;                                                                                       \
         })
        LISTA(140389c20, 0x1200, n_140389c20);
        LISTA(140393990, 0x210, n_140393990);
    }
    {  // unordered_map: obj{n, buckets}, res@0x40, chave@0x60, buckets@0x100, nós@0x200
        auto arm = [](Rng& r, char* B) {
            const u64 n = 1ull << (r.g() % 4);
            wq(B, 0, n);
            wq(B, 8, r.g() % 8 ? end_de(B + 0x100) : 0);
            u64 chaves[6];
            const int nn = r.g() % 7;
            for (int i = 0; i < 6; i++) chaves[i] = r.g();
            for (int i = 0; i < 8; i++) wq(B, 0x100 + i * 8, 0);
            for (int i = 0; i < nn; i++) {
                char* no = B + 0x200 + i * 0x20;
                const u64 bk = r.g() % n;
                wq(no, 0, rq(B, 0x100 + bk * 8));
                wq(no, 8, chaves[i]);
                wq(B, 0x100 + bk * 8, end_de(no));
            }
            // chave procurada: às vezes presente, e no bucket certo quando o nó é religado
            wq(B, 0x60, r.g());
            if (nn && r.g() % 3) wq(B, 0x60, chaves[r.g() % nn]);
        };
        // religa cada nó no bucket do seu hash (32 ou 64 bits)
        auto com_hash = [arm](int bits) {
            return [arm, bits](Rng& r, char* B) {
                arm(r, B);
                const u64 n = rq(B, 0);
                u64 nos[8];
                int nn = 0;
                for (u64 b = 0; b < n; b++)
                    for (u64 p = rq(B, 0x100 + b * 8); p; p = rqa(p)) nos[nn++] = p;
                for (u64 b = 0; b < n; b++) wq(B, 0x100 + b * 8, 0);
                for (int i = 0; i < nn; i++) {
                    u64 k = rqa(nos[i] + 8);
                    if (bits == 32) k = static_cast<u32>(k);
                    const u64 b = fmix(k) & (n - 1);
                    wq(ptr(nos[i]), 0, rq(B, 0x100 + b * 8));
                    wq(B, 0x100 + b * 8, nos[i]);
                }
            };
        };
        caso("1403e3d70", N, seed, 0x400, com_hash(64),
             [](char* B) { return orig<u64, char*, char*, const char*>(0x1403e3d70)(B, B + 0x40, B + 0x60); },
             [](char* B) { return n_hfind<u64>(B, B + 0x40, B + 0x60); });
        caso("140537de0", N, seed, 0x400, com_hash(32),
             [](char* B) { return orig<u64, char*, char*, const char*>(0x140537de0)(B, B + 0x40, B + 0x60); },
             [](char* B) { return n_hfind<u32>(B, B + 0x40, B + 0x60); });
        auto h = com_hash(64);
        caso("1404f1c50", N, seed, 0x400,
             [h](Rng& r, char* B) {
                 h(r, B);
                 const u64 k = rq(B, 0x60);
                 wq(B, 0x300, k);
                 wq(B, 0x58, rq(B, 0));
                 wq(B, 0x60, rq(B, 8));
             },
             [](char* B) { return orig<u32, char*, u64>(0x1404f1c50)(B, rq(B, 0x300)); },
             [](char* B) { return n_1404f1c50(B, rq(B, 0x300)); });
    }
    caso("14069d810", N, seed, 0x1000,
         [](Rng& r, char* B) {
             const u64 n = 1ull << (r.g() % 4);
             wq(B, 0x620, n);
             wq(B, 0x628, r.g() % 8 ? end_de(B + 0x700) : 0);
             for (u64 b = 0; b < n; b++) wq(B, 0x700 + b * 8, 0);
             const int nn = r.g() % 7;
             u64 ch[6];
             u32 c2[6];
             for (int i = 0; i < nn; i++) {
                 char* no = B + 0x800 + i * 0x20;
                 ch[i] = r.g() % 2 ? r.g() % 4 : r.g();
                 c2[i] = static_cast<u32>(r.g() % 5) - 2;
                 u64 h = fmix_meio(ch[i], c2[i]);
                 wq(no, 8, ch[i]);
                 wd(no, 0x10, c2[i]);
                 wq(no, 0, rq(B, 0x700 + (h & (n - 1)) * 8));
                 wq(B, 0x700 + (h & (n - 1)) * 8, end_de(no));
             }
             wq(B, 0x40, r.g());
             wd(B, 0x48, r.w());
             if (nn && r.g() % 4) {
                 const int i = r.g() % nn;
                 wq(B, 0x40, ch[i]);
                 wd(B, 0x48, r.g() % 4 ? c2[i] : c2[i] + 1);
             }
         },
         [](char* B) { return orig<u8, char*, char*, int>(0x14069d810)(B, B + 0x40, (int)rd(B, 0x48)); },
         [](char* B) { return n_14069d810(B, B + 0x40, (int)rd(B, 0x48)); });
    {  // streams: vbtable do binário (derivado) ou armada em B+0x300/0x320
        auto arm = [](Rng& r, char* B) {
            const u32 d = r.g() % 2;
            wd(B, 0x3f0, d);
            if (!d) {
                wq(B, 0, end_de(B + 0x300));
                wq(B, 0x10, end_de(B + 0x320));
                wd(B, 0x304, 0x80 + 8 * (r.g() % 16));
                wd(B, 0x324, 0x80 + 8 * (r.g() % 16));
            }
        };
        caso("1401bb9c0", N, seed, 0x400, arm,
             [](char* B) { return orig<u64, char*, u32, u32, u32, int>(0x1401bb9c0)(B, rd(B, 0x3e0), rd(B, 0x3e4), rd(B, 0x3e8), (int)rd(B, 0x3f0)); },
             [](char* B) { return n_sstream1<0x140fe5d68ull, 0x140fe5d48ull, 0x80>(B, rd(B, 0x3e0), rd(B, 0x3e4), rd(B, 0x3e8), rd(B, 0x3f0) != 0, 0); });
        caso("14090d8e0", N, seed, 0x400, arm,
             [](char* B) { return orig<u64, char*, u32, u32>(0x14090d8e0)(B, rd(B, 0x3e0), rd(B, 0x3f0)); },
             [](char* B) { return n_sstream1<0x140fe5d50ull, 0x140fe5d48ull, 0x70>(B, rd(B, 0x3e0), 0, 0, rd(B, 0x3f0) != 0, 1); });
        caso("140538260", N, seed, 0x400, arm,
             [](char* B) { return orig<u64, char*, u32, u32>(0x140538260)(B, rd(B, 0x3e0), rd(B, 0x3f0)); },
             [](char* B) { return n_140538260(B, rd(B, 0x3e0), rd(B, 0x3f0)); });
        caso("140ab7ec0", N, seed, 0x400, arm,
             [](char* B) { return orig<u64, char*, u32, u32>(0x140ab7ec0)(B, rd(B, 0x3e0), rd(B, 0x3f0)); },
             [](char* B) { return n_140ab7ec0(B, rd(B, 0x3e0), rd(B, 0x3f0)); });
    }
    caso("140916160", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u64>(0x140916160)(B, rq(B, 0x180)); },
         [](char* B) { return n_140916160(B, rq(B, 0x180)); });
    C1(14083aed0, 0x200, n_14083aed0);
    caso("14055f880", N, seed, 0x200, nada,
         [](char* B) { return orig<u64, char*, u64>(0x14055f880)(B, rq(B, 0x1f0)); },
         [](char* B) { return n_14055f880(B, rq(B, 0x1f0)); });
    caso("140527a40", N / 4, seed, 0x700, nada,
         [](char* B) { return orig<u64, char*, u64>(0x140527a40)(B, rq(B, 0x6f0)); },
         [](char* B) { return n_140527a40(B, rq(B, 0x6f0)); });
    {
        char* g = global_rw(0x14146a850ull, 0x201 * 4);
        caso("14016e300", N / 4, seed, 0xa00,
             [g](Rng& r, char* B) {
                 for (int i = 0; i < 0x201; i++) wd(g, i * 4, r.w());
                 wd(B, 0, r.g() % 0x801);
                 wd(B, 4, r.g() % 0x801);
                 wd(B, 0x800, r.g() % 4);
                 wd(B, 0x804, r.g() % 48);
             },
             [](char* B) { orig<void, char*, u32, u32, u32*>(0x14016e300)(B, rd(B, 0x800), rd(B, 0x804), (u32*)(B + 0x900)); return 0; },
             [](char* B) { n_14016e300(B, rd(B, 0x800), rd(B, 0x804), (u32*)(B + 0x900)); return 0; });
    }
    caso("14010f800", N, seed, 0x200,
         [](Rng& r, char* B) {
             const std::uint16_t al[] = {0, 'a', 0x7f, 0x80, 0x7ff, 0x800, 0xd800, 0xdbff, 0xdc00, 0xdfff, 0xffff};
             for (int i = 0; i < 24; i++) ww(B, i * 2, r.g() % 8 ? al[1 + r.g() % 10] : al[0]);
             ww(B, 48, 0);
             wd(B, 0x100, (u32)((int)(r.g() % 30) - 3));
             wq(B, 0x108, r.g() % 8 ? end_de(B) : 0);
             wq(B, 0x110, r.g() % 8 ? end_de(B + 0x180) : 0);
         },
         [](char* B) { return orig<u32, const char*, int, char*>(0x14010f800)(ptr(rq(B, 0x108)), (int)rd(B, 0x100), ptr(rq(B, 0x110))); },
         [](char* B) { return n_14010f800(ptr(rq(B, 0x108)), (int)rd(B, 0x100), ptr(rq(B, 0x110))); });
    caso("1401105a0", N, seed, 0x200,
         [](Rng& r, char* B) {
             const int n = r.g() % 24;
             for (int i = 0; i < n; i++) B[i] = "a/\\bc"[r.g() % 5];
             B[n] = 0;
             wd(B, 0x1f0, (u32)((int)(r.g() % 32) - 3));
             wq(B, 0x1e0, r.g() % 8 ? end_de(B) : 0);
             wq(B, 0x1e8, r.g() % 8 ? end_de(B + 0x100) : 0);
         },
         [](char* B) { return orig<u64, char*, char*, int>(0x1401105a0)(ptr(rq(B, 0x1e0)), ptr(rq(B, 0x1e8)), (int)rd(B, 0x1f0)); },
         [](char* B) { return n_1401105a0(ptr(rq(B, 0x1e0)), ptr(rq(B, 0x1e8)), (int)rd(B, 0x1f0)); });
    caso("140134c00", N, seed, 0x400,
         [](Rng& r, char* B) {
             wd(B, 0x350, r.g() % 0x33);
             const u32 esparso = 1 + r.g() % 40;
             for (int k = 0; k < 0x33; k++) {
                 wq(B, 0x20 + 16 * k, r.g() % (r.g() % 4 ? 100000 : 3));
                 wd(B, 0x28 + 16 * k, r.g() % esparso ? 0 : 1 + r.g() % 5000);
             }
             wd(B, 0x18, r.g() % 100);
         },
         [](char* B) { return orig<u32, char*>(0x140134c00)(B); },
         [](char* B) { return n_140134c00(B); });
    caso("1401420f0", N, seed, 0x400,
         [](Rng& r, char* B) {
             const int n = r.g() % 2 ? r.g() % 100 : r.g() % 8;
             for (int i = 0; i < 128; i++) wq(B, i * 8, r.g() % 4 ? r.g() % 16 : r.g());
             const int passo = n > 0x28 ? (n + 1) >> 3 : 0;
             wq(B, 0x3f0, end_de(B + (passo + r.g() % (n - 2 * passo + 1)) * 8));
             wq(B, 0x3f8, end_de(B + n * 8));
         },
         [](char* B) { orig<void, u64*, u64*, u64*>(0x1401420f0)((u64*)B, (u64*)rq(B, 0x3f0), (u64*)rq(B, 0x3f8)); return 0; },
         [](char* B) {
             n_1401420f0((u64*)B, (u64*)rq(B, 0x3f0), (u64*)rq(B, 0x3f8));
             return 0;
         });
    caso("140143350", N, seed, 0x200,
         [](Rng& r, char* B) {
             for (int i = 0; i < 18; i++) {
                 wq(B, i * 16, (u64)((long long)(r.g() % 6) - 3));
                 wd(B, i * 16 + 8, (u32)((int)(r.g() % 4) - 2));
             }
             const int fundo = r.g() % 14;
             wd(B, 0x180, fundo);
             wd(B, 0x184, r.g() % (fundo ? fundo : 1));
         },
         [](char* B) { orig<void, char*, std::int64_t, std::int64_t, char*>(0x140143350)(B, rd(B, 0x184), rd(B, 0x180), B + 0x100); return 0; },
         [](char* B) { n_140143350(B, rd(B, 0x184), rd(B, 0x180), B + 0x100); return 0; });
    caso("14014a100", N, seed, 0x200,
         [](Rng& r, char* B) {
             for (int s = 0; s < 2; s++) {
                 char* h = B + s * 0x20;
                 char* d = B + 0x100 + s * 0x40;
                 wq(h, 0, end_de(d));
                 wq(h, 8, end_de(d + 4 * (r.g() % 8)));
                 wd(h, 0x18, r.g() % 5);
                 for (int i = 0; i < 8; i++) wd(d, i * 4, r.g() % 3);
             }
         },
         [](char* B) { return orig<u32, char*, char*>(0x14014a100)(B, B + 0x20); },
         [](char* B) { return n_14014a100(B, B + 0x20); });
    caso("14015ec80", N, seed, 0x200,
         [](Rng& r, char* B) {
             wq(B, 0, end_de(B + 0x100));
             wd(B, 8, r.g() % 256);
             wd(B, 0x20, r.g() % 160);
             wd(B, 0x24, r.g() % 120);
         },
         [](char* B) { return orig<u8, char*, u32, u32, const u8*>(0x14015ec80)(B, rd(B, 0x20), rd(B, 0x24), (u8*)B + 0x40); },
         [](char* B) { return n_14015ec80(B, rd(B, 0x20), rd(B, 0x24), (u8*)B + 0x40); });
    caso("1401686f0", N / 100, seed, 0x33000,
         [](Rng& r, char* B) {
             // cadeia estritamente decrescente idx -> ... -> 0
             const u32 idx = 1 + r.g() % 24;
             for (u32 k = 0; k <= 24; k++) {
                 char* p = B + k * 0x28;
                 const u32 m = k ? r.g() % k : 0;
                 wd(p, 0x158, m);
                 wb(p, 0x149, k && m >= 2 && r.g() % 3 == 0);
                 wb(p, 0x14a, r.g() % 2);
                 wd(p, 0x14c, m >= 2 ? r.g() % (m - 1) : 0);
             }
             wd(B, 0x32f00, idx);
         },
         [](char* B) { orig<void, char*, char*, u32>(0x1401686f0)(B, B + 0x32f10, rd(B, 0x32f00)); return 0; },
         [](char* B) { n_1401686f0(B, B + 0x32f10, rd(B, 0x32f00)); return 0; });
    caso("140176a70", N, seed, 0x400,
         [](Rng& r, char* B) {
             // árvore binária aleatória com cores aleatórias (raiz preta); x = folha vermelha nova
             const int n = 1 + r.g() % 20;
             auto no = [B](int i) { return B + 0x40 + i * 0x20; };
             for (int i = 0; i < n; i++) {
                 wq(no(i), 8, 0);
                 wq(no(i), 0x10, 0);
             }
             wq(B, 0, end_de(no(0)));
             wq(no(0), 0, 1);
             for (int i = 1; i < n; i++) {
                 char* c = no(0);
                 for (;;) {
                     const int lado = r.g() % 2 ? 8 : 0x10;
                     const u64 f = rq(c, lado);
                     if (f) {
                         c = ptr(f);
                         continue;
                     }
                     wq(c, lado, end_de(no(i)));
                     wq(no(i), 0, end_de(c) | (i + 1 < n && r.g() % 5 < 2 ? 1 : 0));
                     break;
                 }
             }
             wq(B, 0x20, end_de(no(n - 1)));
         },
         [](char* B) { orig<void, char*, u64>(0x140176a70)(B, rq(B, 0x20)); return 0; },
         [](char* B) { n_140176a70(B, rq(B, 0x20)); return 0; });
    caso("1401c0120", N / 16, seed, 0x1400,
         [](Rng& r, char* B) {
             const u32 sel = r.g() % 4;
             wd(B, 0, sel == 0 ? 624 : sel == 1 ? 1248 + r.g() % 3 : sel == 2 ? r.g() % 624 : 625 + r.g() % 623);
         },
         [](char* B) { return orig<u32, char*>(0x1401c0120)(B); },
         [](char* B) { return n_1401c0120(B); });
    C1(140363860, 0x200, n_140363860);
    caso("14037bf10", N / 4, seed, 0x800,
         [](Rng& r, char* B) {
             wq(B, 0, end_de(B + 0x80));
             for (int i = 0; i < 4; i++) {
                 char* e = B + 0x80 + i * 0x28;
                 char* lista = B + 0x140 + i * 8;
                 wd(e, 8, r.g() % 3 == 0);
                 wd(e, 0xc, r.g() % 2);
                 wq(e, 0x10, end_de(lista));
                 const int nn = r.g() % 3;
                 wq(lista, 0, nn ? end_de(B + 0x200 + i * 0x80) : 0);
                 for (int k = 0; k < nn; k++) {
                     char* no = B + 0x200 + i * 0x80 + k * 0x18;
                     char* item = B + 0x400 + (i * 2 + k) * 0x18;
                     wq(no, 0, end_de(item));
                     wq(no, 0x10, k + 1 < nn ? end_de(no + 0x18) : 0);
                     if (r.g() % 4 == 0) ww(item, 0x14, 0xfffd + r.g() % 3);
                 }
             }
             wd(B, 0x40, r.g() % 2);
             wd(B, 0x44, r.g() % 3);
             wd(B, 0x48, r.g() % 5);
             wd(B, 0x4c, r.w());
         },
         [](char* B) { orig<void, char*, u32, int, int, u32*, u32>(0x14037bf10)(B, rd(B, 0x40), (int)rd(B, 0x44), (int)rd(B, 0x48), (u32*)(B + 0x600), rd(B, 0x4c)); return 0; },
         [](char* B) { n_14037bf10(B, rd(B, 0x40), (int)rd(B, 0x44), (int)rd(B, 0x48), (u32*)(B + 0x600), rd(B, 0x4c)); return 0; });
    caso("1403a0820", N, seed, 0x200,
         [](Rng& r, char* B) {
             const std::uint16_t w = r.g() & 0x3fff;
             for (int s = 0; s < 2; s++) {
                 char* p = B + s * 0x40;
                 ww(p, 8, r.g() % 4 ? static_cast<std::uint16_t>((w & 0x0fff) | (r.g() % 4 << 12)) : r.g());
                 wq(p, 0x10, r.g() % 4);
                 for (int k = 0x18; k <= 0x28; k += 4) wd(p, k, r.g() % 6);
             }
         },
         [](char* B) { return orig<u32, char*, char*>(0x1403a0820)(B, B + 0x40); },
         [](char* B) { return n_1403a0820(B, B + 0x40); });
    caso("1404b8e40", N, seed, 0x200,
         [](Rng& r, char* B) {
             for (int s = 0; s < 2; s++) {
                 char* p = B + s * 0x40;
                 wd(p, 0, 2000 + r.g() % (r.g() % 4 ? 2 : 6));
                 wd(p, 4, r.g() % (r.g() % 4 ? 2 : 12));
                 wd(p, 8, 1 + r.g() % 28);
                 wd(p, 0x1c, r.g() % 7);
                 wd(p, 0x20, r.g() % (r.g() % 3 ? 30 : 366));
             }
             wq(B, 0x100, r.g() % 8 ? end_de(B + 0x120) : 0);
             wq(B, 0x108, r.g() % 8 ? end_de(B + 0x128) : 0);
         },
         [](char* B) { return orig<u32, char*, char*, char*, char*>(0x1404b8e40)(B, B + 0x40, ptr(rq(B, 0x100)), ptr(rq(B, 0x108))); },
         [](char* B) { return n_1404b8e40(B, B + 0x40, ptr(rq(B, 0x100)), ptr(rq(B, 0x108))); });
    caso("1404c9d30", N / 4, seed, 0xc00,
         [](Rng& r, char* B) {
             wd(B, 0x58, (u32)((int)(r.g() % 14) - 2));
             wq(B, 0x298, end_de(B + 0x600));
             wq(B, 0x2c0, end_de(B + 0x300));
             wq(B, 0x2c8, end_de(B + 0x480));
             for (int i = 0; i < 12; i++) wd(B, 0x300 + i * 0x1c, r.g() % 12);
         },
         [](char* B) { orig<void, char*>(0x1404c9d30)(B); return 0; },
         [](char* B) { n_1404c9d30(B); return 0; });
    caso("14092a510", N / 4, seed, 0x800,
         [](Rng& r, char* B) {
             // externo: n@0x80, buckets@0x88; cada nó externo tem {count@0x10, buckets@0x18}
             const u64 n = 1ull << (r.g() % 3);
             wq(B, 0x80, n);
             wq(B, 0x88, r.g() % 8 ? end_de(B + 0x100) : 0);
             for (u64 i = 0; i < n; i++) wq(B, 0x100 + i * 8, 0);
             for (int e = 0; e < 3; e++) {
                 char* no = B + 0x200 + e * 0x40;
                 const u32 k = r.g() % 4;
                 const u64 h = fmix(k) & (n - 1);
                 wq(no, 0, rq(B, 0x100 + h * 8));
                 wd(no, 8, k);
                 wq(B, 0x100 + h * 8, end_de(no));
                 const u64 m = 1ull << (r.g() % 3);
                 char* bk = B + 0x300 + e * 0x40;
                 wq(no, 0x10, m);
                 wq(no, 0x18, r.g() % 8 ? end_de(bk) : 0);
                 for (u64 i = 0; i < m; i++) wq(bk, i * 8, 0);
                 for (int f = 0; f < 3; f++) {
                     char* in = B + 0x400 + e * 0x80 + f * 0x20;
                     const u32 k2 = r.g() % 4;
                     const u64 h2 = fmix(k2) & (m - 1);
                     wq(in, 0, rq(bk, h2 * 8));
                     wd(in, 8, k2);
                     wq(bk, h2 * 8, end_de(in));
                 }
             }
             wd(B, 0x40, r.g() % 5);
             wd(B, 0x44, r.g() % 5);
         },
         [](char* B) { return orig<u64, char*, u32, u32>(0x14092a510)(B, rd(B, 0x40), rd(B, 0x44)); },
         [](char* B) { return n_14092a510(B, rd(B, 0x40), rd(B, 0x44)); });
    caso("1407d38c0", N, seed, 0x200,
         [](Rng& r, char* B) {
             const char* hex = "0123456789abcdefABCF:g";
             if (r.g() % 2) {
                 std::memcpy(B, "#[0x00000000]", 14);
                 for (int i = 4; i < 12; i++) B[i] = hex[r.g() % 22];
                 if (r.g() % 4 == 0) B[r.g() % 13] = "#[0x]:a"[r.g() % 7];
             } else {
                 const int n = r.g() % 24;
                 for (int i = 0; i < n; i++) B[i] = "aAzZ#[:x0\x81"[r.g() % 10];
                 B[n] = 0;
             }
             B[40] = 0;
         },
         [](char* B) { return orig<u32, const char*>(0x1407d38c0)(B); },
         [](char* B) { return n_1407d38c0(B); });
    caso("1409ef4d0", N, seed, 0x400,
         [](Rng& r, char* B) {
             const u32 n = 10 + r.g() % 40;
             const bool liso = r.g() % 2;
             for (int i = 0; i < 0x80; i++) {
                 B[i] = static_cast<char>(liso ? (r.g() % 64 == 0 ? 0x80 : 0) : r.g() % 2 * 0x90);
                 ww(B, 0x100 + 2 * i, r.g() % 48 == 0 ? (r.g() % 2 ? 0x8000 : 1) : 0);
             }
             wd(B, 0x300, r.g() % n);
             wd(B, 0x304, r.g() % n);
             wd(B, 0x308, n);
             wd(B, 0x30c, r.g() % 100);
         },
         [](char* B) { return orig<u8, u32, u32, const u8*, const char*, u32, u32*>(0x1409ef4d0)(rd(B, 0x300), rd(B, 0x304), (u8*)B, B + 0x100, rd(B, 0x308), (u32*)(B + 0x30c)); },
         [](char* B) { return n_1409ef4d0(rd(B, 0x300), rd(B, 0x304), (u8*)B, B + 0x100, rd(B, 0x308), (u32*)(B + 0x30c)); });
    {  // base64: in@0, out@0x100, tam@0x200, len@0x208
        caso("140a04390", N, seed, 0x400,
             [](Rng& r, char* B) {
                 const char* al = "ABCxyz019+/=-_\x81";
                 const int nl = r.g() % 8 ? 4 * (r.g() % 7) : r.g() % 24;
                 for (int i = 0; i < 32; i++) B[i] = al[r.g() % (r.g() % 8 ? 11 : 15)];
                 if (nl >= 4 && r.g() % 2) {
                     B[nl - 1] = '=';
                     if (r.g() % 2) B[nl - 2] = '=';
                 }
                 wq(B, 0x200, r.g() % 4 ? 64 : r.g() % 24);
                 wq(B, 0x208, nl);
             },
             [](char* B) { return orig<u8, u8*, u64*, const u8*, u64>(0x140a04390)((u8*)B + 0x100, (u64*)(B + 0x200), (u8*)B, rq(B, 0x208)); },
             [](char* B) { return n_140a04390((u8*)B + 0x100, (u64*)(B + 0x200), (u8*)B, rq(B, 0x208)); });
        caso("140a044b0", N, seed, 0x400,
             [](Rng& r, char* B) {
                 wq(B, 0x200, r.g() % 4 ? 64 : r.g() % 24);
                 wq(B, 0x208, r.g() % 24);
             },
             [](char* B) { return orig<u8, u8*, u64*, const u8*, u64>(0x140a044b0)((u8*)B + 0x100, (u64*)(B + 0x200), (u8*)B, rq(B, 0x208)); },
             [](char* B) { return n_140a044b0((u8*)B + 0x100, (u64*)(B + 0x200), (u8*)B, rq(B, 0x208)); });
    }
    caso("140a0db50", N, seed, 0x200,
         [](Rng& r, char* B) {
             const u32 c = r.g() % 4 == 0 ? r.g() % 0x110000 : r.g() % (r.g() % 2 ? 0x600 : 0x3000);
             wd(B, 0, c);
             wd(B, 4, r.g() % 16 ? c + r.g() % 48 : c - 1);
         },
         [](char* B) { return orig<u32, u32*, u32, u32*, u32*>(0x140a0db50)((u32*)B, rd(B, 4), (u32*)(B + 8), (u32*)(B + 0xc)); },
         [](char* B) { return n_140a0db50((u32*)B, rd(B, 4), (u32*)(B + 8), (u32*)(B + 0xc)); });
    caso("140a1fcc0", N, seed, 0x200,
         [](Rng& r, char* B) {
             const u8 cab[] = {0xa, 0xb, 0xc, 0xd, 0x85, 'a', 0xc2, 0xe2, 0xf0, 0xf8, 0xfc, 0xc0, 9, 0xe};
             for (int i = 0; i < 8; i++) B[i] = static_cast<char>(r.g() % 0x40 | 0x80);
             B[0] = static_cast<char>(r.g() % 8 ? cab[r.g() % 14] : r.g());
             const u32 k = r.g() % 4;
             if (k == 0) std::memcpy(B, "\xc2\x85", 2);
             if (k == 1) {
                 std::memcpy(B, "\xe2\x80\xa8", 3);
                 B[2] = static_cast<char>(0xa7 + r.g() % 4);
             }
             if (r.g() % 3 == 0) B[1] = 0xa;
             wd(B, 0x40, r.g() % 2 ? 2 : r.g() % 4);
             wq(B, 0x48, end_de(B + 1 + r.g() % 3));
             wd(B, 0x50, r.g() % 2);
         },
         [](char* B) { return orig<u32, const u8*, int, const u8*, u32*, int>(0x140a1fcc0)((u8*)B, (int)rd(B, 0x40), (u8*)rq(B, 0x48), (u32*)(B + 0x60), (int)rd(B, 0x50)); },
         [](char* B) { return n_140a1fcc0((u8*)B, (int)rd(B, 0x40), (u8*)rq(B, 0x48), (u32*)(B + 0x60), (int)rd(B, 0x50)); });
    caso("140a1d160", N / 4, seed, 0x600,
         [](Rng& r, char* B) {
             // md@0: ov@0x10, lcc@0x48, utf@0x68, start@0x98, end@0xa0; ref@0x100, eptr@0x200
             int na, nb;
             par_utf8(r, B + 0x200, B + 0x100, 1 + r.g() % 8, na, nb);
             wq(B, 0x10, end_de(B + 0xc0));
             wq(B, 0x48, end_de(B + 0x400));
             wd(B, 0x68, r.g() % 2);
             wq(B, 0x98, end_de(B + 0x80));
             wq(B, 0xa0, end_de(B + 0x200 + (r.g() % 4 ? na + 8 : r.g() % (na + 1))));
             wd(B, 0xc0, 0x80);
             wd(B, 0xc4, 0x80);
             for (int i = 0; i < 256; i++) B[0x400 + i] = static_cast<char>(r.g() % 8 ? (i | 0x20) : i);
             if (rd(B, 0x68) == 0 && r.g() % 2) std::memcpy(B + 0x200, B + 0x100, nb);
             wd(B, 0x300, r.g() % 8 ? (r.g() % 3 ? nb : r.g() % (nb + 1)) : 0u - r.g() % 3);
             wd(B, 0x304, r.g() % 4 != 0);
             wd(B, 0x308, r.g() % 2);
         },
         [](char* B) { return orig<u32, int, const u8*, int, char*, int>(0x140a1d160)((int)rd(B, 0x308), (u8*)B + 0x200, (int)rd(B, 0x300), B, (int)rd(B, 0x304)); },
         [](char* B) { return n_140a1d160((int)rd(B, 0x308), (u8*)B + 0x200, (int)rd(B, 0x300), B, (int)rd(B, 0x304)); });
    caso("140a1fe70", N, seed, 0x200,
         [](Rng& r, char* B) {
             const u8 al[] = {0xa, 0xb, 0xc, 0xd, 0x85, 'a', 0xc2, 0xe2, 0x80, 0xa8, 0xa9, 0xf0, 9, 0xe, 0xfc};
             for (int i = 0; i < 24; i++) B[i] = static_cast<char>(al[r.g() % 15]);
             B[0] = 'a';
             const int k = 2 + r.g() % 16;
             if (r.g() % 4 == 0) std::memcpy(B + k - 2, "\xc2\x85", 2);
             if (r.g() % 4 == 0 && k >= 3) {
                 std::memcpy(B + k - 3, "\xe2\x80\xa8", 3);
                 B[k - 1] = static_cast<char>(0xa7 + r.g() % 4);
             }
             wq(B, 0x40, end_de(B + k));
             wq(B, 0x48, end_de(B + r.g() % k));
             wd(B, 0x50, r.g() % 2 ? 2 : r.g() % 4);
             wd(B, 0x54, r.g() % 2);
         },
         [](char* B) { return orig<u32, const u8*, int, const u8*, u32*, int>(0x140a1fe70)((u8*)rq(B, 0x40), (int)rd(B, 0x50), (u8*)rq(B, 0x48), (u32*)(B + 0x60), (int)rd(B, 0x54)); },
         [](char* B) { return n_140a1fe70((u8*)rq(B, 0x40), (int)rd(B, 0x50), (u8*)rq(B, 0x48), (u32*)(B + 0x60), (int)rd(B, 0x54)); });
    caso("140a200b0", N, seed, 0x200,
         [](Rng& r, char* B) {
             const u8 cab[] = {'a', 0xc0, 0xc2, 0xdf, 0xe0, 0xe1, 0xed, 0xf0, 0xf4, 0xf5, 0xf8, 0xf9, 0xfc, 0xfd, 0xfe, 0xff, 0x80};
             const u8 cont[] = {0x80, 0x81, 0x87, 0x8f, 0x90, 0x9f, 0xa0, 0xbf, 'a', 0xc0};
             int n = 0;
             const int chars = r.g() % 5;
             for (int k = 0; k < chars && n < 40; k++) {
                 const u8 c = cab[r.g() % (r.g() % 4 ? 14 : 17)];
                 B[n++] = static_cast<char>(c);
                 const int ab = c >= 0xfc ? 5 : c >= 0xf8 ? 4 : c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : c >= 0xc0 ? 1 : 0;
                 for (int i = 0; i < ab; i++) B[n++] = static_cast<char>(cont[r.g() % (r.g() % 8 ? 8 : 10)]);
             }
             B[n] = 0;
             wd(B, 0x100, r.g() % 3 ? (r.g() % 3 ? n : (int)(r.g() % (n + 1))) : -1);
         },
         [](char* B) { return orig<u32, const u8*, int, u32*>(0x140a200b0)((u8*)B, (int)rd(B, 0x100), (u32*)(B + 0x110)); },
         [](char* B) { return n_140a200b0((u8*)B, (int)rd(B, 0x100), (u32*)(B + 0x110)); });
    caso("140a22d10", N, seed, 0x400,
         [](Rng& r, char* B) {
             const u32 utf = r.g() % 2;
             wd(B, 0x1ac, utf);
             wq(B, 0x78, end_de(B + 0x200));
             for (int i = 0; i < 256; i++) B[0x200 + i] = static_cast<char>(r.g() % 4 ? i ^ (1 << (r.g() % 8)) : (r.g() % 2 ? i ^ 0x20 : r.g()));
             u32 c = sorteia_cp(r);
             // utf + não-ASCII sem par de caixa faz a original girar p/ sempre: o chamador nunca faz isso
             if (utf && c > 0x7f && rd(reinterpret_cast<const char*>(ucd(c)), 4) == 0) c = r.g() % 2 ? 0xe9 : 0x3bc;
             if (utf) poe_utf8(B + 0x300, c);
             else wb(B, 0x300, r.g());
         },
         [](char* B) { return orig<u32, char*, const u8*>(0x140a22d10)(B, (u8*)B + 0x300); },
         [](char* B) { return n_140a22d10(B, (u8*)B + 0x300); });
    caso("140a36b50", N / 4, seed, 0x400,
         [](Rng& r, char* B) {
             int na, nb;
             par_utf8(r, B + 0x100, B + 0x200, r.g() % 8, na, nb);
             wq(B, 0x28, end_de(B + 0x200));
             wq(B, 0x18, end_de(B + 0x200 + (r.g() % 4 ? nb : r.g() % (nb + 1))));
             wq(B, 0x40, end_de(B + 0x100 + na));
         },
         [](char* B) { return orig<u64, const u8*, char*, const u8*>(0x140a36b50)((u8*)B + 0x100, B, (u8*)rq(B, 0x40)); },
         [](char* B) { return n_140a36b50((u8*)B + 0x100, B, (u8*)rq(B, 0x40)); });
    {  // ponteiros p/ nós de 0x88; bases em H@0x100 (+0x30 / +0x80); vetor em 0x200
        auto arm = [](Rng& r, char* B) {
            auto no = [B](int i) { return B + 0x400 + i * 0x88; };
            char* h0 = B + 0x100;
            wq(h0, 0x30, end_de(no(0)) - 136 * (r.g() % 3));
            wq(h0, 0x80, end_de(no(0)) - 136 * (r.g() % 6) + r.g() % 136);
            for (int i = 0; i < 12; i++) {
                wb(no(i), 0x34, r.g() % 2);
                wq(no(i), 0x40, end_de(h0));
                wq(no(i), 0x50, r.g() % 2 ? end_de(h0) : 0);
                wq(no(i), 0x20, end_de(h0));
            }
            for (int i = 0; i < 16; i++) wq(B, 0x200 + i * 8, end_de(no(r.g() % 12)));
        };
        caso("140ad3300", N / 4, seed, 0xc00,
             [arm](Rng& r, char* B) {
                 arm(r, B);
                 wq(B, 0, end_de(B + 0x200 + 8 * (1 + r.g() % 12)));
             },
             [](char* B) { orig<void, u64*, u64*>(0x140ad3300)((u64*)(B + 0x200), (u64*)rq(B, 0)); return 0; },
             [](char* B) { n_140ad3300((u64*)(B + 0x200), (u64*)rq(B, 0)); return 0; });
        caso("140ad3590", N / 4, seed, 0xc00,
             [arm](Rng& r, char* B) {
                 arm(r, B);
                 const u32 i = r.g() % 16;
                 wq(B, 0, i);
                 wq(B, 8, r.g() % 4 ? 0 : r.g() % (i + 1));
             },
             [](char* B) { orig<void, u64*, std::int64_t, std::int64_t, const u64*>(0x140ad3590)((u64*)(B + 0x200), rq(B, 8), rq(B, 0), (u64*)(B + 0x278)); return 0; },
             [](char* B) { n_140ad3590((u64*)(B + 0x200), rq(B, 8), rq(B, 0), (u64*)(B + 0x278)); return 0; });
    }
    caso("140582680", N, seed, 0x400,
         [](Rng& r, char* B) {
             wd(B, 0x114, r.g() % 7);
             wq(B, 0x120, end_de(B + 0x140));
             wq(B, 0x28, end_de(B + 0x280));
             for (int i = 0; i < 6; i++) {
                 wd(B, 0x140 + i * 36 + 0x20, r.g() % 4);
                 wd(B, 0x280 + i * 40, r.g() % 3 == 0);
             }
         },
         [](char* B) { return orig<u32, char*, char*, u32>(0x140582680)(B, B + 0x100, 1); },
         [](char* B) { return n_140582680(B, B + 0x100, 1); });
    {
        char* g = global_rw(0x14146a850ull, 0x201 * 4);
        auto hash_tab = [g] {
            u64 h = 0xcbf29ce484222325ull;
            for (int i = 0; i < 0x200 * 4; i += 8) h = (h ^ rq(g, i)) * 0x100000001b3ull;
            return h;
        };
        caso("14016d3b0", N / 16, seed, 0x40,
             [g](Rng& r, char*) {
                 for (int i = 0; i < 0x200 * 4; i += 8) wq(g, i, r.g());
             },
             [hash_tab](char*) { orig<void>(0x14016d3b0)(); return hash_tab(); },
             [hash_tab](char*) { n_14016d3b0(); return hash_tab(); });
    }
    {  // DState@0, bz_stream@0x1000, saída@0x1100, tt@0x2000 (256 entradas)
        auto arm = [](Rng& r, char* B) {
            wq(B, 0, end_de(B + 0x1000));
            wb(B, 0xc, "ab"[r.g() % 2]);
            wd(B, 0x10, r.g() % 4 ? r.g() % 6 : 1);
            wb(B, 0x14, r.g() % 2);
            wd(B, 0x18, r.g() % (r.g() % 2 ? 5 : 800));
            wd(B, 0x1c, r.g() % 4 ? r.g() % 512 : 510 + r.g() % 2);
            wd(B, 0x28, r.g() % 16 != 0);
            wd(B, 0x3c, r.g() % 256);
            wd(B, 0x40, "abab\x00"[r.g() % 4]);
            const u32 fim = r.g() % 40;
            wd(B, 0xfa50, fim);
            wd(B, 0x444, r.g() % 8 ? r.g() % (fim + 2) : fim + r.g() % 4);
            wq(B, 0xc50, end_de(B + 0x2000));
            const u32 alfa = 1 + r.g() % 3;
            for (int i = 0; i < 256; i++)
                wd(B, 0x2000 + 4 * i, ((r.g() % 256) << 8) | ("abc"[r.g() % alfa]));
            wq(B, 0x1018, end_de(B + 0x1100));
            wd(B, 0x1020, r.g() % (r.g() % 2 ? 6 : 200));
            wd(B, 0x1024, r.g() % 8 ? r.g() % 1000 : 0xffffffffu - r.g() % 8);
        };
        caso("1409e88b0", N / 64, seed, 0x10000, arm,
             [](char* B) { return orig<u8, char*>(0x1409e88b0)(B); },
             [](char* B) { return n_1409e88b0(B); });
    }
//@CASOS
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
    std::printf("\n=== F4BC int A: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

// F4BC runner — TIER B ENCADEADO int, frente C. Molde arena em f4b_arena.hpp.
// Auto-contido: edite SÓ este arquivo + o seu CSV docs/data/f4bc-int-c.csv.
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
//   uso: f4bc_int_c_runner <exe> [N]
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

// ---- arena grande (mesma semântica do roda(): buffer inteiro + retorno, estrito) ----
// Necessária p/ elementos de stride até 0x2e0 e campos em +0xc38.
constexpr int kG = 8192;
constexpr int G1 = 0x1000, G2 = 0x1800;

using u16 = std::uint16_t;
using i32 = std::int32_t;

inline u32 g32(const char* p, long off = 0) { u32 v; std::memcpy(&v, p + off, 4); return v; }
inline i32 gi32(const char* p, long off = 0) { i32 v; std::memcpy(&v, p + off, 4); return v; }
inline void p32(char* p, long off, u32 v) { std::memcpy(p + off, &v, 4); }
inline u16 g16(const char* p, long off = 0) { u16 v; std::memcpy(&v, p + off, 2); return v; }
inline void p16(char* p, long off, u16 v) { std::memcpy(p + off, &v, 2); }
inline u8 g8(const char* p, long off = 0) { return static_cast<u8>(p[off]); }
inline void p8(char* p, long off, u8 v) { p[off] = static_cast<char>(v); }
inline char* gp(const char* p, long off = 0) { char* v; std::memcpy(&v, p + off, 8); return v; }
inline void pp(char* p, long off, const void* v) { std::memcpy(p + off, &v, 8); }
inline void p64(char* p, long off, u64 v) { std::memcpy(p + off, &v, 8); }
inline u32 be24(const char* p) { return (static_cast<u32>(g8(p)) << 16) | (g8(p, 1) << 8) | g8(p, 2); }
inline u32 be32(const char* p) { return (be24(p) << 8) | g8(p, 3); }
inline void pbe32(char* p, u32 v) { p8(p, 0, v >> 24); p8(p, 1, v >> 16); p8(p, 2, v >> 8); p8(p, 3, v); }
inline u32 rnd(Rng& r, u32 n) { return static_cast<u32>(r.g() % n); }

// ATENÇÃO: original e reimpl rodam no MESMO endereço (w), restaurado entre as
// duas. O roda() do header copia base->mo/mn, e ponteiros gravados pelo setup
// continuam apontando p/ base: escrita via ponteiro não é comparada.
template <int K = kG, class Setup, class Orig, class Nossa>
void rodaG(const char* nome, long N, u64 seed, Setup setup, Orig o, Nossa nv) {
    Rng rng(seed);
    alignas(16) static char w[K], ini[K], res[K];
    long casos = 0, difs = 0;
    u64 x = seed * 0x9e3779b97f4a7c15ull | 1;
    for (long i = 0; i < N + N / 2; i++) {
        for (int k = 0; k < K; k += 8) {
            x ^= x << 13; x ^= x >> 7; x ^= x << 17;
            std::memcpy(w + k, &x, 8);
        }
        setup(rng, w);
        std::memcpy(ini, w, K);
        const u64 ro = o(w);
        std::memcpy(res, w, K);
        std::memcpy(w, ini, K);
        const u64 rn = nv(w);
        casos++;
        if (ro != rn || std::memcmp(res, w, K) != 0) {
            if (difs < 5) {
                int onde = -1;
                for (int k = 0; k < K; k++)
                    if (res[k] != w[k]) { onde = k; break; }
                std::printf("  DIF %s caso=%ld ret=%llu/%llu off=0x%x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            }
            difs++;
            g_total++;
        }
    }
    std::printf("%-16s casos=%ld difs=%ld %s\n", nome, casos, difs, difs == 0 ? "OK" : "XX");
}

// ---- reimpls portáveis (preencher) ----

// --- família "free-list sobre vetor de registros" (stride S, id em +D) ---
void lista_livre(char* o, long S, long D) {
    i32 b = gi32(o, 0x18);
    const i32 a = gi32(o, 0x14);
    if (a == b) return;
    if (a > b) { p32(o, 0x18, a); return; }
    if (a == -1) return;
    i32 n = gi32(o, 0x10);
    if (b < n) n = b;
    if (n > 0) {
        const char* v = gp(o);
        for (i32 i = 0; i < n; i++) {
            if (gi32(v, i * S + D) != i) { p32(o, 0x14, i); break; }
        }
    }
    i32 ult = gi32(o, 0x14);
    i32 e = ult + 1;
    if (e < n) {
        long ant = ult * S, cur = e * S;
        for (long k = static_cast<long>(n) - e; k != 0; k--) {
            char* v = gp(o);
            if (gi32(v, cur + D) != e) {
                p32(v, ant + D, e);
                ult = e;
                ant = cur;
            }
            e++;
            cur += S;
        }
    }
    i32 cap = gi32(o, 0xc);
    if (b < cap) cap = b;
    if (n < cap) {
        long ant = ult * S, cur = n * S;
        i32 c = n;
        for (long k = static_cast<long>(cap) - n; k != 0; k--) {
            char* v = gp(o);
            ult = c;
            p32(v, ant + D, c);
            ant = cur;
            cur += S;
            c++;
        }
    }
    const i32 total = gi32(o, 0xc);
    if (b < total) {
        i32 i = b;
        long off = b * S;
        do {
            if (gi32(gp(o), off + D) != i) {
                b = i;
                p32(gp(o), ult * S + D, i);
                break;
            }
            i++;
            off += S;
        } while (i < total);
    }
    char* v = gp(o);
    if (gi32(v, ult * S + D) != b) p32(v, ult * S + D, 0xffffffffu);
    p32(o, 0x18, g32(o, 0x14));
}

struct Lista { const char* nome; u64 va; long S, D; };
const Lista kListas[] = {
    {"lista_e48ca0", 0x140e48ca0, 0x1a0, 0}, {"lista_e48e10", 0x140e48e10, 0x58, 0},
    {"lista_e48f60", 0x140e48f60, 0x10, 0},  {"lista_e490b0", 0x140e490b0, 0xd0, 0},
    {"lista_e49220", 0x140e49220, 0x80, 0x68}, {"lista_e49390", 0x140e49390, 0xd0, 0x9c},
    {"lista_e49520", 0x140e49520, 0x40, 0},  {"lista_e49670", 0x140e49670, 0x120, 0},
    {"lista_e497e0", 0x140e497e0, 0x50, 0x20}, {"lista_e49950", 0x140e49950, 0x1c0, 0},
    {"lista_e49ac0", 0x140e49ac0, 0x2c0, 0}, {"lista_e49c30", 0x140e49c30, 0x2e0, 0},
    {"lista_e49da0", 0x140e49da0, 0x180, 0}, {"lista_e49f10", 0x140e49f10, 0x1e0, 0},
};

// --- IDCT inteira (colunas): aritmética mod 2^32, shift aritmético ---
inline u32 sar(u32 v, int n) { return static_cast<u32>(static_cast<i32>(v) >> n); }
inline u8 satura(u32 soma) {
    u32 v = sar(soma, 0x12);
    if (v > 0xff) v = sar(~v, 0x1f) & 0xff;
    return static_cast<u8>(v);
}
// e[k] parte par, q[k] parte ímpar: saída k = e+q, saída 7-k = e-q (passo 8 bytes).
void escreve8(char* out, const u32 e[4], const u32 q[4]) {
    for (int k = 0; k < 4; k++) {
        p8(out, k * 8, satura(e[k] + q[k] + 0x2020000u));
        p8(out, (7 - k) * 8, satura(e[k] - q[k] + 0x2020000u));
    }
}
// ímpar de 3 entradas (z2, z6) -> q0..q3
void impar26(u32 z2, u32 z6, u32 q[4]) {
    const u32 t = (z2 + z6) * 0x25a1u;
    const u32 c = t - z6 * 0x3ec5u;
    const u32 m = t - z2 * 0xc7cu;
    const u32 x2 = z2 * 0xffffe333u, x6 = z6 * 0xffffadfdu;
    q[0] = z2 * 0x300bu + m + x2;
    q[1] = z6 * 0x6254u + c + x6;
    q[2] = m + x6;
    q[3] = c + x2;
}
// ímpar de 4 entradas (z2=[0x20], z6, zA)
void impar26a(u32 z2, u32 z6, u32 zA, u32 q[4]) {
    const u32 x2 = z2 * 0xffffe333u;
    const u32 s = z2 + zA;
    const u32 t = (s + z6) * 0x25a1u;
    const u32 x = (z6 + zA) * 0xffffadfdu;
    const u32 c = t - z6 * 0x3ec5u;
    const u32 m = t - s * 0xc7cu;
    q[0] = z2 * 0x300bu + m + x2;
    q[1] = z6 * 0x6254u + c + x;
    q[2] = zA * 0x41b3u + m + x;
    q[3] = c + x2;
}

void idct3(char* out, const char* in) {  // ea45e0
    const u32 z4 = g32(in, 0x40), z2 = g32(in, 0x20), z0 = g32(in) << 13;
    const u32 a = z4 * 0x1151u, b = z4 * 0x187eu + a;
    const u32 e[4] = {z0 + b, z0 + a, z0 - a, z0 - b};
    const u32 t = z2 * 0x25a1u, s = t - z2 * 0xc7cu, x = z2 * 0xffffe333u;
    const u32 q[4] = {z2 * 0x300bu + s + x, t, s, x + t};
    escreve8(out, e, q);
}
void par4(u32 z0s, u32 z0d, u32 a, u32 b, u32 e[4]) {
    e[0] = z0s + b; e[1] = z0d + a; e[2] = z0d - a; e[3] = z0s - b;
}
void idct4(char* out, const char* in) {  // ea4770
    const u32 z4 = g32(in, 0x40), z0 = g32(in) << 13;
    const u32 a = z4 * 0x1151u, b = z4 * 0x187eu + a;
    u32 e[4], q[4];
    par4(z0, z0, a, b, e);
    impar26(g32(in, 0x20), g32(in, 0x60), q);
    escreve8(out, e, q);
}
void idct5(char* out, const char* in) {  // ea4930
    const u32 z4 = g32(in, 0x40), z8 = g32(in, 0x80), z0 = g32(in);
    const u32 a = z4 * 0x1151u, b = z4 * 0x187eu + a;
    u32 e[4], q[4];
    par4((z0 + z8) << 13, (z0 - z8) << 13, a, b, e);
    impar26(g32(in, 0x20), g32(in, 0x60), q);
    escreve8(out, e, q);
}
void idct6(char* out, const char* in) {  // ea4b00
    const u32 z4 = g32(in, 0x40), z8 = g32(in, 0x80), z0 = g32(in);
    const u32 a = z4 * 0x1151u, b = z4 * 0x187eu + a;
    u32 e[4], q[4];
    par4((z0 + z8) << 13, (z0 - z8) << 13, a, b, e);
    impar26a(g32(in, 0x20), g32(in, 0x60), g32(in, 0xa0), q);
    escreve8(out, e, q);
}
void idct7(char* out, const char* in) {  // ea4d00
    const u32 z4 = g32(in, 0x40), zC = g32(in, 0xc0), z8 = g32(in, 0x80), z0 = g32(in);
    const u32 s = (zC + z4) * 0x1151u;
    const u32 a = s - zC * 0x3b21u, b = z4 * 0x187eu + s;
    u32 e[4], q[4];
    par4((z0 + z8) << 13, (z0 - z8) << 13, a, b, e);
    impar26a(g32(in, 0x20), g32(in, 0x60), g32(in, 0xa0), q);
    escreve8(out, e, q);
}
void idct8(char* out, const char* in) {  // ea4f10
    const u32 z4 = g32(in, 0x40), zC = g32(in, 0xc0), z8 = g32(in, 0x80), z0 = g32(in);
    const u32 z2 = g32(in, 0x20), z6 = g32(in, 0x60), zA = g32(in, 0xa0), zE = g32(in, 0xe0);
    const u32 s = (zC + z4) * 0x1151u;
    const u32 a = s - zC * 0x3b21u, b = z4 * 0x187eu + s;
    u32 e[4], q[4];
    par4((z0 + z8) << 13, (z0 - z8) << 13, a, b, e);
    const u32 p = z2 + zA, r = z6 + zE;
    const u32 t = (p + r) * 0x25a1u;
    const u32 x2 = (z2 + zE) * 0xffffe333u;
    const u32 x6 = (z6 + zA) * 0xffffadfdu;
    const u32 c = t - r * 0x3ec5u;
    const u32 m = t - p * 0xc7cu;
    q[0] = z2 * 0x300bu + m + x2;
    q[1] = z6 * 0x6254u + c + x6;
    q[2] = zA * 0x41b3u + m + x6;
    q[3] = zE * 0x98eu + c + x2;
    escreve8(out, e, q);
}
void idct_w4(char* out, const char* in) {  // ea5130: entrada int16, saída int32
    auto w = [&](int k) { return static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(g16(in, k)))); };
    const u32 z0 = w(0) << 13, z2 = w(2), z4 = w(4), z6 = w(6);
    const u32 a = z4 * 0x1151u, b = z4 * 0x187eu + a;
    u32 e[4], q[4];
    par4(z0, z0, a, b, e);
    impar26(z2, z6, q);
    for (int k = 0; k < 4; k++) {
        p32(out, k * 4, sar(e[k] + q[k] + 0x400u, 0xb));
        p32(out, (7 - k) * 4, sar(e[k] - q[k] + 0x400u, 0xb));
    }
}

// --- buscas binárias em tabelas big-endian (cmap) ---
u64 busca11(char* t, u32 c) {  // dae600
    u32 lo = 0, hi = be32(t);
    char* v = t + 4;
    while (lo < hi) {
        const u32 mid = (hi + lo) >> 1;
        char* e = v + static_cast<u32>(mid * 11u);
        const u32 k = be24(e);
        if (c < k) hi = mid;
        else if (c <= k) return end_de(e + 3);
        else lo = mid + 1;
    }
    return 0;
}
u64 busca4(char* t, u32 c) {  // dae400
    u32 lo = 0, hi = be32(t);
    char* v = t + 4;
    while (lo < hi) {
        const u32 mid = (hi + lo) >> 1;
        char* e = v + static_cast<u32>(mid * 4u);
        const u32 k = be24(e);
        if (c < k) hi = mid;
        else if (c <= k + g8(e, 3)) return 1;
        else lo = mid + 1;
    }
    return 0;
}
u64 busca5(char* t, u32 c) {  // dae4a0
    u32 lo = 0, hi = be32(t);
    char* v = t + 4;
    while (lo < hi) {
        const u32 mid = (hi + lo) >> 1;
        char* e = v + static_cast<u32>(mid * 5u);
        const u32 k = be24(e);
        if (c < k) hi = mid;
        else if (c <= k) return static_cast<u16>(g8(e, 3) << 8) | g8(e, 4);
        else lo = mid + 1;
    }
    return 0;
}
// formato 12 (dae080) / 13 (dae300): próximo código com glifo != 0
void prox_grupo(char* o, bool fmt13) {
    u32 c = g32(o, 0x2c);
    if (c < 0xffffffffu) {
        u32 i = g32(o, 0x34);
        c++;
        const u32 n = g32(o, 0x38);
        if (i < n) {
            const char* tab = gp(o, 0x18);
            u32 off = i * 12u;
            do {
                const char* g = tab + off;
                const u32 ini = be32(g + 0x10), fim = be32(g + 0x14), gl = be32(g + 0x18);
                if (c < ini) c = ini;
                if (fmt13) {
                    if (c <= fim && gl != 0) {
                        p32(o, 0x2c, c); p32(o, 0x30, gl); p32(o, 0x34, i);
                        return;
                    }
                } else if (c <= fim) {
                    do {
                        const u32 v = gl - ini + c;
                        if (v != 0) {
                            p32(o, 0x2c, c); p32(o, 0x30, v); p32(o, 0x34, i);
                            return;
                        }
                        c++;
                    } while (c <= fim);
                }
                i++;
                off += 12;
            } while (i < n);
        }
    }
    p8(o, 0x28, 0);
}

// --- cópias com recorte (UTF-16 LE/BE e UTF-8) ---
void copia16(const char** src, const char* fim, char** dst, const char* dfim, bool be) {
    const char* s = *src;
    if (fim - s > static_cast<std::int64_t>((end_de(dfim) - end_de(*dst)) & ~1ull)) {
        if (!be) {
            if ((g8(fim, -1) & 0xf8) == 0xd8) fim -= 2;
        } else {
            if ((g8(fim, -2) & 0xf8) == 0xd8) fim -= 2;
        }
    }
    if (s == fim) return;
    do {
        char* d = *dst;
        if (d == dfim) break;
        const u16 v = be ? static_cast<u16>((g8(s) << 8) | g8(s, 1))
                         : static_cast<u16>((g8(s, 1) << 8) | g8(s));
        p16(d, 0, v);
        *dst += 2;
        s = *src + 2;
        *src = s;
    } while (s != fim);
}
void copia8(const char** src, const char* fim, char** dst, const char* dfim) {  // e8c7a0
    const char* s = *src;
    char* d = *dst;
    if (fim - s > dfim - d) {
        fim = s + (dfim - d);
        while (s < fim && (g8(fim, -1) & 0xc0) == 0x80) fim--;
    }
    while (s != fim) *d++ = *s++;
    *src = s;
    *dst = d;
}

// --- diversos ---
inline char* rnd_nulo(char* m) { return (g8(m, 0x10) & 0xf) == 0 ? nullptr : m; }
u64 hex4(char* obj, char** ref, u64 erro) {  // ebf9f0
    u32 v = 0;
    for (int n = 0; n < 4; n++) {
        char* st = *ref;
        const char* cur = gp(st);
        bool ruim = cur == gp(st, 0x10);
        if (!ruim) {
            const i32 c = static_cast<signed char>(*cur);
            v = (v << 4) + static_cast<u32>(c);
            if (static_cast<u8>(c - 0x30) <= 9) v += 0xffffffd0u;
            else if (static_cast<u8>(c - 0x41) <= 5) v += 0xffffffc9u;
            else if (static_cast<u8>(c - 0x61) <= 5) v += 0xffffffa9u;
            else ruim = true;
        }
        if (ruim) {
            p32(obj, 0x30, 8);
            p64(obj, 0x38, erro);
            return 0;
        }
        pp(st, 0, cur + 1);
    }
    return v;
}
u64 mapa_bin(const char* o, u32 c) {  // db2c60
    u32 hi = g32(o, 0x18), lo = 0;
    const char* t = gp(o, 0x20);
    if (hi != 0) do {
        const u32 mid = (hi + lo) >> 1;
        const u32 k = g32(t, mid * 8ull);
        if (c == k) return static_cast<u16>(g16(t, mid * 8ull + 4) + 1);
        if (c < k) hi = mid;
        else lo = mid + 1;
    } while (lo < hi);
    return 0;
}
u64 mapa_prox(const char* o, char* cod) {  // db2cc0
    const u32 n = g32(o, 0x18);
    const u32 c = g32(cod) + 1;
    const char* t = gp(o, 0x20);
    u32 lo = 0, hi = n, achou = 0;
    u16 val = 0;
    if (n != 0) do {
        const u32 mid = (hi + lo) >> 1;
        const u32 k = g32(t, mid * 8ull);
        if (c == k) {
            val = static_cast<u16>(g16(t, mid * 8ull + 4) + 1);
            p32(cod, 0, c);
            return val;
        }
        if (c < k) hi = mid;
        else lo = mid + 1;
    } while (lo < hi);
    if (lo < n) {
        achou = g32(t, lo * 8ull);
        val = static_cast<u16>(g16(t, lo * 8ull + 4) + 1);
    }
    p32(cod, 0, achou);
    return val;
}
void descarta_frente(char* o, u32 k) {  // db3850
    if (o == nullptr) return;
    const u32 n = g32(o, 0xc);
    if (n == 0 || k == 0) return;
    if (k >= n) { p32(o, 0xc, 0); return; }
    u32 i = k;
    do {
        char* v = gp(o);
        const u32 dst = i - k;
        const u32 orig = i;
        i++;
        p64(v, dst * 8ull, rq(v, static_cast<int>(orig * 8u)));
    } while (i < g32(o, 0xc));
    p32(o, 0xc, g32(o, 0xc) - k);
}
void espalha(char* o, u32 lado) {  // da5740
    const char* x = gp(o, 0x20);
    const char* reg = gp(o, 0x8);
    char* r10 = gp(x, 0x8);
    char* rbx = gp(x, 0x10);
    if (g32(o) == 0) return;
    reg += 0x38;
    u32 i = 0;
    do {
        const u32 v = g32(reg);
        p32(r10, i * 8ull + (lado != 0 ? 4 : 0), v);
        if (g8(reg, -0x1c) & 0x10) p8(rbx, i, g8(rbx, i) | (lado == 0 ? 0x20 : 0x40));
        reg += 0x40;
        i++;
    } while (i < g32(o));
}
void desliga(char* dono, char* no) {  // e508f0
    char* x = gp(no, 0x28);
    if (no == gp(x, 0x8)) {
        char* v = gp(no, 0x20);
        if (v != nullptr && gp(v, 0x28) == x) pp(x, 0x8, v);
        else p64(x, 0x8, 0);
    }
    char* ant = gp(no, 0x18);
    if (ant != nullptr) pp(ant, 0x20, gp(no, 0x20));
    char* seg = gp(no, 0x20);
    if (seg != nullptr) pp(seg, 0x18, gp(no, 0x18));
    if (no == gp(dono, 0xc38)) pp(dono, 0xc38, gp(no, 0x20));
    p64(no, 0x18, 0);
    p64(no, 0x20, 0);
    p64(no, 0x28, 0);
}
u64 ctor_eccff0(char* o) {
    for (long b : {0x00l, 0x20l}) {
        p64(o, b, 8); p64(o, b + 0x10, 0); p64(o, b + 8, 0); p32(o, b + 0x18, 0x3f800000);
    }
    return end_de(o);
}
u64 ctor_eb2ae0(char* o) {
    p64(o, 0, 0); p64(o, 8, 0); p64(o, 0x10, 0);
    for (long b : {0x18l, 0x38l}) {
        p64(o, b, 8); p64(o, b + 0x10, 0); p64(o, b + 8, 0); p32(o, b + 0x18, 0x3f800000);
    }
    p32(o, 0x58, 0);
    return end_de(o);
}
u64 ctor_ed1da0(char* o) {
    ctor_eccff0(o);
    char* l = o + 0x40;
    p64(l, 0, 0); pp(l, 8, l); pp(l, 0x10, l); p64(l, 0x18, 0);
    return end_de(o);
}
u64 ctor_ebe390(char* o) {
    p64(o, 0, 0); p32(o, 8, 0xffffffffu); p64(o, 0x18, 0);
    pp(o, 0x10, o + 0x28);
    p64(o, 0x20, 0x800000000000000full);
    p8(o, 0x28, 0); p16(o, 0x38, 0); p64(o, 0x48, 0);
    pp(o, 0x40, o + 0x58);
    p64(o, 0x50, 0x800000000000000full);
    p8(o, 0x58, 0); p32(o, 0x68, 0);
    return end_de(o);
}
void vtbl_e78c60(char* o) {
    p64(o, 0xa0, 0x141204738ull);
    p64(o, 0, 0x141204738ull);
}

// --- lote 2 ---
inline u32 meio(u32 v) { return static_cast<u32>(static_cast<i32>(v) / 2); }  // cdq; sub; sar 1

u64 busca_flag(const char* o, char* cod) {  // da2840
    const u32 c = g32(cod) + 1;
    const u32 n = g32(o, 0x18);
    u32 lo = 0, hi = n, alt = 0;
    if (n != 0) {
        const char* t = gp(o, 0x20);
        do {
            const u32 mid = ((hi - lo) >> 1) + lo;
            const u32 k = g32(t, mid * 8ull);
            if (k == c) {
                const u32 v = g32(t, mid * 8ull + 4);
                p32(cod, 0, c);
                return v;
            }
            const u32 kk = k & 0x7fffffffu;
            if (kk == c) alt = g32(t, mid * 8ull + 4);
            if (kk >= c) hi = mid;
            else lo = mid + 1;
        } while (lo < hi);
    }
    if (alt != 0) { p32(cod, 0, c); return alt; }
    if (lo >= g32(o, 0x18)) { p32(cod, 0, 0); return alt; }
    const char* t = gp(o, 0x20);
    const u32 v = g32(t, lo * 8ull + 4);
    p32(cod, 0, g32(t, lo * 8ull) & 0x7fffffffu);
    return v;
}
void marca_nome(const char* s, u32 v, char* vals, char* flags) {  // da2af0
    static const char* const nomes[10] = {"Delta", "Omega", "fraction", "hyphen", "macron", "mu",
                                          "periodcentered", "space", "Tcommaaccent", "tcommaaccent"};
    for (int i = 0; i < 10; i++) {
        if (std::strcmp(nomes[i], s) == 0) {
            if (g32(flags, i * 4) == 0) { p32(flags, i * 4, 1); p32(vals, i * 4, v); }
            return;
        }
    }
}
void zonas(char* o, u32 pos, u32 alt, char* out) {  // da4290
    p32(out, 0, 0);
    char* e = o + 4;
    u32 n = g32(o);
    const u32 estrito_ = g8(o, 0x820);
    if (n != 0) {
        const u32 folga = g32(o, 0x81c);
        do {
            const u32 d = pos - g32(e, 0xc);
            if (static_cast<i32>(d) < static_cast<i32>(0u - folga)) break;
            if (static_cast<i32>(pos) <= static_cast<i32>(g32(e, 8) + folga)) {
                if (estrito_ != 0 || static_cast<i32>(d) <= gi32(o, 0x818)) {
                    p32(out, 0, 1);
                    p32(out, 4, g32(e, 0x10));
                }
                break;
            }
            e += 0x20;
        } while (--n != 0);
    }
    u32 m = g32(o, 0x204);
    char* f = o + 0x1e8 + static_cast<u64>(m) * 0x20;
    if (m != 0) {
        const u32 folga = g32(o, 0x81c);
        do {
            const u32 d = g32(f, 8) - alt;
            if (static_cast<i32>(d) < static_cast<i32>(0u - folga)) break;
            if (static_cast<i32>(alt) >= static_cast<i32>(g32(f, 0xc) - folga)) {
                if (estrito_ != 0 || static_cast<i32>(d) < gi32(o, 0x818)) {
                    p32(out, 0, g32(out) | 2);
                    p32(out, 8, g32(f, 0x10));
                }
                break;
            }
            f -= 0x20;
        } while (--m != 0);
    }
}
void filtro_floor(char* o) {  // da8560 (sar: arredonda p/ baixo)
    auto g = [&](int k) { return g32(o, k); };
    auto w = [&](int k, u32 v) { p32(o, k, v); };
    u32 r8 = g(0x18), edx = g(0x10);
    const u32 r11 = g(8);
    u32 r9 = g(0);
    w(0x30, r8);
    u32 r10 = r8 + 1;
    r8 = g(4);
    u32 eax = sar(edx + 1 + r11, 1);
    r9 = sar(r9 + 1 + r11, 1);
    r10 += edx;
    edx = g(0x1c);
    r8 += 1;
    w(8, r9);
    r10 = sar(r10, 1);
    w(0x28, r10);
    u32 ecx = r9 + 1 + eax;
    w(0x34, edx);
    ecx = sar(ecx, 1);
    r10 += 1;
    eax += r10;
    w(0x10, ecx);
    r10 = g(0xc);
    ecx += 1;
    eax = sar(eax, 1);
    r8 += r10;
    w(0x20, eax);
    eax += ecx;
    ecx = g(0x14);
    eax = sar(eax, 1);
    w(0x18, eax);
    r8 = sar(r8, 1);
    eax = ecx + 1;
    w(0xc, r8);
    eax += r10;
    r9 = ecx + 1;
    eax = sar(eax, 1);
    r9 = sar(r9 + edx, 1);
    w(0x2c, r9);
    ecx = eax + 1;
    eax += 1;
    eax += r9;
    ecx += r8;
    eax = sar(eax, 1);
    w(0x24, eax);
    eax += 1;
    ecx = sar(ecx, 1);
    eax += ecx;
    w(0x14, ecx);
    eax = sar(eax, 1);
    w(0x1c, eax);
}
void filtro_trunc(char* o) {  // db21a0 (divisão truncada)
    auto g = [&](int k) { return g32(o, k); };
    auto w = [&](int k, u32 v) { p32(o, k, v); };
    u32 r11 = g(8), r9 = g(0x18), r10 = g(0x10);
    u32 eax = g(0) + r11;
    w(0x30, r9);
    eax = meio(eax);
    w(8, eax);
    u32 r8 = eax;
    eax = meio(r9 + r10);
    w(0x28, eax);
    r9 = eax;
    eax = r10 + r11;
    r11 = g(0xc);
    r10 = g(0x14);
    eax = meio(eax);
    u32 ecx = eax;
    eax = meio(eax + r8);
    r8 = eax;
    w(0x10, eax);
    eax = r9 + ecx;
    ecx = g(0x1c);
    w(0x34, ecx);
    eax = meio(eax);
    w(0x20, eax);
    w(0x18, meio(eax + r8));
    eax = meio(g(4) + r11);
    r8 = eax;
    w(0xc, eax);
    eax = meio(ecx + r10);
    w(0x2c, eax);
    r9 = eax;
    eax = meio(r10 + r11);
    ecx = eax;
    eax = meio(eax + r8);
    w(0x14, eax);
    r8 = eax;
    eax = meio(r9 + ecx);
    w(0x24, eax);
    w(0x1c, meio(eax + r8));
}
u64 le_registro(char* o, char** cursor, const char* fim, u8 longo) {  // db0840
    const char* p = *cursor;
    char* out = gp(o, 0x18);
    const char* q = p + 5;
    if (end_de(q) > end_de(fim)) return 6;
    for (int i = 0; i < 5; i++) out[i] = p[i];
    if (longo != 0) {
        const char* r = q + 3;
        if (end_de(r) > end_de(fim)) return 6;
        for (int i = 0; i < 3; i++) out[5 + i] = q[i];
        q = r;
    }
    p8(o, 0x20, 1);
    *cursor = const_cast<char*>(q);
    return 0;
}
u64 junta(char* o, u8 sep, char* n_out) {  // db37a0
    u32 pos = 0;
    p32(n_out, 0, 0);
    if (o == nullptr || g32(o, 0xc) == 0) return 0;
    u32 i = 0;
    char* dst = gp(gp(o));
    do {
        const char* s = gp(gp(o), i * 8ull);
        u8 c = g8(s);
        while (c != 0) {
            p8(dst, pos, c);
            s++;
            c = g8(s);
            pos++;
        }
        i++;
        if (i >= g32(o, 0xc)) break;
        p8(dst, pos, sep);
        pos++;
    } while (i < g32(o, 0xc));
    if (end_de(dst) != 0x1411d41d8ull) p8(dst, pos, 0);
    p32(n_out, 0, pos);
    return end_de(dst);
}
u64 hash_nome(const char* s, const char* tab) {  // db5d40
    const u8 c0 = g8(s);
    u32 h = 0;
    char* const vec = gp(tab, 0x10);
    for (const char* p = s; *p != 0; p++)
        h = h * 0x1fu + static_cast<u32>(static_cast<i32>(static_cast<signed char>(*p)));
    const u32 n = g32(tab, 4);
    char* slot = vec + static_cast<u64>(h % n) * 8;
    while (gp(slot) != nullptr) {
        const char* txt = gp(gp(slot));
        if (g8(txt) == c0 && std::strcmp(txt, s) == 0) break;
        slot -= 8;
        if (end_de(slot) < end_de(vec)) slot = vec + static_cast<std::int64_t>(static_cast<i32>(n - 1)) * 8;
    }
    return end_de(slot);
}
void inverte_planos(char* d, const char* s) {  // dc1b00
    p32(d, 0, g32(s));
    for (int b : {0x00, 0x18, 0x30}) {
        if (b != 0) p32(d, b, g32(s, b));
        const u32 h = g32(s, b + 4);
        p32(d, b + 4, h);
        const u32 passo = 0u - g32(s, b + 8);
        p32(d, b + 8, passo);
        const std::int64_t m = static_cast<std::int64_t>(static_cast<i32>(1u - h)) *
                               static_cast<std::int64_t>(static_cast<i32>(passo));
        p64(d, b + 0x10, static_cast<u64>(m) + rq(s, b + 0x10));
    }
}
u64 espia_bits(char* o, i32 quer) {  // dc2f90
    u32 n = g32(o, 0x18), buf = g32(o);
    const char* cur = gp(o, 8);
    const char* fim = gp(o, 0x10);
    if (static_cast<i32>(n) <= 0x18) {
        u32 desl = 0x20u - n;
        do {
            if (end_de(cur) >= end_de(fim)) break;
            u32 v = g8(cur);
            desl -= 8;
            v <<= (desl & 31);
            n += 8;
            buf |= v;
            cur++;
        } while (static_cast<i32>(n) <= 0x18);
    }
    pp(o, 8, cur);
    if (quer > static_cast<i32>(n)) {
        if (end_de(cur) >= end_de(fim)) {
            p32(o, 0x1c, 1);
            p32(o, 0x18, 0x40000000);
            return buf;
        }
        const u32 v = g8(cur) >> (n & 7);
        p32(o, 0x18, n);
        return v | buf;
    }
    p32(o, 0x18, n);
    return buf;
}
u64 huffman(char* o, const char* no) {  // dc30f0
    u8 bits = g8(no);
    if (bits != 0) {
        u32 n = g32(o, 0x18);
        do {
            u32 buf = g32(o);
            const u32 quer = bits;
            if (static_cast<i32>(quer) > static_cast<i32>(n)) {
                const char* cur = gp(o, 8);
                const char* fim = gp(o, 0x10);
                if (end_de(cur) >= end_de(fim)) {
                    n = 0x40000000;
                } else {
                    while (static_cast<i32>(n) <= 0x18) {
                        u32 v = g8(cur);
                        n += 8;
                        cur++;
                        v <<= ((0x20u - n) & 31);
                        buf |= v;
                        if (end_de(cur) >= end_de(fim)) { n = 0x40000000; break; }
                    }
                }
                pp(o, 8, cur);
                if (static_cast<i32>(quer) > static_cast<i32>(n)) buf |= static_cast<u32>(g8(cur)) >> (n & 7);
                p32(o, 0x18, n);
                p32(o, 0, buf);
            }
            const u32 idx = buf >> ((0x20u - quer) & 31);
            no = gp(no, static_cast<std::int64_t>(static_cast<i32>(idx)) * 8 + 8);
            const u8 usa = g8(no, 2);
            buf <<= (usa & 31);
            n -= usa;
            p32(o, 0, buf);
            p32(o, 0x18, n);
            bits = g8(no);
        } while (bits != 0);
    }
    return g8(no, 1);
}
u64 avanca_linhas(char* o, char* out) {  // dc7bc0
    i32 idx = gi32(o, 0x28);
    if (idx <= -1 || idx >= gi32(o, 0x24)) return 0;
    if (out == nullptr) return static_cast<u32>(g32(o, 0x24) - g32(o, 0x28));
    const char* info = gp(o, 8);
    for (i32 i = 0; i < gi32(info, 4); i++) {
        const std::int64_t k = gi32(o, 0x28);
        const u64 base = rq(gp(o, 0x10), i * 8);
        p64(gp(o, 0x18), static_cast<long>(i) * 8, base + static_cast<u64>(k * 4));
    }
    p64(out, 0, rq(o, 0x18));
    return static_cast<u32>(g32(o, 0x24) - g32(o, 0x28));
}
u64 ocupado(const char* o) {  // dd1db0
    const char* p = gp(gp(o, 0x78));
    const std::int64_t sel = gi32(o, 0x38);
    u32 r8 = g32(o, 0x40), r10 = r8;
    const char* v = gp(gp(o, 8), 0x20);
    auto q4 = [&](std::int64_t i) { return static_cast<u32>(gi32(v, i * 4) / 4); };
    u32 eax = q4(sel);
    r10 -= eax;
    r8 += eax;
    if (static_cast<u32>(sel) != 0) {
        r10 += 0u - q4(gi32(o, 0x34));
        eax = q4(gi32(o, 0x3c));
    } else {
        eax = q4(0);
        r10 -= eax;
    }
    const i32 lim = gi32(p, 0x100);
    eax += r8;
    const i32 ini = static_cast<i32>(r10), fim = static_cast<i32>(eax);
    if (!(lim < ini) && lim < fim) return 1;
    const i32 passo = gi32(p, 8);
    const i32 b = fim / passo;
    const i32 a = ini / passo;
    if (a >= b) return 0;
    const char* arr = gp(p, 0xf0);
    for (std::int64_t i = a; i < b; i++)
        if (g32(arr, i * 4) != 0) return 1;
    return 0;
}
inline u64 mistura(u64 k) {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}
u64 contem_par(const char* o, const char* key) {  // df1350
    const char* b = gp(o, 8);
    if (b == nullptr) return 0;
    const u64 x = rq(key, 0x18), y = rq(key, 0x20);
    const u64 h1 = mistura(x) + 0x9e3779b9ull;
    u64 h = mistura(y) + (h1 >> 2);
    h += 0x9e3779b9ull;
    h += h1 << 6;
    h ^= h1;
    h &= rq(o, 0) - 1;
    for (const char* n = gp(b, static_cast<std::int64_t>(h) * 8); n != nullptr; n = gp(n))
        if (x == rq(n, 0x20) && y == rq(n, 0x28)) return 1;
    return 0;
}
u64 acha_u32(char* o, char* it, const char* key) {  // ed5660
    char* b = gp(o, 8);
    if (b == nullptr) {
        const u64 f = rq(o, 0) << 3;
        p64(it, 8, f);
        p64(it, 0x10, f);
        p64(it, 0, 0);
        return end_de(it);
    }
    const u32 k = g32(key, 0x18);
    const u64 n = rq(o, 0);
    u64 x = static_cast<u64>(k) * 0xff51afd7ed558ccdull;
    u64 y = (x >> 33) ^ x;
    y *= 0xc4ceb9fe1a85ec53ull;
    u64 h = (y >> 33) ^ y;
    h += 0x9e3779b9ull;
    h &= n - 1;
    char* slot = b + h * 8;
    char* ant = slot;
    char* cur = gp(slot);
    while (cur != nullptr && k != g32(cur, 0x20)) {
        ant = cur;
        cur = gp(cur);
    }
    cur = gp(ant);
    if (cur == nullptr) slot = b + n * 8;
    pp(it, 0, cur);
    pp(it, 0x10, b + n * 8);
    pp(it, 8, slot);
    return end_de(it);
}
inline u8 satura_cor(u32 v) {
    i32 x = static_cast<i32>(v);
    if (v > 0xff) x = x < 0 ? 0 : (x > 0xff ? 0xff : x);
    return static_cast<u8>(x);
}
void rgb_ycc(char* out, const char* in, u32 n) {  // e99620
    if (n == 0) return;
    do {
        const u32 r = g8(in, 0), b = g8(in, 2), g = g8(in, 1);
        const u32 y = r * 0x4c8bu + b * 0x1d2fu + (g * 0x9646u + 0x8000u);
        const u32 m = g * 0x54cdu;
        p8(out, 0, static_cast<u8>(y >> 16));
        u32 cb = ((b + 1) << 15) - m;
        cb -= r * 0x2b33u;
        cb = sar(cb, 16) - 0xffffff80u;
        p8(out, 1, satura_cor(cb));
        u32 cr = ((r + 1) << 15) - g * 0x6b2fu;
        cr -= b * 0x14d1u;
        cr = sar(cr, 16) - 0xffffff80u;
        p8(out, 2, satura_cor(cr));
        in += 3;
        out += 3;
    } while (--n != 0);
}
void utf8_16(const char* tab, const char** src, const char* fim, char** dst, const char* dfim) {  // e8c820
    const char* s = *src;
    char* d = *dst;
    if (s != fim) {
        do {
            if (d == dfim) break;
            const u8 b = g8(s);
            char* d2 = d + 2;
            const u32 t = static_cast<u32>(g8(tab, b + 0x90)) - 5;
            const u32 sb = static_cast<u32>(static_cast<i32>(static_cast<signed char>(b)));
            auto sx = [&](int k) { return static_cast<u32>(static_cast<i32>(static_cast<signed char>(s[k]))); };
            if (t == 2) {
                if (d2 == dfim) break;
                u32 v = ((sb & 7) << 6) | (sx(1) & 0x3f);
                v = (v << 6) | (sx(2) & 0x3f);
                v = (v << 6) | (sx(3) & 0x3f);
                v -= 0x10000;
                const u16 lo = static_cast<u16>((v & 0x3ff) | 0xdc00);
                const u16 hi = static_cast<u16>((v >> 10) | 0xd800);
                p16(d2, 0, lo);
                p16(d, 0, hi);
                d += 4;
                s += 4;
            } else {
                u32 passo;
                if (t == 0) {
                    const u16 v = static_cast<u16>(static_cast<u16>((b & 0x1f) << 6) | (g8(s, 1) & 0x3f));
                    p16(d, 0, v);
                    passo = 2;
                } else if (t == 1) {
                    u16 v = static_cast<u16>((g8(s, 1) & 0x3f) | static_cast<u16>(sb << 6));
                    const u16 c2 = g8(s, 2) & 0x3f;
                    v = static_cast<u16>(static_cast<u16>(v << 6) | c2);
                    p16(d, 0, v);
                    passo = 3;
                } else {
                    p16(d, 0, static_cast<u16>(sb));
                    passo = 1;
                }
                d = d2;
                s += passo;
            }
        } while (s != fim);
    }
    *src = s;
    *dst = d;
}
u64 quebra76(const char* in, i32 len, char* out, char* cap, u8 flags) {  // eba110
    if (cap == nullptr) return 0;
    u32 n = 0, col = 9;
    for (i32 i = 0; i < len;) {
        if (col == 0x3e5) {
            n += 2;
            if (n > g32(cap)) return 0;
            p16(out, 0, 0x0a0d);
            col = 0xffffffffu;
            out += 2;
            if (flags & 8) {
                n++;
                if (n > g32(cap)) return 0;
                p8(out, 0, 9);
                out++;
                col = 0;
            }
        }
        const u8 c = g8(in);
        if (c == 0x0a && i > 0 && g8(in, -1) == 0x0d) col = 0xffffffffu;
        n++;
        if (n > g32(cap)) return 0;
        p8(out, 0, c);
        in++;
        out++;
        i++;
        col++;
    }
    p32(cap, 0, n);
    return 1;
}
u64 quebra_virgula(const char* in, i32 len, char* out, char* cap) {  // eba1e0
    if (cap == nullptr) return 0;
    u32 total = 0;
    i32 i = 0;
    if (len > 0) {
        for (;;) {
            const u8 c = g8(in);
            const u32 max = g32(cap);
            u32 soma;
            if (c == 0x2c) {
                if (total + 4 > max) return 0;
                i++;
                p8(out, 0, c);
                in++;
                const i32 prox = i + 1;
                if (prox <= len && g8(in) == 0x20) {
                    in++;
                    i = prox;
                }
                p16(out, 1, 0x0a0d);
                out += 3;
                p8(out, 0, 9);
                soma = 4;
            } else {
                if (total + 1 > max) return 0;
                in++;
                p8(out, 0, c);
                i++;
                soma = 1;
            }
            total += soma;
            if (i >= len) break;
            out++;
        }
    }
    p32(cap, 0, total);
    return 1;
}
u64 ogg_pacote(char* o, char* pac, u32 avanca) {  // db99b0
    i32 i = gi32(o, 0x34);
    if (!(gi32(o, 0x30) > i)) return 0;
    const char* lac = gp(o, 0x18) + static_cast<std::int64_t>(i) * 4;
    const u32 v = g32(lac);
    if (v & 0x400) {
        p64(o, 0x168, rq(o, 0x168) + 1);
        p32(o, 0x34, static_cast<u32>(i) + 1);
        return 0xffffffffu;
    }
    if (pac == nullptr && avanca == 0) return 1;
    u32 eos = v & 0x200;
    u32 tam = v & 0xff;
    const u32 bos = v & 0x100;
    if (tam == 0xff) {
        for (;;) {
            lac += 4;
            const u32 w = g32(lac);
            i++;
            const u32 c = w & 0xff;
            if (w & 0x200) eos = 0x200;
            tam += c;
            if (c != 0xff) break;
        }
    }
    if (pac != nullptr) {
        p32(pac, 0x10, eos);
        p32(pac, 0xc, bos);
        p64(pac, 0, static_cast<u64>(static_cast<std::int64_t>(gi32(o, 0x10))) + rq(o, 0));
        p64(pac, 0x20, rq(o, 0x168));
        p64(pac, 0x18, rq(gp(o, 0x20), static_cast<std::int64_t>(i) * 8));
        p32(pac, 8, tam);
    }
    if (avanca != 0) {
        p32(o, 0x10, g32(o, 0x10) + tam);
        p32(o, 0x34, static_cast<u32>(i) + 1);
        p64(o, 0x168, rq(o, 0x168) + 1);
    }
    return 1;
}
void ogg_crc(char* o) {  // db9ad0
    static u32 tab[256];
    if (tab[1] == 0) {
        for (u32 i = 0; i < 256; i++) {
            u32 c = i << 24;
            for (int k = 0; k < 8; k++) c = (c & 0x80000000u) ? (c << 1) ^ 0x04c11db7u : c << 1;
            tab[i] = c;
        }
    }
    if (o == nullptr) return;
    u32 crc = 0;
    for (int k = 0x16; k <= 0x19; k++) p8(gp(o), k, 0);
    const std::int64_t nh = gi32(o, 8);
    if (nh > 0) {
        const char* h = gp(o);
        for (std::int64_t i = 0; i < nh; i++) crc = (crc << 8) ^ tab[g8(h, i) ^ (crc >> 24)];
    }
    const std::int64_t nb = gi32(o, 0x18);
    if (nb > 0) {
        const char* c = gp(o, 0x10);
        for (std::int64_t i = 0; i < nb; i++) crc = (crc << 8) ^ tab[g8(c, i) ^ (crc >> 24)];
    }
    for (int k = 0; k < 4; k++) p8(gp(o), 0x16 + k, static_cast<u8>(crc >> (8 * k)));
}

void run2(long N, u64 seed) {
    auto va = [](u64 v) { return ar.at(v); };
    {
        using F = u64(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140da2840));
        rodaG("busca_da2840", N, seed,
              [](Rng& r, char* m) {
                  const u32 n = rnd(r, 20);
                  p32(m, 0x18, n);
                  pp(m, 0x20, m + 0x100);
                  u32 k = rnd(r, 8);
                  for (u32 i = 0; i < n; i++) {
                      p32(m, 0x100 + 8 * i, k | (rnd(r, 3) == 0 ? 0x80000000u : 0));
                      if (rnd(r, 6) == 0) p32(m, 0x104 + 8 * i, 0);
                      k += rnd(r, 4);
                  }
                  p32(m, 0x80, rnd(r, 60));
              },
              [&](char* m) { return f(m, m + 0x80) & 0xffffffffu; },
              [&](char* m) { return busca_flag(m, m + 0x80); });
    }
    {
        using F = void(MS*)(char*, u32, char*, char*);
        auto f = reinterpret_cast<F>(va(0x140da2af0));
        u32 v = 0;
        rodaG("nome_da2af0", N, seed,
              [&](Rng& r, char* m) {
                  static const char* const nomes[] = {"Delta", "Omega", "fraction", "hyphen", "macron", "mu",
                      "periodcentered", "space", "Tcommaaccent", "tcommaaccent", "", "m", "muu", "Delt", "A"};
                  std::strcpy(m, nomes[rnd(r, 15)]);
                  if (rnd(r, 8) == 0 && m[0]) m[rnd(r, static_cast<u32>(std::strlen(m)))] ^= 1 << rnd(r, 6);
                  for (int i = 0; i < 10; i++)
                      if (rnd(r, 2)) p32(m, 0x100 + 4 * i, 0);
                  v = static_cast<u32>(r.g());
              },
              [&](char* m) { f(m, v, m + 0x80, m + 0x100); return u64{0}; },
              [&](char* m) { marca_nome(m, v, m + 0x80, m + 0x100); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, u32, u32, char*);
        auto f = reinterpret_cast<F>(va(0x140da4290));
        u32 a = 0, b = 0;
        rodaG("zonas_da4290", N, seed,
              [&](Rng& r, char* m) {
                  p32(m, 0, rnd(r, 8));
                  p32(m, 0x204, rnd(r, 8));
                  p8(m, 0x820, rnd(r, 2) ? 0 : static_cast<u8>(r.g()));
                  p32(m, 0x81c, rnd(r, 10));
                  p32(m, 0x818, rnd(r, 20));
                  auto q = [&] { return rnd(r, 32) == 0 ? static_cast<u32>(r.g()) : rnd(r, 100) - 20; };
                  for (int i = 0; i < 9; i++) {
                      p32(m, 4 + 0x20 * i + 8, q());
                      p32(m, 4 + 0x20 * i + 0xc, q());
                      p32(m, 0x1e8 + 0x20 * i + 8, q());
                      p32(m, 0x1e8 + 0x20 * i + 0xc, q());
                  }
                  p32(m, 0x204, rnd(r, 8));
                  a = q();
                  b = q();
              },
              [&](char* m) { f(m, a, b, m + 0x900); return u64{0}; },
              [&](char* m) { zonas(m, a, b, m + 0x900); return u64{0}; });
    }
    for (int t = 0; t < 2; t++) {
        auto f = reinterpret_cast<V1>(va(t ? 0x140db21a0 : 0x140da8560));
        rodaG(t ? "filtro_db21a0" : "filtro_da8560", N, seed,
              [](Rng& r, char* m) {
                  if (rnd(r, 2))
                      for (int k = 0; k < 0x38; k += 4) p32(m, k, rnd(r, 41) - 20);
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { if (t) filtro_trunc(m); else filtro_floor(m); return u64{0}; });
    }
    {
        using F = u64(MS*)(char*, char*, const char*, u8);
        auto f = reinterpret_cast<F>(va(0x140db0840));
        u32 len = 0;
        u8 fl = 0;
        rodaG("registro_db0840", N, seed,
              [&](Rng& r, char* m) {
                  pp(m, 0x18, m + (rnd(r, 8) == 0 ? 0x100 + rnd(r, 8) : 0x200));
                  pp(m, 0x80, m + 0x100);
                  len = rnd(r, 12);
                  fl = rnd(r, 2) ? 0 : static_cast<u8>(r.g());
              },
              [&](char* m) { return f(m, m + 0x80, m + 0x100 + len, fl) & 0xffffffffu; },
              [&](char* m) { return le_registro(m, reinterpret_cast<char**>(m + 0x80), m + 0x100 + len, fl); });
    }
    {
        using F = u64(MS*)(char*, u32, char*);
        auto f = reinterpret_cast<F>(va(0x140db37a0));
        u8 sep = 0;
        bool nulo = false;
        rodaG("junta_db37a0", N, seed,
              [&](Rng& r, char* m) {
                  const u32 n = rnd(r, 6);
                  p32(m, 0xc, n);
                  pp(m, 0, m + 0x40);
                  for (u32 i = 0; i < 6; i++) {
                      char* s = i == 0 ? m + 0x400 : m + 0x100 + 0x40 * i;
                      pp(m, 0x40 + 8 * i, s);
                      const u32 len = rnd(r, 20);
                      for (u32 k = 0; k < len; k++) s[k] = static_cast<char>(1 + rnd(r, 255));
                      s[len] = 0;
                  }
                  sep = static_cast<u8>(r.g());
                  nulo = rnd(r, 16) == 0;
              },
              [&](char* m) { return f(nulo ? nullptr : m, sep, m + 0x20); },
              [&](char* m) { return junta(nulo ? nullptr : m, sep, m + 0x20); });
    }
    {
        using F = u64(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140db5d40));
        rodaG("hash_db5d40", N, seed,
              [](Rng& r, char* m) {
                  auto palavra = [&](char* s) {
                      const u32 len = rnd(r, 4);
                      for (u32 k = 0; k < len; k++) s[k] = static_cast<char>(rnd(r, 8) == 0 ? 0x80 + rnd(r, 4) : 'a' + rnd(r, 3));
                      s[len] = 0;
                  };
                  const u32 n = 2 + rnd(r, 7);
                  p32(m, 4, n);
                  pp(m, 0x10, m + 0x100);
                  const u32 vazio = rnd(r, n);
                  for (u32 i = 0; i < n; i++) {
                      char* no = m + 0x200 + 0x10 * i;
                      pp(no, 0, m + 0x400 + 0x10 * i);
                      palavra(m + 0x400 + 0x10 * i);
                      pp(m, 0x100 + 8 * i, (i == vazio || rnd(r, 4) == 0) ? nullptr : no);
                  }
                  palavra(m + 0x800);
              },
              [&](char* m) { return f(m + 0x800, m); },
              [&](char* m) { return hash_nome(m + 0x800, m); });
    }
    {
        using F = void(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140dc1b00));
        rodaG("planos_dc1b00", N, seed, [](Rng&, char*) {},
              [&](char* m) { f(m, m + 0x100); return u64{0}; },
              [&](char* m) { inverte_planos(m, m + 0x100); return u64{0}; });
    }
    {
        using F = u64(MS*)(char*, i32);
        auto f = reinterpret_cast<F>(va(0x140dc2f90));
        i32 q = 0;
        rodaG("bits_dc2f90", N, seed,
              [&](Rng& r, char* m) {
                  p32(m, 0x18, rnd(r, 33));
                  pp(m, 8, m + 0x100);
                  pp(m, 0x10, m + 0x100 + rnd(r, 8));
                  q = static_cast<i32>(rnd(r, 40));
              },
              [&](char* m) { return f(m, q) & 0xffffffffu; },
              [&](char* m) { return espia_bits(m, q); });
    }
    {
        using F = u64(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140dc30f0));
        rodaG("huffman_dc30f0", N, seed,
              [](Rng& r, char* m) {
                  p32(m, 0x18, rnd(r, 33));
                  pp(m, 8, m + 0x100);
                  pp(m, 0x10, m + 0x100 + rnd(r, 24));
                  // nós 0..3 internos (filho sempre de índice maior), 4..11 folhas
                  auto no = [&](u32 k) { return m + 0x200 + 0x100 * k; };
                  for (u32 k = 0; k < 12; k++) {
                      const u32 bits = k < 4 ? (k == 0 && rnd(r, 16) == 0 ? 0 : 1 + rnd(r, 4)) : 0;
                      p8(no(k), 0, bits);
                      p8(no(k), 2, rnd(r, 8));
                      for (u32 i = 0; i < (bits ? (1u << bits) : 0); i++)
                          pp(no(k), 8 + 8 * i, no(k + 1 + rnd(r, 11 - k)));
                  }
              },
              [&](char* m) { return f(m, m + 0x200) & 0xffu; },
              [&](char* m) { return huffman(m, m + 0x200); });
    }
    {
        using F = u64(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140dc7bc0));
        bool nulo = false;
        rodaG("linhas_dc7bc0", N, seed,
              [&](Rng& r, char* m) {
                  p32(m, 0x28, rnd(r, 16) - 4);
                  p32(m, 0x24, rnd(r, 12));
                  pp(m, 8, m + 0x40);
                  p32(m, 0x44, rnd(r, 10) - 2);
                  pp(m, 0x10, m + 0x100);
                  pp(m, 0x18, m + 0x200);
                  nulo = rnd(r, 8) == 0;
              },
              [&](char* m) { return f(m, nulo ? nullptr : m + 0x80) & 0xffffffffu; },
              [&](char* m) { return avanca_linhas(m, nulo ? nullptr : m + 0x80); });
    }
    {
        using F = u64(MS*)(char*);
        auto f = reinterpret_cast<F>(va(0x140dd1db0));
        rodaG("ocupado_dd1db0", N, seed,
              [](Rng& r, char* m) {
                  pp(m, 0x78, m + 0x80);
                  pp(m, 0x80, m + 0x100);
                  pp(m, 8, m + 0x300);
                  pp(m, 0x320, m + 0x400);
                  p32(m, 0x38, rnd(r, 3) == 0 ? 0 : rnd(r, 8));
                  p32(m, 0x34, rnd(r, 8));
                  p32(m, 0x3c, rnd(r, 8));
                  p32(m, 0x40, rnd(r, 80) - 20);
                  for (int i = 0; i < 8; i++) p32(m, 0x400 + 4 * i, rnd(r, 101) - 50);
                  p32(m, 0x200, rnd(r, 120) - 40);
                  p32(m, 0x108, 1 + rnd(r, 8));
                  pp(m, 0x1f0, m + 0x1000);
                  const u32 modo = rnd(r, 3);
                  for (int k = -0x400; k < 0x400; k += 4)
                      p32(m, 0x1000 + k, modo == 0 ? 0 : (rnd(r, modo == 1 ? 40 : 3) == 0 ? 1 : 0));
              },
              [&](char* m) { return f(m) & 0xffffffffu; },
              [&](char* m) { return ocupado(m); });
    }
    {
        using F = u64(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140df1350));
        rodaG("par_df1350", N, seed,
              [](Rng& r, char* m) {
                  const u64 n = 1ull << rnd(r, 4);
                  p64(m, 0, n);
                  pp(m, 8, rnd(r, 16) == 0 ? nullptr : m + 0x100);
                  const u64 x = rnd(r, 2) ? r.g() : rnd(r, 4), y = rnd(r, 2) ? r.g() : rnd(r, 4);
                  p64(m, 0x58, x);
                  p64(m, 0x60, y);
                  char* ant = nullptr;
                  for (int i = 0; i < 4; i++) {
                      char* no = m + 0x200 + 0x40 * i;
                      pp(no, 0, ant);
                      p64(no, 0x20, rnd(r, 3) ? x : x ^ 1);
                      p64(no, 0x28, rnd(r, 3) ? y : y ^ 1);
                      ant = no;
                  }
                  for (u64 i = 0; i < n; i++)
                      pp(m, 0x100 + 8 * i, rnd(r, 8) == 0 ? nullptr : m + 0x200 + 0x40 * rnd(r, 4));
              },
              [&](char* m) { return f(m, m + 0x40) & 0xffffffffu; },
              [&](char* m) { return contem_par(m, m + 0x40); });
    }
    {
        using F = u64(MS*)(char*, char*, char*);
        auto f = reinterpret_cast<F>(va(0x140ed5660));
        rodaG("acha_ed5660", N, seed,
              [](Rng& r, char* m) {
                  const u64 n = 1ull << rnd(r, 4);
                  p64(m, 0, n);
                  pp(m, 8, rnd(r, 16) == 0 ? nullptr : m + 0x100);
                  const u32 k = rnd(r, 6);
                  p32(m, 0x58, k);
                  char* ant = nullptr;
                  for (int i = 0; i < 4; i++) {
                      char* no = m + 0x200 + 0x40 * i;
                      pp(no, 0, ant);
                      p32(no, 0x20, rnd(r, 6));
                      ant = no;
                  }
                  for (u64 i = 0; i < n; i++)
                      pp(m, 0x100 + 8 * i, rnd(r, 6) == 0 ? nullptr : m + 0x200 + 0x40 * rnd(r, 4));
              },
              [&](char* m) { return f(m, m + 0x80, m + 0x40); },
              [&](char* m) { return acha_u32(m, m + 0x80, m + 0x40); });
    }
    {
        using F = void(MS*)(char*, char*, u32);
        auto f = reinterpret_cast<F>(va(0x140e99620));
        u32 n = 0, desl = 0;
        rodaG("ycc_e99620", N, seed,
              [&](Rng& r, char*) {
                  n = rnd(r, 64);
                  desl = rnd(r, 4) == 0 ? rnd(r, 16) : 0x800;
              },
              [&](char* m) { f(m + desl, m, n); return u64{0}; },
              [&](char* m) { rgb_ycc(m + desl, m, n); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, char*, const char*, char*, const char*);
        auto f = reinterpret_cast<F>(va(0x140e8c820));
        u32 len = 0, cap = 0;
        rodaG("utf_e8c820", N, seed,
              [&](Rng& r, char* m) {
                  pp(m, 0, m + 0x100);
                  pp(m, 8, m + 0x1000);
                  cap = rnd(r, 48) * 2;
                  // fim só é atingido por igualdade: ou longe (dst para antes) ou no fim de sequência
                  u32 pos = 0, alvo = rnd(r, 40);
                  for (u32 c = 0; c < 256; c++) p8(m, 0x890 + c, c < 0x80 ? rnd(r, 5) : (c >= 0xf0 ? 7 : c >= 0xe0 ? 6 : c >= 0xc0 ? 5 : rnd(r, 9)));
                  len = 0x800;
                  for (u32 i = 0; i < 60; i++) {
                      const u8 b = static_cast<u8>(r.g());
                      p8(m, 0x100 + pos, b);
                      const u32 t = g8(m, 0x890 + b);
                      pos += t == 5 ? 2 : t == 6 ? 3 : t == 7 ? 4 : 1;
                      if (i + 1 == alvo) len = pos;
                  }
                  if (alvo == 0) len = 0;
              },
              [&](char* m) { f(m + 0x800, m, m + 0x100 + len, m + 8, m + 0x1000 + cap); return u64{0}; },
              [&](char* m) {
                  utf8_16(m + 0x800, reinterpret_cast<const char**>(m), m + 0x100 + len,
                          reinterpret_cast<char**>(m + 8), m + 0x1000 + cap);
                  return u64{0};
              });
    }
    {
        using F = u64(MS*)(char*, const char*, i32, char*, char*, u32);
        auto f = reinterpret_cast<F>(va(0x140eba110));
        i32 len = 0;
        u32 fl = 0;
        bool nulo = false;
        rodaG("quebra_eba110", N / 4, seed,
              [&](Rng& r, char* m) {
                  len = static_cast<i32>(rnd(r, 2) ? rnd(r, 64) : 960 + rnd(r, 1200)) - 2;
                  fl = static_cast<u32>(r.g());
                  nulo = rnd(r, 16) == 0;
                  p32(m, 0, rnd(r, 4) == 0 ? rnd(r, static_cast<u32>(len + 8)) : 5000);
                  const u32 modo = rnd(r, 3);
                  for (int k = 0x100; k < 0x100 + 2200; k++)
                      if (modo == 0 || rnd(r, modo == 1 ? 700 : 8) != 0) p8(m, k, 'a');
                      else { p8(m, k, 0x0a); if (rnd(r, 2)) p8(m, k - 1, 0x0d); }
              },
              [&](char* m) { return f(nullptr, m + 0x100, len, m + 0x1000, nulo ? nullptr : m, fl) & 0xffffffffu; },
              [&](char* m) { return quebra76(m + 0x100, len, m + 0x1000, nulo ? nullptr : m, static_cast<u8>(fl)); });
    }
    {
        using F = u64(MS*)(char*, const char*, i32, char*, char*);
        auto f = reinterpret_cast<F>(va(0x140eba1e0));
        i32 len = 0;
        bool nulo = false;
        rodaG("quebra_eba1e0", N, seed,
              [&](Rng& r, char* m) {
                  len = static_cast<i32>(rnd(r, 64)) - 2;
                  nulo = rnd(r, 16) == 0;
                  p32(m, 0, rnd(r, 3) == 0 ? rnd(r, 200) : 5000);
                  for (int k = 0x100; k < 0x150; k++)
                      if (rnd(r, 4) == 0) p8(m, k, ',');
                      else if (rnd(r, 4) == 0) p8(m, k, ' ');
              },
              [&](char* m) { return f(nullptr, m + 0x100, len, m + 0x1000, nulo ? nullptr : m) & 0xffffffffu; },
              [&](char* m) { return quebra_virgula(m + 0x100, len, m + 0x1000, nulo ? nullptr : m); });
    }
    {
        using F = u64(MS*)(char*, char*, u32);
        auto f = reinterpret_cast<F>(va(0x140db99b0));
        u32 adv = 0;
        bool nulo = false;
        rodaG("pacote_db99b0", N, seed,
              [&](Rng& r, char* m) {
                  p32(m, 0x30, rnd(r, 16));
                  p32(m, 0x34, rnd(r, 16));
                  pp(m, 0x18, m + 0x200);
                  pp(m, 0x20, m + 0x400);
                  for (int i = 0; i < 40; i++) {
                      u32 v = static_cast<u32>(r.g()) & 0x300;
                      v |= rnd(r, 2) ? 0xff : rnd(r, 256);
                      if (rnd(r, 8) == 0) v |= 0x400;
                      if (i > 24) v = (v & ~0xffu) | rnd(r, 255);
                      p32(m, 0x200 + 4 * i, v);
                  }
                  adv = rnd(r, 2) ? 0 : static_cast<u32>(r.g());
                  nulo = rnd(r, 4) == 0;
              },
              [&](char* m) { return f(m, nulo ? nullptr : m + 0x800, adv) & 0xffffffffu; },
              [&](char* m) { return ogg_pacote(m, nulo ? nullptr : m + 0x800, adv); });
    }
    {
        auto f = reinterpret_cast<V1>(va(0x140db9ad0));
        bool nulo = false;
        rodaG("crc_db9ad0", N, seed,
              [&](Rng& r, char* m) {
                  pp(m, 0, m + 0x100);
                  p32(m, 8, rnd(r, 64) - 4);
                  pp(m, 0x10, m + 0x200);
                  p32(m, 0x18, rnd(r, 64) - 4);
                  nulo = rnd(r, 16) == 0;
              },
              [&](char* m) { f(nulo ? nullptr : m); return u64{0}; },
              [&](char* m) { ogg_crc(nulo ? nullptr : m); return u64{0}; });
    }
}


// ---- transformadas sem desvio (lote 3) ----
// Geradas por tradução linha a linha do disasm p/ C++ portável em forma SSA
// (cada vN é um valor de registrador/spill; loads e stores na ordem original).
// Sem asm e sem chamar a original; a prova é o diff deste runner.
inline const char* EN(u64 a) { return reinterpret_cast<const char*>(a); }
inline char* EW(u64 a) { return reinterpret_cast<char*>(a); }
inline u64 L8(u64 a) { return g8(EN(a)); }
inline u64 L16(u64 a) { return g16(EN(a)); }
inline u64 L32(u64 a) { return g32(EN(a)); }
inline u64 L64(u64 a) { return rq(EN(a), 0); }
inline void S8(u64 a, u64 v) { p8(EW(a), 0, static_cast<u8>(v)); }
inline void S16(u64 a, u64 v) { p16(EW(a), 0, static_cast<u16>(v)); }
inline void S32(u64 a, u64 v) { p32(EW(a), 0, static_cast<u32>(v)); }
inline void S64(u64 a, u64 v) { p64(EW(a), 0, v); }

void t_dba380(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v5 = L8(a_rcx);
    const u64 v6 = static_cast<u64>(static_cast<u32>(v5));
    const u64 v7 = a_rcx - 0x2ull;
    const u64 v8 = L8(v7 + 0x1ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(v8));
    const u64 v10 = a_rcx;
    const u64 v11 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(a_rdx)))));
    const u64 v12 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(0xffull))));
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6))));
    const u64 v14 = a_r8;
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) - static_cast<u64>(static_cast<u32>(v9))));
    const u64 v16 = static_cast<u64>(static_cast<u32>(v15 + v15 * 2));
    const u64 v17 = L8(v7 + 0x3ull);
    const u64 v18 = static_cast<u64>(static_cast<u32>(v17));
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) - static_cast<u64>(static_cast<u32>(v18))));
    const u64 v20 = L8(v7);
    const u64 v21 = static_cast<u64>(static_cast<u32>(v20));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) + static_cast<u64>(static_cast<u32>(v19))));
    const u64 v23 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v22)));
    const u64 v24 = v23 + 0x4ull;
    const u64 v25 = static_cast<u64>(static_cast<std::int64_t>(v24) >> 3);
    const u64 v26 = L32(a_r8 + v25 * 4);
    const u64 v27 = static_cast<u64>(static_cast<u32>(v26));
    const u64 v28 = static_cast<u64>(static_cast<u32>(v9 + v27 * 1));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v28))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(v9 + v27 * 1));
    const u64 v31 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v30))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v29))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) >> 31));
    const u64 v33 = (v32 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v32)) - 1ull & 0xffull);
    const u64 v34 = (v31 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v31)) & static_cast<u64>(static_cast<u8>(v33)) & 0xffull);
    S8(v7 + 0x1ull, static_cast<u64>(static_cast<u8>(v34)));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6))));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) - static_cast<u64>(static_cast<u32>(v27))));
    const u64 v37 = (v6 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v6)) - static_cast<u64>(static_cast<u8>(v27)) & 0xffull);
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v37))));
    const u64 v39 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v36))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v38))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) >> 31));
    const u64 v41 = (v40 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v40)) - 1ull & 0xffull);
    const u64 v42 = v7 + v11;
    const u64 v43 = (v39 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v39)) & static_cast<u64>(static_cast<u8>(v41)) & 0xffull);
    S8(v10, static_cast<u64>(static_cast<u8>(v43)));
    const u64 v44 = L8(v42 + 0x2ull);
    const u64 v45 = static_cast<u64>(static_cast<u32>(v44));
    const u64 v46 = L8(v42 + 0x1ull);
    const u64 v47 = static_cast<u64>(static_cast<u32>(v46));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) - static_cast<u64>(static_cast<u32>(v47))));
    const u64 v50 = static_cast<u64>(static_cast<u32>(v49 + v49 * 2));
    const u64 v51 = L8(v42 + 0x3ull);
    const u64 v52 = static_cast<u64>(static_cast<u32>(v51));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) - static_cast<u64>(static_cast<u32>(v52))));
    const u64 v54 = L8(v42);
    const u64 v55 = static_cast<u64>(static_cast<u32>(v54));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) + static_cast<u64>(static_cast<u32>(v53))));
    const u64 v57 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v56)));
    const u64 v58 = v57 + 0x4ull;
    const u64 v59 = static_cast<u64>(static_cast<std::int64_t>(v58) >> 3);
    const u64 v60 = L32(v14 + v59 * 4);
    const u64 v61 = static_cast<u64>(static_cast<u32>(v60));
    const u64 v62 = static_cast<u64>(static_cast<u32>(v47 + v61 * 1));
    const u64 v63 = (v47 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v47)) + static_cast<u64>(static_cast<u8>(v61)) & 0xffull);
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v63))));
    const u64 v65 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v62))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v64))));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) >> 31));
    const u64 v67 = (v66 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v66)) - 1ull & 0xffull);
    const u64 v68 = (v65 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v65)) & static_cast<u64>(static_cast<u8>(v67)) & 0xffull);
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45))));
    S8(v42 + 0x1ull, static_cast<u64>(static_cast<u8>(v68)));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) - static_cast<u64>(static_cast<u32>(v61))));
    const u64 v71 = (v45 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v45)) - static_cast<u64>(static_cast<u8>(v61)) & 0xffull);
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v71))));
    const u64 v73 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v70))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v72))));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) >> 31));
    const u64 v75 = (v74 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v74)) - 1ull & 0xffull);
    const u64 v76 = (v73 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v73)) & static_cast<u64>(static_cast<u8>(v75)) & 0xffull);
    S8(v42 + 0x2ull, static_cast<u64>(static_cast<u8>(v76)));
    const u64 v77 = v42 + v11;
    const u64 v78 = L8(v77 + 0x2ull);
    const u64 v79 = static_cast<u64>(static_cast<u32>(v78));
    const u64 v80 = L8(v77 + 0x1ull);
    const u64 v81 = static_cast<u64>(static_cast<u32>(v80));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) - static_cast<u64>(static_cast<u32>(v81))));
    const u64 v84 = static_cast<u64>(static_cast<u32>(v83 + v83 * 2));
    const u64 v85 = L8(v77 + 0x3ull);
    const u64 v86 = static_cast<u64>(static_cast<u32>(v85));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) - static_cast<u64>(static_cast<u32>(v86))));
    const u64 v88 = L8(v77);
    const u64 v89 = static_cast<u64>(static_cast<u32>(v88));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) + static_cast<u64>(static_cast<u32>(v87))));
    const u64 v91 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v90)));
    const u64 v92 = v91 + 0x4ull;
    const u64 v93 = static_cast<u64>(static_cast<std::int64_t>(v92) >> 3);
    const u64 v94 = L32(v14 + v93 * 4);
    const u64 v95 = static_cast<u64>(static_cast<u32>(v94));
    const u64 v96 = static_cast<u64>(static_cast<u32>(v81 + v95 * 1));
    const u64 v97 = (v81 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v81)) + static_cast<u64>(static_cast<u8>(v95)) & 0xffull);
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v97))));
    const u64 v99 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v96))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v98))));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) >> 31));
    const u64 v101 = (v100 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v100)) - 1ull & 0xffull);
    const u64 v102 = (v99 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v99)) & static_cast<u64>(static_cast<u8>(v101)) & 0xffull);
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    S8(v77 + 0x1ull, static_cast<u64>(static_cast<u8>(v102)));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103)) - static_cast<u64>(static_cast<u32>(v95))));
    const u64 v105 = (v79 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v79)) - static_cast<u64>(static_cast<u8>(v95)) & 0xffull);
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v105))));
    const u64 v107 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v104))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v106))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) >> 31));
    const u64 v109 = (v108 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v108)) - 1ull & 0xffull);
    const u64 v110 = (v107 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v107)) & static_cast<u64>(static_cast<u8>(v109)) & 0xffull);
    S8(v77 + 0x2ull, static_cast<u64>(static_cast<u8>(v110)));
    const u64 v111 = v77 + v11;
    const u64 v112 = L8(v111 + 0x2ull);
    const u64 v113 = static_cast<u64>(static_cast<u32>(v112));
    const u64 v114 = L8(v111 + 0x1ull);
    const u64 v115 = static_cast<u64>(static_cast<u32>(v114));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) - static_cast<u64>(static_cast<u32>(v115))));
    const u64 v118 = static_cast<u64>(static_cast<u32>(v117 + v117 * 2));
    const u64 v119 = L8(v111 + 0x3ull);
    const u64 v120 = static_cast<u64>(static_cast<u32>(v119));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) - static_cast<u64>(static_cast<u32>(v120))));
    const u64 v122 = L8(v111);
    const u64 v123 = static_cast<u64>(static_cast<u32>(v122));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v123)) + static_cast<u64>(static_cast<u32>(v121))));
    const u64 v125 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v124)));
    const u64 v126 = v125 + 0x4ull;
    const u64 v127 = static_cast<u64>(static_cast<std::int64_t>(v126) >> 3);
    const u64 v128 = L32(v14 + v127 * 4);
    const u64 v129 = static_cast<u64>(static_cast<u32>(v128));
    const u64 v130 = static_cast<u64>(static_cast<u32>(v115 + v129 * 1));
    const u64 v131 = (v115 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v115)) + static_cast<u64>(static_cast<u8>(v129)) & 0xffull);
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v131))));
    const u64 v133 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v130))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v132))));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v130)) >> 31));
    const u64 v135 = (v134 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v134)) - 1ull & 0xffull);
    const u64 v136 = (v133 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v133)) & static_cast<u64>(static_cast<u8>(v135)) & 0xffull);
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113))));
    S8(v111 + 0x1ull, static_cast<u64>(static_cast<u8>(v136)));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) - static_cast<u64>(static_cast<u32>(v129))));
    const u64 v139 = (v113 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v113)) - static_cast<u64>(static_cast<u8>(v129)) & 0xffull);
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v139))));
    const u64 v141 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v138))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v140))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) >> 31));
    const u64 v143 = (v142 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v142)) - 1ull & 0xffull);
    const u64 v144 = (v141 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v141)) & static_cast<u64>(static_cast<u8>(v143)) & 0xffull);
    S8(v111 + 0x2ull, static_cast<u64>(static_cast<u8>(v144)));
    const u64 v145 = v111 + v11;
    const u64 v146 = L8(v145 + 0x2ull);
    const u64 v147 = static_cast<u64>(static_cast<u32>(v146));
    const u64 v148 = L8(v145 + 0x1ull);
    const u64 v149 = static_cast<u64>(static_cast<u32>(v148));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147))));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) - static_cast<u64>(static_cast<u32>(v149))));
    const u64 v152 = static_cast<u64>(static_cast<u32>(v151 + v151 * 2));
    const u64 v153 = L8(v145 + 0x3ull);
    const u64 v154 = static_cast<u64>(static_cast<u32>(v153));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) - static_cast<u64>(static_cast<u32>(v154))));
    const u64 v156 = L8(v145);
    const u64 v157 = static_cast<u64>(static_cast<u32>(v156));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) + static_cast<u64>(static_cast<u32>(v155))));
    const u64 v159 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v158)));
    const u64 v160 = v159 + 0x4ull;
    const u64 v161 = static_cast<u64>(static_cast<std::int64_t>(v160) >> 3);
    const u64 v162 = L32(v14 + v161 * 4);
    const u64 v163 = static_cast<u64>(static_cast<u32>(v162));
    const u64 v164 = static_cast<u64>(static_cast<u32>(v149 + v163 * 1));
    const u64 v165 = (v149 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v149)) + static_cast<u64>(static_cast<u8>(v163)) & 0xffull);
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v165))));
    const u64 v167 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v164))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v166))));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) >> 31));
    const u64 v169 = (v168 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v168)) - 1ull & 0xffull);
    const u64 v170 = (v167 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v167)) & static_cast<u64>(static_cast<u8>(v169)) & 0xffull);
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147))));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) - static_cast<u64>(static_cast<u32>(v163))));
    S8(v145 + 0x1ull, static_cast<u64>(static_cast<u8>(v170)));
    const u64 v173 = (v147 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v147)) - static_cast<u64>(static_cast<u8>(v163)) & 0xffull);
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v173))));
    const u64 v175 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v172))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v174))));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172)) >> 31));
    const u64 v177 = (v176 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v176)) - 1ull & 0xffull);
    const u64 v178 = (v175 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v175)) & static_cast<u64>(static_cast<u8>(v177)) & 0xffull);
    S8(v145 + 0x2ull, static_cast<u64>(static_cast<u8>(v178)));
    const u64 v179 = v145 + v11;
    const u64 v180 = L8(v179 + 0x2ull);
    const u64 v181 = static_cast<u64>(static_cast<u32>(v180));
    const u64 v182 = L8(v179 + 0x1ull);
    const u64 v183 = static_cast<u64>(static_cast<u32>(v182));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181))));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v184)) - static_cast<u64>(static_cast<u32>(v183))));
    const u64 v186 = static_cast<u64>(static_cast<u32>(v185 + v185 * 2));
    const u64 v187 = L8(v179 + 0x3ull);
    const u64 v188 = static_cast<u64>(static_cast<u32>(v187));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) - static_cast<u64>(static_cast<u32>(v188))));
    const u64 v190 = L8(v179);
    const u64 v191 = static_cast<u64>(static_cast<u32>(v190));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v191)) + static_cast<u64>(static_cast<u32>(v189))));
    const u64 v193 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v192)));
    const u64 v194 = v193 + 0x4ull;
    const u64 v195 = static_cast<u64>(static_cast<std::int64_t>(v194) >> 3);
    const u64 v196 = L32(v14 + v195 * 4);
    const u64 v197 = static_cast<u64>(static_cast<u32>(v196));
    const u64 v198 = static_cast<u64>(static_cast<u32>(v183 + v197 * 1));
    const u64 v199 = (v183 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v183)) + static_cast<u64>(static_cast<u8>(v197)) & 0xffull);
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v199))));
    const u64 v201 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v198))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v200))));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v198)) >> 31));
    const u64 v203 = (v202 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v202)) - 1ull & 0xffull);
    const u64 v204 = (v201 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v201)) & static_cast<u64>(static_cast<u8>(v203)) & 0xffull);
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181))));
    S8(v179 + 0x1ull, static_cast<u64>(static_cast<u8>(v204)));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v205)) - static_cast<u64>(static_cast<u32>(v197))));
    const u64 v207 = (v181 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v181)) - static_cast<u64>(static_cast<u8>(v197)) & 0xffull);
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v207))));
    const u64 v209 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v206))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v208))));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v206)) >> 31));
    const u64 v211 = (v210 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v210)) - 1ull & 0xffull);
    const u64 v212 = (v209 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v209)) & static_cast<u64>(static_cast<u8>(v211)) & 0xffull);
    S8(v179 + 0x2ull, static_cast<u64>(static_cast<u8>(v212)));
    const u64 v213 = v179 + v11;
    const u64 v214 = L8(v213 + 0x2ull);
    const u64 v215 = static_cast<u64>(static_cast<u32>(v214));
    const u64 v216 = L8(v213 + 0x1ull);
    const u64 v217 = static_cast<u64>(static_cast<u32>(v216));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v215))));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) - static_cast<u64>(static_cast<u32>(v217))));
    const u64 v220 = static_cast<u64>(static_cast<u32>(v219 + v219 * 2));
    const u64 v221 = L8(v213 + 0x3ull);
    const u64 v222 = static_cast<u64>(static_cast<u32>(v221));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v220)) - static_cast<u64>(static_cast<u32>(v222))));
    const u64 v224 = L8(v213);
    const u64 v225 = static_cast<u64>(static_cast<u32>(v224));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) + static_cast<u64>(static_cast<u32>(v223))));
    const u64 v227 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v226)));
    const u64 v228 = v227 + 0x4ull;
    const u64 v229 = static_cast<u64>(static_cast<std::int64_t>(v228) >> 3);
    const u64 v230 = L32(v14 + v229 * 4);
    const u64 v231 = static_cast<u64>(static_cast<u32>(v230));
    const u64 v232 = static_cast<u64>(static_cast<u32>(v217 + v231 * 1));
    const u64 v233 = (v217 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v217)) + static_cast<u64>(static_cast<u8>(v231)) & 0xffull);
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v233))));
    const u64 v235 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v232))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v234))));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v232)) >> 31));
    const u64 v237 = (v236 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v236)) - 1ull & 0xffull);
    const u64 v238 = (v235 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v235)) & static_cast<u64>(static_cast<u8>(v237)) & 0xffull);
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v215))));
    S8(v213 + 0x1ull, static_cast<u64>(static_cast<u8>(v238)));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v239)) - static_cast<u64>(static_cast<u32>(v231))));
    const u64 v241 = (v215 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v215)) - static_cast<u64>(static_cast<u8>(v231)) & 0xffull);
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v241))));
    const u64 v243 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v240))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v242))));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) >> 31));
    const u64 v245 = (v244 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v244)) - 1ull & 0xffull);
    const u64 v246 = (v243 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v243)) & static_cast<u64>(static_cast<u8>(v245)) & 0xffull);
    S8(v213 + 0x2ull, static_cast<u64>(static_cast<u8>(v246)));
    const u64 v247 = v213 + v11;
    const u64 v248 = L8(v247 + 0x2ull);
    const u64 v249 = static_cast<u64>(static_cast<u32>(v248));
    const u64 v250 = L8(v247 + 0x1ull);
    const u64 v251 = static_cast<u64>(static_cast<u32>(v250));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v249))));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v252)) - static_cast<u64>(static_cast<u32>(v251))));
    const u64 v254 = static_cast<u64>(static_cast<u32>(v253 + v253 * 2));
    const u64 v255 = L8(v247 + 0x3ull);
    const u64 v256 = static_cast<u64>(static_cast<u32>(v255));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v254)) - static_cast<u64>(static_cast<u32>(v256))));
    const u64 v258 = L8(v247);
    const u64 v259 = static_cast<u64>(static_cast<u32>(v258));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v259)) + static_cast<u64>(static_cast<u32>(v257))));
    const u64 v262 = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int32_t>(v261)));
    const u64 v263 = v262 + 0x4ull;
    const u64 v264 = static_cast<u64>(static_cast<std::int64_t>(v263) >> 3);
    const u64 v265 = L32(v14 + v264 * 4);
    const u64 v266 = static_cast<u64>(static_cast<u32>(v265));
    const u64 v268 = static_cast<u64>(static_cast<u32>(v251 + v266 * 1));
    const u64 v269 = (v251 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v251)) + static_cast<u64>(static_cast<u8>(v266)) & 0xffull);
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v269))));
    const u64 v271 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v268))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v270))));
    const u64 v272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v268)) >> 31));
    const u64 v273 = (v272 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v272)) - 1ull & 0xffull);
    const u64 v274 = (v271 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v271)) & static_cast<u64>(static_cast<u8>(v273)) & 0xffull);
    const u64 v275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v249))));
    S8(v247 + 0x1ull, static_cast<u64>(static_cast<u8>(v274)));
    const u64 v276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v275)) - static_cast<u64>(static_cast<u32>(v266))));
    const u64 v277 = (v249 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v249)) - static_cast<u64>(static_cast<u8>(v266)) & 0xffull);
    const u64 v278 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u8>(v277))));
    const u64 v279 = static_cast<u64>(static_cast<u32>((static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v276))) > static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12)))) ? static_cast<u64>(static_cast<u32>(v12)) : static_cast<u64>(static_cast<u32>(v278))));
    const u64 v281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v276)) >> 31));
    const u64 v282 = (v281 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v281)) - 1ull & 0xffull);
    const u64 v283 = (v279 & ~0xffull) | (static_cast<u64>(static_cast<u8>(v279)) & static_cast<u64>(static_cast<u8>(v282)) & 0xffull);
    S8(v247 + 0x2ull, static_cast<u64>(static_cast<u8>(v283)));
}
void t_dc21a0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r8;
    (void)a_r9;
    const u64 v5 = L16(a_rdx + 0xeull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_rcx;
    const u64 v8 = L16(a_rdx + 0x2ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_rdx + 0xaull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_rdx + 0x8ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(v12));
    const u64 v14 = L16(a_rdx);
    const u64 v15 = static_cast<u64>(static_cast<u32>(v14));
    const u64 v16 = L16(a_rdx + 0xcull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(a_rdx + 0x4ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(a_rdx + 0x6ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0xd4dbull));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x8e3aull));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0xfb15ull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x31f1ull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x31f1ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v22))) >> 16)));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v23))) >> 16)));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v24))) >> 16)));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v25))) >> 16)));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v26))) >> 16)));
    const u64 v32 = (v31 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v31)) - static_cast<u64>(static_cast<u16>(v29)) & 0xffffull);
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x8e3aull));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v33))) >> 16)));
    const u64 v35 = (v27 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v27)) - static_cast<u64>(static_cast<u16>(v34)) & 0xffffull);
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0xd4dbull));
    const u64 v37 = static_cast<u64>(static_cast<u32>(v32 + v35 * 1));
    const u64 v38 = (v32 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v32)) - static_cast<u64>(static_cast<u16>(v35)) & 0xffffull);
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v36))) >> 16)));
    const u64 v40 = (v28 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v28)) + static_cast<u64>(static_cast<u16>(v39)) & 0xffffull);
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x61f8ull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0xfb15ull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v41))) >> 16)));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v42))) >> 16)));
    const u64 v45 = (v30 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v30)) + static_cast<u64>(static_cast<u16>(v44)) & 0xffffull);
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v38)))))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0xb505ull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(v40 + v45 * 1));
    const u64 v49 = (v45 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v45)) - static_cast<u64>(static_cast<u16>(v40)) & 0xffffull);
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v49)))))));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) * 0xb505ull));
    const u64 v52 = static_cast<u64>(static_cast<u32>(v13 + v15 * 1));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v52)))));
    const u64 v54 = (v15 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v15)) - static_cast<u64>(static_cast<u16>(v13)) & 0xffffull);
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0xb505ull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v47))) >> 16)));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x61f8ull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v51))) >> 16)));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0xec83ull));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v55))) >> 16)));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u16>(v60))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v57))) >> 16)));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v59))) >> 16)));
    const u64 v64 = (v63 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v63)) + static_cast<u64>(static_cast<u16>(v62)) & 0xffffull);
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v54)))))));
    const u64 v66 = (v61 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v61)) - static_cast<u64>(static_cast<u16>(v64)) & 0xffffull);
    const u64 v67 = (v64 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v64)) + static_cast<u64>(static_cast<u16>(v60)) & 0xffffull);
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) * 0xb505ull));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0xec83ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v68))) >> 16)));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v69))) >> 16)));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u16>(v70))));
    const u64 v73 = (v43 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v43)) - static_cast<u64>(static_cast<u16>(v71)) & 0xffffull);
    const u64 v74 = static_cast<u64>(static_cast<u32>(v48 + v67 * 1));
    const u64 v75 = (v72 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v72)) - static_cast<u64>(static_cast<u16>(v73)) & 0xffffull);
    S16(v7, static_cast<u64>(static_cast<u16>(v74)));
    const u64 v76 = (v73 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v73)) + static_cast<u64>(static_cast<u16>(v70)) & 0xffffull);
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u16>(v58))));
    const u64 v78 = (v58 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v58)) + static_cast<u64>(static_cast<u16>(v56)) & 0xffffull);
    const u64 v79 = (v77 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v77)) - static_cast<u64>(static_cast<u16>(v56)) & 0xffffull);
    const u64 v80 = static_cast<u64>(static_cast<u32>(v76 + v78 * 1));
    const u64 v81 = (v76 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v76)) - static_cast<u64>(static_cast<u16>(v78)) & 0xffffull);
    S16(v7 + 0x10ull, static_cast<u64>(static_cast<u16>(v80)));
    const u64 v82 = static_cast<u64>(static_cast<u32>(v75 + v79 * 1));
    const u64 v83 = (v75 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v75)) - static_cast<u64>(static_cast<u16>(v79)) & 0xffffull);
    S16(v7 + 0x20ull, static_cast<u64>(static_cast<u16>(v82)));
    const u64 v84 = static_cast<u64>(static_cast<u32>(v66 + v37 * 1));
    S16(v7 + 0x50ull, static_cast<u64>(static_cast<u16>(v83)));
    const u64 v85 = (v66 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v66)) - static_cast<u64>(static_cast<u16>(v37)) & 0xffffull);
    S16(v7 + 0x30ull, static_cast<u64>(static_cast<u16>(v84)));
    S16(v7 + 0x40ull, static_cast<u64>(static_cast<u16>(v85)));
    const u64 v86 = (v67 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v67)) - static_cast<u64>(static_cast<u16>(v48)) & 0xffffull);
    S16(v7 + 0x60ull, static_cast<u64>(static_cast<u16>(v81)));
    S16(v7 + 0x70ull, static_cast<u64>(static_cast<u16>(v86)));
}
void t_dc2340(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r8;
    (void)a_r9;
    const u64 v5 = L16(a_rdx + 0x4ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_rcx;
    const u64 v8 = L16(a_rdx + 0x6ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_rdx + 0x2ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x8e3aull));
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0xd4dbull));
    const u64 v14 = L16(a_rdx);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0xb505ull));
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x31f1ull));
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x61f8ull));
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0xfb15ull));
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v12))) >> 16)));
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v16))) >> 16)));
    const u64 v22 = (v20 & ~0xffffull) | (0ull - static_cast<u64>(static_cast<u16>(v20)) & 0xffffull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u16>(v21))));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v17))) >> 16)));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v18))) >> 16)));
    const u64 v26 = (v23 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v23)) - static_cast<u64>(static_cast<u16>(v25)) & 0xffffull);
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v19))) >> 16)));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v13))) >> 16)));
    const u64 v29 = static_cast<u64>(static_cast<u32>(v24 + v22 * 1));
    const u64 v30 = (v24 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v24)) - static_cast<u64>(static_cast<u16>(v22)) & 0xffffull);
    const u64 v31 = static_cast<u64>(static_cast<u32>(v25 + v21 * 1));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0xec83ull));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u16>(v21))));
    const u64 v34 = static_cast<u64>(static_cast<u32>(v28 + v27 * 1));
    const u64 v35 = (v27 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v27)) - static_cast<u64>(static_cast<u16>(v28)) & 0xffffull);
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v32))) >> 16)));
    const u64 v37 = (v33 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v33)) - static_cast<u64>(static_cast<u16>(v36)) & 0xffffull);
    const u64 v38 = (v21 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v21)) + static_cast<u64>(static_cast<u16>(v36)) & 0xffffull);
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v30)))))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) * 0xb505ull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v35)))))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) * 0xb505ull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(v34 + v38 * 1));
    S16(v7, static_cast<u64>(static_cast<u16>(v44)));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v41))) >> 16)));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v43))) >> 16)));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u16>(v46))));
    const u64 v48 = (v47 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v47)) - static_cast<u64>(static_cast<u16>(v45)) & 0xffffull);
    const u64 v49 = (v45 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v45)) + static_cast<u64>(static_cast<u16>(v46)) & 0xffffull);
    const u64 v50 = static_cast<u64>(static_cast<u32>(v31 + v49 * 1));
    const u64 v51 = (v31 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v31)) - static_cast<u64>(static_cast<u16>(v49)) & 0xffffull);
    S16(v7 + 0x10ull, static_cast<u64>(static_cast<u16>(v50)));
    const u64 v52 = static_cast<u64>(static_cast<u32>(v26 + v48 * 1));
    const u64 v53 = (v26 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v26)) - static_cast<u64>(static_cast<u16>(v48)) & 0xffffull);
    S16(v7 + 0x20ull, static_cast<u64>(static_cast<u16>(v52)));
    const u64 v54 = static_cast<u64>(static_cast<u32>(v37 + v29 * 1));
    S16(v7 + 0x50ull, static_cast<u64>(static_cast<u16>(v53)));
    const u64 v56 = (v37 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v37)) - static_cast<u64>(static_cast<u16>(v29)) & 0xffffull);
    const u64 v58 = (v38 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v38)) - static_cast<u64>(static_cast<u16>(v34)) & 0xffffull);
    S16(v7 + 0x60ull, static_cast<u64>(static_cast<u16>(v51)));
    S16(v7 + 0x70ull, static_cast<u64>(static_cast<u16>(v58)));
    S16(v7 + 0x30ull, static_cast<u64>(static_cast<u16>(v54)));
    S16(v7 + 0x40ull, static_cast<u64>(static_cast<u16>(v56)));
}
void t_e9d3d0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v5 = L16(a_r8 + 0x10ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_rcx;
    const u64 v8 = L16(a_r8 + 0x16ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = a_rdx;
    const u64 v11 = L16(a_r8 + 0x12ull);
    const u64 v12 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v11)))));
    const u64 v13 = L16(a_r8 + 0x2ull);
    const u64 v14 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v13)))));
    const u64 v15 = L16(a_r8 + 0x6ull);
    const u64 v16 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v15)))));
    const u64 v17 = L16(a_r8 + 0x26ull);
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v17)))));
    const u64 v19 = L16(a_r8 + 0x20ull);
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v19)))));
    const u64 v21 = L16(a_r8 + 0x22ull);
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v21)))));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x1aaull));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x17ull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x32aull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x1aaull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) + 0x200ull));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) + static_cast<u64>(static_cast<u32>(v27))));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x63ull));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(0x200ull))));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v28))) >> 10)));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) - static_cast<u64>(static_cast<u32>(v29))));
    const u64 v33 = L16(a_r8);
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v33)))));
    S32(a_rcx, static_cast<u64>(static_cast<u32>(v34)));
    const u64 v35 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x1aaull));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v37))) >> 10)));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v39))) >> 10)));
    S32(a_rcx + 0x4ull, static_cast<u64>(static_cast<u32>(v40)));
    S32(a_rcx + 0x8ull, static_cast<u64>(static_cast<u32>(v35)));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x17ull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v42))) >> 10)));
    S32(a_rcx + 0xcull, static_cast<u64>(static_cast<u32>(v43)));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x32aull));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x1aaull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) + static_cast<u64>(static_cast<u32>(v46))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v47))) >> 10)));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v48))) >> 10)));
    S32(v7 + 0x10ull, static_cast<u64>(static_cast<u32>(v50)));
    S32(v7 + 0x14ull, static_cast<u64>(static_cast<u32>(v49)));
    S32(v7 + 0x18ull, static_cast<u64>(static_cast<u32>(v35)));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x17ull));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x17ull));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v53))) >> 10)));
    S32(v7 + 0x1cull, static_cast<u64>(static_cast<u32>(v54)));
    S64(v7 + 0x20ull, v35);
    S64(v7 + 0x28ull, v35);
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x63ull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) - static_cast<u64>(static_cast<u32>(v55))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x1aaull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v58))) >> 10)));
    S32(v7 + 0x30ull, static_cast<u64>(static_cast<u32>(v59)));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30))));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v61))) >> 10)));
    S32(v7 + 0x34ull, static_cast<u64>(static_cast<u32>(v62)));
    S32(v7 + 0x38ull, static_cast<u64>(static_cast<u32>(v35)));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x17ull));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v64))) >> 10)));
    S32(v7 + 0x3cull, static_cast<u64>(static_cast<u32>(v65)));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x3a0ull));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v67))) >> 10)));
    S32(v10, static_cast<u64>(static_cast<u32>(v68)));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x4bull));
    S32(v10 + 0x4ull, static_cast<u64>(static_cast<u32>(v20)));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) - static_cast<u64>(static_cast<u32>(v69))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x3a0ull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v70))) >> 10)));
    S32(v10 + 0x8ull, static_cast<u64>(static_cast<u32>(v72)));
    S32(v10 + 0xcull, static_cast<u64>(static_cast<u32>(v35)));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v73))) >> 10)));
    S32(v10 + 0x10ull, static_cast<u64>(static_cast<u32>(v74)));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x32aull));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x4bull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x1aaull));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) + static_cast<u64>(static_cast<u32>(v77))));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30))));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) - static_cast<u64>(static_cast<u32>(v81))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v83))) >> 10)));
    S32(v10 + 0x14ull, static_cast<u64>(static_cast<u32>(v86)));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v85))) >> 10)));
    S32(v10 + 0x18ull, static_cast<u64>(static_cast<u32>(v87)));
    S64(v10 + 0x1cull, v35);
    S64(v10 + 0x24ull, v35);
    S32(v10 + 0x2cull, static_cast<u64>(static_cast<u32>(v35)));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x3a0ull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x17ull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v90))) >> 10)));
    S32(v10 + 0x30ull, static_cast<u64>(static_cast<u32>(v91)));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x63ull));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) - static_cast<u64>(static_cast<u32>(v92))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x4bull));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) + static_cast<u64>(static_cast<u32>(v30))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v95))) >> 10)));
    S32(v10 + 0x34ull, static_cast<u64>(static_cast<u32>(v96)));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) - static_cast<u64>(static_cast<u32>(v94))));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v97))) >> 10)));
    S32(v10 + 0x38ull, static_cast<u64>(static_cast<u32>(v98)));
    S32(v10 + 0x3cull, static_cast<u64>(static_cast<u32>(v35)));
}
void t_e9d5b0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = L16(a_r8 + 0x16ull);
    const u64 v3 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v2)))));
    const u64 v4 = a_rcx;
    const u64 v5 = L16(a_r8 + 0x12ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_r8;
    const u64 v8 = L16(a_r8 + 0x22ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x10ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x30ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x2ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x6ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v7 + 0x32ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(a_r8 + 0x20ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9))));
    const u64 v23 = L16(a_r8 + 0x26ull);
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v23)))));
    const u64 v25 = L16(a_r8 + 0x36ull);
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v25)))));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24))));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x17ull));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x32aull));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x1aaull));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x17ull));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) * 0x32aull));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28))));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x63ull));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) + 0x200ull));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33))));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) + static_cast<u64>(static_cast<u32>(v35))));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x1aaull));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32)) + 0x200ull));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v37))) >> 10)));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x1aaull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) - static_cast<u64>(static_cast<u32>(v34))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) * 0x63ull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) + 0x200ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) + static_cast<u64>(static_cast<u32>(v39))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v45))) >> 10)));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v46))) >> 10)));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x32aull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) - static_cast<u64>(static_cast<u32>(v43))));
    const u64 v51 = L16(v7);
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v51)))));
    S32(v4, static_cast<u64>(static_cast<u32>(v52)));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) + 0x200ull));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x63ull));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v53))) >> 10)));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) + 0x200ull));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + static_cast<u64>(static_cast<u32>(v56))));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x17ull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v57))) >> 10)));
    S32(v4 + 0x4ull, static_cast<u64>(static_cast<u32>(v59)));
    S32(v4 + 0x8ull, static_cast<u64>(static_cast<u32>(v44)));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x1aaull));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58)) - static_cast<u64>(static_cast<u32>(v54))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x63ull));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61)) + 0x200ull));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v63))) >> 10)));
    S32(v4 + 0xcull, static_cast<u64>(static_cast<u32>(v64)));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x32aull));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) + 0x200ull));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) + static_cast<u64>(static_cast<u32>(v66))));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x32aull));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v67))) >> 10)));
    S32(v4 + 0x10ull, static_cast<u64>(static_cast<u32>(v69)));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x1aaull));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68)) + 0x200ull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) + static_cast<u64>(static_cast<u32>(v71))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x17ull));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v72))) >> 10)));
    S32(v4 + 0x14ull, static_cast<u64>(static_cast<u32>(v74)));
    S32(v4 + 0x18ull, static_cast<u64>(static_cast<u32>(v44)));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) - static_cast<u64>(static_cast<u32>(v62))));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x63ull));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75)) + 0x200ull));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v77))) >> 10)));
    S32(v4 + 0x1cull, static_cast<u64>(static_cast<u32>(v78)));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x17ull));
    S64(v4 + 0x20ull, v44);
    S64(v4 + 0x28ull, v44);
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) - static_cast<u64>(static_cast<u32>(v76))));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80)) + 0x200ull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v81))) >> 10)));
    S32(v4 + 0x30ull, static_cast<u64>(static_cast<u32>(v82)));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0x32aull));
    const u64 v84 = v1;
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83)) + 0x200ull));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) * 0x1aaull));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0x63ull));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) + static_cast<u64>(static_cast<u32>(v85))));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) * 0x17ull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v88))) >> 10)));
    S32(v4 + 0x34ull, static_cast<u64>(static_cast<u32>(v90)));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x1aaull));
    S32(v4 + 0x38ull, static_cast<u64>(static_cast<u32>(v44)));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) - static_cast<u64>(static_cast<u32>(v87))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x145ull));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) + 0x200ull));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v94))) >> 10)));
    S32(v4 + 0x3cull, static_cast<u64>(static_cast<u32>(v95)));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x3a0ull));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) - static_cast<u64>(static_cast<u32>(v93))));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x4bull));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) + 0x200ull));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v99))) >> 10)));
    S32(v84, static_cast<u64>(static_cast<u32>(v100)));
    S32(v84 + 0x4ull, static_cast<u64>(static_cast<u32>(v21)));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x20eull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) - static_cast<u64>(static_cast<u32>(v98))));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x145ull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102)) + 0x200ull));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v104))) >> 10)));
    S32(v84 + 0x8ull, static_cast<u64>(static_cast<u32>(v105)));
    S32(v84 + 0xcull, static_cast<u64>(static_cast<u32>(v44)));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x3a0ull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) - static_cast<u64>(static_cast<u32>(v103))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x4bull));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) + 0x200ull));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v109))) >> 10)));
    S32(v84 + 0x10ull, static_cast<u64>(static_cast<u32>(v110)));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x32aull));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) + 0x200ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v91)) + static_cast<u64>(static_cast<u32>(v112))));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x20eull));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v113))) >> 10)));
    S32(v84 + 0x14ull, static_cast<u64>(static_cast<u32>(v115)));
    const u64 v116 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) - static_cast<u64>(static_cast<u32>(v108))));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0x145ull));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) + 0x200ull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v119))) >> 10)));
    S32(v84 + 0x18ull, static_cast<u64>(static_cast<u32>(v120)));
    S64(v84 + 0x1cull, v116);
    S64(v84 + 0x24ull, v116);
    S32(v84 + 0x2cull, static_cast<u64>(static_cast<u32>(v116)));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) * 0x3a0ull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) - static_cast<u64>(static_cast<u32>(v118))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x63ull));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + 0x200ull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v124))) >> 10)));
    S32(v84 + 0x30ull, static_cast<u64>(static_cast<u32>(v125)));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x17ull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) - static_cast<u64>(static_cast<u32>(v123))));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) * 0x4bull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) + 0x200ull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v129))) >> 10)));
    S32(v84 + 0x34ull, static_cast<u64>(static_cast<u32>(v130)));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0x20eull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131)) - static_cast<u64>(static_cast<u32>(v128))));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v132)) + 0x200ull));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v133))) >> 10)));
    S32(v84 + 0x38ull, static_cast<u64>(static_cast<u32>(v134)));
    S32(v84 + 0x3cull, static_cast<u64>(static_cast<u32>(v116)));
}
void t_e9d860(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = L16(a_r8 + 0x16ull);
    const u64 v3 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v2)))));
    const u64 v4 = a_rcx;
    const u64 v5 = L16(a_r8 + 0x12ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_r8;
    const u64 v8 = L16(a_r8 + 0x10ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x30ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x2ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x6ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x20ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(a_r8 + 0x40ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v7 + 0x32ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = L16(v7 + 0x42ull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v22)))));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9))));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x32aull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x1aaull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) + 0x200ull));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) + static_cast<u64>(static_cast<u32>(v27))));
    const u64 v29 = L16(v7 + 0x46ull);
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v29)))));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v28))) >> 10)));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31))));
    const u64 v33 = L16(a_r8 + 0x22ull);
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v33)))));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34))));
    const u64 v36 = L16(a_r8 + 0x26ull);
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v36)))));
    const u64 v38 = L16(a_r8 + 0x36ull);
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v38)))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x1aaull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) * 0x32aull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) + 0x200ull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + static_cast<u64>(static_cast<u32>(v43))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x17ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v44))) >> 10)));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x63ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48))));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) - static_cast<u64>(static_cast<u32>(v49))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) * 0x63ull));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) + 0x200ull));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x17ull));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v53))) >> 10)));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x17ull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x1aaull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) - static_cast<u64>(static_cast<u32>(v52))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) * 0x63ull));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) + 0x200ull));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58)) + 0x200ull));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v61))) >> 10)));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x32aull));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) - static_cast<u64>(static_cast<u32>(v60))));
    const u64 v67 = L16(v7);
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v67)))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32))));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) + 0x200ull));
    S32(v4, static_cast<u64>(static_cast<u32>(v68)));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x63ull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) + static_cast<u64>(static_cast<u32>(v65))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v70))) >> 10)));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v72))) >> 10)));
    S32(v4 + 0x4ull, static_cast<u64>(static_cast<u32>(v74)));
    S32(v4 + 0x8ull, static_cast<u64>(static_cast<u32>(v19)));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x17ull));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x1aaull));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75)) - static_cast<u64>(static_cast<u32>(v71))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) + 0x200ull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v78))) >> 10)));
    S32(v4 + 0xcull, static_cast<u64>(static_cast<u32>(v79)));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x32aull));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80)) + 0x200ull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) + static_cast<u64>(static_cast<u32>(v81))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) * 0x32aull));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v82))) >> 10)));
    S32(v4 + 0x10ull, static_cast<u64>(static_cast<u32>(v84)));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x1aaull));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83)) + 0x200ull));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85)) + static_cast<u64>(static_cast<u32>(v86))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) * 0x32aull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v87))) >> 10)));
    S32(v4 + 0x14ull, static_cast<u64>(static_cast<u32>(v89)));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x1aaull));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) + 0x200ull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) + static_cast<u64>(static_cast<u32>(v91))));
    const u64 v93 = v1;
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64))));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v92))) >> 10)));
    S32(v4 + 0x18ull, static_cast<u64>(static_cast<u32>(v96)));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) * 0x63ull));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x17ull));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) * 0x1aaull));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98)) - static_cast<u64>(static_cast<u32>(v97))));
    const u64 v101 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) + 0x200ull));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v102))) >> 10)));
    S32(v4 + 0x1cull, static_cast<u64>(static_cast<u32>(v103)));
    S64(v4 + 0x20ull, v101);
    S64(v4 + 0x28ull, v101);
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x63ull));
    const u64 v105 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x17ull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) - static_cast<u64>(static_cast<u32>(v104))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x63ull));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) + 0x200ull));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v109))) >> 10)));
    S32(v4 + 0x30ull, static_cast<u64>(static_cast<u32>(v110)));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x32aull));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) + 0x200ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) + static_cast<u64>(static_cast<u32>(v112))));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) * 0x17ull));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v113))) >> 10)));
    S32(v4 + 0x34ull, static_cast<u64>(static_cast<u32>(v115)));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x1aaull));
    S32(v4 + 0x38ull, static_cast<u64>(static_cast<u32>(v73)));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) - static_cast<u64>(static_cast<u32>(v108))));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x145ull));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) + 0x200ull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v119))) >> 10)));
    S32(v4 + 0x3cull, static_cast<u64>(static_cast<u32>(v120)));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x3a0ull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) - static_cast<u64>(static_cast<u32>(v118))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x4bull));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + 0x200ull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v124))) >> 10)));
    S32(v93, static_cast<u64>(static_cast<u32>(v125)));
    S32(v93 + 0x4ull, static_cast<u64>(static_cast<u32>(v17)));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x20eull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) - static_cast<u64>(static_cast<u32>(v123))));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) * 0x145ull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) + 0x200ull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v129))) >> 10)));
    S32(v93 + 0x8ull, static_cast<u64>(static_cast<u32>(v130)));
    S32(v93 + 0xcull, static_cast<u64>(static_cast<u32>(v105)));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x3a0ull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131)) - static_cast<u64>(static_cast<u32>(v128))));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x4bull));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v132)) + 0x200ull));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v134))) >> 10)));
    S32(v93 + 0x10ull, static_cast<u64>(static_cast<u32>(v135)));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x32aull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136)) + 0x200ull));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) + static_cast<u64>(static_cast<u32>(v137))));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) * 0x20eull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v138))) >> 10)));
    S32(v93 + 0x14ull, static_cast<u64>(static_cast<u32>(v140)));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v139)) - static_cast<u64>(static_cast<u32>(v133))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x145ull));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) + 0x200ull));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v143))) >> 10)));
    S32(v93 + 0x18ull, static_cast<u64>(static_cast<u32>(v144)));
    S64(v93 + 0x1cull, v105);
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) * 0x3a0ull));
    S64(v93 + 0x24ull, v105);
    S32(v93 + 0x2cull, static_cast<u64>(static_cast<u32>(v105)));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) - static_cast<u64>(static_cast<u32>(v142))));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x63ull));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v146)) + 0x200ull));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v148))) >> 10)));
    S32(v93 + 0x30ull, static_cast<u64>(static_cast<u32>(v149)));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x17ull));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) - static_cast<u64>(static_cast<u32>(v147))));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) + 0x200ull));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v152))) >> 10)));
    S32(v93 + 0x34ull, static_cast<u64>(static_cast<u32>(v153)));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x20eull));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) * 0x4bull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) - static_cast<u64>(static_cast<u32>(v155))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) + 0x200ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v157))) >> 10)));
    S32(v93 + 0x38ull, static_cast<u64>(static_cast<u32>(v158)));
    S32(v93 + 0x3cull, static_cast<u64>(static_cast<u32>(v105)));
}
void t_e9db60(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = L16(a_r8 + 0x16ull);
    const u64 v3 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v2)))));
    const u64 v4 = a_rcx;
    const u64 v5 = L16(a_r8 + 0x12ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_r8;
    const u64 v8 = L16(a_r8 + 0x10ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x30ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x40ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(v7 + 0x32ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(v7 + 0x2ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v7 + 0x6ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v7 + 0x42ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = L16(v7 + 0x46ull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v22)))));
    const u64 v24 = L16(v7 + 0x48ull);
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v24)))));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11))));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9))));
    const u64 v28 = L16(a_r8 + 0x20ull);
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v28)))));
    const u64 v30 = L16(a_r8 + 0x36ull);
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v30)))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29))));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x32aull));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x1aaull));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x32aull));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33)) + 0x200ull));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) + static_cast<u64>(static_cast<u32>(v36))));
    const u64 v38 = L16(v7 + 0x8ull);
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v38)))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) + 0x200ull));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v37))) >> 10)));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x1aaull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) + static_cast<u64>(static_cast<u32>(v40))));
    const u64 v45 = L16(v7 + 0x38ull);
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v45)))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46))));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v44))) >> 10)));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48))));
    const u64 v50 = L16(v7 + 0x18ull);
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v50)))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51))));
    const u64 v53 = L16(v7 + 0x28ull);
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v53)))));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54))));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x63ull));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49))));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x17ull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58)) - static_cast<u64>(static_cast<u32>(v56))));
    const u64 v61 = L16(v7 + 0x22ull);
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v61)))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) + 0x200ull));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62))));
    const u64 v65 = L16(v7 + 0x26ull);
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v65)))));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v63))) >> 10)));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x17ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x63ull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x1aaull));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) - static_cast<u64>(static_cast<u32>(v71))));
    const u64 v75 = L16(v7);
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v75)))));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74)) + 0x200ull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v78))) >> 10)));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    S32(v4, static_cast<u64>(static_cast<u32>(v76)));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x32aull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x63ull));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81)) + 0x200ull));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) + static_cast<u64>(static_cast<u32>(v83))));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x17ull));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v84))) >> 10)));
    S32(v4 + 0x4ull, static_cast<u64>(static_cast<u32>(v86)));
    S32(v4 + 0x8ull, static_cast<u64>(static_cast<u32>(v13)));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x1aaull));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85)) - static_cast<u64>(static_cast<u32>(v82))));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) + 0x200ull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v89))) >> 10)));
    S32(v4 + 0xcull, static_cast<u64>(static_cast<u32>(v90)));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x32aull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v91)) + 0x200ull));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87)) + static_cast<u64>(static_cast<u32>(v92))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) * 0x32aull));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v93))) >> 10)));
    S32(v4 + 0x10ull, static_cast<u64>(static_cast<u32>(v95)));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x1aaull));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) + 0x200ull));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) + static_cast<u64>(static_cast<u32>(v97))));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v98))) >> 10)));
    S32(v4 + 0x14ull, static_cast<u64>(static_cast<u32>(v100)));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x32aull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) * 0x63ull));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x1aaull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) + 0x200ull));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103)) + static_cast<u64>(static_cast<u32>(v104))));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x17ull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v105))) >> 10)));
    S32(v4 + 0x18ull, static_cast<u64>(static_cast<u32>(v107)));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x1aaull));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) - static_cast<u64>(static_cast<u32>(v102))));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) + 0x200ull));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v110))) >> 10)));
    S32(v4 + 0x1cull, static_cast<u64>(static_cast<u32>(v111)));
    S32(v4 + 0x20ull, static_cast<u64>(static_cast<u32>(v39)));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47))));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x63ull));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x32aull));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) + 0x200ull));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) + static_cast<u64>(static_cast<u32>(v115))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x17ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v116))) >> 10)));
    S32(v4 + 0x24ull, static_cast<u64>(static_cast<u32>(v118)));
    S32(v4 + 0x28ull, static_cast<u64>(static_cast<u32>(v25)));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80))));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) - static_cast<u64>(static_cast<u32>(v113))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x63ull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) + 0x200ull));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v123))) >> 10)));
    S32(v4 + 0x2cull, static_cast<u64>(static_cast<u32>(v124)));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x17ull));
    const u64 v126 = v1;
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x1aaull));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) - static_cast<u64>(static_cast<u32>(v121))));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x63ull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) + 0x200ull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v130))) >> 10)));
    S32(v4 + 0x30ull, static_cast<u64>(static_cast<u32>(v132)));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) * 0x32aull));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) + 0x200ull));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) + static_cast<u64>(static_cast<u32>(v134))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x17ull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v135))) >> 10)));
    S32(v4 + 0x34ull, static_cast<u64>(static_cast<u32>(v137)));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136)) - static_cast<u64>(static_cast<u32>(v129))));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) * 0x63ull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) + 0x200ull));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v140))) >> 10)));
    S32(v4 + 0x38ull, static_cast<u64>(static_cast<u32>(v141)));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x17ull));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) - static_cast<u64>(static_cast<u32>(v139))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x145ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) + 0x200ull));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v145))) >> 10)));
    S32(v4 + 0x3cull, static_cast<u64>(static_cast<u32>(v146)));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x3a0ull));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) - static_cast<u64>(static_cast<u32>(v144))));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32))));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) + 0x200ull));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v150))) >> 10)));
    S32(v126, static_cast<u64>(static_cast<u32>(v151)));
    S32(v126 + 0x4ull, static_cast<u64>(static_cast<u32>(v149)));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x4bull));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x20eull));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v153)) - static_cast<u64>(static_cast<u32>(v152))));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) * 0x145ull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) + 0x200ull));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v156))) >> 10)));
    S32(v126 + 0x8ull, static_cast<u64>(static_cast<u32>(v157)));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x3a0ull));
    S32(v126 + 0xcull, static_cast<u64>(static_cast<u32>(v131)));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) - static_cast<u64>(static_cast<u32>(v155))));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v159)) + 0x200ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v160))) >> 10)));
    S32(v126 + 0x10ull, static_cast<u64>(static_cast<u32>(v161)));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) * 0x32aull));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x1aaull));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v162)) + 0x200ull));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x4bull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) + static_cast<u64>(static_cast<u32>(v164))));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) * 0x20eull));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v166))) >> 10)));
    S32(v126 + 0x14ull, static_cast<u64>(static_cast<u32>(v168)));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v167)) - static_cast<u64>(static_cast<u32>(v165))));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x145ull));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v169)) + 0x200ull));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v171))) >> 10)));
    S32(v126 + 0x18ull, static_cast<u64>(static_cast<u32>(v172)));
    S32(v126 + 0x1cull, static_cast<u64>(static_cast<u32>(v131)));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x3a0ull));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v173)) - static_cast<u64>(static_cast<u32>(v170))));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55))));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v174)) + 0x200ull));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v176))) >> 10)));
    S32(v126 + 0x20ull, static_cast<u64>(static_cast<u32>(v177)));
    S32(v126 + 0x24ull, static_cast<u64>(static_cast<u32>(v175)));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x4bull));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x20eull));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) - static_cast<u64>(static_cast<u32>(v178))));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) * 0x145ull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v180)) + 0x200ull));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v182))) >> 10)));
    S32(v126 + 0x28ull, static_cast<u64>(static_cast<u32>(v183)));
    S32(v126 + 0x2cull, static_cast<u64>(static_cast<u32>(v131)));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x3a0ull));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v184)) - static_cast<u64>(static_cast<u32>(v181))));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) * 0x63ull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v185)) + 0x200ull));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v187))) >> 10)));
    S32(v126 + 0x30ull, static_cast<u64>(static_cast<u32>(v188)));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x17ull));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v189)) - static_cast<u64>(static_cast<u32>(v186))));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x4bull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v190)) + 0x200ull));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v192))) >> 10)));
    S32(v126 + 0x34ull, static_cast<u64>(static_cast<u32>(v193)));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) * 0x20eull));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) - static_cast<u64>(static_cast<u32>(v191))));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) + 0x200ull));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v196))) >> 10)));
    S32(v126 + 0x38ull, static_cast<u64>(static_cast<u32>(v197)));
    S32(v126 + 0x3cull, static_cast<u64>(static_cast<u32>(v131)));
}
void t_e9df20(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x16ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = L16(a_r8 + 0x12ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x10ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x1aull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(v5 + 0x3aull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x30ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x40ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v5 + 0x8ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v5 + 0x48ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = L16(v5 + 0x2ull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v22)))));
    const u64 v24 = L16(v5 + 0x6ull);
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v24)))));
    const u64 v26 = L16(v5 + 0xaull);
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v26)))));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9))));
    const u64 v29 = L16(a_r8 + 0x20ull);
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v29)))));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15))));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x168ull));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x32aull));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) - static_cast<u64>(static_cast<u32>(v33))));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x1aaull));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) + 0x200ull));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) + static_cast<u64>(static_cast<u32>(v35))));
    const u64 v39 = L16(a_r8 + 0x36ull);
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v39)))));
    const u64 v41 = L16(a_r8 + 0x32ull);
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v41)))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v38))) >> 10)));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x168ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x32aull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) - static_cast<u64>(static_cast<u32>(v45))));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) * 0x1aaull));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) + 0x200ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) + static_cast<u64>(static_cast<u32>(v47))));
    const u64 v51 = L16(v5 + 0x38ull);
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v51)))));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v50))) >> 10)));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53))));
    const u64 v55 = L16(v5 + 0x42ull);
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v55)))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56))));
    const u64 v58 = L16(v5 + 0x46ull);
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v58)))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59))));
    const u64 v62 = L16(v5 + 0x4aull);
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v62)))));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63))));
    const u64 v65 = L16(v5 + 0x18ull);
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v65)))));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66))));
    const u64 v68 = L16(v5 + 0x28ull);
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v68)))));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x17ull));
    const u64 v72 = v2;
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x1f6ull));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) + static_cast<u64>(static_cast<u32>(v71))));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x63ull));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32))));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74)) - static_cast<u64>(static_cast<u32>(v75))));
    const u64 v78 = L16(v5 + 0x22ull);
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v78)))));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) + 0x200ull));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    const u64 v82 = L16(v5 + 0x26ull);
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v82)))));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v80))) >> 10)));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83))));
    const u64 v87 = L16(v5 + 0x2aull);
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v87)))));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x1f6ull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88))));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) * 0x17ull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) + static_cast<u64>(static_cast<u32>(v91))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x63ull));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) - static_cast<u64>(static_cast<u32>(v93))));
    const u64 v95 = L16(v5);
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v95)))));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28))));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) + 0x200ull));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v98))) >> 10)));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99))));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x32aull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) * 0x1aaull));
    S32(v72, static_cast<u64>(static_cast<u32>(v96)));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) + 0x200ull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102)) + static_cast<u64>(static_cast<u32>(v103))));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v104))) >> 10)));
    S32(v72 + 0x4ull, static_cast<u64>(static_cast<u32>(v105)));
    S32(v72 + 0x8ull, static_cast<u64>(static_cast<u32>(v17)));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x1aaull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x63ull));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) * 0x17ull));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) + 0x200ull));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) - static_cast<u64>(static_cast<u32>(v108))));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x168ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) + 0x200ull));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v113))) >> 10)));
    S32(v72 + 0xcull, static_cast<u64>(static_cast<u32>(v114)));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) * 0x32aull));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) - static_cast<u64>(static_cast<u32>(v112))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x1aaull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) + 0x200ull));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) + static_cast<u64>(static_cast<u32>(v118))));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x168ull));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v119))) >> 10)));
    S32(v72 + 0x10ull, static_cast<u64>(static_cast<u32>(v121)));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) * 0x32aull));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) + static_cast<u64>(static_cast<u32>(v122))));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61)) * 0x32aull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v123))) >> 10)));
    S32(v72 + 0x14ull, static_cast<u64>(static_cast<u32>(v125)));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67)) * 0x1aaull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) - static_cast<u64>(static_cast<u32>(v120))));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) * 0x1aaull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) + 0x200ull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) + 0x200ull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) + static_cast<u64>(static_cast<u32>(v130))));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) * 0x63ull));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v131))) >> 10)));
    S32(v72 + 0x18ull, static_cast<u64>(static_cast<u32>(v133)));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x17ull));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v134)) - static_cast<u64>(static_cast<u32>(v132))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) + 0x200ull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v136))) >> 10)));
    S32(v72 + 0x1cull, static_cast<u64>(static_cast<u32>(v137)));
    S32(v72 + 0x20ull, static_cast<u64>(static_cast<u32>(v19)));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60))));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) * 0x32aull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) * 0x63ull));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) + static_cast<u64>(static_cast<u32>(v139))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v141))) >> 10)));
    S32(v72 + 0x24ull, static_cast<u64>(static_cast<u32>(v142)));
    S32(v72 + 0x28ull, static_cast<u64>(static_cast<u32>(v21)));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) * 0x17ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) - static_cast<u64>(static_cast<u32>(v140))));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) * 0x63ull));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85))));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) + 0x200ull));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v148))) >> 10)));
    S32(v72 + 0x2cull, static_cast<u64>(static_cast<u32>(v149)));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x1f6ull));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100))));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x1aaull));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) - static_cast<u64>(static_cast<u32>(v146))));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x17ull));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) + 0x200ull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v153)) + static_cast<u64>(static_cast<u32>(v155))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61)) * 0x63ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v156))) >> 10)));
    S32(v72 + 0x30ull, static_cast<u64>(static_cast<u32>(v158)));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) * 0x32aull));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v159)) + 0x200ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) + static_cast<u64>(static_cast<u32>(v160))));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x1f6ull));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v161))) >> 10)));
    S32(v72 + 0x34ull, static_cast<u64>(static_cast<u32>(v163)));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v162)) - static_cast<u64>(static_cast<u32>(v157))));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) * 0x17ull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v165)) + 0x200ull));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) + static_cast<u64>(static_cast<u32>(v166))));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) * 0x63ull));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v167))) >> 10)));
    S32(v72 + 0x38ull, static_cast<u64>(static_cast<u32>(v169)));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x17ull));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) - static_cast<u64>(static_cast<u32>(v168))));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) + 0x200ull));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v172))) >> 10)));
    S32(v72 + 0x3cull, static_cast<u64>(static_cast<u32>(v173)));
    const u64 v174 = v1;
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x145ull));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) * 0x3a0ull));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v176)) - static_cast<u64>(static_cast<u32>(v175))));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31))));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v177)) + 0x200ull));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v179))) >> 10)));
    S32(v174, static_cast<u64>(static_cast<u32>(v180)));
    S32(v174 + 0x4ull, static_cast<u64>(static_cast<u32>(v178)));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) * 0x4bull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x20eull));
    const u64 v183 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v182)) - static_cast<u64>(static_cast<u32>(v181))));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) * 0x145ull));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v184)) + 0x200ull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v186))) >> 10)));
    S32(v174 + 0x8ull, static_cast<u64>(static_cast<u32>(v187)));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x3a0ull));
    S32(v174 + 0xcull, static_cast<u64>(static_cast<u32>(v183)));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v188)) - static_cast<u64>(static_cast<u32>(v185))));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) * 0x168ull));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v189)) + 0x200ull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v191))) >> 10)));
    S32(v174 + 0x10ull, static_cast<u64>(static_cast<u32>(v192)));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) * 0x32aull));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) - static_cast<u64>(static_cast<u32>(v190))));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81)) * 0x1aaull));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) + 0x200ull));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) + static_cast<u64>(static_cast<u32>(v196))));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x4bull));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v197))) >> 10)));
    S32(v174 + 0x14ull, static_cast<u64>(static_cast<u32>(v199)));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) * 0x20eull));
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v200)) - static_cast<u64>(static_cast<u32>(v198))));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) * 0x145ull));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v201)) + 0x200ull));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v203))) >> 10)));
    S32(v174 + 0x18ull, static_cast<u64>(static_cast<u32>(v204)));
    S32(v174 + 0x1cull, static_cast<u64>(static_cast<u32>(v183)));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) * 0x3a0ull));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v205)) - static_cast<u64>(static_cast<u32>(v202))));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70))));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v206)) + 0x200ull));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v208))) >> 10)));
    S32(v174 + 0x20ull, static_cast<u64>(static_cast<u32>(v209)));
    S32(v174 + 0x24ull, static_cast<u64>(static_cast<u32>(v207)));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) * 0x4bull));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) * 0x20eull));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) - static_cast<u64>(static_cast<u32>(v210))));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) * 0x145ull));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v212)) + 0x200ull));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v214))) >> 10)));
    S32(v174 + 0x28ull, static_cast<u64>(static_cast<u32>(v215)));
    S32(v174 + 0x2cull, static_cast<u64>(static_cast<u32>(v183)));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x3a0ull));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v216)) - static_cast<u64>(static_cast<u32>(v213))));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) * 0x63ull));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) + 0x200ull));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v219))) >> 10)));
    S32(v174 + 0x30ull, static_cast<u64>(static_cast<u32>(v220)));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) * 0x1f6ull));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v221)) - static_cast<u64>(static_cast<u32>(v218))));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81)) * 0x17ull));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v223)) + 0x200ull));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v222)) + static_cast<u64>(static_cast<u32>(v224))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x4bull));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v225))) >> 10)));
    S32(v174 + 0x34ull, static_cast<u64>(static_cast<u32>(v227)));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) * 0x20eull));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v228)) - static_cast<u64>(static_cast<u32>(v226))));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v229)) + 0x200ull));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v230))) >> 10)));
    S32(v174 + 0x38ull, static_cast<u64>(static_cast<u32>(v231)));
    S32(v174 + 0x3cull, static_cast<u64>(static_cast<u32>(v183)));
}
void t_e9e370(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x10ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = L16(a_r8 + 0x16ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x1aull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x12ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x30ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x32ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x36ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4))));
    const u64 v19 = L16(a_r8 + 0x20ull);
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v19)))));
    const u64 v21 = L16(a_r8 + 0x40ull);
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v21)))));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v20))));
    const u64 v24 = L16(a_r8 + 0x50ull);
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v24)))));
    const u64 v26 = L16(a_r8 + 0x3aull);
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v26)))));
    const u64 v28 = L16(v5 + 0x56ull);
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v28)))));
    const u64 v30 = L16(v5 + 0x5aull);
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v30)))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25))));
    const u64 v33 = L16(v5 + 0x8ull);
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v33)))));
    const u64 v35 = L16(v5 + 0x48ull);
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v35)))));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13))));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x168ull));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x32aull));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x32aull));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) - static_cast<u64>(static_cast<u32>(v38))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x1aaull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) + 0x200ull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) + static_cast<u64>(static_cast<u32>(v41))));
    const u64 v45 = L16(v5 + 0x52ull);
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v45)))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v44))) >> 10)));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x168ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) - static_cast<u64>(static_cast<u32>(v49))));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x1aaull));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) + 0x200ull));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) + static_cast<u64>(static_cast<u32>(v50))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) * 0x32aull));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v53))) >> 10)));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55))));
    const u64 v57 = L16(v5 + 0x42ull);
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v57)))));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = L16(v5 + 0x46ull);
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v60)))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61))));
    const u64 v63 = L16(v5 + 0x4aull);
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v63)))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64))));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x168ull));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) - static_cast<u64>(static_cast<u32>(v66))));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x1aaull));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68)) + 0x200ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) + static_cast<u64>(static_cast<u32>(v67))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x1f6ull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v70))) >> 10)));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72))));
    const u64 v74 = L16(v5 + 0x18ull);
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v74)))));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75))));
    const u64 v77 = L16(v5 + 0x28ull);
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v77)))));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78))));
    const u64 v80 = L16(v5 + 0x38ull);
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v80)))));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81))));
    const u64 v83 = L16(v5 + 0x58ull);
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v83)))));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84))));
    const u64 v86 = L16(v5 + 0x2ull);
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v86)))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87))));
    const u64 v89 = L16(v5 + 0x6ull);
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v89)))));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90))));
    const u64 v92 = L16(v5 + 0xaull);
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v92)))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93))));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x17ull));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71)) + static_cast<u64>(static_cast<u32>(v95))));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x63ull));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) - static_cast<u64>(static_cast<u32>(v97))));
    const u64 v99 = L16(v5 + 0x22ull);
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v99)))));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100))));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98)) + 0x200ull));
    const u64 v103 = L16(v5 + 0x26ull);
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v103)))));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v102))) >> 10)));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104))));
    const u64 v107 = L16(v5 + 0x2aull);
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v107)))));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105))));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x1f6ull));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108))));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x17ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) + static_cast<u64>(static_cast<u32>(v112))));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73))));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x63ull));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) - static_cast<u64>(static_cast<u32>(v115))));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x17ull));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) + 0x200ull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v119))) >> 10)));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120))));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x1f6ull));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + static_cast<u64>(static_cast<u32>(v118))));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) * 0x63ull));
    const u64 v125 = v2;
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v123)) - static_cast<u64>(static_cast<u32>(v124))));
    const u64 v127 = L16(v5);
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v127)))));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) + 0x200ull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v130))) >> 10)));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131))));
    S32(v125, static_cast<u64>(static_cast<u32>(v128)));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x1aaull));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) * 0x32aull));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v134)) + static_cast<u64>(static_cast<u32>(v133))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x168ull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) - static_cast<u64>(static_cast<u32>(v136))));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) * 0x63ull));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) + 0x200ull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v139))) >> 10)));
    S32(v125 + 0x4ull, static_cast<u64>(static_cast<u32>(v140)));
    S32(v125 + 0x8ull, static_cast<u64>(static_cast<u32>(v22)));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x1f6ull));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) - static_cast<u64>(static_cast<u32>(v138))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x17ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) + 0x200ull));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) + static_cast<u64>(static_cast<u32>(v145))));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x168ull));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v146))) >> 10)));
    S32(v125 + 0xcull, static_cast<u64>(static_cast<u32>(v148)));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v91)) * 0x32aull));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) - static_cast<u64>(static_cast<u32>(v147))));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) * 0x1aaull));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) + 0x200ull));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) + static_cast<u64>(static_cast<u32>(v152))));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x1aaull));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v153))) >> 10)));
    S32(v125 + 0x10ull, static_cast<u64>(static_cast<u32>(v155)));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) * 0x32aull));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) + static_cast<u64>(static_cast<u32>(v154))));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x168ull));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) - static_cast<u64>(static_cast<u32>(v158))));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) * 0x168ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v159)) + 0x200ull));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v161))) >> 10)));
    S32(v125 + 0x14ull, static_cast<u64>(static_cast<u32>(v162)));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x32aull));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) - static_cast<u64>(static_cast<u32>(v160))));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x1aaull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v165)) + 0x200ull));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) + static_cast<u64>(static_cast<u32>(v166))));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) * 0x63ull));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v167))) >> 10)));
    S32(v125 + 0x18ull, static_cast<u64>(static_cast<u32>(v169)));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x1f6ull));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) - static_cast<u64>(static_cast<u32>(v168))));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x17ull));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172)) + 0x200ull));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) + static_cast<u64>(static_cast<u32>(v173))));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x1aaull));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v174))) >> 10)));
    S32(v125 + 0x1cull, static_cast<u64>(static_cast<u32>(v176)));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) * 0x32aull));
    S32(v125 + 0x20ull, static_cast<u64>(static_cast<u32>(v34)));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85))));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v177)) + static_cast<u64>(static_cast<u32>(v175))));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) * 0x168ull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) - static_cast<u64>(static_cast<u32>(v180))));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181)) + 0x200ull));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v182))) >> 10)));
    S32(v125 + 0x24ull, static_cast<u64>(static_cast<u32>(v183)));
    S32(v125 + 0x28ull, static_cast<u64>(static_cast<u32>(v36)));
    const u64 v184 = v1;
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82))));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v132))));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121))));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v185)) * 0x63ull));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) * 0x1f6ull));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v189)) - static_cast<u64>(static_cast<u32>(v188))));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x17ull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v191)) + 0x200ull));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v190)) + static_cast<u64>(static_cast<u32>(v192))));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v91)) * 0x63ull));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v193))) >> 10)));
    S32(v125 + 0x2cull, static_cast<u64>(static_cast<u32>(v195)));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x1f6ull));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v196)) - static_cast<u64>(static_cast<u32>(v194))));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) * 0x17ull));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v198)) + 0x200ull));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v197)) + static_cast<u64>(static_cast<u32>(v199))));
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) * 0x168ull));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v200))) >> 10)));
    S32(v125 + 0x30ull, static_cast<u64>(static_cast<u32>(v202)));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) * 0x32aull));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) - static_cast<u64>(static_cast<u32>(v201))));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x1aaull));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v205)) + 0x200ull));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) + static_cast<u64>(static_cast<u32>(v206))));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x63ull));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v207))) >> 10)));
    S32(v125 + 0x34ull, static_cast<u64>(static_cast<u32>(v209)));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) * 0x1f6ull));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v210)) - static_cast<u64>(static_cast<u32>(v208))));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x17ull));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v212)) + 0x200ull));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + static_cast<u64>(static_cast<u32>(v213))));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) * 0x63ull));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v214))) >> 10)));
    S32(v125 + 0x38ull, static_cast<u64>(static_cast<u32>(v216)));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) * 0x1f6ull));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) - static_cast<u64>(static_cast<u32>(v215))));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x17ull));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v219)) + 0x200ull));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) + static_cast<u64>(static_cast<u32>(v220))));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) * 0x145ull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v221))) >> 10)));
    S32(v125 + 0x3cull, static_cast<u64>(static_cast<u32>(v223)));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x3a0ull));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v224)) - static_cast<u64>(static_cast<u32>(v222))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0xdaull));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v226)) + 0x200ull));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) + static_cast<u64>(static_cast<u32>(v227))));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23))));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v228))) >> 10)));
    S32(v184, static_cast<u64>(static_cast<u32>(v230)));
    S32(v184 + 0x4ull, static_cast<u64>(static_cast<u32>(v229)));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) * 0x20eull));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x313ull));
    const u64 v233 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v232)) + static_cast<u64>(static_cast<u32>(v231))));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x4bull));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v234)) - static_cast<u64>(static_cast<u32>(v235))));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) * 0x145ull));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v236)) + 0x200ull));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v238))) >> 10)));
    S32(v184 + 0x8ull, static_cast<u64>(static_cast<u32>(v239)));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x3a0ull));
    S32(v184 + 0xcull, static_cast<u64>(static_cast<u32>(v233)));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) - static_cast<u64>(static_cast<u32>(v237))));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0xdaull));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v242)) + 0x200ull));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v241)) + static_cast<u64>(static_cast<u32>(v243))));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x168ull));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v244))) >> 10)));
    S32(v184 + 0x10ull, static_cast<u64>(static_cast<u32>(v246)));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) * 0x32aull));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v247)) - static_cast<u64>(static_cast<u32>(v245))));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) * 0x1aaull));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v249)) + 0x200ull));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v248)) + static_cast<u64>(static_cast<u32>(v250))));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v251))) >> 10)));
    S32(v184 + 0x14ull, static_cast<u64>(static_cast<u32>(v252)));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x313ull));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) * 0x20eull));
    const u64 v255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v253)) + static_cast<u64>(static_cast<u32>(v254))));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x4bull));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v255)) - static_cast<u64>(static_cast<u32>(v256))));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v185)) * 0x145ull));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v257)) + 0x200ull));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v259))) >> 10)));
    S32(v184 + 0x18ull, static_cast<u64>(static_cast<u32>(v260)));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x3a0ull));
    S32(v184 + 0x1cull, static_cast<u64>(static_cast<u32>(v233)));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v261)) - static_cast<u64>(static_cast<u32>(v258))));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) * 0xdaull));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v263)) + 0x200ull));
    const u64 v265 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v262)) + static_cast<u64>(static_cast<u32>(v264))));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v265))) >> 10)));
    S32(v184 + 0x20ull, static_cast<u64>(static_cast<u32>(v267)));
    S32(v184 + 0x24ull, static_cast<u64>(static_cast<u32>(v266)));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v185)) * 0x20eull));
    const u64 v269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) * 0x313ull));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v269)) + static_cast<u64>(static_cast<u32>(v268))));
    const u64 v271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x4bull));
    const u64 v272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v270)) - static_cast<u64>(static_cast<u32>(v271))));
    const u64 v273 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x3a0ull));
    const u64 v274 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v272)) + 0x200ull));
    const u64 v275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v274))) >> 10)));
    S32(v184 + 0x28ull, static_cast<u64>(static_cast<u32>(v275)));
    S32(v184 + 0x2cull, static_cast<u64>(static_cast<u32>(v233)));
    const u64 v276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) * 0xdaull));
    const u64 v277 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v276)) + static_cast<u64>(static_cast<u32>(v273))));
    const u64 v278 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) * 0x145ull));
    const u64 v279 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v277)) - static_cast<u64>(static_cast<u32>(v278))));
    const u64 v280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) * 0x63ull));
    const u64 v281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v279)) + 0x200ull));
    const u64 v282 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v281))) >> 10)));
    S32(v184 + 0x30ull, static_cast<u64>(static_cast<u32>(v282)));
    const u64 v283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x1f6ull));
    const u64 v284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v283)) - static_cast<u64>(static_cast<u32>(v280))));
    const u64 v285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) * 0x17ull));
    const u64 v286 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v285)) + 0x200ull));
    const u64 v287 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v284)) + static_cast<u64>(static_cast<u32>(v286))));
    const u64 v288 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) * 0x20eull));
    const u64 v289 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v287))) >> 10)));
    S32(v184 + 0x34ull, static_cast<u64>(static_cast<u32>(v289)));
    const u64 v290 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) * 0x313ull));
    const u64 v291 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v290)) + static_cast<u64>(static_cast<u32>(v288))));
    const u64 v292 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x4bull));
    const u64 v293 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v291)) - static_cast<u64>(static_cast<u32>(v292))));
    const u64 v294 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v293)) + 0x200ull));
    const u64 v295 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v294))) >> 10)));
    S32(v184 + 0x38ull, static_cast<u64>(static_cast<u32>(v295)));
    S32(v184 + 0x3cull, static_cast<u64>(static_cast<u32>(v233)));
}
void t_e9e8d0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x10ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = L16(a_r8 + 0x16ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x1aull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x12ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x30ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x36ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x32ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4))));
    const u64 v19 = L16(a_r8 + 0x20ull);
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v19)))));
    const u64 v21 = L16(a_r8 + 0x40ull);
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v21)))));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v20))));
    const u64 v24 = L16(a_r8 + 0x50ull);
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v24)))));
    const u64 v26 = L16(v5 + 0x56ull);
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v26)))));
    const u64 v28 = L16(v5 + 0x5aull);
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v28)))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25))));
    const u64 v31 = L16(a_r8 + 0x60ull);
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v31)))));
    const u64 v33 = L16(a_r8 + 0x3aull);
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v33)))));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32))));
    const u64 v36 = L16(v5 + 0x8ull);
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v36)))));
    const u64 v38 = L16(v5 + 0x48ull);
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v38)))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x168ull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x32aull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x32aull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) - static_cast<u64>(static_cast<u32>(v41))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x1aaull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) + 0x200ull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) + static_cast<u64>(static_cast<u32>(v44))));
    const u64 v48 = L16(v5 + 0x52ull);
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v48)))));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v47))) >> 10)));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) * 0x168ull));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) - static_cast<u64>(static_cast<u32>(v52))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x1aaull));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) + 0x200ull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) + static_cast<u64>(static_cast<u32>(v53))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x32aull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v56))) >> 10)));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = L16(v5 + 0x42ull);
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v60)))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61))));
    const u64 v63 = L16(v5 + 0x46ull);
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v63)))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64))));
    const u64 v66 = L16(v5 + 0x4aull);
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v66)))));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) * 0x168ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) - static_cast<u64>(static_cast<u32>(v69))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) * 0x1aaull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71)) + 0x200ull));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) + static_cast<u64>(static_cast<u32>(v70))));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x1f6ull));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v73))) >> 10)));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75))));
    const u64 v77 = L16(v5 + 0x18ull);
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v77)))));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78))));
    const u64 v80 = L16(v5 + 0x28ull);
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v80)))));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81))));
    const u64 v83 = L16(v5 + 0x38ull);
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v83)))));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84))));
    const u64 v86 = L16(v5 + 0x58ull);
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v86)))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87))));
    const u64 v89 = L16(v5 + 0x68ull);
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v89)))));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90))));
    const u64 v92 = L16(v5 + 0x2ull);
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v92)))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93))));
    const u64 v95 = L16(v5 + 0x6ull);
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v95)))));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96))));
    const u64 v98 = L16(v5 + 0xaull);
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v98)))));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99))));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x17ull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74)) + static_cast<u64>(static_cast<u32>(v101))));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x63ull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102)) - static_cast<u64>(static_cast<u32>(v103))));
    const u64 v105 = L16(v5 + 0x22ull);
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v105)))));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) + 0x200ull));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106))));
    const u64 v109 = L16(v5 + 0x26ull);
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v109)))));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v107))) >> 10)));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111))));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110))));
    const u64 v114 = L16(v5 + 0x2aull);
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v114)))));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x17ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76))));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) * 0x1f6ull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) + static_cast<u64>(static_cast<u32>(v117))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x63ull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) - static_cast<u64>(static_cast<u32>(v121))));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) * 0x17ull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v123)) + 0x200ull));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v125))) >> 10)));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126))));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) * 0x1f6ull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) + static_cast<u64>(static_cast<u32>(v124))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) * 0x63ull));
    const u64 v131 = v2;
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) - static_cast<u64>(static_cast<u32>(v130))));
    const u64 v133 = L16(v5 + 0x62ull);
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v133)))));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v132)) + 0x200ull));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v134))));
    const u64 v137 = L16(v5 + 0x66ull);
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v137)))));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v135))) >> 10)));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v139))));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138))));
    const u64 v142 = L16(v5 + 0x6aull);
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v142)))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143))));
    const u64 v145 = L16(v5);
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v145)))));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40))));
    S32(v131, static_cast<u64>(static_cast<u32>(v146)));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x1aaull));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x32aull));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) + static_cast<u64>(static_cast<u32>(v148))));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x168ull));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) - static_cast<u64>(static_cast<u32>(v151))));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x63ull));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) + 0x200ull));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v154))) >> 10)));
    S32(v131 + 0x4ull, static_cast<u64>(static_cast<u32>(v155)));
    S32(v131 + 0x8ull, static_cast<u64>(static_cast<u32>(v22)));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x1f6ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) - static_cast<u64>(static_cast<u32>(v153))));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x17ull));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v159)) + 0x200ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) + static_cast<u64>(static_cast<u32>(v160))));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) * 0x168ull));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v161))) >> 10)));
    S32(v131 + 0xcull, static_cast<u64>(static_cast<u32>(v163)));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) * 0x32aull));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) - static_cast<u64>(static_cast<u32>(v162))));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x1aaull));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v166)) + 0x200ull));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v165)) + static_cast<u64>(static_cast<u32>(v167))));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x1aaull));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v168))) >> 10)));
    S32(v131 + 0x10ull, static_cast<u64>(static_cast<u32>(v170)));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x32aull));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) + static_cast<u64>(static_cast<u32>(v169))));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x168ull));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172)) - static_cast<u64>(static_cast<u32>(v173))));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68)) * 0x168ull));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v174)) + 0x200ull));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v176))) >> 10)));
    S32(v131 + 0x14ull, static_cast<u64>(static_cast<u32>(v177)));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) * 0x32aull));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) - static_cast<u64>(static_cast<u32>(v175))));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x1aaull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v180)) + 0x200ull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) + static_cast<u64>(static_cast<u32>(v181))));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x63ull));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v182))) >> 10)));
    S32(v131 + 0x18ull, static_cast<u64>(static_cast<u32>(v184)));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x1f6ull));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v185)) - static_cast<u64>(static_cast<u32>(v183))));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x17ull));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) + 0x200ull));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) + static_cast<u64>(static_cast<u32>(v188))));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v189))) >> 10)));
    S32(v131 + 0x1cull, static_cast<u64>(static_cast<u32>(v190)));
    S32(v131 + 0x20ull, static_cast<u64>(static_cast<u32>(v37)));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) * 0x1aaull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85)) * 0x32aull));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88))));
    const u64 v194 = v1;
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v140))));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v192)) + static_cast<u64>(static_cast<u32>(v191))));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0x168ull));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v196)) - static_cast<u64>(static_cast<u32>(v197))));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v198)) + 0x200ull));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v199))) >> 10)));
    S32(v131 + 0x24ull, static_cast<u64>(static_cast<u32>(v200)));
    S32(v131 + 0x28ull, static_cast<u64>(static_cast<u32>(v39)));
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85))));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v201)) * 0x63ull));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0x1f6ull));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) - static_cast<u64>(static_cast<u32>(v202))));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) * 0x17ull));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v205)) + 0x200ull));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) + static_cast<u64>(static_cast<u32>(v206))));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) * 0x63ull));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v207))) >> 10)));
    S32(v131 + 0x2cull, static_cast<u64>(static_cast<u32>(v209)));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) * 0x1f6ull));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v210)) - static_cast<u64>(static_cast<u32>(v208))));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x17ull));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v212)) + 0x200ull));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + static_cast<u64>(static_cast<u32>(v213))));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) * 0x168ull));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v214))) >> 10)));
    S32(v131 + 0x30ull, static_cast<u64>(static_cast<u32>(v216)));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x32aull));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) - static_cast<u64>(static_cast<u32>(v215))));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x1aaull));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v219)) + 0x200ull));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) + static_cast<u64>(static_cast<u32>(v220))));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) * 0x63ull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v221))) >> 10)));
    S32(v131 + 0x34ull, static_cast<u64>(static_cast<u32>(v223)));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68)) * 0x1f6ull));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v224)) - static_cast<u64>(static_cast<u32>(v222))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x17ull));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v226)) + 0x200ull));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) + static_cast<u64>(static_cast<u32>(v227))));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x63ull));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v228))) >> 10)));
    S32(v131 + 0x38ull, static_cast<u64>(static_cast<u32>(v230)));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) * 0x1f6ull));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v231)) - static_cast<u64>(static_cast<u32>(v229))));
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x17ull));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v233)) + 0x200ull));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v232)) + static_cast<u64>(static_cast<u32>(v234))));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x145ull));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v235))) >> 10)));
    S32(v131 + 0x3cull, static_cast<u64>(static_cast<u32>(v237)));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x3a0ull));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v238)) - static_cast<u64>(static_cast<u32>(v236))));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0xdaull));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) + 0x200ull));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v239)) + static_cast<u64>(static_cast<u32>(v241))));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23))));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v242))) >> 10)));
    S32(v194, static_cast<u64>(static_cast<u32>(v244)));
    S32(v194 + 0x4ull, static_cast<u64>(static_cast<u32>(v243)));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) * 0x20eull));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) * 0x313ull));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v246)) + static_cast<u64>(static_cast<u32>(v245))));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x4bull));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v247)) - static_cast<u64>(static_cast<u32>(v248))));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35))));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v249)) + 0x200ull));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v251))) >> 10)));
    S32(v194 + 0x8ull, static_cast<u64>(static_cast<u32>(v252)));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x3a0ull));
    S32(v194 + 0xcull, static_cast<u64>(static_cast<u32>(v250)));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x145ull));
    const u64 v255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v253)) - static_cast<u64>(static_cast<u32>(v254))));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0xdaull));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v256)) + 0x200ull));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v255)) + static_cast<u64>(static_cast<u32>(v257))));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v258))) >> 10)));
    S32(v194 + 0x10ull, static_cast<u64>(static_cast<u32>(v259)));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x168ull));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x32aull));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v261)) - static_cast<u64>(static_cast<u32>(v260))));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) * 0x1aaull));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v263)) + 0x200ull));
    const u64 v265 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v262)) + static_cast<u64>(static_cast<u32>(v264))));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x20eull));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v265))) >> 10)));
    S32(v194 + 0x14ull, static_cast<u64>(static_cast<u32>(v267)));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x313ull));
    const u64 v269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v268)) + static_cast<u64>(static_cast<u32>(v266))));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x4bull));
    const u64 v271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v269)) - static_cast<u64>(static_cast<u32>(v270))));
    const u64 v272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) * 0x168ull));
    const u64 v273 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v271)) + 0x200ull));
    const u64 v274 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v273))) >> 10)));
    S32(v194 + 0x18ull, static_cast<u64>(static_cast<u32>(v274)));
    const u64 v275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x32aull));
    const u64 v276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v275)) - static_cast<u64>(static_cast<u32>(v272))));
    const u64 v277 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136)) * 0x1aaull));
    const u64 v278 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v277)) + 0x200ull));
    const u64 v279 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v276)) + static_cast<u64>(static_cast<u32>(v278))));
    const u64 v280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v201)) * 0x145ull));
    const u64 v281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v279))) >> 10)));
    S32(v194 + 0x1cull, static_cast<u64>(static_cast<u32>(v281)));
    const u64 v282 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) * 0x3a0ull));
    const u64 v283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v282)) - static_cast<u64>(static_cast<u32>(v280))));
    const u64 v284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0xdaull));
    const u64 v285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v284)) + 0x200ull));
    const u64 v286 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v283)) + static_cast<u64>(static_cast<u32>(v285))));
    const u64 v287 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82))));
    const u64 v288 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v286))) >> 10)));
    S32(v194 + 0x20ull, static_cast<u64>(static_cast<u32>(v288)));
    S32(v194 + 0x24ull, static_cast<u64>(static_cast<u32>(v287)));
    const u64 v289 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v201)) * 0x20eull));
    const u64 v290 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0x313ull));
    const u64 v291 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v290)) + static_cast<u64>(static_cast<u32>(v289))));
    const u64 v292 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) * 0x4bull));
    const u64 v293 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v291)) - static_cast<u64>(static_cast<u32>(v292))));
    const u64 v294 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v91))));
    const u64 v295 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v293)) + 0x200ull));
    const u64 v296 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v295))) >> 10)));
    S32(v194 + 0x28ull, static_cast<u64>(static_cast<u32>(v296)));
    S32(v194 + 0x2cull, static_cast<u64>(static_cast<u32>(v294)));
    const u64 v297 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x3a0ull));
    const u64 v298 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) * 0xdaull));
    const u64 v299 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v298)) + static_cast<u64>(static_cast<u32>(v297))));
    const u64 v300 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x145ull));
    const u64 v301 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v299)) - static_cast<u64>(static_cast<u32>(v300))));
    const u64 v302 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x63ull));
    const u64 v303 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v301)) + 0x200ull));
    const u64 v304 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v303))) >> 10)));
    S32(v194 + 0x30ull, static_cast<u64>(static_cast<u32>(v304)));
    const u64 v305 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x1f6ull));
    const u64 v306 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v305)) - static_cast<u64>(static_cast<u32>(v302))));
    const u64 v307 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) * 0x17ull));
    const u64 v308 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v307)) + 0x200ull));
    const u64 v309 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v306)) + static_cast<u64>(static_cast<u32>(v308))));
    const u64 v310 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x20eull));
    const u64 v311 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v309))) >> 10)));
    S32(v194 + 0x34ull, static_cast<u64>(static_cast<u32>(v311)));
    const u64 v312 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) * 0x313ull));
    const u64 v313 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v312)) + static_cast<u64>(static_cast<u32>(v310))));
    const u64 v314 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x4bull));
    const u64 v315 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v313)) - static_cast<u64>(static_cast<u32>(v314))));
    const u64 v316 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x63ull));
    const u64 v317 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v315)) + 0x200ull));
    const u64 v318 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v317))) >> 10)));
    S32(v194 + 0x38ull, static_cast<u64>(static_cast<u32>(v318)));
    const u64 v319 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) * 0x1f6ull));
    const u64 v320 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v319)) - static_cast<u64>(static_cast<u32>(v316))));
    const u64 v321 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136)) * 0x17ull));
    const u64 v322 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v321)) + 0x200ull));
    const u64 v323 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v320)) + static_cast<u64>(static_cast<u32>(v322))));
    const u64 v324 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v323))) >> 10)));
    S32(v194 + 0x3cull, static_cast<u64>(static_cast<u32>(v324)));
}
void t_e9eea0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x10ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4))));
    const u64 v7 = L16(a_r8 + 0x20ull);
    const u64 v8 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v7)))));
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v8))));
    const u64 v10 = L16(a_r8 + 0x30ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x50ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x16ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x1eull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(a_r8 + 0x1aull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(a_r8 + 0x12ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11))));
    const u64 v23 = L16(a_r8 + 0x40ull);
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v23)))));
    const u64 v25 = L16(a_r8 + 0x36ull);
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v25)))));
    const u64 v27 = L16(a_r8 + 0x3aull);
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v27)))));
    const u64 v29 = L16(a_r8 + 0x32ull);
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v29)))));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24))));
    const u64 v32 = L16(a_r8 + 0x60ull);
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v32)))));
    const u64 v34 = L16(a_r8 + 0x56ull);
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v34)))));
    const u64 v36 = L16(a_r8 + 0x52ull);
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v36)))));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33))));
    const u64 v39 = L16(v5 + 0x5eull);
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v39)))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x32aull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x11cull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) + static_cast<u64>(static_cast<u32>(v42))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x168ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) - static_cast<u64>(static_cast<u32>(v45))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x1aaull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) + 0x200ull));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) + static_cast<u64>(static_cast<u32>(v46))));
    const u64 v50 = L16(a_r8 + 0x3eull);
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v50)))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v49))) >> 10)));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) * 0x32aull));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x11cull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) + static_cast<u64>(static_cast<u32>(v54))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28)) * 0x168ull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) - static_cast<u64>(static_cast<u32>(v57))));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) * 0x1aaull));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) + 0x200ull));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) + static_cast<u64>(static_cast<u32>(v58))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x11cull));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v61))) >> 10)));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63))));
    const u64 v65 = L16(a_r8 + 0x42ull);
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v65)))));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66))));
    const u64 v68 = L16(a_r8 + 0x46ull);
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v68)))));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69))));
    const u64 v71 = L16(a_r8 + 0x4aull);
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v71)))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72))));
    const u64 v74 = L16(a_r8 + 0x4eull);
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v74)))));
    const u64 v76 = L16(a_r8 + 0x5aull);
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v76)))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75))));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x32aull));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) + static_cast<u64>(static_cast<u32>(v79))));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x168ull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80)) - static_cast<u64>(static_cast<u32>(v81))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x1aaull));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83)) + 0x200ull));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) + static_cast<u64>(static_cast<u32>(v82))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v85))) >> 10)));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86))));
    const u64 v88 = L16(v5 + 0x8ull);
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v88)))));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89))));
    const u64 v91 = L16(v5 + 0x18ull);
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v91)))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92))));
    const u64 v94 = L16(v5 + 0x28ull);
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v94)))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95))));
    const u64 v97 = L16(v5 + 0x38ull);
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v97)))));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98))));
    const u64 v100 = L16(v5 + 0x48ull);
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v100)))));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101))));
    const u64 v103 = L16(v5 + 0x58ull);
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v103)))));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104))));
    const u64 v106 = L16(v5 + 0x68ull);
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v106)))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107))));
    const u64 v109 = L16(v5 + 0x2ull);
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v109)))));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110))));
    const u64 v112 = L16(v5 + 0x6ull);
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v112)))));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113))));
    const u64 v115 = L16(v5 + 0xaull);
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v115)))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116))));
    const u64 v118 = L16(v5 + 0xeull);
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v118)))));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x1f6ull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x377ull));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + static_cast<u64>(static_cast<u32>(v121))));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x17ull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v123)) + static_cast<u64>(static_cast<u32>(v124))));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x63ull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) - static_cast<u64>(static_cast<u32>(v126))));
    const u64 v128 = L16(v5 + 0x22ull);
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v128)))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) + 0x200ull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129))));
    const u64 v132 = L16(v5 + 0x26ull);
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v132)))));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v130))) >> 10)));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v134))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133))));
    const u64 v137 = L16(v5 + 0x2aull);
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v137)))));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138))));
    const u64 v140 = L16(v5 + 0x2eull);
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v140)))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141))));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28)) * 0x1f6ull));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x377ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) + static_cast<u64>(static_cast<u32>(v143))));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) * 0x17ull));
    const u64 v147 = L16(v5 + 0x6eull);
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v147)))));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) + static_cast<u64>(static_cast<u32>(v146))));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) * 0x63ull));
    const u64 v151 = v2;
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) - static_cast<u64>(static_cast<u32>(v150))));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x1f6ull));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) + 0x200ull));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v154))) >> 10)));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v155))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x377ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) + static_cast<u64>(static_cast<u32>(v153))));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x17ull));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) + static_cast<u64>(static_cast<u32>(v159))));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x63ull));
    const u64 v162 = L16(v5 + 0x6aull);
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v162)))));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v160)) - static_cast<u64>(static_cast<u32>(v161))));
    const u64 v165 = L16(v5 + 0x62ull);
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v165)))));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) + 0x200ull));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v166))));
    const u64 v169 = L16(v5 + 0x66ull);
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v169)))));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v167))) >> 10)));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171))));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x32aull));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170))));
    const u64 v175 = L16(v5);
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v175)))));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41))));
    S32(v151, static_cast<u64>(static_cast<u32>(v176)));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x1aaull));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v173)) + static_cast<u64>(static_cast<u32>(v178))));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v177)) * 0x168ull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) - static_cast<u64>(static_cast<u32>(v180))));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31))));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181)) + 0x200ull));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v183))) >> 10)));
    S32(v151 + 0x4ull, static_cast<u64>(static_cast<u32>(v184)));
    S32(v151 + 0x8ull, static_cast<u64>(static_cast<u32>(v182)));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x63ull));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v177)) * 0x1f6ull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) - static_cast<u64>(static_cast<u32>(v185))));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x17ull));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v188)) + 0x200ull));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) + static_cast<u64>(static_cast<u32>(v189))));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) * 0x11cull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v190))) >> 10)));
    S32(v151 + 0xcull, static_cast<u64>(static_cast<u32>(v192)));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x32aull));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) + static_cast<u64>(static_cast<u32>(v191))));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) * 0x168ull));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) - static_cast<u64>(static_cast<u32>(v195))));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x1aaull));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v197)) + 0x200ull));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v196)) + static_cast<u64>(static_cast<u32>(v198))));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v199))) >> 10)));
    S32(v151 + 0x10ull, static_cast<u64>(static_cast<u32>(v200)));
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x32aull));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x1aaull));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87))));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172))));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v201)) + static_cast<u64>(static_cast<u32>(v202))));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) * 0x168ull));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v205)) - static_cast<u64>(static_cast<u32>(v206))));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) * 0x11cull));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v207)) + 0x200ull));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v209))) >> 10)));
    S32(v151 + 0x14ull, static_cast<u64>(static_cast<u32>(v210)));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) * 0x32aull));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + static_cast<u64>(static_cast<u32>(v208))));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) * 0x168ull));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v212)) - static_cast<u64>(static_cast<u32>(v213))));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67)) * 0x1aaull));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v215)) + 0x200ull));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v214)) + static_cast<u64>(static_cast<u32>(v216))));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x63ull));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v217))) >> 10)));
    S32(v151 + 0x18ull, static_cast<u64>(static_cast<u32>(v219)));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) * 0x1f6ull));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v220)) - static_cast<u64>(static_cast<u32>(v218))));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x17ull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v222)) + 0x200ull));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v221)) + static_cast<u64>(static_cast<u32>(v223))));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v224))) >> 10)));
    S32(v151 + 0x1cull, static_cast<u64>(static_cast<u32>(v226)));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x32aull));
    S32(v151 + 0x20ull, static_cast<u64>(static_cast<u32>(v225)));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) * 0x1aaull));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v227)) + static_cast<u64>(static_cast<u32>(v228))));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) * 0x168ull));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v229)) - static_cast<u64>(static_cast<u32>(v230))));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102))));
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v231)) + 0x200ull));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v233))) >> 10)));
    S32(v151 + 0x24ull, static_cast<u64>(static_cast<u32>(v234)));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) * 0x1f6ull));
    S32(v151 + 0x28ull, static_cast<u64>(static_cast<u32>(v232)));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x63ull));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v235)) - static_cast<u64>(static_cast<u32>(v236))));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) * 0x17ull));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v238)) + 0x200ull));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v237)) + static_cast<u64>(static_cast<u32>(v239))));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) * 0x1f6ull));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v240))) >> 10)));
    S32(v151 + 0x2cull, static_cast<u64>(static_cast<u32>(v242)));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) * 0x377ull));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v243)) + static_cast<u64>(static_cast<u32>(v241))));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x63ull));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v244)) - static_cast<u64>(static_cast<u32>(v245))));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x17ull));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v247)) + 0x200ull));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v246)) + static_cast<u64>(static_cast<u32>(v248))));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) * 0x168ull));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v249))) >> 10)));
    S32(v151 + 0x30ull, static_cast<u64>(static_cast<u32>(v251)));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x32aull));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v252)) - static_cast<u64>(static_cast<u32>(v250))));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) * 0x1aaull));
    const u64 v255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v254)) + 0x200ull));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v253)) + static_cast<u64>(static_cast<u32>(v255))));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) * 0x1f6ull));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v256))) >> 10)));
    S32(v151 + 0x34ull, static_cast<u64>(static_cast<u32>(v258)));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) * 0x377ull));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v259)) + static_cast<u64>(static_cast<u32>(v257))));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) * 0x63ull));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v260)) - static_cast<u64>(static_cast<u32>(v261))));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67)) * 0x17ull));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v263)) + 0x200ull));
    const u64 v265 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v262)) + static_cast<u64>(static_cast<u32>(v264))));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x63ull));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v265))) >> 10)));
    S32(v151 + 0x38ull, static_cast<u64>(static_cast<u32>(v267)));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) * 0x1f6ull));
    const u64 v269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v268)) - static_cast<u64>(static_cast<u32>(v266))));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) * 0x17ull));
    const u64 v271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v270)) + 0x200ull));
    const u64 v272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v269)) + static_cast<u64>(static_cast<u32>(v271))));
    const u64 v273 = v1;
    const u64 v274 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v272))) >> 10)));
    S32(v151 + 0x3cull, static_cast<u64>(static_cast<u32>(v274)));
    const u64 v275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x145ull));
    const u64 v276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x3a0ull));
    const u64 v277 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v276)) - static_cast<u64>(static_cast<u32>(v275))));
    const u64 v278 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v177)) * 0xdaull));
    const u64 v279 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v278)) + 0x200ull));
    const u64 v280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v277)) + static_cast<u64>(static_cast<u32>(v279))));
    const u64 v281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9))));
    const u64 v282 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v280))) >> 10)));
    S32(v273, static_cast<u64>(static_cast<u32>(v282)));
    S32(v273 + 0x4ull, static_cast<u64>(static_cast<u32>(v281)));
    const u64 v283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x20eull));
    const u64 v284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v177)) * 0x313ull));
    const u64 v285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v284)) + static_cast<u64>(static_cast<u32>(v283))));
    const u64 v286 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x4bull));
    const u64 v287 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v285)) - static_cast<u64>(static_cast<u32>(v286))));
    const u64 v288 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38))));
    const u64 v289 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v287)) + 0x200ull));
    const u64 v290 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v289))) >> 10)));
    S32(v273 + 0x8ull, static_cast<u64>(static_cast<u32>(v290)));
    const u64 v291 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x3a0ull));
    S32(v273 + 0xcull, static_cast<u64>(static_cast<u32>(v288)));
    const u64 v292 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x145ull));
    const u64 v293 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v291)) - static_cast<u64>(static_cast<u32>(v292))));
    const u64 v294 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) * 0xdaull));
    const u64 v295 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v294)) + 0x200ull));
    const u64 v296 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v293)) + static_cast<u64>(static_cast<u32>(v295))));
    const u64 v297 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) * 0x11cull));
    const u64 v298 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v296))) >> 10)));
    S32(v273 + 0x10ull, static_cast<u64>(static_cast<u32>(v298)));
    const u64 v299 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136)) * 0x32aull));
    const u64 v300 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v299)) + static_cast<u64>(static_cast<u32>(v297))));
    const u64 v301 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v139)) * 0x168ull));
    const u64 v302 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v300)) - static_cast<u64>(static_cast<u32>(v301))));
    const u64 v303 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131)) * 0x1aaull));
    const u64 v304 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v303)) + 0x200ull));
    const u64 v305 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v302)) + static_cast<u64>(static_cast<u32>(v304))));
    const u64 v306 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) * 0x20eull));
    const u64 v307 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v305))) >> 10)));
    S32(v273 + 0x14ull, static_cast<u64>(static_cast<u32>(v307)));
    const u64 v308 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) * 0x313ull));
    const u64 v309 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v308)) + static_cast<u64>(static_cast<u32>(v306))));
    const u64 v310 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x4bull));
    const u64 v311 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v309)) - static_cast<u64>(static_cast<u32>(v310))));
    const u64 v312 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) * 0x11cull));
    const u64 v313 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v311)) + 0x200ull));
    const u64 v314 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v313))) >> 10)));
    S32(v273 + 0x18ull, static_cast<u64>(static_cast<u32>(v314)));
    const u64 v315 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v174)) * 0x32aull));
    const u64 v316 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v315)) + static_cast<u64>(static_cast<u32>(v312))));
    const u64 v317 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) * 0x168ull));
    const u64 v318 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v316)) - static_cast<u64>(static_cast<u32>(v317))));
    const u64 v319 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v168)) * 0x1aaull));
    const u64 v320 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v319)) + 0x200ull));
    const u64 v321 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v318)) + static_cast<u64>(static_cast<u32>(v320))));
    const u64 v322 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x145ull));
    const u64 v323 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v321))) >> 10)));
    S32(v273 + 0x1cull, static_cast<u64>(static_cast<u32>(v323)));
    const u64 v324 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) * 0x3a0ull));
    const u64 v325 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v324)) - static_cast<u64>(static_cast<u32>(v322))));
    const u64 v326 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) * 0xdaull));
    const u64 v327 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v326)) + 0x200ull));
    const u64 v328 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v325)) + static_cast<u64>(static_cast<u32>(v327))));
    const u64 v329 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96))));
    const u64 v330 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v328))) >> 10)));
    S32(v273 + 0x20ull, static_cast<u64>(static_cast<u32>(v330)));
    const u64 v331 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) * 0x313ull));
    S32(v273 + 0x24ull, static_cast<u64>(static_cast<u32>(v329)));
    const u64 v332 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x20eull));
    const u64 v333 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v331)) + static_cast<u64>(static_cast<u32>(v332))));
    const u64 v334 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) * 0x4bull));
    const u64 v335 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v333)) - static_cast<u64>(static_cast<u32>(v334))));
    const u64 v336 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108))));
    const u64 v337 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v335)) + 0x200ull));
    const u64 v338 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v337))) >> 10)));
    S32(v273 + 0x28ull, static_cast<u64>(static_cast<u32>(v338)));
    const u64 v339 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) * 0xdaull));
    S32(v273 + 0x2cull, static_cast<u64>(static_cast<u32>(v336)));
    const u64 v340 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) * 0x3a0ull));
    const u64 v341 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v339)) + static_cast<u64>(static_cast<u32>(v340))));
    const u64 v342 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x145ull));
    const u64 v343 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v341)) - static_cast<u64>(static_cast<u32>(v342))));
    const u64 v344 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v139)) * 0x1f6ull));
    const u64 v345 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v343)) + 0x200ull));
    const u64 v346 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v345))) >> 10)));
    S32(v273 + 0x30ull, static_cast<u64>(static_cast<u32>(v346)));
    const u64 v347 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) * 0x377ull));
    const u64 v348 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v347)) + static_cast<u64>(static_cast<u32>(v344))));
    const u64 v349 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136)) * 0x63ull));
    const u64 v350 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v348)) - static_cast<u64>(static_cast<u32>(v349))));
    const u64 v351 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131)) * 0x17ull));
    const u64 v352 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v351)) + 0x200ull));
    const u64 v353 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v350)) + static_cast<u64>(static_cast<u32>(v352))));
    const u64 v354 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) * 0x20eull));
    const u64 v355 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v353))) >> 10)));
    S32(v273 + 0x34ull, static_cast<u64>(static_cast<u32>(v355)));
    const u64 v356 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) * 0x313ull));
    const u64 v357 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v356)) + static_cast<u64>(static_cast<u32>(v354))));
    const u64 v358 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) * 0x4bull));
    const u64 v359 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v357)) - static_cast<u64>(static_cast<u32>(v358))));
    const u64 v360 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) * 0x1f6ull));
    const u64 v361 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v359)) + 0x200ull));
    const u64 v362 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v361))) >> 10)));
    S32(v273 + 0x38ull, static_cast<u64>(static_cast<u32>(v362)));
    const u64 v363 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) * 0x377ull));
    const u64 v364 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v363)) + static_cast<u64>(static_cast<u32>(v360))));
    const u64 v365 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v174)) * 0x63ull));
    const u64 v366 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v364)) - static_cast<u64>(static_cast<u32>(v365))));
    const u64 v367 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v168)) * 0x17ull));
    const u64 v368 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v367)) + 0x200ull));
    const u64 v369 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v366)) + static_cast<u64>(static_cast<u32>(v368))));
    const u64 v370 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v369))) >> 10)));
    S32(v273 + 0x3cull, static_cast<u64>(static_cast<u32>(v370)));
}
void t_e9fd50(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v4 = a_rdx;
    const u64 v5 = L16(a_r8 + 0x12ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_rcx;
    const u64 v8 = L16(a_r8 + 0x16ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(0x200ull))));
    const u64 v11 = L16(a_r8 + 0x14ull);
    const u64 v12 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v11)))));
    const u64 v13 = L16(a_r8 + 0x2ull);
    const u64 v14 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v13)))));
    const u64 v15 = L16(a_r8 + 0x6ull);
    const u64 v16 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v15)))));
    const u64 v17 = L16(a_r8 + 0x22ull);
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v17)))));
    const u64 v19 = L16(a_r8 + 0x26ull);
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v19)))));
    const u64 v21 = L16(a_r8 + 0x4ull);
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v21)))));
    const u64 v23 = L16(a_r8 + 0x24ull);
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v23)))));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x145ull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x20eull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x3a0ull));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x3a0ull));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28)) - static_cast<u64>(static_cast<u32>(v25))));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x4bull));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v32))) >> 10)));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) - static_cast<u64>(static_cast<u32>(v31))));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x145ull));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v36))) >> 10)));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) - static_cast<u64>(static_cast<u32>(v35))));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33)) * 0x1aaull));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v40))) >> 10)));
    S32(v7, static_cast<u64>(static_cast<u32>(v41)));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x20eull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v43))) >> 10)));
    S32(v7 + 0x4ull, static_cast<u64>(static_cast<u32>(v44)));
    S32(v7 + 0x8ull, static_cast<u64>(static_cast<u32>(v27)));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33)) * 0x17ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v46))) >> 10)));
    S32(v7 + 0xcull, static_cast<u64>(static_cast<u32>(v47)));
    S32(v7 + 0x10ull, static_cast<u64>(static_cast<u32>(v22)));
    const u64 v48 = v4;
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x1aaull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v50))) >> 10)));
    S32(v7 + 0x14ull, static_cast<u64>(static_cast<u32>(v51)));
    S32(v7 + 0x18ull, static_cast<u64>(static_cast<u32>(v27)));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x17ull));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v53))) >> 10)));
    S32(v7 + 0x1cull, static_cast<u64>(static_cast<u32>(v54)));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x4bull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) - static_cast<u64>(static_cast<u32>(v55))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x1aaull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v58))) >> 10)));
    S32(v7 + 0x20ull, static_cast<u64>(static_cast<u32>(v59)));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x3a0ull));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v61))) >> 10)));
    S32(v7 + 0x24ull, static_cast<u64>(static_cast<u32>(v62)));
    S32(v7 + 0x28ull, static_cast<u64>(static_cast<u32>(v27)));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x17ull));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v64))) >> 10)));
    S32(v7 + 0x2cull, static_cast<u64>(static_cast<u32>(v65)));
    S64(v7 + 0x30ull, v27);
    S64(v7 + 0x38ull, v27);
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33)) * 0x3a0ull));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v67))) >> 10)));
    S32(v48, static_cast<u64>(static_cast<u32>(v68)));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v20)) * 0x145ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) - static_cast<u64>(static_cast<u32>(v69))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33)) * 0x4bull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v72))) >> 10)));
    S32(v48 + 0x4ull, static_cast<u64>(static_cast<u32>(v73)));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10))));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74)) - static_cast<u64>(static_cast<u32>(v71))));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v75))) >> 10)));
    S32(v48 + 0x8ull, static_cast<u64>(static_cast<u32>(v76)));
    S32(v48 + 0xcull, static_cast<u64>(static_cast<u32>(v27)));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10))));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x3a0ull));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v81))) >> 10)));
    S32(v48 + 0x10ull, static_cast<u64>(static_cast<u32>(v82)));
    S32(v48 + 0x14ull, static_cast<u64>(static_cast<u32>(v24)));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x4bull));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) - static_cast<u64>(static_cast<u32>(v84))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x3a0ull));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v85))) >> 10)));
    S32(v48 + 0x18ull, static_cast<u64>(static_cast<u32>(v87)));
    S32(v48 + 0x1cull, static_cast<u64>(static_cast<u32>(v27)));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v20)) * 0x20eull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v89))) >> 10)));
    S32(v48 + 0x20ull, static_cast<u64>(static_cast<u32>(v90)));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x4bull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) - static_cast<u64>(static_cast<u32>(v91))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x4bull));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v94))) >> 10)));
    S32(v48 + 0x24ull, static_cast<u64>(static_cast<u32>(v95)));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10)) - static_cast<u64>(static_cast<u32>(v93))));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v96))) >> 10)));
    S32(v48 + 0x28ull, static_cast<u64>(static_cast<u32>(v97)));
    S64(v48 + 0x2cull, v27);
    S64(v48 + 0x34ull, v27);
    S32(v48 + 0x3cull, static_cast<u64>(static_cast<u32>(v27)));
}
void t_e9ff30(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v2 = a_rdx;
    const u64 v3 = L16(a_r8 + 0x16ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_rcx;
    const u64 v6 = L16(a_r8 + 0x32ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x36ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x12ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x14ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(a_r8 + 0x34ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(a_r8 + 0x2ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(a_r8 + 0x4ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(a_r8 + 0x24ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x3a0ull));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x145ull));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x20eull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x20eull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x3a0ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) - static_cast<u64>(static_cast<u32>(v23))));
    const u64 v28 = L16(a_r8 + 0x22ull);
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v28)))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29))));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) + 0x200ull));
    const u64 v32 = L16(a_r8 + 0x26ull);
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v32)))));
    const u64 v34 = L16(a_r8 + 0x6ull);
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v34)))));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33))));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x145ull));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v31))) >> 10)));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x3a0ull));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) - static_cast<u64>(static_cast<u32>(v37))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x4bull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) + 0x200ull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v42))) >> 10)));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) - static_cast<u64>(static_cast<u32>(v41))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x4bull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x1aaull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) + 0x200ull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v47))) >> 10)));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) - static_cast<u64>(static_cast<u32>(v45))));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x145ull));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) + 0x200ull));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v51))) >> 10)));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) - static_cast<u64>(static_cast<u32>(v50))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x63ull));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) + 0x200ull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v55))) >> 10)));
    S32(v5, static_cast<u64>(static_cast<u32>(v56)));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x32aull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) + 0x200ull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) + static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x17ull));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v59))) >> 10)));
    S32(v5 + 0x4ull, static_cast<u64>(static_cast<u32>(v61)));
    S32(v5 + 0x8ull, static_cast<u64>(static_cast<u32>(0x0ull)));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x1aaull));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) - static_cast<u64>(static_cast<u32>(v54))));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x63ull));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) + 0x200ull));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v65))) >> 10)));
    S32(v5 + 0xcull, static_cast<u64>(static_cast<u32>(v66)));
    S32(v5 + 0x10ull, static_cast<u64>(static_cast<u32>(v19)));
    const u64 v67 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x32aull));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68)) + 0x200ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) + static_cast<u64>(static_cast<u32>(v69))));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x17ull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v70))) >> 10)));
    S32(v5 + 0x14ull, static_cast<u64>(static_cast<u32>(v72)));
    S32(v5 + 0x18ull, static_cast<u64>(static_cast<u32>(v67)));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x1aaull));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71)) - static_cast<u64>(static_cast<u32>(v64))));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x4bull));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74)) + 0x200ull));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v76))) >> 10)));
    S32(v5 + 0x1cull, static_cast<u64>(static_cast<u32>(v77)));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x20eull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) - static_cast<u64>(static_cast<u32>(v75))));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) + 0x200ull));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v80))) >> 10)));
    S32(v5 + 0x20ull, static_cast<u64>(static_cast<u32>(v81)));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) * 0x32aull));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) + 0x200ull));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) + static_cast<u64>(static_cast<u32>(v83))));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v84))) >> 10)));
    S32(v5 + 0x24ull, static_cast<u64>(static_cast<u32>(v85)));
    const u64 v86 = v2;
    S32(v5 + 0x28ull, static_cast<u64>(static_cast<u32>(v67)));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) * 0x63ull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x17ull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) - static_cast<u64>(static_cast<u32>(v88))));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x145ull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) + 0x200ull));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v92))) >> 10)));
    S32(v5 + 0x2cull, static_cast<u64>(static_cast<u32>(v93)));
    S64(v5 + 0x30ull, v67);
    S64(v5 + 0x38ull, v67);
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x3a0ull));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) - static_cast<u64>(static_cast<u32>(v91))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x145ull));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) + 0x200ull));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v97))) >> 10)));
    S32(v86, static_cast<u64>(static_cast<u32>(v98)));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) * 0x3a0ull));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) - static_cast<u64>(static_cast<u32>(v96))));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x4bull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) + 0x200ull));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v102))) >> 10)));
    S32(v86 + 0x4ull, static_cast<u64>(static_cast<u32>(v103)));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x20eull));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) - static_cast<u64>(static_cast<u32>(v101))));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x145ull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) + 0x200ull));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v107))) >> 10)));
    S32(v86 + 0x8ull, static_cast<u64>(static_cast<u32>(v108)));
    S32(v86 + 0xcull, static_cast<u64>(static_cast<u32>(v67)));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x3a0ull));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) - static_cast<u64>(static_cast<u32>(v106))));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x4bull));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) + 0x200ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v112))) >> 10)));
    S32(v86 + 0x10ull, static_cast<u64>(static_cast<u32>(v113)));
    S32(v86 + 0x14ull, static_cast<u64>(static_cast<u32>(v21)));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x20eull));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) - static_cast<u64>(static_cast<u32>(v111))));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) * 0x145ull));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) + 0x200ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v117))) >> 10)));
    S32(v86 + 0x18ull, static_cast<u64>(static_cast<u32>(v118)));
    S32(v86 + 0x1cull, static_cast<u64>(static_cast<u32>(v67)));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x3a0ull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) - static_cast<u64>(static_cast<u32>(v116))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) * 0x4bull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) + 0x200ull));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v122))) >> 10)));
    S32(v86 + 0x20ull, static_cast<u64>(static_cast<u32>(v123)));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x20eull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) - static_cast<u64>(static_cast<u32>(v121))));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x4bull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) + 0x200ull));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v127))) >> 10)));
    S32(v86 + 0x24ull, static_cast<u64>(static_cast<u32>(v128)));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) * 0x20eull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) - static_cast<u64>(static_cast<u32>(v126))));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v130)) + 0x200ull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v131))) >> 10)));
    S32(v86 + 0x28ull, static_cast<u64>(static_cast<u32>(v132)));
    S64(v86 + 0x2cull, v67);
    S64(v86 + 0x34ull, v67);
    S32(v86 + 0x3cull, static_cast<u64>(static_cast<u32>(v67)));
}
void t_ea01e0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = L16(a_r8 + 0x12ull);
    const u64 v3 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v2)))));
    const u64 v4 = a_rcx;
    const u64 v5 = L16(a_r8 + 0x32ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = L16(a_r8 + 0x16ull);
    const u64 v8 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v7)))));
    const u64 v9 = L16(a_r8 + 0x6ull);
    const u64 v10 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v9)))));
    const u64 v11 = L16(a_r8 + 0x14ull);
    const u64 v12 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v11)))));
    const u64 v13 = L16(a_r8 + 0x34ull);
    const u64 v14 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v13)))));
    const u64 v15 = L16(a_r8 + 0x2ull);
    const u64 v16 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v15)))));
    const u64 v17 = L16(a_r8 + 0x4ull);
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v17)))));
    const u64 v19 = L16(a_r8 + 0x24ull);
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v19)))));
    const u64 v21 = L16(a_r8 + 0x44ull);
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v21)))));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x3a0ull));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v8)) * 0x145ull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v8)) * 0x20eull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x3a0ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) - static_cast<u64>(static_cast<u32>(v24))));
    const u64 v28 = L16(a_r8 + 0x22ull);
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v28)))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) + 0x200ull));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29))));
    const u64 v32 = L16(a_r8 + 0x26ull);
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v32)))));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v30))) >> 10)));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34))));
    const u64 v36 = L16(a_r8 + 0x36ull);
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v36)))));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33))));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x145ull));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x20eull));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) - static_cast<u64>(static_cast<u32>(v39))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x4bull));
    const u64 v43 = L16(a_r8 + 0x42ull);
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v43)))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + 0x200ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v45))) >> 10)));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) - static_cast<u64>(static_cast<u32>(v42))));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x4bull));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) + 0x200ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v49))) >> 10)));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50))));
    const u64 v52 = L16(a_r8 + 0x46ull);
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v52)))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35))));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) - static_cast<u64>(static_cast<u32>(v48))));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) + 0x200ull));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10)) * 0x145ull));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v56))) >> 10)));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x3a0ull));
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) * 0x1aaull));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) - static_cast<u64>(static_cast<u32>(v57))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x145ull));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) + 0x200ull));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61)) + 0x200ull));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v64))) >> 10)));
    S32(v4, static_cast<u64>(static_cast<u32>(v66)));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x32aull));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65)) + static_cast<u64>(static_cast<u32>(v67))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x3a0ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v68))) >> 10)));
    S32(v4 + 0x4ull, static_cast<u64>(static_cast<u32>(v70)));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x1aaull));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) - static_cast<u64>(static_cast<u32>(v63))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x63ull));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) + 0x200ull));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v74))) >> 10)));
    S32(v4 + 0x8ull, static_cast<u64>(static_cast<u32>(v75)));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) * 0x17ull));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) - static_cast<u64>(static_cast<u32>(v73))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x63ull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) + 0x200ull));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v79))) >> 10)));
    S32(v4 + 0xcull, static_cast<u64>(static_cast<u32>(v80)));
    S32(v4 + 0x10ull, static_cast<u64>(static_cast<u32>(v18)));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x32aull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81)) + 0x200ull));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71)) + static_cast<u64>(static_cast<u32>(v82))));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x17ull));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v83))) >> 10)));
    S32(v4 + 0x14ull, static_cast<u64>(static_cast<u32>(v85)));
    S32(v4 + 0x18ull, static_cast<u64>(static_cast<u32>(v22)));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) - static_cast<u64>(static_cast<u32>(v78))));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) + 0x200ull));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v87))) >> 10)));
    S32(v4 + 0x1cull, static_cast<u64>(static_cast<u32>(v88)));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10)) * 0x20eull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59))));
    const u64 v91 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x4bull));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x1aaull));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) - static_cast<u64>(static_cast<u32>(v93))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x4bull));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) + 0x200ull));
    const u64 v98 = v1;
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v97))) >> 10)));
    S32(v4 + 0x20ull, static_cast<u64>(static_cast<u32>(v99)));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) * 0x32aull));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) + 0x200ull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) + static_cast<u64>(static_cast<u32>(v101))));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x20eull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v102))) >> 10)));
    S32(v4 + 0x24ull, static_cast<u64>(static_cast<u32>(v104)));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103)) - static_cast<u64>(static_cast<u32>(v96))));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) * 0x63ull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) + 0x200ull));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v107))) >> 10)));
    S32(v4 + 0x28ull, static_cast<u64>(static_cast<u32>(v108)));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x17ull));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) - static_cast<u64>(static_cast<u32>(v106))));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x145ull));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) + 0x200ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v112))) >> 10)));
    S32(v4 + 0x2cull, static_cast<u64>(static_cast<u32>(v113)));
    S64(v4 + 0x30ull, v91);
    S64(v4 + 0x38ull, v91);
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) * 0x3a0ull));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) - static_cast<u64>(static_cast<u32>(v111))));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x145ull));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) + 0x200ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v117))) >> 10)));
    S32(v98, static_cast<u64>(static_cast<u32>(v118)));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x3a0ull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) - static_cast<u64>(static_cast<u32>(v116))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) * 0x4bull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) + 0x200ull));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v122))) >> 10)));
    S32(v98 + 0x4ull, static_cast<u64>(static_cast<u32>(v123)));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x20eull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) - static_cast<u64>(static_cast<u32>(v121))));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x145ull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) + 0x200ull));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v127))) >> 10)));
    S32(v98 + 0x8ull, static_cast<u64>(static_cast<u32>(v128)));
    S32(v98 + 0xcull, static_cast<u64>(static_cast<u32>(v91)));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x3a0ull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) - static_cast<u64>(static_cast<u32>(v126))));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x4bull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v130)) + 0x200ull));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v132))) >> 10)));
    S32(v98 + 0x10ull, static_cast<u64>(static_cast<u32>(v133)));
    S32(v98 + 0x14ull, static_cast<u64>(static_cast<u32>(v20)));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x20eull));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v134)) - static_cast<u64>(static_cast<u32>(v131))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) * 0x145ull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) + 0x200ull));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v137))) >> 10)));
    S32(v98 + 0x18ull, static_cast<u64>(static_cast<u32>(v138)));
    S32(v98 + 0x1cull, static_cast<u64>(static_cast<u32>(v91)));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x3a0ull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v139)) - static_cast<u64>(static_cast<u32>(v136))));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x4bull));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v140)) + 0x200ull));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v142))) >> 10)));
    S32(v98 + 0x20ull, static_cast<u64>(static_cast<u32>(v143)));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x20eull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) - static_cast<u64>(static_cast<u32>(v141))));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x4bull));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) + 0x200ull));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v147))) >> 10)));
    S32(v98 + 0x24ull, static_cast<u64>(static_cast<u32>(v148)));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90)) * 0x20eull));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) - static_cast<u64>(static_cast<u32>(v146))));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) + 0x200ull));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v151))) >> 10)));
    S32(v98 + 0x28ull, static_cast<u64>(static_cast<u32>(v152)));
    S64(v98 + 0x2cull, v91);
    S64(v98 + 0x34ull, v91);
    S32(v98 + 0x3cull, static_cast<u64>(static_cast<u32>(v91)));
}
void t_ea04e0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = L16(a_r8 + 0x16ull);
    const u64 v3 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v2)))));
    const u64 v4 = a_rcx;
    const u64 v5 = L16(a_r8 + 0x12ull);
    const u64 v6 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v5)))));
    const u64 v7 = a_r8;
    const u64 v8 = L16(a_r8 + 0x1aull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0xdaull));
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x313ull));
    const u64 v12 = L16(v7 + 0x36ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(v7 + 0x2ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(v7 + 0xaull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v7 + 0x6ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v7 + 0x4ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = L16(v7 + 0x44ull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v22)))));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x3a0ull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) + static_cast<u64>(static_cast<u32>(v10))));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x145ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) - static_cast<u64>(static_cast<u32>(v26))));
    const u64 v28 = L16(a_r8 + 0x22ull);
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v28)))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) + 0x200ull));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29))));
    const u64 v32 = L16(a_r8 + 0x26ull);
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v32)))));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v30))) >> 10)));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34))));
    const u64 v36 = L16(v7 + 0x3aull);
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v36)))));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33))));
    const u64 v39 = L16(a_r8 + 0x2aull);
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v39)))));
    const u64 v41 = L16(a_r8 + 0x32ull);
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v41)))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40))));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0xdaull));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x313ull));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) * 0x3a0ull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) + static_cast<u64>(static_cast<u32>(v44))));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x145ull));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) - static_cast<u64>(static_cast<u32>(v48))));
    const u64 v50 = L16(v7 + 0x14ull);
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v50)))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51))));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) + 0x200ull));
    const u64 v54 = L16(v7 + 0x24ull);
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v54)))));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55))));
    const u64 v57 = L16(v7 + 0x34ull);
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v57)))));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v3)) * 0x20eull));
    const u64 v61 = L16(v7 + 0x42ull);
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v61)))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v53))) >> 10)));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) + static_cast<u64>(static_cast<u32>(v60))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v6)) * 0x4bull));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) - static_cast<u64>(static_cast<u32>(v65))));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x20eull));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x1aaull));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) + 0x200ull));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v69))) >> 10)));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70))));
    const u64 v72 = L16(v7 + 0x46ull);
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v72)))));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) + static_cast<u64>(static_cast<u32>(v67))));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) * 0x4bull));
    const u64 v76 = L16(v7 + 0x4aull);
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v76)))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68)) + 0x200ull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74)) - static_cast<u64>(static_cast<u32>(v75))));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0xdaull));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) + 0x200ull));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v81))) >> 10)));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82))));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x3a0ull));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) + static_cast<u64>(static_cast<u32>(v80))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x145ull));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85)) - static_cast<u64>(static_cast<u32>(v86))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0xdaull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87)) + 0x200ull));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v89))) >> 10)));
    S32(v4, static_cast<u64>(static_cast<u32>(v90)));
    const u64 v91 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) * 0x32aull));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) + static_cast<u64>(static_cast<u32>(v91))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x3a0ull));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v92))) >> 10)));
    S32(v4 + 0x4ull, static_cast<u64>(static_cast<u32>(v94)));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) + static_cast<u64>(static_cast<u32>(v88))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) * 0x145ull));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) - static_cast<u64>(static_cast<u32>(v96))));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) + 0x200ull));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v98))) >> 10)));
    S32(v4 + 0x8ull, static_cast<u64>(static_cast<u32>(v99)));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59))));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x17ull));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) * 0x63ull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) * 0x1aaull));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102)) - static_cast<u64>(static_cast<u32>(v103))));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) * 0x63ull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) + 0x200ull));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v107))) >> 10)));
    S32(v4 + 0xcull, static_cast<u64>(static_cast<u32>(v108)));
    S32(v4 + 0x10ull, static_cast<u64>(static_cast<u32>(v21)));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83))));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) * 0x32aull));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) + 0x200ull));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) + static_cast<u64>(static_cast<u32>(v111))));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) * 0x17ull));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v112))) >> 10)));
    S32(v4 + 0x14ull, static_cast<u64>(static_cast<u32>(v114)));
    S32(v4 + 0x18ull, static_cast<u64>(static_cast<u32>(v23)));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71))));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) - static_cast<u64>(static_cast<u32>(v106))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) * 0x1aaull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) + 0x200ull));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x20eull));
    const u64 v120 = v1;
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v118))) >> 10)));
    S32(v4 + 0x1cull, static_cast<u64>(static_cast<u32>(v121)));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x313ull));
    const u64 v123 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + static_cast<u64>(static_cast<u32>(v119))));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x4bull));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) - static_cast<u64>(static_cast<u32>(v125))));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73)) * 0x20eull));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) + 0x200ull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v128))) >> 10)));
    S32(v4 + 0x20ull, static_cast<u64>(static_cast<u32>(v129)));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x32aull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v130)) + 0x200ull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) + static_cast<u64>(static_cast<u32>(v131))));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) * 0x313ull));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v132))) >> 10)));
    S32(v4 + 0x24ull, static_cast<u64>(static_cast<u32>(v134)));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) + static_cast<u64>(static_cast<u32>(v127))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x4bull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) - static_cast<u64>(static_cast<u32>(v136))));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x63ull));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) + 0x200ull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v139))) >> 10)));
    S32(v4 + 0x28ull, static_cast<u64>(static_cast<u32>(v140)));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) * 0x17ull));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) - static_cast<u64>(static_cast<u32>(v138))));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) * 0x145ull));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) + 0x200ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v144))) >> 10)));
    S32(v4 + 0x2cull, static_cast<u64>(static_cast<u32>(v145)));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x3a0ull));
    S64(v4 + 0x30ull, v123);
    S64(v4 + 0x38ull, v123);
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v146)) - static_cast<u64>(static_cast<u32>(v143))));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0xdaull));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) + 0x200ull));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v149))) >> 10)));
    S32(v120, static_cast<u64>(static_cast<u32>(v150)));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x3a0ull));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) + static_cast<u64>(static_cast<u32>(v148))));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x145ull));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) - static_cast<u64>(static_cast<u32>(v153))));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35)) * 0x4bull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) + 0x200ull));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v156))) >> 10)));
    S32(v120 + 0x4ull, static_cast<u64>(static_cast<u32>(v157)));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) * 0x20eull));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) - static_cast<u64>(static_cast<u32>(v155))));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) * 0x145ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v159)) + 0x200ull));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v161))) >> 10)));
    S32(v120 + 0x8ull, static_cast<u64>(static_cast<u32>(v162)));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) * 0x3a0ull));
    S32(v120 + 0xcull, static_cast<u64>(static_cast<u32>(v123)));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) - static_cast<u64>(static_cast<u32>(v160))));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) + 0x200ull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56))));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v165))) >> 10)));
    S32(v120 + 0x10ull, static_cast<u64>(static_cast<u32>(v167)));
    S32(v120 + 0x14ull, static_cast<u64>(static_cast<u32>(v166)));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) * 0x4bull));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) * 0x20eull));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v169)) - static_cast<u64>(static_cast<u32>(v168))));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x145ull));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) + 0x200ull));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v172))) >> 10)));
    S32(v120 + 0x18ull, static_cast<u64>(static_cast<u32>(v173)));
    S32(v120 + 0x1cull, static_cast<u64>(static_cast<u32>(v123)));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) * 0x3a0ull));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v174)) - static_cast<u64>(static_cast<u32>(v171))));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x20eull));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v175)) + 0x200ull));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v177))) >> 10)));
    S32(v120 + 0x20ull, static_cast<u64>(static_cast<u32>(v178)));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x313ull));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) + static_cast<u64>(static_cast<u32>(v176))));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) * 0x4bull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v180)) - static_cast<u64>(static_cast<u32>(v181))));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) * 0x4bull));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v182)) + 0x200ull));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v184))) >> 10)));
    S32(v120 + 0x24ull, static_cast<u64>(static_cast<u32>(v185)));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x20eull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) - static_cast<u64>(static_cast<u32>(v183))));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) + 0x200ull));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v188))) >> 10)));
    S32(v120 + 0x28ull, static_cast<u64>(static_cast<u32>(v189)));
    S64(v120 + 0x2cull, v123);
    S64(v120 + 0x34ull, v123);
    S32(v120 + 0x3cull, static_cast<u64>(static_cast<u32>(v123)));
}
void t_ea0880(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x16ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = L16(a_r8 + 0x32ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x12ull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x1aull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(v5 + 0x52ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(v5 + 0x56ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(v5 + 0x44ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v5 + 0x6ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v5 + 0xaull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0xdaull));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x313ull));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x3a0ull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x3a0ull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x3a0ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) + static_cast<u64>(static_cast<u32>(v22))));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x145ull));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) - static_cast<u64>(static_cast<u32>(v28))));
    const u64 v30 = L16(a_r8 + 0x22ull);
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v30)))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31))));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) + 0x200ull));
    const u64 v34 = L16(a_r8 + 0x26ull);
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v34)))));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35))));
    const u64 v37 = L16(a_r8 + 0x2aull);
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v37)))));
    const u64 v39 = L16(a_r8 + 0x36ull);
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v39)))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v33))) >> 10)));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42))));
    const u64 v44 = L16(v5 + 0x3aull);
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v44)))));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) * 0xdaull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) * 0x313ull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) + static_cast<u64>(static_cast<u32>(v46))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x145ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) - static_cast<u64>(static_cast<u32>(v49))));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) + 0x200ull));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v51))) >> 10)));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v54 = L16(v5 + 0x5aull);
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v54)))));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0xdaull));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) + static_cast<u64>(static_cast<u32>(v56))));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x145ull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) - static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = L16(v5 + 0x14ull);
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v60)))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) + 0x200ull));
    const u64 v64 = L16(v5 + 0x24ull);
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v64)))));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65))));
    const u64 v67 = L16(v5 + 0x34ull);
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v67)))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68))));
    const u64 v70 = L16(v5 + 0x54ull);
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v70)))));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71))));
    const u64 v73 = L16(v5 + 0x2ull);
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v73)))));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74))));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x20eull));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v63))) >> 10)));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0x313ull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77))));
    const u64 v80 = L16(v5 + 0x4ull);
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v80)))));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) + static_cast<u64>(static_cast<u32>(v76))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x4bull));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) - static_cast<u64>(static_cast<u32>(v83))));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x20eull));
    const u64 v86 = L16(v5 + 0x4aull);
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v86)))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) + 0x200ull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v88))) >> 10)));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89))));
    const u64 v91 = L16(v5 + 0x42ull);
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v91)))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) + static_cast<u64>(static_cast<u32>(v85))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x4bull));
    const u64 v95 = L16(v5 + 0x46ull);
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v95)))));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) - static_cast<u64>(static_cast<u32>(v94))));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x20eull));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) + 0x200ull));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v99))) >> 10)));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100))));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) + static_cast<u64>(static_cast<u32>(v98))));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x4bull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102)) - static_cast<u64>(static_cast<u32>(v103))));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) + 0x200ull));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v105))) >> 10)));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75)) * 0x3a0ull));
    const u64 v108 = v2;
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62))));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72))));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0xdaull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) + static_cast<u64>(static_cast<u32>(v112))));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x145ull));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) - static_cast<u64>(static_cast<u32>(v114))));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x1aaull));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) + 0x200ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v117))) >> 10)));
    S32(v108, static_cast<u64>(static_cast<u32>(v118)));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x32aull));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) + static_cast<u64>(static_cast<u32>(v116))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x168ull));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) - static_cast<u64>(static_cast<u32>(v121))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87)) * 0xdaull));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + 0x200ull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v124))) >> 10)));
    S32(v108 + 0x4ull, static_cast<u64>(static_cast<u32>(v125)));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x3a0ull));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) + static_cast<u64>(static_cast<u32>(v123))));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) * 0x145ull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) - static_cast<u64>(static_cast<u32>(v128))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x63ull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) + 0x200ull));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v131))) >> 10)));
    S32(v108 + 0x8ull, static_cast<u64>(static_cast<u32>(v132)));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x1f6ull));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) - static_cast<u64>(static_cast<u32>(v130))));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x17ull));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) + 0x200ull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v134)) + static_cast<u64>(static_cast<u32>(v136))));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) * 0x1aaull));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v137))) >> 10)));
    S32(v108 + 0xcull, static_cast<u64>(static_cast<u32>(v139)));
    S32(v108 + 0x10ull, static_cast<u64>(static_cast<u32>(v81)));
    const u64 v140 = v2;
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x32aull));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) + static_cast<u64>(static_cast<u32>(v138))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x168ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) - static_cast<u64>(static_cast<u32>(v144))));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x63ull));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) + 0x200ull));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v147))) >> 10)));
    S32(v140 + 0x14ull, static_cast<u64>(static_cast<u32>(v148)));
    S32(v140 + 0x18ull, static_cast<u64>(static_cast<u32>(v17)));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101))));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x1f6ull));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v150)) - static_cast<u64>(static_cast<u32>(v146))));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) * 0x17ull));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) + 0x200ull));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) + static_cast<u64>(static_cast<u32>(v153))));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x20eull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v154))) >> 10)));
    S32(v140 + 0x1cull, static_cast<u64>(static_cast<u32>(v156)));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x313ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90))));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) + static_cast<u64>(static_cast<u32>(v155))));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75)) * 0x4bull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v159)) - static_cast<u64>(static_cast<u32>(v160))));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) * 0x1aaull));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v161)) + 0x200ull));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v163))) >> 10)));
    S32(v140 + 0x20ull, static_cast<u64>(static_cast<u32>(v164)));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) * 0x32aull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v165)) + static_cast<u64>(static_cast<u32>(v162))));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) * 0x168ull));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v166)) - static_cast<u64>(static_cast<u32>(v167))));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) * 0x20eull));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v168)) + 0x200ull));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v170))) >> 10)));
    S32(v140 + 0x24ull, static_cast<u64>(static_cast<u32>(v171)));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87)) * 0x313ull));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172)) + static_cast<u64>(static_cast<u32>(v169))));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x4bull));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v173)) - static_cast<u64>(static_cast<u32>(v174))));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v175)) + 0x200ull));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v176))) >> 10)));
    S32(v140 + 0x28ull, static_cast<u64>(static_cast<u32>(v177)));
    const u64 v178 = v1;
    const u64 v179 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) * 0x63ull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) * 0x1f6ull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181)) - static_cast<u64>(static_cast<u32>(v180))));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) * 0x17ull));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v183)) + 0x200ull));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v182)) + static_cast<u64>(static_cast<u32>(v184))));
    const u64 v186 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v185))) >> 10)));
    S32(v140 + 0x2cull, static_cast<u64>(static_cast<u32>(v187)));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x3a0ull));
    S64(v140 + 0x30ull, v186);
    S64(v140 + 0x38ull, v186);
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x145ull));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v188)) - static_cast<u64>(static_cast<u32>(v189))));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0xdaull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v191)) + 0x200ull));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v190)) + static_cast<u64>(static_cast<u32>(v192))));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) * 0xdaull));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v193))) >> 10)));
    S32(v178, static_cast<u64>(static_cast<u32>(v195)));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32)) * 0x3a0ull));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v196)) + static_cast<u64>(static_cast<u32>(v194))));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x145ull));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v197)) - static_cast<u64>(static_cast<u32>(v198))));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x20eull));
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v199)) + 0x200ull));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v201))) >> 10)));
    S32(v178 + 0x4ull, static_cast<u64>(static_cast<u32>(v202)));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x313ull));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) + static_cast<u64>(static_cast<u32>(v200))));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x4bull));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) - static_cast<u64>(static_cast<u32>(v205))));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x145ull));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v206)) + 0x200ull));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v208))) >> 10)));
    S32(v178 + 0x8ull, static_cast<u64>(static_cast<u32>(v209)));
    S32(v178 + 0xcull, static_cast<u64>(static_cast<u32>(v179)));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) * 0x3a0ull));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v210)) - static_cast<u64>(static_cast<u32>(v207))));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0xdaull));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v212)) + 0x200ull));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + static_cast<u64>(static_cast<u32>(v213))));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66))));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v214))) >> 10)));
    S32(v178 + 0x10ull, static_cast<u64>(static_cast<u32>(v216)));
    S32(v178 + 0x14ull, static_cast<u64>(static_cast<u32>(v215)));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) * 0x20eull));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111)) * 0x313ull));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) + static_cast<u64>(static_cast<u32>(v217))));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110)) * 0x4bull));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v219)) - static_cast<u64>(static_cast<u32>(v220))));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) * 0x145ull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v221)) + 0x200ull));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v223))) >> 10)));
    S32(v178 + 0x18ull, static_cast<u64>(static_cast<u32>(v224)));
    S32(v178 + 0x1cull, static_cast<u64>(static_cast<u32>(v179)));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) * 0x3a0ull));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) - static_cast<u64>(static_cast<u32>(v222))));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) * 0xdaull));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v226)) + 0x200ull));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v228)) + static_cast<u64>(static_cast<u32>(v227))));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x20eull));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v229))) >> 10)));
    S32(v178 + 0x20ull, static_cast<u64>(static_cast<u32>(v231)));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) * 0x313ull));
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v232)) + static_cast<u64>(static_cast<u32>(v230))));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32)) * 0x4bull));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v233)) - static_cast<u64>(static_cast<u32>(v234))));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) * 0x20eull));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v235)) + 0x200ull));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v237))) >> 10)));
    S32(v178 + 0x24ull, static_cast<u64>(static_cast<u32>(v238)));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106)) * 0x313ull));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v239)) + static_cast<u64>(static_cast<u32>(v236))));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) * 0x4bull));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) - static_cast<u64>(static_cast<u32>(v241))));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v242)) + 0x200ull));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v243))) >> 10)));
    S32(v178 + 0x28ull, static_cast<u64>(static_cast<u32>(v244)));
    S64(v178 + 0x2cull, v179);
    S64(v178 + 0x34ull, v179);
    S32(v178 + 0x3cull, static_cast<u64>(static_cast<u32>(v179)));
}
void t_ea0d10(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x32ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = L16(a_r8 + 0x12ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x1aull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x16ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(v5 + 0x52ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(v5 + 0x56ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(v5 + 0x44ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v5 + 0x6ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v5 + 0xaull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0xdaull));
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x313ull));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x3a0ull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x3a0ull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x3a0ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) + static_cast<u64>(static_cast<u32>(v22))));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x145ull));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) - static_cast<u64>(static_cast<u32>(v28))));
    const u64 v30 = L16(a_r8 + 0x22ull);
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v30)))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31))));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) + 0x200ull));
    const u64 v34 = L16(a_r8 + 0x26ull);
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v34)))));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v35))));
    const u64 v37 = L16(a_r8 + 0x2aull);
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v37)))));
    const u64 v39 = L16(a_r8 + 0x36ull);
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v39)))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v33))) >> 10)));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42))));
    const u64 v44 = L16(v5 + 0x3aull);
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v44)))));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) * 0xdaull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) * 0x313ull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) + static_cast<u64>(static_cast<u32>(v46))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x145ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) - static_cast<u64>(static_cast<u32>(v49))));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) + 0x200ull));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v51))) >> 10)));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v54 = L16(v5 + 0x5aull);
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v54)))));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0xdaull));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) + static_cast<u64>(static_cast<u32>(v56))));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x145ull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) - static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = L16(v5 + 0x62ull);
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v60)))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) + 0x200ull));
    const u64 v64 = L16(v5 + 0x66ull);
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v64)))));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65))));
    const u64 v67 = L16(v5 + 0x6aull);
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v67)))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68))));
    const u64 v70 = L16(v5 + 0x14ull);
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v70)))));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71))));
    const u64 v73 = L16(v5 + 0x24ull);
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v73)))));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74))));
    const u64 v76 = L16(v5 + 0x34ull);
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v76)))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77))));
    const u64 v79 = L16(v5 + 0x54ull);
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v79)))));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80))));
    const u64 v82 = L16(v5 + 0x64ull);
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v82)))));
    const u64 v84 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83))));
    const u64 v85 = L16(v5 + 0x2ull);
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v85)))));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x20eull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v63))) >> 10)));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89))));
    const u64 v91 = L16(v5 + 0x4ull);
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v91)))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) + static_cast<u64>(static_cast<u32>(v88))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x4bull));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) - static_cast<u64>(static_cast<u32>(v94))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x20eull));
    const u64 v97 = L16(v5 + 0x4aull);
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v97)))));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) + 0x200ull));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v99))) >> 10)));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100))));
    const u64 v102 = L16(v5 + 0x42ull);
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v102)))));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v47)) + static_cast<u64>(static_cast<u32>(v96))));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x4bull));
    const u64 v106 = L16(v5 + 0x46ull);
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v106)))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) - static_cast<u64>(static_cast<u32>(v105))));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) + 0x200ull));
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v109))) >> 10)));
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110))));
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87)) * 0x3a0ull));
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53))));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78))));
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x20eull));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v90))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v55)) * 0x313ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111))));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) + static_cast<u64>(static_cast<u32>(v115))));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x4bull));
    const u64 v121 = v2;
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119)) - static_cast<u64>(static_cast<u32>(v120))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0xdaull));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v122)) + 0x200ull));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v124))) >> 10)));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) + static_cast<u64>(static_cast<u32>(v123))));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x145ull));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126)) - static_cast<u64>(static_cast<u32>(v127))));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x1aaull));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) + 0x200ull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v130))) >> 10)));
    S32(v121, static_cast<u64>(static_cast<u32>(v131)));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x32aull));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v132)) + static_cast<u64>(static_cast<u32>(v129))));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x168ull));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) - static_cast<u64>(static_cast<u32>(v134))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98)) * 0xdaull));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135)) + 0x200ull));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v137))) >> 10)));
    S32(v121 + 0x4ull, static_cast<u64>(static_cast<u32>(v138)));
    const u64 v139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103)) * 0x3a0ull));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v139)) + static_cast<u64>(static_cast<u32>(v136))));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) * 0x145ull));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v140)) - static_cast<u64>(static_cast<u32>(v141))));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x63ull));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) + 0x200ull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v144))) >> 10)));
    S32(v121 + 0x8ull, static_cast<u64>(static_cast<u32>(v145)));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x1f6ull));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v146)) - static_cast<u64>(static_cast<u32>(v143))));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x17ull));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) + 0x200ull));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147)) + static_cast<u64>(static_cast<u32>(v149))));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x1aaull));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v150))) >> 10)));
    S32(v121 + 0xcull, static_cast<u64>(static_cast<u32>(v152)));
    S32(v121 + 0x10ull, static_cast<u64>(static_cast<u32>(v92)));
    const u64 v153 = v2;
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81))));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x32aull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v155)) + static_cast<u64>(static_cast<u32>(v151))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) * 0x168ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) - static_cast<u64>(static_cast<u32>(v157))));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x63ull));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) + 0x200ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v160))) >> 10)));
    S32(v153 + 0x14ull, static_cast<u64>(static_cast<u32>(v161)));
    S32(v153 + 0x18ull, static_cast<u64>(static_cast<u32>(v17)));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72))));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) * 0x1f6ull));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) - static_cast<u64>(static_cast<u32>(v159))));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v162)) * 0x17ull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v165)) + 0x200ull));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) + static_cast<u64>(static_cast<u32>(v166))));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v19)) * 0x20eull));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v167))) >> 10)));
    S32(v153 + 0x1cull, static_cast<u64>(static_cast<u32>(v169)));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x313ull));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101))));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) + static_cast<u64>(static_cast<u32>(v168))));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87)) * 0x4bull));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172)) - static_cast<u64>(static_cast<u32>(v173))));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) * 0x1aaull));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v174)) + 0x200ull));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v176))) >> 10)));
    S32(v153 + 0x20ull, static_cast<u64>(static_cast<u32>(v177)));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x32aull));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) + static_cast<u64>(static_cast<u32>(v175))));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) * 0x168ull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) - static_cast<u64>(static_cast<u32>(v180))));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181)) + 0x200ull));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v182))) >> 10)));
    S32(v153 + 0x24ull, static_cast<u64>(static_cast<u32>(v183)));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) * 0x20eull));
    const u64 v185 = v1;
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98)) * 0x313ull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) + static_cast<u64>(static_cast<u32>(v184))));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103)) * 0x4bull));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) - static_cast<u64>(static_cast<u32>(v188))));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x63ull));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v189)) + 0x200ull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v191))) >> 10)));
    S32(v153 + 0x28ull, static_cast<u64>(static_cast<u32>(v192)));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) * 0x1f6ull));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) - static_cast<u64>(static_cast<u32>(v190))));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) * 0x17ull));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) + 0x200ull));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) + static_cast<u64>(static_cast<u32>(v196))));
    const u64 v198 = static_cast<u64>(static_cast<u32>(0ull));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v197))) >> 10)));
    S32(v153 + 0x2cull, static_cast<u64>(static_cast<u32>(v199)));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x3a0ull));
    S64(v153 + 0x30ull, v198);
    S64(v153 + 0x38ull, v198);
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x145ull));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v200)) - static_cast<u64>(static_cast<u32>(v201))));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0xdaull));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) + 0x200ull));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v202)) + static_cast<u64>(static_cast<u32>(v204))));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) * 0xdaull));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v205))) >> 10)));
    S32(v185, static_cast<u64>(static_cast<u32>(v207)));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32)) * 0x3a0ull));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v208)) + static_cast<u64>(static_cast<u32>(v206))));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x145ull));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v209)) - static_cast<u64>(static_cast<u32>(v210))));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x20eull));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + 0x200ull));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v213))) >> 10)));
    S32(v185 + 0x4ull, static_cast<u64>(static_cast<u32>(v214)));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x313ull));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v215)) + static_cast<u64>(static_cast<u32>(v212))));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) * 0x4bull));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v216)) - static_cast<u64>(static_cast<u32>(v217))));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0xdaull));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) + 0x200ull));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v220))) >> 10)));
    S32(v185 + 0x8ull, static_cast<u64>(static_cast<u32>(v221)));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x3a0ull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v222)) + static_cast<u64>(static_cast<u32>(v219))));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) * 0x145ull));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v223)) - static_cast<u64>(static_cast<u32>(v224))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x145ull));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) + 0x200ull));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v227))) >> 10)));
    S32(v185 + 0xcull, static_cast<u64>(static_cast<u32>(v228)));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v162)) * 0x3a0ull));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v229)) - static_cast<u64>(static_cast<u32>(v226))));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) * 0xdaull));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v231)) + 0x200ull));
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v230)) + static_cast<u64>(static_cast<u32>(v232))));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v75))));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v233))) >> 10)));
    S32(v185 + 0x10ull, static_cast<u64>(static_cast<u32>(v235)));
    S32(v185 + 0x14ull, static_cast<u64>(static_cast<u32>(v234)));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v114)) * 0x20eull));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v154)) * 0x313ull));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v237)) + static_cast<u64>(static_cast<u32>(v236))));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v162)) * 0x4bull));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v238)) - static_cast<u64>(static_cast<u32>(v239))));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84))));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) + 0x200ull));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v242))) >> 10)));
    S32(v185 + 0x18ull, static_cast<u64>(static_cast<u32>(v243)));
    S32(v185 + 0x1cull, static_cast<u64>(static_cast<u32>(v241)));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x145ull));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) * 0x3a0ull));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v245)) - static_cast<u64>(static_cast<u32>(v244))));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) * 0xdaull));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v246)) + 0x200ull));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v248)) + static_cast<u64>(static_cast<u32>(v247))));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v249))) >> 10)));
    S32(v185 + 0x20ull, static_cast<u64>(static_cast<u32>(v250)));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x20eull));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) * 0x313ull));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v252)) + static_cast<u64>(static_cast<u32>(v251))));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v32)) * 0x4bull));
    const u64 v255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v253)) - static_cast<u64>(static_cast<u32>(v254))));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x20eull));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v255)) + 0x200ull));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v257))) >> 10)));
    S32(v185 + 0x24ull, static_cast<u64>(static_cast<u32>(v258)));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) * 0x313ull));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v259)) + static_cast<u64>(static_cast<u32>(v256))));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) * 0x4bull));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v260)) - static_cast<u64>(static_cast<u32>(v261))));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) * 0x20eull));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v262)) + 0x200ull));
    const u64 v265 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v264))) >> 10)));
    S32(v185 + 0x28ull, static_cast<u64>(static_cast<u32>(v265)));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x313ull));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v266)) + static_cast<u64>(static_cast<u32>(v263))));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62)) * 0x4bull));
    const u64 v269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v267)) - static_cast<u64>(static_cast<u32>(v268))));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v269)) + 0x200ull));
    const u64 v271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v270))) >> 10)));
    const u64 v272 = static_cast<u64>(static_cast<u32>(0ull));
    S32(v185 + 0x2cull, static_cast<u64>(static_cast<u32>(v271)));
    S64(v185 + 0x30ull, v272);
    S64(v185 + 0x38ull, v272);
}
void t_ea1210(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_rdx;
    const u64 v2 = a_rcx;
    const u64 v3 = L16(a_r8 + 0x16ull);
    const u64 v4 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v3)))));
    const u64 v5 = a_r8;
    const u64 v6 = L16(a_r8 + 0x12ull);
    const u64 v7 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v6)))));
    const u64 v8 = L16(a_r8 + 0x1aull);
    const u64 v9 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v8)))));
    const u64 v10 = L16(a_r8 + 0x32ull);
    const u64 v11 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v10)))));
    const u64 v12 = L16(a_r8 + 0x36ull);
    const u64 v13 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v12)))));
    const u64 v14 = L16(v5 + 0x52ull);
    const u64 v15 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v14)))));
    const u64 v16 = L16(v5 + 0x56ull);
    const u64 v17 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v16)))));
    const u64 v18 = L16(v5 + 0x44ull);
    const u64 v19 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v18)))));
    const u64 v20 = L16(v5 + 0x6ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v20)))));
    const u64 v22 = L16(v5 + 0xaull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v22)))));
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0xdaull));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v9)) * 0x313ull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x3a0ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x3a0ull));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x3a0ull));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) + static_cast<u64>(static_cast<u32>(v24))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x145ull));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v29)) - static_cast<u64>(static_cast<u32>(v30))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) + 0x200ull));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v32))) >> 10)));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33))));
    const u64 v35 = L16(v5 + 0x3aull);
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v35)))));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0xdaull));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36)) * 0x313ull));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) + static_cast<u64>(static_cast<u32>(v37))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x145ull));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) - static_cast<u64>(static_cast<u32>(v40))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + 0x200ull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v42))) >> 10)));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43))));
    const u64 v45 = L16(v5 + 0x5aull);
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v45)))));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0xdaull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28)) + static_cast<u64>(static_cast<u32>(v47))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x145ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) - static_cast<u64>(static_cast<u32>(v49))));
    const u64 v51 = L16(v5 + 0x14ull);
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v51)))));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52))));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v50)) + 0x200ull));
    const u64 v55 = L16(v5 + 0x24ull);
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v55)))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56))));
    const u64 v58 = L16(v5 + 0x34ull);
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v58)))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59))));
    const u64 v61 = L16(v5 + 0x54ull);
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v61)))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62))));
    const u64 v64 = L16(v5 + 0x64ull);
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v64)))));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65))));
    const u64 v67 = L16(v5 + 0x2ull);
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v67)))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68))));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v4)) * 0x20eull));
    const u64 v71 = L16(v5 + 0x42ull);
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v71)))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v54))) >> 10)));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73))));
    const u64 v75 = L16(v5 + 0x4ull);
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v75)))));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v25)) + static_cast<u64>(static_cast<u32>(v70))));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v7)) * 0x4bull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) - static_cast<u64>(static_cast<u32>(v78))));
    const u64 v80 = L16(v5 + 0x22ull);
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v80)))));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v81))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) + 0x200ull));
    const u64 v84 = L16(v5 + 0x26ull);
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v84)))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85))));
    const u64 v87 = L16(v5 + 0x2aull);
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v87)))));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88))));
    const u64 v90 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v13)) * 0x20eull));
    const u64 v91 = L16(v5 + 0x4aull);
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v91)))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v83))) >> 10)));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93))));
    const u64 v95 = L16(v5 + 0x46ull);
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v95)))));
    const u64 v97 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) + static_cast<u64>(static_cast<u32>(v90))));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v11)) * 0x4bull));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v97)) - static_cast<u64>(static_cast<u32>(v98))));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v17)) * 0x20eull));
    const u64 v101 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) + 0x200ull));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v101))) >> 10)));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102))));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v46)) * 0x313ull));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) + static_cast<u64>(static_cast<u32>(v100))));
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v15)) * 0x4bull));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v105)) - static_cast<u64>(static_cast<u32>(v106))));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107)) + 0x200ull));
    const u64 v109 = L16(v5 + 0x62ull);
    const u64 v110 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v109)))));
    const u64 v111 = L16(v5 + 0x6aull);
    const u64 v112 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v111)))));
    const u64 v113 = L16(v5 + 0xcull);
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v113)))));
    const u64 v115 = L16(v5 + 0x4cull);
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v115)))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v108))) >> 10)));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74))));
    const u64 v119 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117))));
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x3a0ull));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v110))));
    const u64 v122 = L16(v5 + 0x66ull);
    const u64 v123 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v122)))));
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v123))));
    const u64 v125 = L16(v5 + 0x1cull);
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v125)))));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v126))));
    const u64 v128 = L16(v5 + 0x2cull);
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v128)))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129))));
    const u64 v131 = L16(v5 + 0x3cull);
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v131)))));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v132))));
    const u64 v134 = L16(v5 + 0x5cull);
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v134)))));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v135))));
    const u64 v137 = L16(v5 + 0x6cull);
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v137)))));
    const u64 v139 = v2;
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138))));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0xdaull));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120)) + static_cast<u64>(static_cast<u32>(v141))));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x145ull));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v142)) - static_cast<u64>(static_cast<u32>(v143))));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) * 0x1aaull));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v144)) + 0x200ull));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v146))) >> 10)));
    S32(v139, static_cast<u64>(static_cast<u32>(v147)));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x32aull));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) + static_cast<u64>(static_cast<u32>(v145))));
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x168ull));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v149)) - static_cast<u64>(static_cast<u32>(v150))));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0xdaull));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151)) + 0x200ull));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v153))) >> 10)));
    S32(v139 + 0x4ull, static_cast<u64>(static_cast<u32>(v154)));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x3a0ull));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v155)) + static_cast<u64>(static_cast<u32>(v152))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) * 0x145ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156)) - static_cast<u64>(static_cast<u32>(v157))));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x63ull));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) + 0x200ull));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v160))) >> 10)));
    S32(v139 + 0x8ull, static_cast<u64>(static_cast<u32>(v161)));
    const u64 v162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x1f6ull));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v162)) - static_cast<u64>(static_cast<u32>(v159))));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) * 0x17ull));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) + 0x200ull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163)) + static_cast<u64>(static_cast<u32>(v165))));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x1aaull));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v166))) >> 10)));
    S32(v139 + 0xcull, static_cast<u64>(static_cast<u32>(v168)));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60)) * 0x32aull));
    S32(v139 + 0x10ull, static_cast<u64>(static_cast<u32>(v76)));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63))));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v169)) + static_cast<u64>(static_cast<u32>(v167))));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x168ull));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) - static_cast<u64>(static_cast<u32>(v172))));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v173)) + 0x200ull));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v174))) >> 10)));
    S32(v139 + 0x14ull, static_cast<u64>(static_cast<u32>(v175)));
    S32(v139 + 0x18ull, static_cast<u64>(static_cast<u32>(v19)));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v60))));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v176)) * 0x63ull));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x1f6ull));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) - static_cast<u64>(static_cast<u32>(v177))));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x17ull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v180)) + 0x200ull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) + static_cast<u64>(static_cast<u32>(v181))));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v21)) * 0x20eull));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v182))) >> 10)));
    S32(v139 + 0x1cull, static_cast<u64>(static_cast<u32>(v184)));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v23)) * 0x313ull));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v185)) + static_cast<u64>(static_cast<u32>(v183))));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69)) * 0x4bull));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v186)) - static_cast<u64>(static_cast<u32>(v187))));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v188)) + 0x200ull));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v189))) >> 10)));
    S32(v139 + 0x20ull, static_cast<u64>(static_cast<u32>(v190)));
    const u64 v191 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x1aaull));
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103))));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v119))));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136))));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v192)) * 0x32aull));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) + static_cast<u64>(static_cast<u32>(v191))));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0x168ull));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v196)) - static_cast<u64>(static_cast<u32>(v197))));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) * 0x20eull));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v198)) + 0x200ull));
    const u64 v201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v200))) >> 10)));
    S32(v139 + 0x24ull, static_cast<u64>(static_cast<u32>(v201)));
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92)) * 0x313ull));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v202)) + static_cast<u64>(static_cast<u32>(v199))));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v72)) * 0x4bull));
    const u64 v205 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v203)) - static_cast<u64>(static_cast<u32>(v204))));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v192)) * 0x63ull));
    const u64 v207 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v205)) + 0x200ull));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v207))) >> 10)));
    S32(v139 + 0x28ull, static_cast<u64>(static_cast<u32>(v208)));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0x1f6ull));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v209)) - static_cast<u64>(static_cast<u32>(v206))));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x17ull));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + 0x200ull));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v210)) + static_cast<u64>(static_cast<u32>(v212))));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) * 0x168ull));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v213))) >> 10)));
    S32(v139 + 0x2cull, static_cast<u64>(static_cast<u32>(v215)));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) * 0x32aull));
    S32(v139 + 0x30ull, static_cast<u64>(static_cast<u32>(v114)));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v216)) - static_cast<u64>(static_cast<u32>(v214))));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x1aaull));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) + 0x200ull));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) + static_cast<u64>(static_cast<u32>(v219))));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) * 0x63ull));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v220))) >> 10)));
    S32(v139 + 0x34ull, static_cast<u64>(static_cast<u32>(v222)));
    S32(v139 + 0x38ull, static_cast<u64>(static_cast<u32>(v116)));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) * 0x1f6ull));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v223)) - static_cast<u64>(static_cast<u32>(v221))));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x17ull));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) + 0x200ull));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v224)) + static_cast<u64>(static_cast<u32>(v226))));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x145ull));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v227))) >> 10)));
    S32(v139 + 0x3cull, static_cast<u64>(static_cast<u32>(v229)));
    const u64 v230 = v1;
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) * 0x3a0ull));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v231)) - static_cast<u64>(static_cast<u32>(v228))));
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0xdaull));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v233)) + 0x200ull));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v232)) + static_cast<u64>(static_cast<u32>(v234))));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) * 0xdaull));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v235))) >> 10)));
    S32(v230, static_cast<u64>(static_cast<u32>(v237)));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) * 0x3a0ull));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v238)) + static_cast<u64>(static_cast<u32>(v236))));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) * 0x145ull));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v239)) - static_cast<u64>(static_cast<u32>(v240))));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v44)) * 0x20eull));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v241)) + 0x200ull));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v243))) >> 10)));
    S32(v230 + 0x4ull, static_cast<u64>(static_cast<u32>(v244)));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x313ull));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v245)) + static_cast<u64>(static_cast<u32>(v242))));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) * 0x4bull));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v246)) - static_cast<u64>(static_cast<u32>(v247))));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0xdaull));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v248)) + 0x200ull));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v250))) >> 10)));
    S32(v230 + 0x8ull, static_cast<u64>(static_cast<u32>(v251)));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) * 0x3a0ull));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v252)) + static_cast<u64>(static_cast<u32>(v249))));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) * 0x145ull));
    const u64 v255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v253)) - static_cast<u64>(static_cast<u32>(v254))));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v176)) * 0x145ull));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v255)) + 0x200ull));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v257))) >> 10)));
    S32(v230 + 0xcull, static_cast<u64>(static_cast<u32>(v258)));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x3a0ull));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v259)) - static_cast<u64>(static_cast<u32>(v256))));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0xdaull));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v261)) + 0x200ull));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v260)) + static_cast<u64>(static_cast<u32>(v262))));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57))));
    const u64 v265 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v263))) >> 10)));
    S32(v230 + 0x10ull, static_cast<u64>(static_cast<u32>(v265)));
    S32(v230 + 0x14ull, static_cast<u64>(static_cast<u32>(v264)));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v176)) * 0x20eull));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x313ull));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v267)) + static_cast<u64>(static_cast<u32>(v266))));
    const u64 v269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v53)) * 0x4bull));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v268)) - static_cast<u64>(static_cast<u32>(v269))));
    const u64 v271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66))));
    const u64 v272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v270)) + 0x200ull));
    const u64 v273 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v272))) >> 10)));
    S32(v230 + 0x18ull, static_cast<u64>(static_cast<u32>(v273)));
    const u64 v274 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x3a0ull));
    S32(v230 + 0x1cull, static_cast<u64>(static_cast<u32>(v271)));
    const u64 v275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v192)) * 0x145ull));
    const u64 v276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v274)) - static_cast<u64>(static_cast<u32>(v275))));
    const u64 v277 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0xdaull));
    const u64 v278 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v277)) + 0x200ull));
    const u64 v279 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v276)) + static_cast<u64>(static_cast<u32>(v278))));
    const u64 v280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v86)) * 0x20eull));
    const u64 v281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v279))) >> 10)));
    S32(v230 + 0x20ull, static_cast<u64>(static_cast<u32>(v281)));
    const u64 v282 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) * 0x313ull));
    const u64 v283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v282)) + static_cast<u64>(static_cast<u32>(v280))));
    const u64 v284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) * 0x4bull));
    const u64 v285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v283)) - static_cast<u64>(static_cast<u32>(v284))));
    const u64 v286 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v192)) * 0x20eull));
    const u64 v287 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v285)) + 0x200ull));
    const u64 v288 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v287))) >> 10)));
    S32(v230 + 0x24ull, static_cast<u64>(static_cast<u32>(v288)));
    const u64 v289 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) * 0x313ull));
    const u64 v290 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v289)) + static_cast<u64>(static_cast<u32>(v286))));
    const u64 v291 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) * 0x4bull));
    const u64 v292 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v290)) - static_cast<u64>(static_cast<u32>(v291))));
    const u64 v293 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) * 0x20eull));
    const u64 v294 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v292)) + 0x200ull));
    const u64 v295 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v294))) >> 10)));
    S32(v230 + 0x28ull, static_cast<u64>(static_cast<u32>(v295)));
    const u64 v296 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v112)) * 0x313ull));
    const u64 v297 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v296)) + static_cast<u64>(static_cast<u32>(v293))));
    const u64 v298 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) * 0x4bull));
    const u64 v299 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v297)) - static_cast<u64>(static_cast<u32>(v298))));
    const u64 v300 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x3a0ull));
    const u64 v301 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v299)) + 0x200ull));
    const u64 v302 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v301))) >> 10)));
    S32(v230 + 0x2cull, static_cast<u64>(static_cast<u32>(v302)));
    const u64 v303 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) * 0xdaull));
    const u64 v304 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v303)) + static_cast<u64>(static_cast<u32>(v300))));
    const u64 v305 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) * 0x145ull));
    const u64 v306 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v304)) - static_cast<u64>(static_cast<u32>(v305))));
    const u64 v307 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v130))));
    const u64 v308 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v306)) + 0x200ull));
    const u64 v309 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v308))) >> 10)));
    S32(v230 + 0x30ull, static_cast<u64>(static_cast<u32>(v309)));
    S32(v230 + 0x34ull, static_cast<u64>(static_cast<u32>(v307)));
    const u64 v310 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v133)) * 0x20eull));
    const u64 v311 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v194)) * 0x313ull));
    const u64 v312 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v311)) + static_cast<u64>(static_cast<u32>(v310))));
    const u64 v313 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x4bull));
    const u64 v314 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v312)) - static_cast<u64>(static_cast<u32>(v313))));
    const u64 v315 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v140))));
    const u64 v316 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v314)) + 0x200ull));
    const u64 v317 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v316))) >> 10)));
    S32(v230 + 0x38ull, static_cast<u64>(static_cast<u32>(v317)));
    S32(v230 + 0x3cull, static_cast<u64>(static_cast<u32>(v315)));
}
void t_ea17f0(u64 a_rcx, u64 a_rdx, u64 a_r8, u64 a_r9) {
    (void)a_r9;
    const u64 v1 = a_r8;
    const u64 v2 = a_rdx;
    const u64 v3 = a_rcx;
    const u64 v4 = L16(a_r8 + 0x16ull);
    const u64 v5 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v4)))));
    const u64 v6 = a_r8;
    const u64 v7 = L16(a_r8 + 0x12ull);
    const u64 v8 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v7)))));
    const u64 v9 = L16(a_r8 + 0x1eull);
    const u64 v10 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v9)))));
    const u64 v11 = L16(a_r8 + 0x1aull);
    const u64 v12 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v11)))));
    const u64 v13 = L16(a_r8 + 0x3eull);
    const u64 v14 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v13)))));
    const u64 v15 = L16(a_r8 + 0x36ull);
    const u64 v16 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v15)))));
    const u64 v17 = L16(a_r8 + 0x32ull);
    const u64 v18 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v17)))));
    const u64 v19 = L16(v6 + 0x52ull);
    const u64 v20 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v19)))));
    const u64 v21 = L16(v6 + 0x5eull);
    const u64 v22 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v21)))));
    const u64 v23 = L16(v6 + 0x56ull);
    const u64 v24 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v23)))));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10)) * 0xb8ull));
    const u64 v26 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v8)) * 0x3a0ull));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v20)) * 0x3a0ull));
    const u64 v28 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v26)) - static_cast<u64>(static_cast<u32>(v25))));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0xdaull));
    const u64 v30 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) * 0x313ull));
    const u64 v31 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v28)) + static_cast<u64>(static_cast<u32>(v29))));
    const u64 v32 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v5)) * 0x145ull));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v31)) - static_cast<u64>(static_cast<u32>(v32))));
    const u64 v34 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0xb8ull));
    const u64 v35 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v33)) + 0x200ull));
    const u64 v36 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v35))) >> 10)));
    const u64 v37 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v36))));
    const u64 v38 = L16(a_r8 + 0x3aull);
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v38)))));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x3a0ull));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) - static_cast<u64>(static_cast<u32>(v34))));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) * 0xdaull));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + static_cast<u64>(static_cast<u32>(v42))));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x145ull));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v43)) - static_cast<u64>(static_cast<u32>(v44))));
    const u64 v46 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0xb8ull));
    const u64 v47 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v45)) + 0x200ull));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v47))) >> 10)));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48))));
    const u64 v50 = L16(v6 + 0x5aull);
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v50)))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v27)) - static_cast<u64>(static_cast<u32>(v46))));
    const u64 v53 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0xdaull));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v52)) + static_cast<u64>(static_cast<u32>(v53))));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) * 0x145ull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) - static_cast<u64>(static_cast<u32>(v55))));
    const u64 v57 = L16(v6 + 0x14ull);
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v57)))));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v58))));
    const u64 v60 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) + 0x200ull));
    const u64 v61 = L16(v6 + 0x24ull);
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v61)))));
    const u64 v63 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v62))));
    const u64 v64 = L16(v6 + 0x34ull);
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v64)))));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v65))));
    const u64 v67 = v1;
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v60))) >> 10)));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v68))));
    const u64 v70 = L16(v6 + 0x4ull);
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v70)))));
    const u64 v72 = L16(v6 + 0x44ull);
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v72)))));
    const u64 v74 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v73))));
    const u64 v75 = L16(v67 + 0x54ull);
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v75)))));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76))));
    const u64 v78 = L16(v67 + 0x64ull);
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v78)))));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79))));
    const u64 v81 = L16(v67 + 0x2ull);
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v81)))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82))));
    const u64 v84 = L16(v67 + 0x6ull);
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v84)))));
    const u64 v86 = L16(v67 + 0xaull);
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v86)))));
    const u64 v88 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v87))));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v85))));
    const u64 v90 = v1;
    const u64 v91 = L16(v90 + 0xeull);
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v91)))));
    const u64 v93 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v92))));
    const u64 v94 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10)) * 0x17full));
    const u64 v95 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v30)) - static_cast<u64>(static_cast<u32>(v94))));
    const u64 v96 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v5)) * 0x20eull));
    const u64 v98 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v95)) + static_cast<u64>(static_cast<u32>(v96))));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v8)) * 0x4bull));
    const u64 v100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98)) - static_cast<u64>(static_cast<u32>(v99))));
    const u64 v101 = L16(v90 + 0x22ull);
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v101)))));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v100)) + 0x200ull));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102))));
    const u64 v105 = L16(v90 + 0x26ull);
    const u64 v106 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v105)))));
    const u64 v107 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v103))) >> 10)));
    const u64 v108 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v107))));
    const u64 v109 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v106))));
    const u64 v110 = L16(v90 + 0x2aull);
    const u64 v111 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v110)))));
    const u64 v112 = L16(v90 + 0x46ull);
    const u64 v113 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v112)))));
    const u64 v114 = L16(v90 + 0x4eull);
    const u64 v115 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v114)))));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v69))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) * 0x313ull));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v111))));
    const u64 v119 = L16(v90 + 0x2eull);
    const u64 v120 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v119)))));
    const u64 v121 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v120))));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) * 0x17full));
    const u64 v123 = L16(v90 + 0x4aull);
    const u64 v124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v123)))));
    const u64 v125 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v117)) - static_cast<u64>(static_cast<u32>(v122))));
    const u64 v126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) * 0x20eull));
    const u64 v127 = L16(v90 + 0x42ull);
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v127)))));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v125)) + static_cast<u64>(static_cast<u32>(v126))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v18)) * 0x4bull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) - static_cast<u64>(static_cast<u32>(v130))));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v22)) * 0x17full));
    const u64 v133 = L16(v90 + 0x4cull);
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v133)))));
    const u64 v135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131)) + 0x200ull));
    const u64 v136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v135))) >> 10)));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v136))));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0x313ull));
    const u64 v139 = L16(v90 + 0xcull);
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v139)))));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) - static_cast<u64>(static_cast<u32>(v132))));
    const u64 v142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v24)) * 0x20eull));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v141)) + static_cast<u64>(static_cast<u32>(v142))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v20)) * 0x4bull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) - static_cast<u64>(static_cast<u32>(v144))));
    const u64 v146 = L16(v90 + 0x62ull);
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v146)))));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v147))));
    const u64 v149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) + 0x200ull));
    const u64 v150 = L16(v90 + 0x66ull);
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v150)))));
    const u64 v152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v149))) >> 10)));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v151))));
    const u64 v154 = L16(v90 + 0x6aull);
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v154)))));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83)) * 0x3a0ull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v155))));
    const u64 v159 = L16(v90 + 0x6eull);
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v159)))));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v160))));
    const u64 v162 = L16(v90 + 0x1cull);
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v162)))));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v163))));
    const u64 v165 = L16(v90 + 0x2cull);
    const u64 v166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v165)))));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v166))));
    const u64 v168 = L16(v90 + 0x3cull);
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v168)))));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v169))));
    const u64 v171 = L16(v90 + 0x5cull);
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v171)))));
    const u64 v173 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172))));
    const u64 v174 = L16(v90 + 0x6cull);
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v174)))));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v175))));
    const u64 v177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) * 0xb8ull));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) - static_cast<u64>(static_cast<u32>(v177))));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) * 0xdaull));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v178)) + static_cast<u64>(static_cast<u32>(v179))));
    const u64 v181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) * 0x145ull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v180)) - static_cast<u64>(static_cast<u32>(v181))));
    const u64 v183 = v3;
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v182)) + 0x200ull));
    const u64 v185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v184))) >> 10)));
    S32(v183, static_cast<u64>(static_cast<u32>(v185)));
    const u64 v186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x1aaull));
    const u64 v187 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) * 0x32aull));
    const u64 v188 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v187)) + static_cast<u64>(static_cast<u32>(v186))));
    const u64 v189 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x168ull));
    const u64 v190 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v188)) - static_cast<u64>(static_cast<u32>(v189))));
    const u64 v191 = v3;
    const u64 v192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v190)) + 0x200ull));
    const u64 v193 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v192))) >> 10)));
    S32(v191 + 0x4ull, static_cast<u64>(static_cast<u32>(v193)));
    const u64 v194 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) * 0xb8ull));
    const u64 v195 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) * 0x3a0ull));
    const u64 v196 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) - static_cast<u64>(static_cast<u32>(v194))));
    const u64 v197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) * 0xdaull));
    const u64 v198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v196)) + static_cast<u64>(static_cast<u32>(v197))));
    const u64 v199 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x145ull));
    const u64 v200 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v198)) - static_cast<u64>(static_cast<u32>(v199))));
    const u64 v201 = v3;
    const u64 v202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v200)) + 0x200ull));
    const u64 v203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v202))) >> 10)));
    S32(v201 + 0x8ull, static_cast<u64>(static_cast<u32>(v203)));
    const u64 v204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x1f6ull));
    const u64 v205 = v3;
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) * 0x63ull));
    const u64 v207 = v3;
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v156))));
    const u64 v209 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v173))));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v204)) - static_cast<u64>(static_cast<u32>(v206))));
    const u64 v211 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x17ull));
    const u64 v212 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v211)) + 0x200ull));
    const u64 v213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v210)) + static_cast<u64>(static_cast<u32>(v212))));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x1aaull));
    const u64 v215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v213))) >> 10)));
    S32(v207 + 0xcull, static_cast<u64>(static_cast<u32>(v215)));
    const u64 v216 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) * 0x32aull));
    S32(v207 + 0x10ull, static_cast<u64>(static_cast<u32>(v71)));
    const u64 v217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77))));
    const u64 v218 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v216)) + static_cast<u64>(static_cast<u32>(v214))));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) * 0x168ull));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v218)) - static_cast<u64>(static_cast<u32>(v219))));
    const u64 v221 = v3;
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v220)) + 0x200ull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v222))) >> 10)));
    S32(v207 + 0x14ull, static_cast<u64>(static_cast<u32>(v223)));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v74))));
    S32(v221 + 0x18ull, static_cast<u64>(static_cast<u32>(v224)));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) * 0x63ull));
    const u64 v227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) * 0x1f6ull));
    const u64 v228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v227)) - static_cast<u64>(static_cast<u32>(v226))));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x17ull));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v229)) + 0x200ull));
    const u64 v231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v228)) + static_cast<u64>(static_cast<u32>(v230))));
    const u64 v232 = v3;
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v231))) >> 10)));
    S32(v232 + 0x1cull, static_cast<u64>(static_cast<u32>(v233)));
    const u64 v234 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v93)) * 0x17full));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v88)) * 0x313ull));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v235)) - static_cast<u64>(static_cast<u32>(v234))));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v89)) * 0x20eull));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v236)) + static_cast<u64>(static_cast<u32>(v237))));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83)) * 0x4bull));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v238)) - static_cast<u64>(static_cast<u32>(v239))));
    const u64 v241 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) * 0x1aaull));
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) + 0x200ull));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v242))) >> 10)));
    S32(v205 + 0x20ull, static_cast<u64>(static_cast<u32>(v243)));
    const u64 v244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) * 0x32aull));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v244)) + static_cast<u64>(static_cast<u32>(v241))));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v208)) * 0x168ull));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v245)) - static_cast<u64>(static_cast<u32>(v246))));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v115)) * 0x17full));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v247)) + 0x200ull));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v249))) >> 10)));
    S32(v205 + 0x24ull, static_cast<u64>(static_cast<u32>(v250)));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v124)) * 0x313ull));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v251)) - static_cast<u64>(static_cast<u32>(v248))));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v113)) * 0x20eull));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v252)) + static_cast<u64>(static_cast<u32>(v253))));
    const u64 v255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) * 0x4bull));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v254)) - static_cast<u64>(static_cast<u32>(v255))));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) * 0x63ull));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v256)) + 0x200ull));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v258))) >> 10)));
    S32(v205 + 0x28ull, static_cast<u64>(static_cast<u32>(v259)));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v208)) * 0x1f6ull));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v260)) - static_cast<u64>(static_cast<u32>(v257))));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) * 0x17ull));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v262)) + 0x200ull));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v261)) + static_cast<u64>(static_cast<u32>(v263))));
    const u64 v265 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v209)) * 0x168ull));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v264))) >> 10)));
    S32(v205 + 0x2cull, static_cast<u64>(static_cast<u32>(v266)));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x32aull));
    S32(v205 + 0x30ull, static_cast<u64>(static_cast<u32>(v140)));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v267)) - static_cast<u64>(static_cast<u32>(v265))));
    const u64 v269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) * 0x1aaull));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v269)) + 0x200ull));
    const u64 v271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v268)) + static_cast<u64>(static_cast<u32>(v270))));
    const u64 v272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v271))) >> 10)));
    S32(v205 + 0x34ull, static_cast<u64>(static_cast<u32>(v272)));
    S32(v205 + 0x38ull, static_cast<u64>(static_cast<u32>(v134)));
    const u64 v273 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v209)) * 0x1f6ull));
    const u64 v274 = v2;
    const u64 v275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x63ull));
    const u64 v276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v273)) - static_cast<u64>(static_cast<u32>(v275))));
    const u64 v277 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) * 0x17ull));
    const u64 v278 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v277)) + 0x200ull));
    const u64 v279 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v276)) + static_cast<u64>(static_cast<u32>(v278))));
    const u64 v280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) * 0x145ull));
    const u64 v281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v279))) >> 10)));
    S32(v205 + 0x3cull, static_cast<u64>(static_cast<u32>(v281)));
    const u64 v282 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x3a0ull));
    const u64 v283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v282)) - static_cast<u64>(static_cast<u32>(v280))));
    const u64 v284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0xdaull));
    const u64 v285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v284)) + 0x200ull));
    const u64 v286 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v283)) + static_cast<u64>(static_cast<u32>(v285))));
    const u64 v287 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) * 0xb8ull));
    const u64 v288 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v286))) >> 10)));
    S32(v274, static_cast<u64>(static_cast<u32>(v288)));
    const u64 v289 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) * 0x3a0ull));
    const u64 v290 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v289)) - static_cast<u64>(static_cast<u32>(v287))));
    const u64 v291 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0xdaull));
    const u64 v292 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v290)) + static_cast<u64>(static_cast<u32>(v291))));
    const u64 v293 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x145ull));
    const u64 v294 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v292)) - static_cast<u64>(static_cast<u32>(v293))));
    const u64 v295 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) * 0x20eull));
    const u64 v296 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v294)) + 0x200ull));
    const u64 v297 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v296))) >> 10)));
    S32(v274 + 0x4ull, static_cast<u64>(static_cast<u32>(v297)));
    const u64 v298 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v116)) * 0x313ull));
    const u64 v299 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v298)) + static_cast<u64>(static_cast<u32>(v295))));
    const u64 v300 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v37)) * 0x4bull));
    const u64 v301 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v299)) - static_cast<u64>(static_cast<u32>(v300))));
    const u64 v302 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v161)) * 0xb8ull));
    const u64 v303 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v301)) + 0x200ull));
    const u64 v304 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v303))) >> 10)));
    S32(v274 + 0x8ull, static_cast<u64>(static_cast<u32>(v304)));
    const u64 v305 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) * 0x3a0ull));
    const u64 v306 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v305)) - static_cast<u64>(static_cast<u32>(v302))));
    const u64 v307 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) * 0xdaull));
    const u64 v308 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v306)) + static_cast<u64>(static_cast<u32>(v307))));
    const u64 v309 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v153)) * 0x145ull));
    const u64 v310 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v308)) - static_cast<u64>(static_cast<u32>(v309))));
    const u64 v311 = v274;
    const u64 v312 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v310)) + 0x200ull));
    const u64 v313 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v312))) >> 10)));
    S32(v311 + 0xcull, static_cast<u64>(static_cast<u32>(v313)));
    const u64 v314 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x3a0ull));
    const u64 v315 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) * 0x145ull));
    const u64 v316 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v314)) - static_cast<u64>(static_cast<u32>(v315))));
    const u64 v317 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) * 0xdaull));
    const u64 v318 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v317)) + 0x200ull));
    const u64 v319 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v316)) + static_cast<u64>(static_cast<u32>(v318))));
    const u64 v320 = v274;
    const u64 v321 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v319))) >> 10)));
    S32(v320 + 0x10ull, static_cast<u64>(static_cast<u32>(v321)));
    const u64 v322 = v274;
    const u64 v323 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63))));
    S32(v322 + 0x14ull, static_cast<u64>(static_cast<u32>(v323)));
    const u64 v324 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v225)) * 0x20eull));
    const u64 v325 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v217)) * 0x313ull));
    const u64 v326 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v325)) + static_cast<u64>(static_cast<u32>(v324))));
    const u64 v327 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0x4bull));
    const u64 v328 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v326)) - static_cast<u64>(static_cast<u32>(v327))));
    const u64 v329 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v80))));
    const u64 v330 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v328)) + 0x200ull));
    const u64 v331 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v330))) >> 10)));
    S32(v274 + 0x18ull, static_cast<u64>(static_cast<u32>(v331)));
    const u64 v332 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) * 0x3a0ull));
    S32(v274 + 0x1cull, static_cast<u64>(static_cast<u32>(v329)));
    const u64 v333 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) * 0x145ull));
    const u64 v334 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v332)) - static_cast<u64>(static_cast<u32>(v333))));
    const u64 v335 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v208)) * 0xdaull));
    const u64 v336 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v335)) + 0x200ull));
    const u64 v337 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v334)) + static_cast<u64>(static_cast<u32>(v336))));
    const u64 v338 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v121)) * 0x17full));
    const u64 v339 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v337))) >> 10)));
    S32(v274 + 0x20ull, static_cast<u64>(static_cast<u32>(v339)));
    const u64 v340 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v118)) * 0x313ull));
    const u64 v341 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v340)) - static_cast<u64>(static_cast<u32>(v338))));
    const u64 v342 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v109)) * 0x20eull));
    const u64 v343 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v341)) + static_cast<u64>(static_cast<u32>(v342))));
    const u64 v344 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v104)) * 0x4bull));
    const u64 v345 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v343)) - static_cast<u64>(static_cast<u32>(v344))));
    const u64 v346 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) * 0x20eull));
    const u64 v347 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v345)) + 0x200ull));
    const u64 v348 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v347))) >> 10)));
    S32(v274 + 0x24ull, static_cast<u64>(static_cast<u32>(v348)));
    const u64 v349 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v208)) * 0x313ull));
    const u64 v350 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v349)) + static_cast<u64>(static_cast<u32>(v346))));
    const u64 v351 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v108)) * 0x4bull));
    const u64 v352 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v350)) - static_cast<u64>(static_cast<u32>(v351))));
    const u64 v353 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v161)) * 0x17full));
    const u64 v354 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v352)) + 0x200ull));
    const u64 v355 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v354))) >> 10)));
    S32(v274 + 0x28ull, static_cast<u64>(static_cast<u32>(v355)));
    const u64 v356 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) * 0x313ull));
    const u64 v357 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v356)) - static_cast<u64>(static_cast<u32>(v353))));
    const u64 v358 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v153)) * 0x20eull));
    const u64 v359 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v357)) + static_cast<u64>(static_cast<u32>(v358))));
    const u64 v360 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) * 0x4bull));
    const u64 v361 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v359)) - static_cast<u64>(static_cast<u32>(v360))));
    const u64 v362 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) * 0x3a0ull));
    const u64 v363 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v361)) + 0x200ull));
    const u64 v364 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v363))) >> 10)));
    S32(v274 + 0x2cull, static_cast<u64>(static_cast<u32>(v364)));
    const u64 v365 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v209)) * 0xdaull));
    const u64 v366 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v365)) + static_cast<u64>(static_cast<u32>(v362))));
    const u64 v367 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x145ull));
    const u64 v368 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v366)) - static_cast<u64>(static_cast<u32>(v367))));
    const u64 v369 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v167))));
    const u64 v370 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v368)) + 0x200ull));
    const u64 v371 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v370))) >> 10)));
    S32(v274 + 0x30ull, static_cast<u64>(static_cast<u32>(v371)));
    S32(v274 + 0x34ull, static_cast<u64>(static_cast<u32>(v369)));
    const u64 v372 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v170)) * 0x20eull));
    const u64 v373 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v209)) * 0x313ull));
    const u64 v374 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v373)) + static_cast<u64>(static_cast<u32>(v372))));
    const u64 v375 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) * 0x4bull));
    const u64 v376 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v374)) - static_cast<u64>(static_cast<u32>(v375))));
    const u64 v377 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v176))));
    const u64 v378 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v376)) + 0x200ull));
    const u64 v379 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v378))) >> 10)));
    S32(v274 + 0x38ull, static_cast<u64>(static_cast<u32>(v379)));
    S32(v274 + 0x3cull, static_cast<u64>(static_cast<u32>(v377)));
}

void run3(long N, u64 seed) {
    using F = void(MS*)(u64, u64, u64, u64);
    struct T { const char* nome; u64 va; void (*fn)(u64, u64, u64, u64); };
    const T ts[] = {
        {"t_dc21a0", 0x140dc21a0, t_dc21a0},
        {"t_dc2340", 0x140dc2340, t_dc2340},
        {"t_e9d3d0", 0x140e9d3d0, t_e9d3d0},
        {"t_e9d5b0", 0x140e9d5b0, t_e9d5b0},
        {"t_e9d860", 0x140e9d860, t_e9d860},
        {"t_e9db60", 0x140e9db60, t_e9db60},
        {"t_e9df20", 0x140e9df20, t_e9df20},
        {"t_e9e370", 0x140e9e370, t_e9e370},
        {"t_e9e8d0", 0x140e9e8d0, t_e9e8d0},
        {"t_e9eea0", 0x140e9eea0, t_e9eea0},
        {"t_e9fd50", 0x140e9fd50, t_e9fd50},
        {"t_e9ff30", 0x140e9ff30, t_e9ff30},
        {"t_ea01e0", 0x140ea01e0, t_ea01e0},
        {"t_ea04e0", 0x140ea04e0, t_ea04e0},
        {"t_ea0880", 0x140ea0880, t_ea0880},
        {"t_ea0d10", 0x140ea0d10, t_ea0d10},
        {"t_ea1210", 0x140ea1210, t_ea1210},
        {"t_ea17f0", 0x140ea17f0, t_ea17f0},
    };
    for (const T& t : ts) {
        auto f = reinterpret_cast<F>(ar.at(t.va));
        rodaG(t.nome, N, seed,
              [](Rng& r, char* m) {
                  // entrada int16 em +0x1000: aleatória, pequena ou esparsa
                  const u32 modo = rnd(r, 4);
                  if (modo == 0) return;
                  for (int k = 0; k < 0x200; k += 2) {
                      const u32 v = modo == 1 ? rnd(r, 513) - 256
                                    : modo == 2 ? rnd(r, 33) - 16
                                                : (rnd(r, 4) == 0 ? rnd(r, 4097) - 2048 : 0);
                      p16(m, 0x1000 + k, static_cast<u16>(v));
                      p16(m, 0x800 + k, static_cast<u16>(v));
                  }
              },
              [&](char* m) {
                  // dc21a0/dc2340: 2 args (saída, entrada); demais: (saída, saída, entrada)
                  const bool dois = t.va < 0x140e00000;
                  f(end_de(m + 0x100), end_de(m + (dois ? 0x1000 : 0x800)), end_de(m + 0x1000), 0);
                  return u64{0};
              },
              [&](char* m) {
                  const bool dois = t.va < 0x140e00000;
                  t.fn(end_de(m + 0x100), end_de(m + (dois ? 0x1000 : 0x800)), end_de(m + 0x1000), 0);
                  return u64{0};
              });
    }
    {
        // filtro de borda: (pixels, stride, tabela centrada)
        auto f = reinterpret_cast<F>(ar.at(0x140dba380));
        u64 passo = 0;
        rodaG("t_dba380", N, seed,
              [&](Rng& r, char* m) {
                  passo = static_cast<u64>(static_cast<std::int64_t>(static_cast<i32>(rnd(r, 129)) - 64));
                  if (rnd(r, 2))
                      for (int k = 0x400; k < 0x800; k++) p8(m, k, 100 + rnd(r, 24));
                  if (rnd(r, 2))
                      for (int k = -0x400; k < 0x404; k += 4) p32(m, 0x1400 + k, rnd(r, 65) - 32);
              },
              [&](char* m) { f(end_de(m + 0x600), passo, end_de(m + 0x1400), 0); return u64{0}; },
              [&](char* m) { t_dba380(end_de(m + 0x600), passo, end_de(m + 0x1400), 0); return u64{0}; });
    }
}

// --- lote 4 ---
constexpr int kX = 0x8000;  // objetos com campos até +0x3578

u64 acha_par(char* o, char* it, const char* key) {  // df1440
    char* b = gp(o, 8);
    if (b == nullptr) {
        const u64 f = rq(o, 0) << 3;
        p64(it, 8, f);
        p64(it, 0x10, f);
        p64(it, 0, 0);
        return end_de(it);
    }
    const u64 x = rq(key, 0x18), y = rq(key, 0x20);
    const u64 n = rq(o, 0);
    const u64 h1 = mistura(x) + 0x9e3779b9ull;
    u64 h = mistura(y) + (h1 >> 2);
    h += 0x9e3779b9ull;
    h += h1 << 6;
    h ^= h1;
    h &= n - 1;
    char* slot = b + h * 8;
    char* ant = slot;
    char* cur = gp(slot);
    while (cur != nullptr && !(x == rq(cur, 0x20) && y == rq(cur, 0x28))) {
        ant = cur;
        cur = gp(cur);
    }
    cur = gp(ant);
    if (cur == nullptr) slot = b + n * 8;
    pp(it, 0, cur);
    pp(it, 0x10, b + n * 8);
    pp(it, 8, slot);
    return end_de(it);
}
u64 acha_2u32(char* o, char* it, const char* key) {  // ed13a0
    char* b = gp(o, 8);
    if (b == nullptr) {
        const u64 f = rq(o, 0) << 3;
        p64(it, 8, f);
        p64(it, 0x10, f);
        p64(it, 0, 0);
        return end_de(it);
    }
    const u32 x = g32(key, 0x18), y = g32(key, 0x38);
    const u64 n = rq(o, 0);
    const u64 h1 = mistura(x) + 0x13c6ef372ull;
    u64 h = mistura(y) + (h1 >> 2);
    h += 0x13c6ef372ull;
    h += h1 << 6;
    h ^= h1;
    h &= n - 1;
    char* slot = b + h * 8;
    char* ant = slot;
    char* cur = gp(slot);
    while (cur != nullptr && !(x == g32(cur, 0x20) && y == g32(cur, 0x40))) {
        ant = cur;
        cur = gp(cur);
    }
    cur = gp(ant);
    if (cur == nullptr) slot = b + n * 8;
    pp(it, 0, cur);
    pp(it, 0x10, b + n * 8);
    pp(it, 8, slot);
    return end_de(it);
}
void conta_simbolos(char* o, i32 idx) {  // e99930
    if (idx >= 3) return;
    const std::int64_t i = idx;
    char* dc = o + (idx == 0 ? 0x1c90 : 0x2090);
    char* ac = o + (idx == 0 ? 0x2490 : 0x2890);
    const u32 ant = g32(o, i * 4 + 0x2c90);
    const u32 v0 = static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(g16(o, 0x1cc))));
    p32(o, i * 4 + 0x2c90, v0);
    const u32 d = v0 - ant;
    u32 mag = ant - v0;
    if (static_cast<i32>(d) >= 0) mag = d;
    u32 bits = 0;
    while (mag != 0) { bits++; mag = sar(mag, 1); }
    p32(dc, static_cast<i32>(bits) * 4l, g32(dc, static_cast<i32>(bits) * 4l) + 1);
    u32 zeros = 0;
    const char* c = o + 0x1ce;
    for (int k = 0; k < 63; k++, c += 2) {
        const i32 v = static_cast<std::int16_t>(g16(c));
        if (v == 0) { zeros++; continue; }
        if (static_cast<i32>(zeros) >= 0x10) {
            const u32 q = zeros >> 4;
            zeros += (0u - q) << 4;
            p32(ac, 0x3c0, g32(ac, 0x3c0) + q);
        }
        u32 m = static_cast<u32>(v < 0 ? -v : v);
        u32 nb = 1;
        for (m = sar(m, 1); m != 0; m = sar(m, 1)) nb++;
        const i32 sim = static_cast<i32>(nb + (zeros << 4));
        p32(ac, sim * 4l, g32(ac, sim * 4l) + 1);
        zeros = 0;
    }
    if (zeros != 0) p32(ac, 0, g32(ac) + 1);
}
u64 quoted(const char* in, u32 len, char* out, char* n_out, u8 flags) {  // ebb5f0
    if (in == nullptr || out == nullptr || n_out == nullptr) return 0;
    static const char hex[] = "0123456789ABCDEF";
    u32 total = 0, col = 0;
    if (static_cast<i32>(len) > 0) {
        std::uint64_t resta = len;
        do {
            const u8 c = g8(in);
            const signed char sc = static_cast<signed char>(c);
            in++;
            bool literal = false;
            if (col == 0 && c == '.') {
                if (flags & 1) {
                    p8(out, 0, c);
                    total++;
                    out++;
                    total++;
                    col = 2;
                    p8(out, 0, c);
                } else {
                    literal = true;
                }
            } else {
                if (!(sc <= 0x20) && sc < 0x3d) literal = true;
                else if (static_cast<u8>(c - 0x3e) <= 0x40) literal = true;
                else if ((c == 0x20 || c == 9) && static_cast<i32>(col) < 0x40) literal = true;
                else {
                    p8(out, 0, '=');
                    total += 3;
                    p8(out, 1, hex[c >> 4]);
                    out += 2;
                    p8(out, 0, hex[c & 0xf]);
                    col += 3;
                }
            }
            if (literal) {
                total++;
                p8(out, 0, c);
                col++;
            }
            out++;
            if (static_cast<i32>(col) >= 0x41) {
                p16(out, 0, 0x0d3d);
                col = 0;
                p8(out, 2, 0x0a);
                out += 3;
                total += 3;
            }
        } while (--resta != 0);
    }
    if (flags & 2) {
        p16(out, 0, 0x0d3d);
        total += 3;
        p8(out, 2, 0x0a);
    }
    p32(n_out, 0, total);
    return 1;
}
inline u8 sat8(u32 v) {
    if (v > 0xff) v = sar(~v, 0x1f) & 0xff;
    return static_cast<u8>(v);
}
// ycc -> rgba: tabelas em obj+0x2570 (c1->R), 0x2970 (c2->B), 0x2d70/0x3170 (G)
struct Croma {
    u32 r, g, b;
    Croma(const char* o, u32 c1, u32 c2)
        : r(g32(o, c1 * 4 + 0x2570)),
          g(sar(g32(o, c2 * 4 + 0x3170) + g32(o, c1 * 4 + 0x2d70), 0x10)),
          b(g32(o, c2 * 4 + 0x2970)) {}
};
inline void pixel(char* out, u32 y, const Croma& c) {
    p8(out, 0, sat8(y + c.r));
    p8(out, 1, sat8(y + c.g));
    p8(out, 2, sat8(y + c.b));
    p8(out, 3, 0xff);
}
void ycc444(char* o) {  // e9c470
    const i32 desl = static_cast<i32>((g32(o, 0x278) - g32(o, 0x2b8)) << 3);
    char* out = gp(o, 0x3570);
    i32 linhas = gi32(o, 0x2508);
    const char* src = gp(o, 0x2568) + static_cast<std::int64_t>(desl);
    if (linhas <= 0) return;
    const char* base = src + 0x80;
    do {
        const char* p = base;
        for (int g = 0; g < 2; g++) {
            for (int i = 0; i < 4; i++) {
                const u32 c1 = g8(p, i), y = g8(p, i - 0x80), c2 = g8(p, i - 0x40);
                p8(out, i * 4, sat8(g32(o, c1 * 4 + 0x2570) + y));
                p8(out, i * 4 + 1, sat8(sar(g32(o, c2 * 4 + 0x3170) + g32(o, c1 * 4 + 0x2d70), 0x10) + y));
                p8(out, i * 4 + 2, sat8(g32(o, c2 * 4 + 0x2970) + y));
                p8(out, i * 4 + 3, 0xff);
            }
            p += 4;
            out += 0x10;
        }
        base += 0xc0;
        linhas--;
    } while (linhas > 0);
}
void ycc420(char* o) {  // e9c6e0
    const u32 pos = g32(o, 0x278) - g32(o, 0x2b8);
    char* o1 = gp(o, 0x3570);
    char* o2 = gp(o, 0x3578);
    const char* src = gp(o, 0x2568);
    std::int64_t dy;
    if (static_cast<i32>(pos) < 8) dy = static_cast<i32>(pos * 8u);
    else dy = static_cast<std::int64_t>((pos & 7) << 3) + 0x40;
    const char* y = src + dy;
    i32 linhas = gi32(o, 0x2508);
    if (linhas <= 0) return;
    const char* c = src + static_cast<std::int64_t>(static_cast<i32>(sar(pos, 1) << 3)) + 0x80;
    do {
        for (int j = 0; j < 8; j++) {
            const Croma k(o, g8(c, 0x40 + j), g8(c, j));
            const int q = j & 3;
            const char* yy = y + (j >> 2) * 4 + q;
            pixel(o1 + q * 4, g8(yy, 0), k);
            pixel(o2 + q * 4, g8(yy, 8), k);
            if (q == 3) { o1 += 0x10; o2 += 0x10; }
        }
        y += 0x100;
        c += 0x100;
        linhas--;
    } while (linhas > 0);
}
void ycc422(char* o) {  // e9caf0
    const i32 desl = static_cast<i32>((g32(o, 0x278) - g32(o, 0x2b8)) << 3);
    i32 linhas = gi32(o, 0x2508);
    char* out = gp(o, 0x3570);
    const char* y = gp(o, 0x2568) + static_cast<std::int64_t>(desl);
    const char* c = y + 0x80;
    if (linhas <= 0) return;
    do {
        for (int g = 0; g < 2; g++) {
            for (int j = 0; j < 4; j++) {
                const Croma k(o, g8(c, 0x40 + j), g8(c, j));
                pixel(out + j * 8, g8(y, 2 * j), k);
                pixel(out + j * 8 + 4, g8(y, 2 * j + 1), k);
            }
            c += 4;
            y += 0x40;
            out += 0x20;
        }
        y += 0x80;
        c += 0xf8;
        linhas--;
    } while (linhas > 0);
}
void ycc420v(char* o) {  // e9ceb0
    const u32 pos = g32(o, 0x278) - g32(o, 0x2b8);
    char* o1 = gp(o, 0x3570);
    char* o2 = gp(o, 0x3578);
    const char* src = gp(o, 0x2568);
    std::int64_t dy;
    if (static_cast<i32>(pos) < 8) dy = static_cast<i32>(pos * 8u);
    else dy = static_cast<std::int64_t>((pos & 7) << 3) + 0x80;
    i32 linhas = gi32(o, 0x2508);
    const char* y = src + dy;
    const char* c = src + static_cast<std::int64_t>(static_cast<i32>(sar(pos, 1) << 3)) + 0x100;
    if (linhas <= 0) return;
    do {
        const char* bloco = y + 8;
        for (int a = 0; a < 2; a++) {
            const char* l = bloco;
            for (int b = 0; b < 2; b++) {
                for (int j = 0; j < 2; j++) {
                    const Croma k(o, g8(c, 0x40 + j), g8(c, j));
                    pixel(o1 + j * 8, g8(l, 2 * j - 8), k);
                    pixel(o1 + j * 8 + 4, g8(l, 2 * j - 7), k);
                    pixel(o2 + j * 8, g8(l, 2 * j), k);
                    pixel(o2 + j * 8 + 4, g8(l, 2 * j + 1), k);
                }
                o1 += 0x10;
                c += 2;
                o2 += 0x10;
                l += 4;
            }
            bloco += 0x40;
        }
        y += 0x180;
        c += 0x178;
        linhas--;
    } while (linhas > 0);
}
void limita_kraft(char* a, i32 cont, i32 lim) {  // e9a720
    if (cont <= 1) return;
    const std::int64_t n = lim;
    std::int64_t i = static_cast<i32>(static_cast<u32>(lim) + 1u);
    auto at = [&](std::int64_t k) { return g32(a, k * 4); };
    auto set = [&](std::int64_t k, u32 v) { p32(a, k * 4, v); };
    if (i <= 0x20) {
        u32 soma = at(n);
        do {
            soma += at(i);
            i++;
            set(n, soma);
        } while (i <= 0x20);
    }
    u32 par = 0, imp = 0, topo = 0, usados = static_cast<u32>(lim), desl = 0;
    std::int64_t d = n;
    if (d >= 2) {
        usados -= static_cast<u32>((static_cast<std::uint64_t>(n - 2) >> 1) * 2 + 2);
        do {
            par += at(d) << (desl & 31);
            const u32 s1 = desl + 1;
            desl += 2;
            const u32 v = at(d - 1);
            d -= 2;
            imp += v << (s1 & 31);
        } while (d > 1);
    }
    if (d > 0) topo = at(d) << ((static_cast<u32>(lim) - usados) & 31);
    u32 total = topo + imp + par;
    const u32 cheio = 1u << (static_cast<u32>(lim) & 31);
    if (total == cheio) return;
    total -= cheio;
    std::uint64_t resta = total;
    do {
        set(n, at(n) - 1);
        std::int64_t k = n - 1;
        if (n - 1 > 0) {
            do {
                const u32 v = at(k);
                if (v != 0) {
                    set(k + 1, at(k + 1) + 2);
                    set(k, v - 1);
                    break;
                }
                k--;
            } while (k > 0);
        }
    } while (--resta != 0);
}
// família strtol: classe de dígitos por base + tabela de valores
inline bool e_digito(u8 c, int base) {
    if (base == 8) return c >= '0' && c <= '7';
    if (c >= '0' && c <= '9') return true;
    return base == 16 && ((c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'));
}
inline u32 valor_digito(u8 c) {
    if (c <= '9') return c - '0';
    return (c | 0x20) - 'a' + 10;
}
struct Num { const char* s; u32 base; int classe; };
inline Num prefixo(const char* s, u32 base) {
    int classe = base == 8 ? 8 : base == 16 ? 16 : 10;
    if (classe == 10) base = 10;
    if (g8(s) == '0' && (static_cast<u8>(g8(s, 1) - 0x58) & 0xdf) == 0) {
        base = 16;
        classe = 16;
        s += 2;
    }
    return {s, base, classe};
}
u64 le_int(const char* s, char* fim, u32 base) {  // db3280
    if (s == nullptr || g8(s) == 0) return 0;
    u32 neg = 0;
    if (g8(s) == '-') { s++; neg = 1; }
    Num n = prefixo(s, base);
    u32 v = 0;
    while (e_digito(g8(n.s), n.classe)) {
        v = v * n.base + valor_digito(g8(n.s));
        n.s++;
    }
    if (fim != nullptr) pp(fim, 0, n.s);
    if (neg) v = 0u - v;
    return v;
}
u64 le_short(const char* s, char* fim, u32 base) {  // db3390
    if (s == nullptr || g8(s) == 0) return 0;
    u16 neg = 0;
    if (g8(s) == '-') { s++; neg = 1; }
    Num n = prefixo(s, base);
    u16 v = 0;
    while (e_digito(g8(n.s), n.classe)) {
        v = static_cast<u16>(static_cast<u32>(v) * n.base + valor_digito(g8(n.s)));
        n.s++;
    }
    if (fim != nullptr) pp(fim, 0, n.s);
    u32 r = static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(v)));
    if (neg) r = 0u - r;
    return r;
}
u64 le_uint(const char* s, char* fim, u32 base) {  // db34b0
    if (s == nullptr || g8(s) == 0) return 0;
    Num n = prefixo(s, base);
    u32 v = 0;
    while (e_digito(g8(n.s), n.classe)) {
        v = v * n.base + valor_digito(g8(n.s));
        n.s++;
    }
    if (fim != nullptr) pp(fim, 0, n.s);
    return v;
}

void run4(long N, u64 seed) {
    auto va = [](u64 v) { return ar.at(v); };
    for (int t = 0; t < 2; t++) {
        using F = u64(MS*)(char*, char*, char*);
        auto f = reinterpret_cast<F>(va(t ? 0x140ed13a0 : 0x140df1440));
        rodaG(t ? "acha_ed13a0" : "acha_df1440", N, seed,
              [t](Rng& r, char* m) {
                  const u64 n = 1ull << rnd(r, 4);
                  p64(m, 0, n);
                  pp(m, 8, rnd(r, 16) == 0 ? nullptr : m + 0x100);
                  const u64 x = rnd(r, 3), y = rnd(r, 3);
                  if (t) { p32(m, 0x58, static_cast<u32>(x)); p32(m, 0x78, static_cast<u32>(y)); }
                  else { p64(m, 0x58, x); p64(m, 0x60, y); }
                  char* ant = nullptr;
                  for (int i = 0; i < 4; i++) {
                      char* no = m + 0x200 + 0x80 * i;
                      pp(no, 0, ant);
                      if (t) { p32(no, 0x20, rnd(r, 3)); p32(no, 0x40, rnd(r, 3)); }
                      else { p64(no, 0x20, rnd(r, 3)); p64(no, 0x28, rnd(r, 3)); }
                      ant = no;
                  }
                  for (u64 i = 0; i < n; i++)
                      pp(m, 0x100 + 8 * i, rnd(r, 6) == 0 ? nullptr : m + 0x200 + 0x80 * rnd(r, 4));
              },
              [&](char* m) { return f(m, m + 0x80, m + 0x40); },
              [&](char* m) { return t ? acha_2u32(m, m + 0x80, m + 0x40) : acha_par(m, m + 0x80, m + 0x40); });
    }
    {
        using F = void(MS*)(char*, i32);
        auto f = reinterpret_cast<F>(va(0x140e99930));
        i32 idx = 0;
        rodaG<kX>("simb_e99930", N / 4, seed,
              [&](Rng& r, char* m) {
                  idx = static_cast<i32>(rnd(r, 7)) - 2;
                  p32(m, 0x2c90 + 4l * idx, rnd(r, 2) ? rnd(r, 4096) - 2048 : rnd(r, 0x100000));
                  const u32 modo = rnd(r, 4);
                  for (int k = 0x1cc; k < 0x1ce + 126; k += 2)
                      if (modo == 1) p16(m, k, static_cast<u16>(rnd(r, 5) - 2));
                      else if (modo != 0) p16(m, k, rnd(r, modo == 2 ? 8 : 30) == 0 ? static_cast<u16>(r.g()) : 0);
              },
              [&](char* m) { f(m, idx); return u64{0}; },
              [&](char* m) { conta_simbolos(m, idx); return u64{0}; });
    }
    {
        using F = u64(MS*)(const char*, u32, char*, char*, u32);
        auto f = reinterpret_cast<F>(va(0x140ebb5f0));
        u32 len = 0, fl = 0, nulo = 0;
        rodaG("qp_ebb5f0", N / 2, seed,
              [&](Rng& r, char* m) {
                  len = rnd(r, 200) - 2;
                  fl = static_cast<u32>(r.g());
                  nulo = rnd(r, 32);
                  const u32 modo = rnd(r, 3);
                  static const char alf[] = "..  \t\t==abz~>?<\r\n\x7f\x80\xff!";
                  for (int k = 0; k < 200; k++)
                      if (modo == 0) p8(m, k, alf[rnd(r, sizeof(alf) - 1)]);
                      else if (modo == 1) p8(m, k, rnd(r, 8) == 0 ? alf[rnd(r, sizeof(alf) - 1)] : 'a');
              },
              [&](char* m) {
                  return f(nulo == 1 ? nullptr : m, len, nulo == 2 ? nullptr : m + 0x400,
                           nulo == 3 ? nullptr : m + 0x300, fl) & 0xffffffffu;
              },
              [&](char* m) {
                  return quoted(nulo == 1 ? nullptr : m, len, nulo == 2 ? nullptr : m + 0x400,
                                nulo == 3 ? nullptr : m + 0x300, static_cast<u8>(fl));
              });
    }
    {
        struct T { const char* nome; u64 va; void (*fn)(char*); };
        const T ts[] = {{"ycc_e9c470", 0x140e9c470, ycc444}, {"ycc_e9c6e0", 0x140e9c6e0, ycc420},
                        {"ycc_e9caf0", 0x140e9caf0, ycc422}, {"ycc_e9ceb0", 0x140e9ceb0, ycc420v}};
        for (const T& t : ts) {
            auto f = reinterpret_cast<V1>(va(t.va));
            rodaG<kX>(t.nome, N / 8, seed,
                  [](Rng& r, char* m) {
                      const u32 pos = rnd(r, 16);
                      const u32 b = rnd(r, 100);
                      p32(m, 0x278, b + pos);
                      p32(m, 0x2b8, b);
                      p32(m, 0x2508, rnd(r, 5) - 1);
                      pp(m, 0x2568, m + 0x4000);
                      pp(m, 0x3570, m + 0x6000);
                      pp(m, 0x3578, m + 0x7000);
                      if (rnd(r, 4) != 0) {
                          for (int k = 0; k < 256; k++) {
                              p32(m, 0x2570 + 4 * k, rnd(r, 513) - 256);
                              p32(m, 0x2970 + 4 * k, rnd(r, 513) - 256);
                              p32(m, 0x2d70 + 4 * k, (rnd(r, 257) - 128) << 16 | rnd(r, 0x10000));
                              p32(m, 0x3170 + 4 * k, (rnd(r, 257) - 128) << 16 | rnd(r, 0x10000));
                          }
                      }
                  },
                  [&](char* m) { f(m); return u64{0}; },
                  [&](char* m) { t.fn(m); return u64{0}; });
        }
    }
    {
        using F = void(MS*)(char*, i32, i32);
        auto f = reinterpret_cast<F>(va(0x140e9a720));
        i32 cont = 0, lim = 0;
        rodaG("kraft_e9a720", N / 4, seed,
              [&](Rng& r, char* m) {
                  lim = static_cast<i32>(1 + rnd(r, 8));
                  cont = static_cast<i32>(rnd(r, 8)) - 2;
                  for (int k = 0; k <= 0x20; k++) p32(m, 4 * k, rnd(r, 8) == 0 ? rnd(r, 4) : 0);
                  p32(m, 4, 2 + rnd(r, 4));  // soma de Kraft >= 1<<lim (senão o laço é ~2^32)
              },
              [&](char* m) { f(m, cont, lim); return u64{0}; },
              [&](char* m) { limita_kraft(m, cont, lim); return u64{0}; });
    }
    {
        using F = u64(MS*)(const char*, char*, u32);
        struct T { const char* nome; u64 va; u64 (*fn)(const char*, char*, u32); };
        const T ts[] = {{"int_db3280", 0x140db3280, le_int}, {"short_db3390", 0x140db3390, le_short},
                        {"uint_db34b0", 0x140db34b0, le_uint}};
        for (const T& t : ts) {
            auto f = reinterpret_cast<F>(va(t.va));
            u32 base = 0, nulo = 0;
            rodaG(t.nome, N, seed,
                  [&](Rng& r, char* m) {
                      static const char alf[] = "0123456789012345abcdefABCDEFgxX- /:@G`";
                      const u32 b[] = {8, 10, 16, 0, 2, 36};
                      base = b[rnd(r, 6)];
                      nulo = rnd(r, 16);
                      int k = 0;
                      if (rnd(r, 4) == 0) m[k++] = '-';
                      if (rnd(r, 3) == 0) { m[k++] = '0'; m[k++] = rnd(r, 2) ? 'x' : 'X'; }
                      const u32 len = rnd(r, 14);
                      for (u32 i = 0; i < len; i++) m[k++] = alf[rnd(r, rnd(r, 2) ? 10 : sizeof(alf) - 1)];
                      m[k] = 0;
                  },
                  [&](char* m) {
                      return f(nulo == 1 ? nullptr : m, nulo == 2 ? nullptr : m + 0x100, base) & 0xffffffffu;
                  },
                  [&](char* m) { return t.fn(nulo == 1 ? nullptr : m, nulo == 2 ? nullptr : m + 0x100, base); });
        }
    }
}

// --- lote 5 ---
inline u32 be16(const char* p) { return (static_cast<u32>(g8(p)) << 8) | g8(p, 1); }

// T = trie constante do .rdata (0x1411c4c60), passada como dado (não é código)
u64 nome_unicode(const char* p, const char* fim, const char* T) {  // da29c0
    if (p == nullptr || end_de(p) >= end_de(fim)) return 0;
    i32 c = static_cast<signed char>(*p++);
    i32 lo = 0, hi = 0x34;
    const char* e = nullptr;
    do {
        const i32 mid = (hi + lo) >> 1;
        const char* x = T + be16(T + 2 + mid * 2);
        const i32 k = g8(x) & 0x7f;
        if (k == c) { e = x; break; }
        if (k < c) lo = mid + 1;
        else hi = mid;
    } while (lo < hi);
    if (e == nullptr) return 0;
    while (end_de(p) < end_de(fim)) {
        c = static_cast<signed char>(*p++);
        if (g8(e) & 0x80) {
            e++;
            if (c != static_cast<i32>(g8(e) & 0x7f)) return 0;
        } else {
            const u8 b = g8(e, 1);
            e++;
            i32 filhos = b & 0x7f;
            if (b & 0x80) e += 2;
            e++;
            for (;;) {
                if (filhos <= 0) return 0;
                const char* x = T + be16(e);
                if (c == static_cast<i32>(g8(x) & 0x7f)) { e = x; break; }
                filhos--;
                e += 2;
            }
        }
    }
    if (g8(e) & 0x80) return 0;
    if (!(g8(e, 1) & 0x80)) return 0;
    return be16(e + 2);
}
void marca_extremos(char* o) {  // da4860
    auto prox = [](char* n) { return gp(n); };
    auto ant = [](char* n) { return gp(n, 8); };
    u32 i = 0;
    u32 k = 0;
    if (g32(o, 4) != 0) {
        do {
            const char* cont = gp(o, 0x10) + static_cast<u64>(i) * 16;
            if (g32(cont, 8) != 0) {
                char* ini = gp(cont);
                char* a = ini;
                do {
                    a = prox(a);
                    if (a == ini) { k = i + 1; goto segunda; }
                } while (g32(a, 0x30) == g32(ini, 0x30));
                char* rax = ant(a);
                char* const fim = rax;
                char* d = rax;
                for (;;) {
                    d = ant(d);
                    if (d == fim) break;
                    const i32 c = gi32(rax, 0x30);
                    if (gi32(d, 0x30) == c) continue;
                    const bool marca = gi32(a, 0x30) >= c ? gi32(d, 0x30) > c : gi32(d, 0x30) < c;
                    if (marca) {
                        do {
                            p32(rax, 0x1c, g32(rax, 0x1c) | 0x40);
                            rax = ant(rax);
                        } while (rax != d);
                    }
                    a = prox(d);
                    rax = d;
                }
            }
            i++;
        } while (i < g32(o, 4));
    }
    k = 0;
segunda:
    for (; k < g32(o); k++) {
        char* pt = gp(o, 8) + (static_cast<u64>(k) << 6);
        char* a = pt;
        char* b = pt;
        const u32 f = g32(pt, 0x1c);
        if (f & 0x40) {
            bool volta = false;
            do {
                a = prox(a);
                if (a == pt) { volta = true; break; }
            } while (g32(a, 0x34) == g32(pt, 0x34));
            if (volta) continue;
            do {
                b = ant(b);
                if (b == pt) { volta = true; break; }
            } while (g32(b, 0x34) == g32(pt, 0x34));
            if (volta) continue;
        }
        const i32 va_ = gi32(a, 0x34), v = gi32(pt, 0x34);
        if (va_ < v) {
            if (gi32(b, 0x34) > v) p32(pt, 0x1c, f | 0x80);
        } else if (va_ > v) {
            if (gi32(b, 0x34) < v) p32(pt, 0x1c, f | 0x100);
        }
    }
}
void encaixa_zonas(char* o, const char* lista) {  // da4be0
    u32 resta = g32(lista);
    char* f = gp(lista, 8);
    if (resta == 0) return;
    f += 0x1c;
    do {
        const bool hor = (static_cast<u8>(g8(f, 4) + 2) & 0xfb) == 0 || (static_cast<u8>(g8(f, 5) + 2) & 0xfb) == 0;
        if (hor && !(g8(f) & 0x10)) {
            u32 n = g32(o);
            const u32 pos = g32(f, 0x14);
            if (n != 0) {
                const char* e = o + 0xc;
                do {
                    const u32 folga = g32(o, 0x81c);
                    const u32 d = pos - g32(e, 4);
                    if (static_cast<i32>(d) < static_cast<i32>(0u - folga)) break;
                    if (static_cast<i32>(pos) <= static_cast<i32>(folga + g32(e))) {
                        if (g8(o, 0x820) != 0 || static_cast<i32>(d) <= gi32(o, 0x818)) {
                            const u32 v = g32(e, 0x10);
                            p32(f, 0, g32(f) | 0x30);
                            p32(f, 0x1c, v);
                        }
                    }
                    e += 0x20;
                } while (--n != 0);
            }
            u32 m = g32(o, 0x204);
            if (m != 0) {
                const char* e = o + 0x1f4 + (static_cast<u64>(m) << 5);
                do {
                    const u32 folga = g32(o, 0x81c);
                    const u32 d = g32(e, -4) - pos;
                    if (static_cast<i32>(d) < static_cast<i32>(0u - folga)) break;
                    if (static_cast<i32>(pos) >= static_cast<i32>(g32(e) - folga)) {
                        if (g8(o, 0x820) != 0 || static_cast<i32>(d) < gi32(o, 0x818)) {
                            const u32 v = g32(e, 0x10);
                            p32(f, 0, g32(f) | 0x30);
                            p32(f, 0x1c, v);
                        }
                    }
                    e -= 0x20;
                } while (--m != 0);
            }
        }
        f += 0x40;
    } while (--resta != 0);
}
void zonas_blue(const char* o, char* pts, u32 cont, i32 folga, i32 dir) {  // da5d10
    if (cont == 0) return;
    char* const* vec = reinterpret_cast<char* const*>(gp(o, 0x10));
    const u32 n = g32(o, 4);
    char* q = pts + 0x1c;
    do {
        u32 f = g32(q);
        const u32 pos = g32(q, 0x14);
        auto perto = [&](bool largura) -> const char* {
            for (u32 i = 0; i < n; i++) {
                const char* z = vec[i];
                u32 d = pos;
                if (largura) d -= g32(z, 4);
                d -= g32(z);
                if (static_cast<i32>(d) < folga && static_cast<i32>(0u - d) < folga) return z;
            }
            return nullptr;
        };
        if (!(f & 0x10)) {
            const u32 udir = static_cast<u32>(dir), neg = 0u - udir;
            auto sx = [&](int k) { return static_cast<u32>(static_cast<i32>(static_cast<signed char>(q[k]))); };
            u32 c = sx(4);
            bool casa = c == udir || c == neg;
            if (!casa) {
                c = sx(5);
                casa = c == udir || c == neg;
            }
            if (casa && c != 0) {
                const bool largura = c != udir;
                if (const char* z = perto(largura)) {
                    f |= largura ? 0x410u : 0x210u;
                    pp(q, 0xc, z);
                    p32(q, 0, f);
                }
            } else if (f & 0x40) {
                const u32 bit_a = dir == 2 ? 0x80u : 0x100u;
                const u32 bit_b = dir == 2 ? 0x100u : 0x80u;
                const char* z = nullptr;
                if (f & bit_a) {
                    z = perto(false);
                    if (z) f |= 0x210;
                } else if (f & bit_b) {
                    z = perto(true);
                    if (z) f |= 0x410;
                }
                if (z) {
                    p32(q, 0, f);
                    pp(q, 0xc, z);
                }
                if (rq(q, 0xc) == 0) {
                    for (u32 i = 0; i < n; i++) {
                        const char* y = vec[i];
                        u32 a = g32(y);
                        if (static_cast<i32>(pos) >= static_cast<i32>(a)) {
                            a += g32(y, 4);
                            if (static_cast<i32>(pos) <= static_cast<i32>(a)) {
                                pp(q, 0xc, y);
                                break;
                            }
                        }
                    }
                }
            }
        }
        q += 0x40;
    } while (--cont != 0);
}
// dropout do rasterizador (monocromático); largo=false: bitmap comum; true: variante com faixa suja
void dropout(char* o, u16 x, i32 y1, i32 y2, const char* seg, const char* seg2, bool largo) {  // da7910/da8620
    const u32 passo = g32(o, 4);
    const u32 mask = 0u - passo;
    const i32 r11 = static_cast<i32>((static_cast<u32>(y1) - 1 + passo) & mask);
    const i32 ebx = static_cast<i32>(mask & static_cast<u32>(y2));
    i32 a = r11, ori = r11;
    const i32 xs = static_cast<std::int16_t>(x);
    const i32 lim_largo = g16(o, 0x50);
    auto shr_s = [](i32 v, u32 n) { return v >> (n & 31); };
    if (r11 > ebx) {
        const u32 f = g32(seg, 0x18);
        const u32 tipo = f & 7;
        if (static_cast<u32>(r11) != passo + static_cast<u32>(ebx)) return;
        if (tipo != 0) {
            if (tipo != 1 && tipo != 4 && tipo != 5) return;
            const i32 alt = static_cast<i32>(static_cast<u32>(y2) - static_cast<u32>(y1));
            if (tipo != 4) {
                if (gp(seg, 0x28) == seg2 && gi32(seg, 0x1c) <= 0) {
                    if (!(f & 0x10)) return;
                    if (alt < gi32(o, 8)) return;
                }
                if (gp(seg2, 0x28) == seg && gi32(seg, 0x20) == xs) {
                    if (!(f & 0x20)) return;
                    if (alt < gi32(o, 8)) return;
                }
            }
        }
        if (tipo == 0 || tipo == 1) {
            a = ebx;
        } else {
            const i32 soma = static_cast<i32>(static_cast<u32>(y2) - 1 + static_cast<u32>(y1));
            a = static_cast<i32>((static_cast<u32>(soma / 2) + g32(o, 8)) & mask);
        }
        if (a < 0) {
            a = r11;
        } else {
            const i32 lin = largo ? lim_largo : gi32(o, 0xa0);
            if (shr_s(a, g32(o)) >= lin) a = ebx;
        }
        const u32 sh = g32(o);
        if (a == ori) ori = ebx;
        ori = shr_s(ori, sh);
        if (!largo) {
            const u32 pitch = g32(o, 0xa8);
            const u32 prod = pitch * static_cast<u32>(ori);
            const u32 bit = 0x80u >> (static_cast<u32>(xs) & 7);
            char* p = gp(o, 0x58) + (static_cast<std::int64_t>(xs) >> 3) - static_cast<std::int64_t>(static_cast<i32>(prod));
            if (static_cast<i32>(pitch) > 0)
                p += static_cast<std::int64_t>(static_cast<i32>((g32(o, 0xa0) - 1) * pitch));
            if (ori >= 0 && ori < gi32(o, 0xa0) && (g8(p) & bit)) return;
        } else if (ori >= 0 && ori < lim_largo) {
            const i32 byte = ori >> 3;
            const i32 off = static_cast<i32>(static_cast<u32>(static_cast<std::int16_t>(byte)) + g32(o, 0xf0));
            if (g8(gp(o, 0x58), off) & (0x80u >> (ori & 7))) return;
        }
    }
    const i32 r = shr_s(a, g32(o));
    if (r < 0) return;
    if (!largo) {
        if (r >= gi32(o, 0xa0)) return;
        const u32 pitch = g32(o, 0xa8);
        const u32 prod = pitch * static_cast<u32>(r);
        char* p = gp(o, 0x58) + (static_cast<std::int64_t>(xs) >> 3) - static_cast<std::int64_t>(static_cast<i32>(prod));
        if (static_cast<i32>(pitch) > 0)
            p += static_cast<std::int64_t>(static_cast<i32>((g32(o, 0xa0) - 1) * pitch));
        p8(p, 0, g8(p) | static_cast<u8>(0x80u >> (static_cast<u32>(xs) & 7)));
    } else {
        if (r >= lim_largo) return;
        const u16 byte = static_cast<u16>(r >> 3);
        const std::int16_t sb = static_cast<std::int16_t>(byte);
        if (static_cast<std::int16_t>(g16(o, 0xfa)) > sb) p16(o, 0xfa, byte);
        if (static_cast<std::int16_t>(g16(o, 0xfc)) < sb) p16(o, 0xfc, byte);
        const i32 off = static_cast<i32>(g32(o, 0xf0) + static_cast<u32>(static_cast<i32>(sb)));
        char* p = gp(o, 0x58) + static_cast<std::int64_t>(off);
        p8(p, 0, g8(p) | static_cast<u8>(0x80u >> (r & 7)));
    }
}
void preenche_trecho(char* o, i32 x1, i32 x2) {  // da8850
    const u32 passo = g32(o, 4);
    u32 mask = 0u - passo;
    u32 a = (static_cast<u32>(x1) - 1 + passo) & mask;
    const u32 sh = g32(o) & 31;
    const u32 larg = static_cast<u32>(x2) - passo - static_cast<u32>(x1);
    a = static_cast<u32>(static_cast<i32>(a) >> sh);
    i32 ini = static_cast<i32>(a), fim;
    if (static_cast<i32>(larg) > gi32(o, 0x14))
        fim = static_cast<i32>(mask & static_cast<u32>(x2)) >> sh;
    else
        fim = ini;
    if (fim < 0) return;
    const i32 n = g16(o, 0x50);
    if (ini >= n) return;
    if (ini < 0) ini = 0;
    if (fim >= n) fim = n - 1;
    const std::int16_t b1 = static_cast<std::int16_t>(ini >> 3);
    const u8 m1 = static_cast<u8>(0xffu >> (ini & 7));
    const std::int16_t b2 = static_cast<std::int16_t>(fim >> 3);
    const u8 m2 = static_cast<u8>(~(0x7fu >> (fim & 7)));
    if (static_cast<std::int16_t>(g16(o, 0xfa)) > static_cast<i32>(b1)) p16(o, 0xfa, static_cast<u16>(b1));
    if (static_cast<std::int16_t>(g16(o, 0xfc)) < static_cast<i32>(b2)) p16(o, 0xfc, static_cast<u16>(b2));
    char* p = gp(o, 0x58) + static_cast<std::int64_t>(gi32(o, 0xf0)) + static_cast<std::int64_t>(b1);
    i32 d = static_cast<i32>(b2) - static_cast<i32>(b1);
    if (d > 0) {
        p8(p, 0, g8(p) | m1);
        d--;
        while (d > 0) {
            p++;
            d--;
            p8(p, 0, 0xff);
        }
        p8(p, 1, g8(p, 1) | m2);
    } else {
        p8(p, 0, g8(p) | static_cast<u8>(m2 & m1));
    }
}
u64 glifo_f8(const char* o, u32 c) {  // dab320
    const char* t = gp(o, 0x18);
    u32 n = be32(t + 0x200c);
    const char* g = t + 0x2010;
    while (n != 0) {
        const u32 ini = be32(g), fim = be32(g + 4), gl = be32(g + 8);
        if (c < ini) break;
        if (c <= fim) return static_cast<u32>(c + (gl - ini));
        g += 12;
        n--;
    }
    return 0;
}
u64 prox_f8(const char* o, char* cod) {  // dab460
    const char* t = gp(o, 0x18);
    u32 c = g32(cod) + 1;
    u32 n = be32(t + 0x200c);
    if (n == 0) { p32(cod, 0, 0); return 0; }
    const char* g = t + 0x2010;
    do {
        const u32 ini = be32(g), fim = be32(g + 4), gl = be32(g + 8);
        g += 12;
        if (c < ini) c = ini;
        if (c <= fim) {
            const u32 v = gl - ini + c;
            if (v != 0) { p32(cod, 0, c); return v; }
        }
    } while (--n != 0);
    p32(cod, 0, 0);
    return 0;
}
u64 cmap4_seg(char* o, u32 i) {  // daf050
    const u32 n = g32(o, 0x30);
    const char* t = gp(o, 0x18);
    if (i >= n) return 0xffffffffu;
    const u32 passo_ini = n * 2 + 2, passo = n * 2;
    u32 dois = i * 2;
    do {
        const char* p = t + 0xe + static_cast<u64>(dois);
        const u32 fim = be16(p);
        p32(o, 0x3c, fim);
        p += passo_ini;
        const u32 ini = be16(p);
        p += passo;
        p32(o, 0x38, ini);
        const u32 delta = static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(g8(p) << 8))) | g8(p, 1);
        p += passo;
        p32(o, 0x40, delta);
        const u32 ro = be16(p);
        if (i >= n - 1 && ini == 0xffff && fim == ini) {
            const char* face = gp(o);
            if (ro != 0) {
                const u64 lim = static_cast<u64>(g32(face, 0x288)) + rq(face, 0x280);
                if (end_de(p) + (static_cast<u64>(ro) + 2) > lim) {
                    p32(o, 0x40, 1);
                    p32(o, 0x34, i);
                    p64(o, 0x48, 0);
                    return 0;
                }
            }
        }
        if (ro != 0xffff) {
            p32(o, 0x34, i);
            p64(o, 0x48, ro == 0 ? 0 : end_de(p) + ro);
            return 0;
        }
        i++;
        dois += 2;
    } while (i < n);
    return 0xffffffffu;
}

void run5(long N, u64 seed) {
    auto va = [](u64 v) { return ar.at(v); };
    {
        using F = u64(MS*)(const char*, const char*);
        auto f = reinterpret_cast<F>(va(0x140da29c0));
        const char* T = static_cast<const char*>(ar.at(0x1411c4c60));
        u32 len = 0;
        rodaG("nome_da29c0", N, seed,
              [&](Rng& r, char* m) {
                  static const char* const nomes[] = {"A", "AE", "Aacute", "Delta", "Omega", "space", "zero", "a",
                      "adieresis", "fraction", "hyphen", "macron", "mu", "periodcentered", "Tcommaaccent",
                      "quotedblright", "afii10017", "summationtp", "z", "zuhiragana", "Lslash", "ohorn", "uni"};
                  std::strcpy(m, nomes[rnd(r, 23)]);
                  len = static_cast<u32>(std::strlen(m));
                  if (rnd(r, 3) == 0) m[rnd(r, len)] = static_cast<char>(rnd(r, 2) ? 'a' + rnd(r, 26) : r.g());
                  if (rnd(r, 4) == 0) len = rnd(r, len + 4);
              },
              [&](char* m) { return f(rnd_nulo(m + 0x100) ? m : nullptr, m + len) & 0xffffffffu; },
              [&](char* m) { return nome_unicode(rnd_nulo(m + 0x100) ? m : nullptr, m + len, T); });
    }
    {
        auto f = reinterpret_cast<V1>(va(0x140da4860));
        rodaG("extremos_da4860", N, seed,
              [](Rng& r, char* m) {
                  const u32 np = rnd(r, 13);
                  p32(m, 0, np);
                  pp(m, 8, m + 0x400);
                  pp(m, 0x10, m + 0x100);
                  // anéis: fatias contíguas dos pontos
                  u32 ini = 0, nc = 0;
                  const u32 modo = 2 + rnd(r, 3);
                  while (ini < np) {
                      u32 len = 1 + rnd(r, 6);
                      if (ini + len > np) len = np - ini;
                      for (u32 j = 0; j < len; j++) {
                          char* q = m + 0x400 + 0x40 * (ini + j);
                          pp(q, 0, m + 0x400 + 0x40 * (ini + (j + 1) % len));
                          pp(q, 8, m + 0x400 + 0x40 * (ini + (j + len - 1) % len));
                          p32(q, 0x30, rnd(r, modo) - 1);
                          p32(q, 0x34, rnd(r, modo) - 1);
                          if (rnd(r, 2)) p32(q, 0x1c, rnd(r, 2) ? 0x40 : 0);
                      }
                      pp(m, 0x100 + 16 * nc, m + 0x400 + 0x40 * (ini + rnd(r, len)));
                      p32(m, 0x108 + 16 * nc, rnd(r, 8) == 0 ? 0 : len);
                      nc++;
                      ini += len;
                  }
                  p32(m, 4, nc);
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { marca_extremos(m); return u64{0}; });
    }
    // parâmetros das zonas (compartilhado por da4be0)
    {
        using F = void(MS*)(char*, char*);
        auto f = reinterpret_cast<F>(va(0x140da4be0));
        rodaG("encaixa_da4be0", N, seed,
              [](Rng& r, char* m) {
                  auto q = [&] { return rnd(r, 32) == 0 ? static_cast<u32>(r.g()) : rnd(r, 100) - 20; };
                  p32(m, 0, rnd(r, 8));
                  p8(m, 0x820, rnd(r, 2) ? 0 : static_cast<u8>(r.g()));
                  p32(m, 0x81c, rnd(r, 10));
                  p32(m, 0x818, rnd(r, 20));
                  for (int i = 0; i < 9; i++) {
                      p32(m, 0xc + 0x20 * i, q());
                      p32(m, 0x10 + 0x20 * i, q());
                      p32(m, 0x1f0 + 0x20 * i, q());
                      p32(m, 0x1f4 + 0x20 * i, q());
                  }
                  p32(m, 0x204, rnd(r, 8));
                  p32(m, 0x900, rnd(r, 6));
                  pp(m, 0x908, m + 0xa00);
                  for (int i = 0; i < 6; i++) {
                      char* pt = m + 0xa1c + 0x40 * i;
                      p8(pt, 4, static_cast<u8>(rnd(r, 7) - 3));
                      p8(pt, 5, static_cast<u8>(rnd(r, 7) - 3));
                      p32(pt, 0x14, q());
                  }
              },
              [&](char* m) { f(m, m + 0x900); return u64{0}; },
              [&](char* m) { encaixa_zonas(m, m + 0x900); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, char*, u32, i32, i32);
        auto f = reinterpret_cast<F>(va(0x140da5d10));
        u32 cont = 0;
        i32 folga = 0, dir = 0;
        rodaG("blue_da5d10", N, seed,
              [&](Rng& r, char* m) {
                  p32(m, 4, rnd(r, 5));
                  pp(m, 0x10, m + 0x40);
                  for (int i = 0; i < 5; i++) {
                      pp(m, 0x40 + 8 * i, m + 0x80 + 8 * i);
                      p32(m, 0x80 + 8 * i, rnd(r, 80) - 10);
                      p32(m, 0x84 + 8 * i, rnd(r, 30) - 5);
                  }
                  cont = rnd(r, 6);
                  folga = static_cast<i32>(rnd(r, 12)) - 1;
                  const i32 dirs[] = {1, -1, 2, -2, 0};
                  dir = dirs[rnd(r, 5)];
                  for (int i = 0; i < 6; i++) {
                      char* q = m + 0x11c + 0x40 * i;
                      p32(q, 0, static_cast<u32>(r.g()) & (rnd(r, 3) == 0 ? 0x1ff : 0x1cf));
                      p8(q, 4, static_cast<u8>(rnd(r, 5) - 2));
                      p8(q, 5, static_cast<u8>(rnd(r, 5) - 2));
                      p32(q, 0x14, rnd(r, 80) - 10);
                      if (rnd(r, 2)) p64(q, 0xc, 0);
                  }
              },
              [&](char* m) { f(m, m + 0x100, cont, folga, dir); return u64{0}; },
              [&](char* m) { zonas_blue(m, m + 0x100, cont, folga, dir); return u64{0}; });
    }
    for (int largo = 0; largo < 2; largo++) {
        using F = void(MS*)(char*, u32, i32, i32, char*, char*);
        auto f = reinterpret_cast<F>(va(largo ? 0x140da8620 : 0x140da7910));
        u32 x = 0;
        i32 y1 = 0, y2 = 0;
        rodaG(largo ? "drop_da8620" : "drop_da7910", N, seed,
              [&](Rng& r, char* m) {
                  const u32 sh = rnd(r, 7);
                  const u32 passo = 1u << sh;
                  p32(m, 0, sh);
                  p32(m, 4, passo);
                  p32(m, 8, rnd(r, 3 * passo + 1));
                  p32(m, 0xa0, rnd(r, 40));
                  p16(m, 0x50, static_cast<u16>(rnd(r, 200)));
                  p32(m, 0xa8, rnd(r, 17) - 8);
                  pp(m, 0x58, m + 0x1000);
                  p32(m, 0xf0, rnd(r, 64) - 32);
                  p16(m, 0xfa, static_cast<u16>(rnd(r, 40) - 10));
                  p16(m, 0xfc, static_cast<u16>(rnd(r, 40) - 10));
                  x = static_cast<u32>(r.g()) & 0xffff0000u;
                  x |= static_cast<u16>(rnd(r, 160) - 60);
                  y1 = static_cast<i32>(rnd(r, 40 * passo)) - static_cast<i32>(4 * passo);
                  y2 = rnd(r, 4) == 0 ? static_cast<i32>(rnd(r, 40 * passo)) - static_cast<i32>(4 * passo)
                                      : y1 + static_cast<i32>(rnd(r, passo + 2)) - static_cast<i32>(passo + 1) / 2 - 1;
                  // metade: cai exatamente na condição de dropout (teto(y1) == passo + piso(y2))
                  if (rnd(r, 2)) y2 = y1 - static_cast<i32>(1 + rnd(r, passo));
                  char* s1 = m + 0x200;
                  char* s2 = m + 0x240;
                  const u32 tipos[] = {0, 1, 4, 5, 1, 5, 2, 3};
                  p32(s1, 0x18, (static_cast<u32>(r.g()) & ~7u) | tipos[rnd(r, 8)]);
                  p32(s1, 0x1c, rnd(r, 5) - 2);
                  p32(s1, 0x20, rnd(r, 2) ? static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(x))) : rnd(r, 9));
                  pp(s1, 0x28, rnd(r, 2) ? s2 : m);
                  pp(s2, 0x28, rnd(r, 2) ? s1 : m);
              },
              [&](char* m) { f(m, x, y1, y2, m + 0x200, m + 0x240); return u64{0}; },
              [&](char* m) {
                  dropout(m, static_cast<u16>(x), y1, y2, m + 0x200, m + 0x240, largo != 0);
                  return u64{0};
              });
    }
    {
        using F = void(MS*)(char*, u32, i32, i32);
        auto f = reinterpret_cast<F>(va(0x140da8850));
        i32 x1 = 0, x2 = 0;
        rodaG("trecho_da8850", N, seed,
              [&](Rng& r, char* m) {
                  const u32 sh = rnd(r, 7);
                  p32(m, 0, sh);
                  p32(m, 4, 1u << sh);
                  p32(m, 0x14, rnd(r, 4u << sh) - (1u << sh));
                  p16(m, 0x50, static_cast<u16>(rnd(r, 200)));
                  pp(m, 0x58, m + 0x1000);
                  p32(m, 0xf0, rnd(r, 64) - 32);
                  p16(m, 0xfa, static_cast<u16>(rnd(r, 40) - 10));
                  p16(m, 0xfc, static_cast<u16>(rnd(r, 40) - 10));
                  x1 = static_cast<i32>(rnd(r, 220u << sh)) - static_cast<i32>(20u << sh);
                  x2 = x1 + static_cast<i32>(rnd(r, 60u << sh)) - static_cast<i32>(4u << sh);
              },
              [&](char* m) { f(m, 0, x1, x2); return u64{0}; },
              [&](char* m) { preenche_trecho(m, x1, x2); return u64{0}; });
    }
    {
        auto grupos = [](Rng& r, char* m) {
            pp(m, 0x18, m + 0x100);
            const u32 n = rnd(r, 8);
            pbe32(m + 0x100 + 0x200c, n);
            u32 k = rnd(r, 20);
            for (u32 i = 0; i < n + 1; i++) {
                char* g = m + 0x100 + 0x2010 + 12 * i;
                const u32 fim = k + rnd(r, 10);
                pbe32(g, k);
                pbe32(g + 4, rnd(r, 16) == 0 ? k - 1 : fim);
                const u32 modo = rnd(r, 4);
                pbe32(g + 8, modo == 0 ? 0 : modo == 1 ? static_cast<u32>(-static_cast<i32>(rnd(r, 8))) : rnd(r, 100));
                k = fim + rnd(r, 5);
            }
            p32(m, 0x80, rnd(r, 32) == 0 ? 0xffffffffu : rnd(r, 80));
        };
        using F1 = u64(MS*)(char*, u32);
        auto f1 = reinterpret_cast<F1>(va(0x140dab320));
        rodaG<kX>("cmap_dab320", N / 4, seed, grupos,
              [&](char* m) { return f1(m, g32(m, 0x80)) & 0xffffffffu; },
              [&](char* m) { return glifo_f8(m, g32(m, 0x80)); });
        using F2 = u64(MS*)(char*, char*);
        auto f2 = reinterpret_cast<F2>(va(0x140dab460));
        rodaG<kX>("cmap_dab460", N / 4, seed, grupos,
              [&](char* m) { return f2(m, m + 0x80) & 0xffffffffu; },
              [&](char* m) { return prox_f8(m, m + 0x80); });
    }
    {
        using F = u64(MS*)(char*, u32);
        auto f = reinterpret_cast<F>(va(0x140daf050));
        u32 i = 0;
        rodaG("cmap_daf050", N, seed,
              [&](Rng& r, char* m) {
                  const u32 n = 1 + rnd(r, 8);
                  p32(m, 0x30, rnd(r, 16) == 0 ? 0 : n);
                  pp(m, 0x18, m + 0x400);
                  pp(m, 0, m + 0x1000);
                  pp(m, 0x1280, m + 0x400);
                  p32(m, 0x1288, rnd(r, 0x100));
                  auto be = [&](u32 off, u32 v) { p8(m, off, v >> 8); p8(m, off + 1, v); };
                  for (u32 k = 0; k < n; k++) {
                      const bool ultimo = rnd(r, 3) == 0;
                      be(0x40e + 2 * k, ultimo ? 0xffff : rnd(r, 0x10000));
                      be(0x40e + 2 * n + 2 + 2 * k, ultimo ? 0xffff : rnd(r, 0x10000));
                      const u32 modo = rnd(r, 4);
                      be(0x40e + 6 * n + 2 + 2 * k, modo == 0 ? 0 : modo == 1 ? 0xffff : rnd(r, 0x100));
                  }
                  i = rnd(r, n + 2);
              },
              [&](char* m) { return f(m, i) & 0xffffffffu; },
              [&](char* m) { return cmap4_seg(m, i); });
    }
}

// --- lote 6 ---
u64 kern_par(const char* o, u32 esq, u32 dir) {  // da9d60
    const char* p = gp(o, 0x400);
    const char* fim = p + g32(o, 0x408);
    u32 n = g32(o, 0x40c);
    p += 4;
    u32 soma = 0, bit = 1;
    if (n == 0) return 0;
    do {
        if (end_de(p + 6) > end_de(fim)) break;
        const u32 len = be16(p + 2);
        const u32 cob = be16(p + 4);
        const char* prox = p + len;
        if (end_de(prox) > end_de(fim)) prox = fim;
        if ((g32(o, 0x410) & bit) && end_de(p + 0xe) <= end_de(prox)) {
            u32 np = be16(p + 6);
            p += 0xe;
            const std::int64_t cabe = prox - p;
            if (cabe < static_cast<std::int64_t>(static_cast<i32>(np * 6u)))
                np = static_cast<u32>(cabe / 6);
            if ((cob & 0xffffff00u) == 0) {
                const u32 chave = (esq << 16) | dir;
                auto aplica = [&](const char* par) {
                    const u32 v = static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(g8(par, 4) << 8))) | g8(par, 5);
                    soma += v;
                    if (cob & 8) soma = v;
                };
                if (g32(o, 0x414) & bit) {
                    u32 lo = 0, hi = np;
                    if (np != 0) do {
                        const u32 mid = (hi + lo) >> 1;
                        const char* par = p + static_cast<u64>(mid * 6u);
                        const u32 k = be32(par);
                        if (k == chave) { aplica(par); break; }
                        if (k < chave) lo = mid + 1;
                        else hi = mid;
                    } while (lo < hi);
                } else {
                    for (u32 k = np; k != 0; k--, p += 6)
                        if (be32(p) == chave) { aplica(p); break; }
                }
            }
        }
        bit += bit;
        p = prox;
    } while (--n != 0);
    return soma;
}
u64 cmap4_prox(const char* o, char* cod, u8 avanca) {  // daed70
    const char* t = gp(o, 0x18);
    const u32 segx2 = be16(t + 6) & 0xfffffffeu;
    const u32 n = segx2 >> 1;
    u32 code = g32(cod);
    u32 gid = 0;
    if (n == 0) return 0;
    if (avanca) code++;
    if (code <= 0xffff) {
        const char* ini0 = t + 0x10 + static_cast<u64>(segx2);
        const char* fim0 = t + 0xe;
        for (;;) {
            const char* pf = fim0;
            const char* pi = ini0;
            for (u32 seg = 0; seg < n;) {
                const u32 fim = be16(pf);
                pf += 2;
                pi += 2;
                const u32 ini = be16(pi - 2);
                if (code < ini || code > fim) { seg++; continue; }
                const char* a = pi + (static_cast<u64>(segx2) - 2);
                const u32 delta = static_cast<u32>(static_cast<i32>(static_cast<std::int16_t>(g8(a) << 8))) | g8(a, 1);
                a += segx2;
                const u32 ro = be16(a);
                if (seg >= n - 1 && ini == 0xffff && fim == ini) {
                    const char* face = gp(o);
                    if (ro != 0) {
                        const u64 lim = static_cast<u64>(g32(face, 0x288)) + rq(face, 0x280);
                        if (end_de(a + 2) + ro > lim) {
                            gid = static_cast<u16>(1u + code);
                            break;
                        }
                    }
                }
                if (ro == 0xffff) { seg++; continue; }
                if (ro == 0) {
                    gid = static_cast<u16>(delta + code);
                    break;
                }
                const u32 off = ro + (code - ini) * 2;
                const u32 g = (static_cast<u32>(g8(a, off)) << 8) | g8(a, static_cast<std::int64_t>(off) + 1);
                gid = g;
                if (g != 0) gid = static_cast<u16>(delta + g);
                break;
            }
            if (!avanca || gid != 0) break;
            code++;
            if (code > 0xffff) break;
        }
    }
    if (avanca && gid != 0) p32(cod, 0, code);
    return gid;
}
void cobertura_blocos(char* o) {  // dbac70
    char* frag = gp(o, 0x110);
    p32(o, 0x2ec, 0);
    const char* plano = o + 0x98;
    const char* fim = frag;
    for (int pli = 0; pli < 3; pli++, plano += 0x28) {
        u32 esi = g32(o, 0x14), edi = g32(o, 0xc) + esi;
        u32 r15 = g32(o, 0x18), r14 = g32(o, 0x10) + r15;
        if (pli != 0) {
            const u32 fl = g32(o, 0x30);
            if (!(fl & 1)) { esi = sar(esi, 1); edi = sar(edi + 1, 1); }
            if (!(fl & 2)) { r15 = sar(r15, 1); r14 = sar(r14 + 1, 1); }
        }
        const i32 sx0 = static_cast<i32>(esi), sx1 = static_cast<i32>(edi);
        const std::int64_t sy0 = static_cast<i32>(r15), sy1 = static_cast<i32>(r14);
        i32 y = 0;
        fim = fim + rq(plano, 0x10) * 4;
        while (end_de(frag) < end_de(fim)) {
            u32 x = 0;
            const char* fim_linha = frag + static_cast<std::int64_t>(gi32(plano)) * 4;
            if (end_de(frag) >= end_de(fim_linha)) {
                y = static_cast<i32>(static_cast<u32>(y) + 8);
                continue;
            }
            i32 prox_y = y;
            do {
                const i32 ecx = static_cast<i32>(x + 8);
                const i32 y8 = static_cast<i32>(static_cast<u32>(y) + 8);
                const std::int64_t yy = y;
                const i32 sx = static_cast<i32>(x);
                prox_y = y8;
                if (!(ecx > sx0 && sx1 > sx && y8 > static_cast<i32>(r15) && sy1 > yy && sx0 < sx1 && sy0 < sy1)) {
                    p32(frag, 0, g32(frag) | 2);
                } else if (!(sx < sx0 || sx1 < ecx || yy < sy0 || static_cast<i32>(r14) < y8)) {
                    p32(frag, 0, g32(frag) | 0xf800);
                } else {
                    u64 masc = 0;
                    u32 nb = 0;
                    for (i32 lin = 0; lin < 8; lin++) {
                        for (int i = 0; i < 8; i++) {
                            const i32 px = static_cast<i32>(x + static_cast<u32>(i));
                            if (px >= sx0 && px < sx1) {
                                const i32 py = static_cast<i32>(static_cast<u32>(lin) + static_cast<u32>(y));
                                if (py >= static_cast<i32>(r15) && py < static_cast<i32>(r14)) {
                                    masc |= 1ull << ((lin * 8 + i) & 63);
                                    nb++;
                                }
                            }
                        }
                    }
                    const i32 cnt = gi32(o, 0x2ec);
                    i32 c = 0;
                    std::uint64_t idx = 0;
                    bool achou = false;
                    if (cnt > 0) {
                        do {
                            if (rq(o, static_cast<int>(0x2f0 + idx * 16)) == masc) { achou = true; break; }
                            c++;
                            idx++;
                        } while (c < cnt);
                    }
                    if (!achou) {
                        p32(o, 0x2ec, static_cast<u32>(cnt) + 1);
                        p64(o, static_cast<long>(0x2f0 + idx * 16), masc);
                        p32(o, static_cast<long>(0x2f8 + idx * 16), nb);
                    }
                    const u32 marca = static_cast<u32>(c) << 11;
                    u32 v = marca ^ g32(frag);
                    v &= 0xffff07ffu;
                    v ^= marca;
                    p32(frag, 0, v);
                }
                frag += 4;
                x = static_cast<u32>(ecx);
            } while (end_de(frag) < end_de(fim_linha));
            y = prox_y;
        }
    }
}
void lista_codificados(char* o) {  // dbecf0
    const char* fl = gp(o, 0x138);
    char* cont = o + 0x170;
    char* lista = gp(o, 0x168);
    const char* n_pl = o + 0xbc;
    const char* mapa = gp(o, 0x130);
    char* frags = gp(o, 0x110);
    u64 total = 0, antes = 0;
    u32 ate = 0, sb = 0;
    for (int pl = 0; pl < 3; pl++, n_pl += 0x28, cont += 8) {
        ate += g32(n_pl);
        if (sb < ate) {
            for (u32 b = sb; b < ate; b++) {
                u32 masc = 1;
                for (u32 q = 0; q < 4; q++) {
                    if (((g8(fl, b) >> 2) & masc) & 0xf) {
                        const u64 idx = (static_cast<u64>(b) * 4 + q) * 4;
                        for (int j = 0; j < 4; j++) {
                            const std::int64_t fi = static_cast<std::int64_t>(rq(mapa, static_cast<int>((idx + j) * 8)));
                            if (fi >= 0) {
                                char* f = frags + fi * 4;
                                p32(f, 0, (g32(f) & 0xfffff9ffu) | 0x101);
                                p64(lista, static_cast<long>(total * 8), static_cast<u64>(fi));
                                total++;
                            }
                        }
                    }
                    masc = (masc << 1) | (masc >> 31);
                }
            }
            sb = ate;
        }
        p64(cont, 0, total - antes);
        antes = total;
    }
    p64(o, 0x188, total);
}
inline u8 recorta(u32 soma) {  // soma = a+b (32 bits): satura em [0,255]
    u8 c = static_cast<u8>(soma);
    if (static_cast<i32>(soma) > 0xff) c = 0xff;
    const u8 d = static_cast<u8>((soma >> 31) - 1);
    return c & d;
}
void residuo_media(char* dst, const char* p1, const char* p2, i32 passo, const char* res) {  // dc1c90
    res += 4;
    const std::int64_t st = passo;
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            const u32 media = (static_cast<u32>(g8(p2, x)) + g8(p1, x)) >> 1;
            const i32 r = static_cast<std::int16_t>(g16(res, x * 2 - 4));
            p8(dst, x, recorta(media + static_cast<u32>(r)));
        }
        p1 += st;
        p2 += st;
        dst += st;
        res += 0x10;
    }
}
void residuo(char* dst, const char* pred, i32 passo, const char* res) {  // dc1e60
    res += 4;
    const std::int64_t st = passo;
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            const i32 r = static_cast<std::int16_t>(g16(res, x * 2 - 4));
            p8(dst, x, recorta(static_cast<u32>(g8(pred, x)) + static_cast<u32>(r)));
        }
        pred += st;
        dst += st;
        res += 0x10;
    }
}
inline u64 combina(u64 s, u64 k) { return s ^ ((s >> 2) + (s << 6) + mistura(k) + 0x9e3779b9ull); }
u64 acha_3u32(const char* o, char* it, const char* key) {  // e28ea0
    char* b = gp(o, 8);
    if (b == nullptr) {
        const u64 f = rq(o, 0) << 3;
        p64(it, 8, f);
        p64(it, 0x10, f);
        p64(it, 0, 0);
        return end_de(it);
    }
    const u32 a = g32(key, 0x18), c = g32(key, 0x1c), d = g32(key, 0x20);
    u64 h = mistura(a) + 0x9e3779b9ull;
    h = combina(h, c);
    h = combina(h, d);
    const u64 n = rq(o, 0);
    h &= n - 1;
    char* slot = b + h * 8;
    char* ant = slot;
    char* cur = gp(slot);
    while (cur != nullptr && !(a == g32(cur, 0x20) && c == g32(cur, 0x24) && d == g32(cur, 0x28))) {
        ant = cur;
        cur = gp(cur);
    }
    cur = gp(ant);
    if (cur == nullptr) slot = b + n * 8;
    pp(it, 0, cur);
    pp(it, 0x10, b + n * 8);
    pp(it, 8, slot);
    return end_de(it);
}
void reduz_2x2(char* o, i32 lin, i32 col) {  // e9ac60
    const std::int64_t off = static_cast<i32>((static_cast<u32>(lin) * 3u << 4) + static_cast<u32>(col));
    char* out = o + 0xcc;
    const char* tab = o + 0x50;
    for (int it = 0; it < 4; it++) {
        for (int m = 0; m < 2; m++) {
            const char* a = gp(tab, m * 0x10 - 8) + off;
            const char* b = gp(tab, m * 0x10) + off;
            for (int k = 0; k < 8; k++) {
                const int c = 6 * k;
                u32 v = static_cast<u32>(g8(a, c + 3)) + g8(b, c + 3) + g8(b, c) + g8(a, c);
                if ((k & 1) != m) v += 2;
                p32(out, (m * 8 + k) * 4, (v >> 2) + 0xffffff80u);
            }
        }
        out += 0x40;
        tab += 0x20;
    }
}
void quantiza(char* o, i32 croma) {  // e9b730
    static const u8 zz[64] = {0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48,
                              41, 34, 27, 20, 13, 6, 7, 14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22,
                              15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};
    const char* qt = o + (croma > 0 ? 0x34c : 0x24c);
    char* out = o + 0x1cc;
    for (int i = 0; i < 64; i++) {
        const i32 q = gi32(qt, i * 4);
        const i32 v = gi32(o, zz[i] * 4 + 0xcc);
        const u32 meia = sar(static_cast<u32>(q), 1);
        u16 r = 0;
        if (v < 0) {
            const i32 t = static_cast<i32>(meia - static_cast<u32>(v));
            if (t >= q) r = static_cast<u16>(0u - static_cast<u32>(t / q));
        } else {
            const i32 t = static_cast<i32>(static_cast<u32>(v) + meia);
            if (t >= q) r = static_cast<u16>(t / q);
        }
        p16(out, i * 2, r);
    }
}
void comprimentos_min(char* a, i32 n) {  // e99740 (Huffman de redundância mínima, in-place)
    if (n == 0) return;
    if (n == 1) { p32(a, 0, 1); return; }
    auto ler = [&](std::int64_t i) { return g32(a, i * 8); };
    auto gravar = [&](std::int64_t i, u32 v) { p32(a, i * 8, v); };
    gravar(0, ler(0) + ler(1));
    i32 folha = 2;
    if (n - 1 > 1) {
        std::int64_t raiz = 0, fl = 2, prox = 1, usadas = 0;
        i32 pai = 1;
        do {
            u32 v;
            if (folha < n && !(ler(raiz) < g32(a, fl * 8))) {
                v = g32(a, fl * 8);
                folha++;
                gravar(prox, v);
                fl++;
            } else {
                gravar(prox, ler(raiz));
                usadas++;
                gravar(raiz, static_cast<u32>(pai));
                raiz++;
            }
            if (folha < n && (usadas >= prox || !(ler(raiz) < g32(a, fl * 8)))) {
                const u32 k = g32(a, fl * 8);
                folha++;
                fl++;
                gravar(prox, ler(prox) + k);
            } else {
                usadas++;
                gravar(prox, ler(prox) + ler(raiz));
                gravar(raiz, static_cast<u32>(pai));
                raiz++;
            }
            pai++;
            prox++;
        } while (pai < n - 1);
    }
    gravar(n - 2, 0);
    for (std::int64_t j = n - 3; j >= 0; j--) gravar(j, ler(ler(j)) + 1);
    std::int64_t disp = 1, fundo = n - 2, escreve = n - 1;
    u32 prof = 0;
    do {
        u32 usados = 0;
        while (fundo >= 0 && ler(fundo) == prof) { usados++; fundo--; }
        if (static_cast<i32>(disp) > static_cast<i32>(usados) || (fundo < 0 && usados == 0)) {
            disp = static_cast<u32>(static_cast<u32>(disp) - usados);
            do {
                gravar(escreve, prof);
                escreve--;
            } while (--disp != 0);
        }
        disp = static_cast<u32>(usados * 2);
        prof++;
    } while (static_cast<i32>(disp) > 0);
}
void geometria_scan(char* o) {  // ea2750
    i32 hmax = 0, vmax = 0;
    const i32 n = gi32(o, 0x1cc);
    for (i32 i = 0; i < n; i++) {
        const i32 h = gi32(o, 0x1d0 + 4l * i);
        if (!(h <= hmax)) hmax = h;
        const i32 v = gi32(o, 0x1e0 + 4l * i);
        if (!(v <= vmax)) vmax = v;
    }
    auto teto8 = [](i32 x) { return static_cast<i32>(static_cast<u32>(x) + 7u) / 8; };
    if (n > 0) {
        i32 i = 0;
        do {
            const i32 a = static_cast<i32>(g32(o, 0x1d0 + 4l * i) * g32(o, 0x108) - 1u + static_cast<u32>(hmax)) / hmax;
            p32(o, 0x210 + 4l * i, static_cast<u32>(teto8(a)));
            const i32 b = static_cast<i32>(g32(o, 0x1e0 + 4l * i) * g32(o, 0x10c) - 1u + static_cast<u32>(vmax)) / vmax;
            p32(o, 0x220 + 4l * i, static_cast<u32>(teto8(b)));
            i++;
        } while (i < gi32(o, 0x1cc));
    }
    const i32 ncomp = gi32(o, 0x230);
    if (ncomp == 1) {
        const std::int64_t c = gi32(o, 0x234);
        p32(o, 0x284, g32(o, c * 4 + 0x210));
        p32(o, 0x288, g32(o, c * 4 + 0x220));
        p32(o, 0x28c, g32(o, 0x234));
        p32(o, 0x27c, 1);
        return;
    }
    p32(o, 0x284, static_cast<u32>(static_cast<i32>(static_cast<u32>(teto8(gi32(o, 0x108))) - 1u + static_cast<u32>(hmax)) / hmax));
    p32(o, 0x288, static_cast<u32>(static_cast<i32>(static_cast<u32>(teto8(gi32(o, 0x10c))) - 1u + static_cast<u32>(vmax)) / vmax));
    p32(o, 0x27c, 0);
    if (ncomp > 0) {
        const char* sel = o + 0x234;
        i32 k = 0;
        do {
            const std::int64_t c = gi32(sel);
            u32 q = g32(o, c * 4 + 0x1e0) * g32(o, c * 4 + 0x1d0);
            while (q != 0) {
                p32(o, static_cast<std::int64_t>(gi32(o, 0x27c)) * 4 + 0x28c, static_cast<u32>(c));
                p32(o, 0x27c, g32(o, 0x27c) + 1);
                q--;
            }
            k++;
            sel += 4;
        } while (k < gi32(o, 0x230));
    }
}
u64 le_bits_ogg(char* o, i32 bits) {  // f44130
    auto erro = [&]() -> u64 {
        p32(o, 0, g32(o, 0x18));
        p64(o, 0x10, 0);
        p32(o, 4, 1);
        return 0xffffffffu;
    };
    if (static_cast<u32>(bits) > 0x20) return erro();
    const u32 tam = g32(o, 0x18);
    const u32 masc = bits == 32 ? 0xffffffffu : (1u << bits) - 1u;
    const u32 bit = g32(o, 4);
    const i32 r8 = static_cast<i32>(static_cast<u32>(bits) + bit);
    const i32 byte = gi32(o, 0);
    if (byte >= static_cast<i32>(tam - 4)) {
        const i32 nb = static_cast<i32>(sar(static_cast<u32>(r8) + 7, 3));
        if (byte > static_cast<i32>(tam - static_cast<u32>(nb))) return erro();
        if (r8 == 0) return 0;
    }
    const char* p = gp(o, 0x10);
    u32 v = static_cast<u32>(g8(p)) >> (bit & 31);
    if (r8 > 8) {
        v |= static_cast<u32>(g8(p, 1)) << ((8 - bit) & 31);
        if (r8 > 0x10) {
            v |= static_cast<u32>(g8(p, 2)) << ((0x10 - bit) & 31);
            if (r8 > 0x18) {
                v |= static_cast<u32>(g8(p, 3)) << ((0x18 - bit) & 31);
                if (r8 > 0x20 && bit != 0) v |= static_cast<u32>(g8(p, 4)) << ((0x20 - bit) & 31);
            }
        }
    }
    const i32 av = r8 / 8;
    p32(o, 4, static_cast<u32>(r8) & 7);
    pp(o, 0x10, p + static_cast<std::int64_t>(av));
    p32(o, 0, static_cast<u32>(av) + static_cast<u32>(byte));
    return v & masc;
}

void run6(long N, u64 seed) {
    auto va = [](u64 v) { return ar.at(v); };
    {
        using F = u64(MS*)(char*, u32, u32);
        auto f = reinterpret_cast<F>(va(0x140da9d60));
        u32 e = 0, d = 0;
        rodaG("kern_da9d60", N, seed,
              [&](Rng& r, char* m) {
                  pp(m, 0x400, m + 0x800);
                  p32(m, 0x410, rnd(r, 4) == 0 ? static_cast<u32>(r.g()) : 0xff);
                  p32(m, 0x414, static_cast<u32>(r.g()));
                  const u32 nsub = rnd(r, 4);
                  p32(m, 0x40c, nsub + (rnd(r, 8) == 0 ? 1 : 0));
                  e = rnd(r, 6);
                  d = rnd(r, 6);
                  u32 pos = 4;
                  auto be = [&](u32 off, u32 v) { p8(m, 0x800 + off, v >> 8); p8(m, 0x800 + off + 1, v); };
                  for (u32 s = 0; s < nsub; s++) {
                      const u32 np = rnd(r, 8);
                      const u32 len = 14 + 6 * np + (rnd(r, 4) == 0 ? rnd(r, 8) : 0);
                      be(pos + 2, len);
                      const u32 cob = rnd(r, 8) == 0 ? rnd(r, 0x10000) : (rnd(r, 2) ? 1 : 9);
                      be(pos + 4, cob);
                      be(pos + 6, np + (rnd(r, 8) == 0 ? rnd(r, 4) : 0));
                      u32 ee = 0, dd = 0;
                      for (u32 i = 0; i < np; i++) {
                          dd += 1 + rnd(r, 4);
                          if (dd > 6) { dd -= 6; ee++; }
                          be(pos + 14 + 6 * i, ee);
                          be(pos + 16 + 6 * i, dd);
                          be(pos + 18 + 6 * i, rnd(r, 0x10000));
                      }
                      pos += len;
                  }
                  p32(m, 0x408, pos - (rnd(r, 8) == 0 ? rnd(r, 12) : 0));
              },
              [&](char* m) { return f(m, e, d) & 0xffffffffu; },
              [&](char* m) { return kern_par(m, e, d); });
    }
    {
        using F = u64(MS*)(char*, char*, u8);
        auto f = reinterpret_cast<F>(va(0x140daed70));
        u8 av = 0;
        rodaG("cmap_daed70", N / 4, seed,
              [&](Rng& r, char* m) {
                  const u32 n = rnd(r, 6);
                  pp(m, 0x18, m + 0x400);
                  pp(m, 0, m + 0x1000);
                  pp(m, 0x1280, m + 0x400);
                  p32(m, 0x1288, rnd(r, 0x100));
                  auto be = [&](u32 off, u32 v) { p8(m, off, v >> 8); p8(m, off + 1, v); };
                  be(0x406, n * 2 + (rnd(r, 8) == 0 ? 1 : 0));
                  u32 ini = 0xff00 + rnd(r, 64);
                  for (u32 k = 0; k < n; k++) {
                      u32 fim = ini + rnd(r, 24);
                      const bool ultimo = k == n - 1 && rnd(r, 2);
                      be(0x40e + 2 * k, ultimo ? 0xffff : fim);
                      be(0x410 + 2 * n + 2 * k, ultimo ? 0xffff : ini);
                      be(0x410 + 4 * n + 2 * k, rnd(r, 3) == 0 ? (0x10000 - ini) & 0xffff : rnd(r, 0x10000));
                      const u32 modo = rnd(r, 4);
                      be(0x410 + 6 * n + 2 * k, modo == 0 ? 0 : modo == 1 ? 0xffff : 2 * rnd(r, 0x80));
                      ini = fim + rnd(r, 24);
                  }
                  for (int k = 0x500; k < 0x700; k += 2)
                      if (rnd(r, 2)) p16(m, k, 0);
                  p32(m, 0x80, rnd(r, 16) == 0 ? 0xffff + rnd(r, 3) : 0xfef0 + rnd(r, 0x110));
                  av = rnd(r, 2) ? 0 : static_cast<u8>(r.g());
              },
              [&](char* m) { return f(m, m + 0x80, av) & 0xffffffffu; },
              [&](char* m) { return cmap4_prox(m, m + 0x80, av); });
    }
    {
        auto f = reinterpret_cast<V1>(va(0x140dbac70));
        rodaG("blocos_dbac70", N / 8, seed,
              [](Rng& r, char* m) {
                  pp(m, 0x110, m + 0x1000);
                  p32(m, 0xc, rnd(r, 24) - 4);
                  p32(m, 0x10, rnd(r, 24) - 4);
                  p32(m, 0x14, rnd(r, 40) - 4);
                  p32(m, 0x18, rnd(r, 40) - 4);
                  for (int pl = 0; pl < 3; pl++) {
                      const u32 nh = 1 + rnd(r, 4), nv = rnd(r, 4);
                      p32(m, 0x98 + 0x28 * pl, nh);
                      p64(m, 0xa8 + 0x28 * pl, nh * nv + (rnd(r, 8) == 0 ? rnd(r, 3) : 0));
                  }
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { cobertura_blocos(m); return u64{0}; });
    }
    {
        auto f = reinterpret_cast<V1>(va(0x140dbecf0));
        rodaG<kX>("codif_dbecf0", N / 8, seed,
              [](Rng& r, char* m) {
                  pp(m, 0x138, m + 0x200);
                  pp(m, 0x168, m + 0x4000);
                  pp(m, 0x130, m + 0x1000);
                  pp(m, 0x110, m + 0x3000);
                  for (int pl = 0; pl < 3; pl++) p32(m, 0xbc + 0x28 * pl, rnd(r, 4));
                  for (int k = 0; k < 10 * 16; k++)
                      p64(m, 0x1000 + 8 * k, rnd(r, 3) == 0 ? ~0ull - rnd(r, 4) : rnd(r, 64));
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { lista_codificados(m); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, char*, char*, i32, char*);
        auto f = reinterpret_cast<F>(va(0x140dc1c90));
        using G = void(MS*)(char*, char*, i32, char*);
        auto g = reinterpret_cast<G>(va(0x140dc1e60));
        i32 st = 0;
        u32 od = 0;
        auto prep = [&](Rng& r, char* m) {
            st = static_cast<i32>(rnd(r, 65)) - 16;
            od = rnd(r, 4) == 0 ? 0x400 + rnd(r, 32) - 16 : 0x1000;  // às vezes sobrepõe a predição
            if (rnd(r, 2))
                for (int k = 0; k < 0x80; k += 2) p16(m, 0x1800 + k, static_cast<u16>(rnd(r, 601) - 300));
        };
        rodaG("media_dc1c90", N, seed, prep,
              [&](char* m) { f(m + od, m + 0x400, m + 0xa00, st, m + 0x1800); return u64{0}; },
              [&](char* m) { residuo_media(m + od, m + 0x400, m + 0xa00, st, m + 0x1800); return u64{0}; });
        rodaG("resid_dc1e60", N, seed, prep,
              [&](char* m) { g(m + od, m + 0x400, st, m + 0x1800); return u64{0}; },
              [&](char* m) { residuo(m + od, m + 0x400, st, m + 0x1800); return u64{0}; });
    }
    {
        using F = u64(MS*)(char*, char*, char*);
        auto f = reinterpret_cast<F>(va(0x140e28ea0));
        rodaG("acha_e28ea0", N, seed,
              [](Rng& r, char* m) {
                  const u64 n = 1ull << rnd(r, 4);
                  p64(m, 0, n);
                  pp(m, 8, rnd(r, 16) == 0 ? nullptr : m + 0x100);
                  for (int k = 0; k < 3; k++) p32(m, 0x58 + 4 * k, rnd(r, 2));
                  char* ant = nullptr;
                  for (int i = 0; i < 6; i++) {
                      char* no = m + 0x200 + 0x40 * i;
                      pp(no, 0, ant);
                      for (int k = 0; k < 3; k++) p32(no, 0x20 + 4 * k, rnd(r, 2));
                      ant = no;
                  }
                  for (u64 i = 0; i < n; i++)
                      pp(m, 0x100 + 8 * i, rnd(r, 6) == 0 ? nullptr : m + 0x200 + 0x40 * rnd(r, 6));
              },
              [&](char* m) { return f(m, m + 0x80, m + 0x40); },
              [&](char* m) { return acha_3u32(m, m + 0x80, m + 0x40); });
    }
    {
        using F = void(MS*)(char*, i32, i32);
        auto f = reinterpret_cast<F>(va(0x140e9ac60));
        i32 lin = 0, col = 0;
        rodaG("reduz_e9ac60", N, seed,
              [&](Rng& r, char* m) {
                  lin = static_cast<i32>(rnd(r, 4));
                  col = static_cast<i32>(rnd(r, 64));
                  for (int i = 0; i < 16; i++) pp(m, 0x48 + 8 * i, m + 0x800 + rnd(r, 0x1000));
              },
              [&](char* m) { f(m, lin, col); return u64{0}; },
              [&](char* m) { reduz_2x2(m, lin, col); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, i32);
        auto f = reinterpret_cast<F>(va(0x140e9b730));
        i32 c = 0;
        rodaG("quant_e9b730", N, seed,
              [&](Rng& r, char* m) {
                  c = static_cast<i32>(rnd(r, 5)) - 2;
                  for (int k = 0x24c; k < 0x44c; k += 4)
                      p32(m, k, rnd(r, 16) == 0 ? 0u - (2 + rnd(r, 50)) : 1 + rnd(r, 255));
                  if (rnd(r, 4) != 0)
                      for (int k = 0xcc; k < 0x1cc; k += 4) p32(m, k, rnd(r, 4097) - 2048);
              },
              [&](char* m) { f(m, c); return u64{0}; },
              [&](char* m) { quantiza(m, c); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, i32);
        auto f = reinterpret_cast<F>(va(0x140e99740));
        i32 n = 0;
        rodaG("huff_e99740", N / 2, seed,
              [&](Rng& r, char* m) {
                  n = static_cast<i32>(rnd(r, 40));
                  u32 k = 1 + rnd(r, 4);
                  const u32 passo = 1 + rnd(r, 40);
                  for (int i = 0; i < 48; i++) {
                      p32(m, 8 * i, k);
                      k += rnd(r, passo);
                      if (passo > 20) k += k / 2;  // árvores profundas
                      if (k > 0x1000000) k = 0x1000000;
                  }
              },
              [&](char* m) { f(m, n); return u64{0}; },
              [&](char* m) { comprimentos_min(m, n); return u64{0}; });
    }
    {
        auto f = reinterpret_cast<V1>(va(0x140ea2750));
        rodaG("scan_ea2750", N, seed,
              [](Rng& r, char* m) {
                  const u32 n = 1 + rnd(r, 4);
                  p32(m, 0x1cc, n);
                  for (int i = 0; i < 4; i++) {
                      p32(m, 0x1d0 + 4 * i, 1 + rnd(r, 4));
                      p32(m, 0x1e0 + 4 * i, 1 + rnd(r, 4));
                      p32(m, 0x234 + 4 * i, rnd(r, n));
                  }
                  p32(m, 0x230, rnd(r, 6) - 1);
                  if (gi32(m, 0x230) > 4) p32(m, 0x230, 1);
                  if (rnd(r, 2)) { p32(m, 0x108, rnd(r, 4096)); p32(m, 0x10c, rnd(r, 4096)); }
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { geometria_scan(m); return u64{0}; });
    }
    {
        using F = u64(MS*)(char*, i32);
        auto f = reinterpret_cast<F>(va(0x140f44130));
        i32 b = 0;
        rodaG("ogg_f44130", N, seed,
              [&](Rng& r, char* m) {
                  b = static_cast<i32>(rnd(r, 40)) - 3;
                  p32(m, 0, rnd(r, 16));
                  p32(m, 4, rnd(r, 8));
                  p32(m, 0x18, rnd(r, 20));
                  pp(m, 0x10, m + 0x100);
              },
              [&](char* m) { return f(m, b) & 0xffffffffu; },
              [&](char* m) { return le_bits_ogg(m, b); });
    }
}

void t_e98e90(u64 a_rcx) {  // 2 lacos de 4 iteracoes desenrolados
    const u64 v1 = a_rcx;
    const u64 v3 = a_rcx + 0x8ull;
    const u64 v4 = v3;
    const u64 v7 = L32(v3 + 0x8ull);
    const u64 v8 = static_cast<u64>(static_cast<u32>(v7));
    const u64 v9 = L32(v3 - 0x8ull);
    const u64 v10 = static_cast<u64>(static_cast<u32>(v9));
    const u64 v11 = L32(v3 - 0x4ull);
    const u64 v12 = static_cast<u64>(static_cast<u32>(v11));
    const u64 v13 = L32(v3);
    const u64 v14 = static_cast<u64>(static_cast<u32>(v13));
    const u64 v15 = L32(v3 + 0x4ull);
    const u64 v16 = static_cast<u64>(static_cast<u32>(v15));
    const u64 v17 = L32(v3 + 0xcull);
    const u64 v18 = static_cast<u64>(static_cast<u32>(v17));
    const u64 v19 = v4;
    const u64 v20 = L32(v19 + 0x10ull);
    const u64 v21 = static_cast<u64>(static_cast<u32>(v20));
    const u64 v22 = L32(v19 + 0x14ull);
    const u64 v23 = static_cast<u64>(static_cast<u32>(v22));
    const u64 v24 = static_cast<u64>(static_cast<u32>(v21 + v12 * 1));
    const u64 v25 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v12)) - static_cast<u64>(static_cast<u32>(v21))));
    const u64 v26 = static_cast<u64>(static_cast<u32>(v23 + v10 * 1));
    const u64 v27 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v10)) - static_cast<u64>(static_cast<u32>(v23))));
    const u64 v28 = static_cast<u64>(static_cast<u32>(v18 + v14 * 1));
    const u64 v29 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v14)) - static_cast<u64>(static_cast<u32>(v18))));
    const u64 v30 = static_cast<u64>(static_cast<u32>(v28 + v24 * 1));
    const u64 v31 = (v24 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v24)) - static_cast<u64>(static_cast<u16>(v28)) & 0xffffull);
    const u64 v32 = static_cast<u64>(static_cast<u32>(v8 + v16 * 1));
    const u64 v33 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v16)) - static_cast<u64>(static_cast<u32>(v8))));
    const u64 v34 = static_cast<u64>(static_cast<u32>(v32 + v26 * 1));
    const u64 v35 = (v26 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v26)) - static_cast<u64>(static_cast<u16>(v32)) & 0xffffull);
    const u64 v36 = static_cast<u64>(static_cast<u32>(v29 + v27 * 1));
    const u64 v37 = static_cast<u64>(static_cast<u32>(v35 + v31 * 1));
    const u64 v38 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v37)))));
    const u64 v39 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v38)) * 0x1151ull));
    const u64 v40 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v35)))))));
    const u64 v41 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v40)) * 0x187eull));
    const u64 v42 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v31)))))));
    const u64 v43 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v42)) * 0x3b21ull));
    const u64 v44 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v41)) + static_cast<u64>(static_cast<u32>(v39))));
    const u64 v45 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v39)) - static_cast<u64>(static_cast<u32>(v43))));
    const u64 v46 = static_cast<u64>(static_cast<u32>(v25 + v33 * 1));
    const u64 v47 = static_cast<u64>(static_cast<u32>(v46 + v36 * 1));
    const u64 v48 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v47)))));
    const u64 v49 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v48)) * 0x25a1ull));
    const u64 v50 = static_cast<u64>(static_cast<u32>(v27 + v33 * 1));
    const u64 v51 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v50)))));
    const u64 v52 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v51)) * 0xffffe333ull));
    const u64 v53 = static_cast<u64>(static_cast<u32>(v25 + v29 * 1));
    const u64 v54 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v53)))));
    const u64 v55 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v54)) * 0xffffadfdull));
    const u64 v56 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v46)))))));
    const u64 v57 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49))));
    const u64 v58 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v56)) * 0x3ec5ull));
    const u64 v59 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v36)))))));
    const u64 v60 = v4;
    const u64 v61 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v57)) - static_cast<u64>(static_cast<u32>(v58))));
    const u64 v62 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v59)) * 0xc7cull));
    const u64 v63 = static_cast<u64>(static_cast<u32>(v30 + v34 * 1));
    const u64 v64 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v34)) - static_cast<u64>(static_cast<u32>(v30))));
    const u64 v65 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v63)) << 2));
    S32(v60 - 0x8ull, static_cast<u64>(static_cast<u32>(v65)));
    const u64 v66 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v27)))))));
    const u64 v67 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v66)) * 0x300bull));
    const u64 v68 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v49)) - static_cast<u64>(static_cast<u32>(v62))));
    const u64 v69 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v64)) << 2));
    S32(v60 + 0x8ull, static_cast<u64>(static_cast<u32>(v69)));
    const u64 v70 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v67)) + 0x400ull));
    const u64 v71 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v70)) + static_cast<u64>(static_cast<u32>(v68))));
    const u64 v72 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v71)) + static_cast<u64>(static_cast<u32>(v52))));
    const u64 v73 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v72))) >> 11)));
    S32(v60 - 0x4ull, static_cast<u64>(static_cast<u32>(v73)));
    const u64 v74 = static_cast<u64>(static_cast<u32>(v44 + 0x400ull));
    const u64 v75 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v74))) >> 11)));
    S32(v60, static_cast<u64>(static_cast<u32>(v75)));
    const u64 v76 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v25)))))));
    const u64 v77 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v76)) * 0x6254ull));
    const u64 v78 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v77)) + 0x400ull));
    const u64 v79 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v78)) + static_cast<u64>(static_cast<u32>(v61))));
    const u64 v80 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v79)) + static_cast<u64>(static_cast<u32>(v55))));
    const u64 v81 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v80))) >> 11)));
    S32(v60 + 0x4ull, static_cast<u64>(static_cast<u32>(v81)));
    const u64 v82 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v29)))))));
    const u64 v83 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v82)) * 0x41b3ull));
    const u64 v84 = static_cast<u64>(static_cast<u32>(v55 + 0x400ull));
    const u64 v85 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v83)) + static_cast<u64>(static_cast<u32>(v68))));
    const u64 v86 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v84)) + static_cast<u64>(static_cast<u32>(v85))));
    const u64 v87 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v86))) >> 11)));
    S32(v60 + 0xcull, static_cast<u64>(static_cast<u32>(v87)));
    const u64 v88 = static_cast<u64>(static_cast<u32>(v45 + 0x400ull));
    const u64 v89 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v88))) >> 11)));
    const u64 v90 = L32(v60 + 0x28ull);
    const u64 v91 = static_cast<u64>(static_cast<u32>(v90));
    const u64 v92 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v61)) + 0x400ull));
    const u64 v93 = L32(v60 + 0x18ull);
    const u64 v94 = static_cast<u64>(static_cast<u32>(v93));
    const u64 v95 = L32(v60 + 0x1cull);
    const u64 v96 = static_cast<u64>(static_cast<u32>(v95));
    const u64 v97 = L32(v60 + 0x20ull);
    const u64 v98 = static_cast<u64>(static_cast<u32>(v97));
    S32(v60 + 0x10ull, static_cast<u64>(static_cast<u32>(v89)));
    const u64 v99 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v33)))))));
    const u64 v100 = L32(v60 + 0x24ull);
    const u64 v101 = static_cast<u64>(static_cast<u32>(v100));
    const u64 v102 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v99)) * 0x98eull));
    const u64 v103 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v102)) + static_cast<u64>(static_cast<u32>(v92))));
    const u64 v104 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v103)) + static_cast<u64>(static_cast<u32>(v52))));
    const u64 v105 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v104))) >> 11)));
    S32(v60 + 0x14ull, static_cast<u64>(static_cast<u32>(v105)));
    const u64 v106 = L32(v60 + 0x2cull);
    const u64 v107 = static_cast<u64>(static_cast<u32>(v106));
    const u64 v108 = v4;
    const u64 v109 = L32(v108 + 0x30ull);
    const u64 v110 = static_cast<u64>(static_cast<u32>(v109));
    const u64 v111 = L32(v108 + 0x34ull);
    const u64 v112 = static_cast<u64>(static_cast<u32>(v111));
    const u64 v113 = static_cast<u64>(static_cast<u32>(v110 + v96 * 1));
    const u64 v114 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v96)) - static_cast<u64>(static_cast<u32>(v110))));
    const u64 v115 = static_cast<u64>(static_cast<u32>(v112 + v94 * 1));
    const u64 v116 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v94)) - static_cast<u64>(static_cast<u32>(v112))));
    const u64 v117 = static_cast<u64>(static_cast<u32>(v107 + v98 * 1));
    const u64 v118 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v98)) - static_cast<u64>(static_cast<u32>(v107))));
    const u64 v119 = static_cast<u64>(static_cast<u32>(v117 + v113 * 1));
    const u64 v120 = (v113 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v113)) - static_cast<u64>(static_cast<u16>(v117)) & 0xffffull);
    const u64 v121 = static_cast<u64>(static_cast<u32>(v91 + v101 * 1));
    const u64 v122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v101)) - static_cast<u64>(static_cast<u32>(v91))));
    const u64 v123 = static_cast<u64>(static_cast<u32>(v121 + v115 * 1));
    const u64 v124 = (v115 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v115)) - static_cast<u64>(static_cast<u16>(v121)) & 0xffffull);
    const u64 v125 = static_cast<u64>(static_cast<u32>(v116 + v118 * 1));
    const u64 v126 = static_cast<u64>(static_cast<u32>(v124 + v120 * 1));
    const u64 v127 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v126)))));
    const u64 v128 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v127)) * 0x1151ull));
    const u64 v129 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v124)))))));
    const u64 v130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v129)) * 0x187eull));
    const u64 v131 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v120)))))));
    const u64 v132 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v131)) * 0x3b21ull));
    const u64 v133 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v130)) + static_cast<u64>(static_cast<u32>(v128))));
    const u64 v134 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v128)) - static_cast<u64>(static_cast<u32>(v132))));
    const u64 v135 = static_cast<u64>(static_cast<u32>(v114 + v122 * 1));
    const u64 v136 = static_cast<u64>(static_cast<u32>(v135 + v125 * 1));
    const u64 v137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v136)))));
    const u64 v138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v137)) * 0x25a1ull));
    const u64 v139 = static_cast<u64>(static_cast<u32>(v116 + v122 * 1));
    const u64 v140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v139)))));
    const u64 v141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v140)) * 0xffffe333ull));
    const u64 v142 = static_cast<u64>(static_cast<u32>(v114 + v118 * 1));
    const u64 v143 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v142)))));
    const u64 v144 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v143)) * 0xffffadfdull));
    const u64 v145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v135)))))));
    const u64 v146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138))));
    const u64 v147 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v145)) * 0x3ec5ull));
    const u64 v148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v125)))))));
    const u64 v149 = v4;
    const u64 v150 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v146)) - static_cast<u64>(static_cast<u32>(v147))));
    const u64 v151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v148)) * 0xc7cull));
    const u64 v152 = static_cast<u64>(static_cast<u32>(v119 + v123 * 1));
    const u64 v153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v123)) - static_cast<u64>(static_cast<u32>(v119))));
    const u64 v154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v152)) << 2));
    S32(v149 + 0x18ull, static_cast<u64>(static_cast<u32>(v154)));
    const u64 v155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v116)))))));
    const u64 v156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v138)) - static_cast<u64>(static_cast<u32>(v151))));
    const u64 v157 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v155)) * 0x300bull));
    const u64 v158 = static_cast<u64>(static_cast<u32>(v141 + 0x400ull));
    const u64 v159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v157)) + static_cast<u64>(static_cast<u32>(v156))));
    const u64 v160 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v158)) + static_cast<u64>(static_cast<u32>(v159))));
    const u64 v161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v160))) >> 11)));
    S32(v149 + 0x1cull, static_cast<u64>(static_cast<u32>(v161)));
    const u64 v162 = static_cast<u64>(static_cast<u32>(v133 + 0x400ull));
    const u64 v163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v162))) >> 11)));
    S32(v149 + 0x20ull, static_cast<u64>(static_cast<u32>(v163)));
    const u64 v164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v114)))))));
    const u64 v165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v164)) * 0x6254ull));
    const u64 v166 = static_cast<u64>(static_cast<u32>(v144 + 0x400ull));
    const u64 v167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v165)) + static_cast<u64>(static_cast<u32>(v150))));
    const u64 v168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v166)) + static_cast<u64>(static_cast<u32>(v167))));
    const u64 v169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v168))) >> 11)));
    const u64 v170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v153)) << 2));
    S32(v149 + 0x24ull, static_cast<u64>(static_cast<u32>(v169)));
    S32(v149 + 0x28ull, static_cast<u64>(static_cast<u32>(v170)));
    const u64 v171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v118)))))));
    const u64 v172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v171)) * 0x41b3ull));
    const u64 v173 = static_cast<u64>(static_cast<u32>(v144 + 0x400ull));
    const u64 v174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v172)) + static_cast<u64>(static_cast<u32>(v156))));
    const u64 v175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v173)) + static_cast<u64>(static_cast<u32>(v174))));
    const u64 v176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v175))) >> 11)));
    S32(v149 + 0x2cull, static_cast<u64>(static_cast<u32>(v176)));
    const u64 v177 = static_cast<u64>(static_cast<u32>(v134 + 0x400ull));
    const u64 v178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v177))) >> 11)));
    S32(v149 + 0x30ull, static_cast<u64>(static_cast<u32>(v178)));
    const u64 v179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v122)))))));
    const u64 v180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v179)) * 0x98eull));
    const u64 v181 = static_cast<u64>(static_cast<u32>(v141 + 0x400ull));
    const u64 v182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v180)) + static_cast<u64>(static_cast<u32>(v150))));
    const u64 v183 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v181)) + static_cast<u64>(static_cast<u32>(v182))));
    const u64 v184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v183))) >> 11)));
    S32(v149 + 0x34ull, static_cast<u64>(static_cast<u32>(v184)));
    const u64 v185 = v149 + 0x40ull;
    const u64 v187 = v185;
    const u64 v188 = L32(v185 + 0x8ull);
    const u64 v189 = static_cast<u64>(static_cast<u32>(v188));
    const u64 v190 = L32(v185 - 0x8ull);
    const u64 v191 = static_cast<u64>(static_cast<u32>(v190));
    const u64 v192 = L32(v185 - 0x4ull);
    const u64 v193 = static_cast<u64>(static_cast<u32>(v192));
    const u64 v194 = L32(v185);
    const u64 v195 = static_cast<u64>(static_cast<u32>(v194));
    const u64 v196 = L32(v185 + 0x4ull);
    const u64 v197 = static_cast<u64>(static_cast<u32>(v196));
    const u64 v198 = L32(v185 + 0xcull);
    const u64 v199 = static_cast<u64>(static_cast<u32>(v198));
    const u64 v200 = v187;
    const u64 v201 = L32(v200 + 0x10ull);
    const u64 v202 = static_cast<u64>(static_cast<u32>(v201));
    const u64 v203 = L32(v200 + 0x14ull);
    const u64 v204 = static_cast<u64>(static_cast<u32>(v203));
    const u64 v205 = static_cast<u64>(static_cast<u32>(v202 + v193 * 1));
    const u64 v206 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v193)) - static_cast<u64>(static_cast<u32>(v202))));
    const u64 v207 = static_cast<u64>(static_cast<u32>(v204 + v191 * 1));
    const u64 v208 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v191)) - static_cast<u64>(static_cast<u32>(v204))));
    const u64 v209 = static_cast<u64>(static_cast<u32>(v199 + v195 * 1));
    const u64 v210 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v195)) - static_cast<u64>(static_cast<u32>(v199))));
    const u64 v211 = static_cast<u64>(static_cast<u32>(v209 + v205 * 1));
    const u64 v212 = (v205 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v205)) - static_cast<u64>(static_cast<u16>(v209)) & 0xffffull);
    const u64 v213 = static_cast<u64>(static_cast<u32>(v189 + v197 * 1));
    const u64 v214 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v197)) - static_cast<u64>(static_cast<u32>(v189))));
    const u64 v215 = static_cast<u64>(static_cast<u32>(v213 + v207 * 1));
    const u64 v216 = (v207 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v207)) - static_cast<u64>(static_cast<u16>(v213)) & 0xffffull);
    const u64 v217 = static_cast<u64>(static_cast<u32>(v210 + v208 * 1));
    const u64 v218 = static_cast<u64>(static_cast<u32>(v216 + v212 * 1));
    const u64 v219 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v218)))));
    const u64 v220 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v219)) * 0x1151ull));
    const u64 v221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v216)))))));
    const u64 v222 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v221)) * 0x187eull));
    const u64 v223 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v212)))))));
    const u64 v224 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v223)) * 0x3b21ull));
    const u64 v225 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v222)) + static_cast<u64>(static_cast<u32>(v220))));
    const u64 v226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v220)) - static_cast<u64>(static_cast<u32>(v224))));
    const u64 v227 = static_cast<u64>(static_cast<u32>(v206 + v214 * 1));
    const u64 v228 = static_cast<u64>(static_cast<u32>(v227 + v217 * 1));
    const u64 v229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v228)))));
    const u64 v230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v229)) * 0x25a1ull));
    const u64 v231 = static_cast<u64>(static_cast<u32>(v208 + v214 * 1));
    const u64 v232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v231)))));
    const u64 v233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v232)) * 0xffffe333ull));
    const u64 v234 = static_cast<u64>(static_cast<u32>(v206 + v210 * 1));
    const u64 v235 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v234)))));
    const u64 v236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v235)) * 0xffffadfdull));
    const u64 v237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v227)))))));
    const u64 v238 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v230))));
    const u64 v239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v237)) * 0x3ec5ull));
    const u64 v240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v217)))))));
    const u64 v241 = v187;
    const u64 v242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v238)) - static_cast<u64>(static_cast<u32>(v239))));
    const u64 v243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v240)) * 0xc7cull));
    const u64 v244 = static_cast<u64>(static_cast<u32>(v211 + v215 * 1));
    const u64 v245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v215)) - static_cast<u64>(static_cast<u32>(v211))));
    const u64 v246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v244)) << 2));
    S32(v241 - 0x8ull, static_cast<u64>(static_cast<u32>(v246)));
    const u64 v247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v208)))))));
    const u64 v248 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v247)) * 0x300bull));
    const u64 v249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v230)) - static_cast<u64>(static_cast<u32>(v243))));
    const u64 v250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v245)) << 2));
    S32(v241 + 0x8ull, static_cast<u64>(static_cast<u32>(v250)));
    const u64 v251 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v248)) + 0x400ull));
    const u64 v252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v251)) + static_cast<u64>(static_cast<u32>(v249))));
    const u64 v253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v252)) + static_cast<u64>(static_cast<u32>(v233))));
    const u64 v254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v253))) >> 11)));
    S32(v241 - 0x4ull, static_cast<u64>(static_cast<u32>(v254)));
    const u64 v255 = static_cast<u64>(static_cast<u32>(v225 + 0x400ull));
    const u64 v256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v255))) >> 11)));
    S32(v241, static_cast<u64>(static_cast<u32>(v256)));
    const u64 v257 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v206)))))));
    const u64 v258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v257)) * 0x6254ull));
    const u64 v259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v258)) + 0x400ull));
    const u64 v260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v259)) + static_cast<u64>(static_cast<u32>(v242))));
    const u64 v261 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v260)) + static_cast<u64>(static_cast<u32>(v236))));
    const u64 v262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v261))) >> 11)));
    S32(v241 + 0x4ull, static_cast<u64>(static_cast<u32>(v262)));
    const u64 v263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v210)))))));
    const u64 v264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v263)) * 0x41b3ull));
    const u64 v265 = static_cast<u64>(static_cast<u32>(v236 + 0x400ull));
    const u64 v266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v264)) + static_cast<u64>(static_cast<u32>(v249))));
    const u64 v267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v265)) + static_cast<u64>(static_cast<u32>(v266))));
    const u64 v268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v267))) >> 11)));
    S32(v241 + 0xcull, static_cast<u64>(static_cast<u32>(v268)));
    const u64 v269 = static_cast<u64>(static_cast<u32>(v226 + 0x400ull));
    const u64 v270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v269))) >> 11)));
    const u64 v271 = L32(v241 + 0x28ull);
    const u64 v272 = static_cast<u64>(static_cast<u32>(v271));
    const u64 v273 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v242)) + 0x400ull));
    const u64 v274 = L32(v241 + 0x18ull);
    const u64 v275 = static_cast<u64>(static_cast<u32>(v274));
    const u64 v276 = L32(v241 + 0x1cull);
    const u64 v277 = static_cast<u64>(static_cast<u32>(v276));
    const u64 v278 = L32(v241 + 0x20ull);
    const u64 v279 = static_cast<u64>(static_cast<u32>(v278));
    S32(v241 + 0x10ull, static_cast<u64>(static_cast<u32>(v270)));
    const u64 v280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v214)))))));
    const u64 v281 = L32(v241 + 0x24ull);
    const u64 v282 = static_cast<u64>(static_cast<u32>(v281));
    const u64 v283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v280)) * 0x98eull));
    const u64 v284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v283)) + static_cast<u64>(static_cast<u32>(v273))));
    const u64 v285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v284)) + static_cast<u64>(static_cast<u32>(v233))));
    const u64 v286 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v285))) >> 11)));
    S32(v241 + 0x14ull, static_cast<u64>(static_cast<u32>(v286)));
    const u64 v287 = L32(v241 + 0x2cull);
    const u64 v288 = static_cast<u64>(static_cast<u32>(v287));
    const u64 v289 = v187;
    const u64 v290 = L32(v289 + 0x30ull);
    const u64 v291 = static_cast<u64>(static_cast<u32>(v290));
    const u64 v292 = L32(v289 + 0x34ull);
    const u64 v293 = static_cast<u64>(static_cast<u32>(v292));
    const u64 v294 = static_cast<u64>(static_cast<u32>(v291 + v277 * 1));
    const u64 v295 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v277)) - static_cast<u64>(static_cast<u32>(v291))));
    const u64 v296 = static_cast<u64>(static_cast<u32>(v293 + v275 * 1));
    const u64 v297 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v275)) - static_cast<u64>(static_cast<u32>(v293))));
    const u64 v298 = static_cast<u64>(static_cast<u32>(v288 + v279 * 1));
    const u64 v299 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v279)) - static_cast<u64>(static_cast<u32>(v288))));
    const u64 v300 = static_cast<u64>(static_cast<u32>(v298 + v294 * 1));
    const u64 v301 = (v294 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v294)) - static_cast<u64>(static_cast<u16>(v298)) & 0xffffull);
    const u64 v302 = static_cast<u64>(static_cast<u32>(v272 + v282 * 1));
    const u64 v303 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v282)) - static_cast<u64>(static_cast<u32>(v272))));
    const u64 v304 = static_cast<u64>(static_cast<u32>(v302 + v296 * 1));
    const u64 v305 = (v296 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v296)) - static_cast<u64>(static_cast<u16>(v302)) & 0xffffull);
    const u64 v306 = static_cast<u64>(static_cast<u32>(v297 + v299 * 1));
    const u64 v307 = static_cast<u64>(static_cast<u32>(v305 + v301 * 1));
    const u64 v308 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v307)))));
    const u64 v309 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v308)) * 0x1151ull));
    const u64 v310 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v305)))))));
    const u64 v311 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v310)) * 0x187eull));
    const u64 v312 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v301)))))));
    const u64 v313 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v312)) * 0x3b21ull));
    const u64 v314 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v311)) + static_cast<u64>(static_cast<u32>(v309))));
    const u64 v315 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v309)) - static_cast<u64>(static_cast<u32>(v313))));
    const u64 v316 = static_cast<u64>(static_cast<u32>(v295 + v303 * 1));
    const u64 v317 = static_cast<u64>(static_cast<u32>(v316 + v306 * 1));
    const u64 v318 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v317)))));
    const u64 v319 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v318)) * 0x25a1ull));
    const u64 v320 = static_cast<u64>(static_cast<u32>(v297 + v303 * 1));
    const u64 v321 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v320)))));
    const u64 v322 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v321)) * 0xffffe333ull));
    const u64 v323 = static_cast<u64>(static_cast<u32>(v295 + v299 * 1));
    const u64 v324 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v323)))));
    const u64 v325 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v324)) * 0xffffadfdull));
    const u64 v326 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v316)))))));
    const u64 v327 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v319))));
    const u64 v328 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v326)) * 0x3ec5ull));
    const u64 v329 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v306)))))));
    const u64 v330 = v187;
    const u64 v331 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v327)) - static_cast<u64>(static_cast<u32>(v328))));
    const u64 v332 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v329)) * 0xc7cull));
    const u64 v333 = static_cast<u64>(static_cast<u32>(v300 + v304 * 1));
    const u64 v334 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v304)) - static_cast<u64>(static_cast<u32>(v300))));
    const u64 v335 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v333)) << 2));
    S32(v330 + 0x18ull, static_cast<u64>(static_cast<u32>(v335)));
    const u64 v336 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v297)))))));
    const u64 v337 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v319)) - static_cast<u64>(static_cast<u32>(v332))));
    const u64 v338 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v336)) * 0x300bull));
    const u64 v339 = static_cast<u64>(static_cast<u32>(v322 + 0x400ull));
    const u64 v340 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v338)) + static_cast<u64>(static_cast<u32>(v337))));
    const u64 v341 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v339)) + static_cast<u64>(static_cast<u32>(v340))));
    const u64 v342 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v341))) >> 11)));
    S32(v330 + 0x1cull, static_cast<u64>(static_cast<u32>(v342)));
    const u64 v343 = static_cast<u64>(static_cast<u32>(v314 + 0x400ull));
    const u64 v344 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v343))) >> 11)));
    S32(v330 + 0x20ull, static_cast<u64>(static_cast<u32>(v344)));
    const u64 v345 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v295)))))));
    const u64 v346 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v345)) * 0x6254ull));
    const u64 v347 = static_cast<u64>(static_cast<u32>(v325 + 0x400ull));
    const u64 v348 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v346)) + static_cast<u64>(static_cast<u32>(v331))));
    const u64 v349 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v347)) + static_cast<u64>(static_cast<u32>(v348))));
    const u64 v350 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v349))) >> 11)));
    const u64 v351 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v334)) << 2));
    S32(v330 + 0x24ull, static_cast<u64>(static_cast<u32>(v350)));
    S32(v330 + 0x28ull, static_cast<u64>(static_cast<u32>(v351)));
    const u64 v352 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v299)))))));
    const u64 v353 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v352)) * 0x41b3ull));
    const u64 v354 = static_cast<u64>(static_cast<u32>(v325 + 0x400ull));
    const u64 v355 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v353)) + static_cast<u64>(static_cast<u32>(v337))));
    const u64 v356 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v354)) + static_cast<u64>(static_cast<u32>(v355))));
    const u64 v357 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v356))) >> 11)));
    S32(v330 + 0x2cull, static_cast<u64>(static_cast<u32>(v357)));
    const u64 v358 = static_cast<u64>(static_cast<u32>(v315 + 0x400ull));
    const u64 v359 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v358))) >> 11)));
    S32(v330 + 0x30ull, static_cast<u64>(static_cast<u32>(v359)));
    const u64 v360 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v303)))))));
    const u64 v361 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v360)) * 0x98eull));
    const u64 v362 = static_cast<u64>(static_cast<u32>(v322 + 0x400ull));
    const u64 v363 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v361)) + static_cast<u64>(static_cast<u32>(v331))));
    const u64 v364 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v362)) + static_cast<u64>(static_cast<u32>(v363))));
    const u64 v365 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v364))) >> 11)));
    S32(v330 + 0x34ull, static_cast<u64>(static_cast<u32>(v365)));
    const u64 v366 = v330 + 0x40ull;
    const u64 v368 = v366;
    const u64 v369 = L32(v366 + 0x8ull);
    const u64 v370 = static_cast<u64>(static_cast<u32>(v369));
    const u64 v371 = L32(v366 - 0x8ull);
    const u64 v372 = static_cast<u64>(static_cast<u32>(v371));
    const u64 v373 = L32(v366 - 0x4ull);
    const u64 v374 = static_cast<u64>(static_cast<u32>(v373));
    const u64 v375 = L32(v366);
    const u64 v376 = static_cast<u64>(static_cast<u32>(v375));
    const u64 v377 = L32(v366 + 0x4ull);
    const u64 v378 = static_cast<u64>(static_cast<u32>(v377));
    const u64 v379 = L32(v366 + 0xcull);
    const u64 v380 = static_cast<u64>(static_cast<u32>(v379));
    const u64 v381 = v368;
    const u64 v382 = L32(v381 + 0x10ull);
    const u64 v383 = static_cast<u64>(static_cast<u32>(v382));
    const u64 v384 = L32(v381 + 0x14ull);
    const u64 v385 = static_cast<u64>(static_cast<u32>(v384));
    const u64 v386 = static_cast<u64>(static_cast<u32>(v383 + v374 * 1));
    const u64 v387 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v374)) - static_cast<u64>(static_cast<u32>(v383))));
    const u64 v388 = static_cast<u64>(static_cast<u32>(v385 + v372 * 1));
    const u64 v389 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v372)) - static_cast<u64>(static_cast<u32>(v385))));
    const u64 v390 = static_cast<u64>(static_cast<u32>(v380 + v376 * 1));
    const u64 v391 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v376)) - static_cast<u64>(static_cast<u32>(v380))));
    const u64 v392 = static_cast<u64>(static_cast<u32>(v390 + v386 * 1));
    const u64 v393 = (v386 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v386)) - static_cast<u64>(static_cast<u16>(v390)) & 0xffffull);
    const u64 v394 = static_cast<u64>(static_cast<u32>(v370 + v378 * 1));
    const u64 v395 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v378)) - static_cast<u64>(static_cast<u32>(v370))));
    const u64 v396 = static_cast<u64>(static_cast<u32>(v394 + v388 * 1));
    const u64 v397 = (v388 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v388)) - static_cast<u64>(static_cast<u16>(v394)) & 0xffffull);
    const u64 v398 = static_cast<u64>(static_cast<u32>(v391 + v389 * 1));
    const u64 v399 = static_cast<u64>(static_cast<u32>(v397 + v393 * 1));
    const u64 v400 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v399)))));
    const u64 v401 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v400)) * 0x1151ull));
    const u64 v402 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v397)))))));
    const u64 v403 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v402)) * 0x187eull));
    const u64 v404 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v393)))))));
    const u64 v405 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v404)) * 0x3b21ull));
    const u64 v406 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v403)) + static_cast<u64>(static_cast<u32>(v401))));
    const u64 v407 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v401)) - static_cast<u64>(static_cast<u32>(v405))));
    const u64 v408 = static_cast<u64>(static_cast<u32>(v387 + v395 * 1));
    const u64 v409 = static_cast<u64>(static_cast<u32>(v408 + v398 * 1));
    const u64 v410 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v409)))));
    const u64 v411 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v410)) * 0x25a1ull));
    const u64 v412 = static_cast<u64>(static_cast<u32>(v389 + v395 * 1));
    const u64 v413 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v412)))));
    const u64 v414 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v413)) * 0xffffe333ull));
    const u64 v415 = static_cast<u64>(static_cast<u32>(v387 + v391 * 1));
    const u64 v416 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v415)))));
    const u64 v417 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v416)) * 0xffffadfdull));
    const u64 v418 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v408)))))));
    const u64 v419 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v411))));
    const u64 v420 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v418)) * 0x3ec5ull));
    const u64 v421 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v398)))))));
    const u64 v422 = v368;
    const u64 v423 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v419)) - static_cast<u64>(static_cast<u32>(v420))));
    const u64 v424 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v421)) * 0xc7cull));
    const u64 v425 = static_cast<u64>(static_cast<u32>(v392 + v396 * 1));
    const u64 v426 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v396)) - static_cast<u64>(static_cast<u32>(v392))));
    const u64 v427 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v425)) << 2));
    S32(v422 - 0x8ull, static_cast<u64>(static_cast<u32>(v427)));
    const u64 v428 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v389)))))));
    const u64 v429 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v428)) * 0x300bull));
    const u64 v430 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v411)) - static_cast<u64>(static_cast<u32>(v424))));
    const u64 v431 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v426)) << 2));
    S32(v422 + 0x8ull, static_cast<u64>(static_cast<u32>(v431)));
    const u64 v432 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v429)) + 0x400ull));
    const u64 v433 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v432)) + static_cast<u64>(static_cast<u32>(v430))));
    const u64 v434 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v433)) + static_cast<u64>(static_cast<u32>(v414))));
    const u64 v435 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v434))) >> 11)));
    S32(v422 - 0x4ull, static_cast<u64>(static_cast<u32>(v435)));
    const u64 v436 = static_cast<u64>(static_cast<u32>(v406 + 0x400ull));
    const u64 v437 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v436))) >> 11)));
    S32(v422, static_cast<u64>(static_cast<u32>(v437)));
    const u64 v438 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v387)))))));
    const u64 v439 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v438)) * 0x6254ull));
    const u64 v440 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v439)) + 0x400ull));
    const u64 v441 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v440)) + static_cast<u64>(static_cast<u32>(v423))));
    const u64 v442 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v441)) + static_cast<u64>(static_cast<u32>(v417))));
    const u64 v443 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v442))) >> 11)));
    S32(v422 + 0x4ull, static_cast<u64>(static_cast<u32>(v443)));
    const u64 v444 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v391)))))));
    const u64 v445 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v444)) * 0x41b3ull));
    const u64 v446 = static_cast<u64>(static_cast<u32>(v417 + 0x400ull));
    const u64 v447 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v445)) + static_cast<u64>(static_cast<u32>(v430))));
    const u64 v448 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v446)) + static_cast<u64>(static_cast<u32>(v447))));
    const u64 v449 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v448))) >> 11)));
    S32(v422 + 0xcull, static_cast<u64>(static_cast<u32>(v449)));
    const u64 v450 = static_cast<u64>(static_cast<u32>(v407 + 0x400ull));
    const u64 v451 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v450))) >> 11)));
    const u64 v452 = L32(v422 + 0x28ull);
    const u64 v453 = static_cast<u64>(static_cast<u32>(v452));
    const u64 v454 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v423)) + 0x400ull));
    const u64 v455 = L32(v422 + 0x18ull);
    const u64 v456 = static_cast<u64>(static_cast<u32>(v455));
    const u64 v457 = L32(v422 + 0x1cull);
    const u64 v458 = static_cast<u64>(static_cast<u32>(v457));
    const u64 v459 = L32(v422 + 0x20ull);
    const u64 v460 = static_cast<u64>(static_cast<u32>(v459));
    S32(v422 + 0x10ull, static_cast<u64>(static_cast<u32>(v451)));
    const u64 v461 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v395)))))));
    const u64 v462 = L32(v422 + 0x24ull);
    const u64 v463 = static_cast<u64>(static_cast<u32>(v462));
    const u64 v464 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v461)) * 0x98eull));
    const u64 v465 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v464)) + static_cast<u64>(static_cast<u32>(v454))));
    const u64 v466 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v465)) + static_cast<u64>(static_cast<u32>(v414))));
    const u64 v467 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v466))) >> 11)));
    S32(v422 + 0x14ull, static_cast<u64>(static_cast<u32>(v467)));
    const u64 v468 = L32(v422 + 0x2cull);
    const u64 v469 = static_cast<u64>(static_cast<u32>(v468));
    const u64 v470 = v368;
    const u64 v471 = L32(v470 + 0x30ull);
    const u64 v472 = static_cast<u64>(static_cast<u32>(v471));
    const u64 v473 = L32(v470 + 0x34ull);
    const u64 v474 = static_cast<u64>(static_cast<u32>(v473));
    const u64 v475 = static_cast<u64>(static_cast<u32>(v472 + v458 * 1));
    const u64 v476 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v458)) - static_cast<u64>(static_cast<u32>(v472))));
    const u64 v477 = static_cast<u64>(static_cast<u32>(v474 + v456 * 1));
    const u64 v478 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v456)) - static_cast<u64>(static_cast<u32>(v474))));
    const u64 v479 = static_cast<u64>(static_cast<u32>(v469 + v460 * 1));
    const u64 v480 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v460)) - static_cast<u64>(static_cast<u32>(v469))));
    const u64 v481 = static_cast<u64>(static_cast<u32>(v479 + v475 * 1));
    const u64 v482 = (v475 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v475)) - static_cast<u64>(static_cast<u16>(v479)) & 0xffffull);
    const u64 v483 = static_cast<u64>(static_cast<u32>(v453 + v463 * 1));
    const u64 v484 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v463)) - static_cast<u64>(static_cast<u32>(v453))));
    const u64 v485 = static_cast<u64>(static_cast<u32>(v483 + v477 * 1));
    const u64 v486 = (v477 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v477)) - static_cast<u64>(static_cast<u16>(v483)) & 0xffffull);
    const u64 v487 = static_cast<u64>(static_cast<u32>(v478 + v480 * 1));
    const u64 v488 = static_cast<u64>(static_cast<u32>(v486 + v482 * 1));
    const u64 v489 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v488)))));
    const u64 v490 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v489)) * 0x1151ull));
    const u64 v491 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v486)))))));
    const u64 v492 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v491)) * 0x187eull));
    const u64 v493 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v482)))))));
    const u64 v494 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v493)) * 0x3b21ull));
    const u64 v495 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v492)) + static_cast<u64>(static_cast<u32>(v490))));
    const u64 v496 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v490)) - static_cast<u64>(static_cast<u32>(v494))));
    const u64 v497 = static_cast<u64>(static_cast<u32>(v476 + v484 * 1));
    const u64 v498 = static_cast<u64>(static_cast<u32>(v497 + v487 * 1));
    const u64 v499 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v498)))));
    const u64 v500 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v499)) * 0x25a1ull));
    const u64 v501 = static_cast<u64>(static_cast<u32>(v478 + v484 * 1));
    const u64 v502 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v501)))));
    const u64 v503 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v502)) * 0xffffe333ull));
    const u64 v504 = static_cast<u64>(static_cast<u32>(v476 + v480 * 1));
    const u64 v505 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v504)))));
    const u64 v506 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v505)) * 0xffffadfdull));
    const u64 v507 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v497)))))));
    const u64 v508 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v500))));
    const u64 v509 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v507)) * 0x3ec5ull));
    const u64 v510 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v487)))))));
    const u64 v511 = v368;
    const u64 v512 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v508)) - static_cast<u64>(static_cast<u32>(v509))));
    const u64 v513 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v510)) * 0xc7cull));
    const u64 v514 = static_cast<u64>(static_cast<u32>(v481 + v485 * 1));
    const u64 v515 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v485)) - static_cast<u64>(static_cast<u32>(v481))));
    const u64 v516 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v514)) << 2));
    S32(v511 + 0x18ull, static_cast<u64>(static_cast<u32>(v516)));
    const u64 v517 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v478)))))));
    const u64 v518 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v500)) - static_cast<u64>(static_cast<u32>(v513))));
    const u64 v519 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v517)) * 0x300bull));
    const u64 v520 = static_cast<u64>(static_cast<u32>(v503 + 0x400ull));
    const u64 v521 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v519)) + static_cast<u64>(static_cast<u32>(v518))));
    const u64 v522 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v520)) + static_cast<u64>(static_cast<u32>(v521))));
    const u64 v523 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v522))) >> 11)));
    S32(v511 + 0x1cull, static_cast<u64>(static_cast<u32>(v523)));
    const u64 v524 = static_cast<u64>(static_cast<u32>(v495 + 0x400ull));
    const u64 v525 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v524))) >> 11)));
    S32(v511 + 0x20ull, static_cast<u64>(static_cast<u32>(v525)));
    const u64 v526 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v476)))))));
    const u64 v527 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v526)) * 0x6254ull));
    const u64 v528 = static_cast<u64>(static_cast<u32>(v506 + 0x400ull));
    const u64 v529 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v527)) + static_cast<u64>(static_cast<u32>(v512))));
    const u64 v530 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v528)) + static_cast<u64>(static_cast<u32>(v529))));
    const u64 v531 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v530))) >> 11)));
    const u64 v532 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v515)) << 2));
    S32(v511 + 0x24ull, static_cast<u64>(static_cast<u32>(v531)));
    S32(v511 + 0x28ull, static_cast<u64>(static_cast<u32>(v532)));
    const u64 v533 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v480)))))));
    const u64 v534 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v533)) * 0x41b3ull));
    const u64 v535 = static_cast<u64>(static_cast<u32>(v506 + 0x400ull));
    const u64 v536 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v534)) + static_cast<u64>(static_cast<u32>(v518))));
    const u64 v537 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v535)) + static_cast<u64>(static_cast<u32>(v536))));
    const u64 v538 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v537))) >> 11)));
    S32(v511 + 0x2cull, static_cast<u64>(static_cast<u32>(v538)));
    const u64 v539 = static_cast<u64>(static_cast<u32>(v496 + 0x400ull));
    const u64 v540 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v539))) >> 11)));
    S32(v511 + 0x30ull, static_cast<u64>(static_cast<u32>(v540)));
    const u64 v541 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v484)))))));
    const u64 v542 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v541)) * 0x98eull));
    const u64 v543 = static_cast<u64>(static_cast<u32>(v503 + 0x400ull));
    const u64 v544 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v542)) + static_cast<u64>(static_cast<u32>(v512))));
    const u64 v545 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v543)) + static_cast<u64>(static_cast<u32>(v544))));
    const u64 v546 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v545))) >> 11)));
    S32(v511 + 0x34ull, static_cast<u64>(static_cast<u32>(v546)));
    const u64 v547 = v511 + 0x40ull;
    const u64 v549 = v547;
    const u64 v550 = L32(v547 + 0x8ull);
    const u64 v551 = static_cast<u64>(static_cast<u32>(v550));
    const u64 v552 = L32(v547 - 0x8ull);
    const u64 v553 = static_cast<u64>(static_cast<u32>(v552));
    const u64 v554 = L32(v547 - 0x4ull);
    const u64 v555 = static_cast<u64>(static_cast<u32>(v554));
    const u64 v556 = L32(v547);
    const u64 v557 = static_cast<u64>(static_cast<u32>(v556));
    const u64 v558 = L32(v547 + 0x4ull);
    const u64 v559 = static_cast<u64>(static_cast<u32>(v558));
    const u64 v560 = L32(v547 + 0xcull);
    const u64 v561 = static_cast<u64>(static_cast<u32>(v560));
    const u64 v562 = v549;
    const u64 v563 = L32(v562 + 0x10ull);
    const u64 v564 = static_cast<u64>(static_cast<u32>(v563));
    const u64 v565 = L32(v562 + 0x14ull);
    const u64 v566 = static_cast<u64>(static_cast<u32>(v565));
    const u64 v567 = static_cast<u64>(static_cast<u32>(v564 + v555 * 1));
    const u64 v568 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v555)) - static_cast<u64>(static_cast<u32>(v564))));
    const u64 v569 = static_cast<u64>(static_cast<u32>(v566 + v553 * 1));
    const u64 v570 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v553)) - static_cast<u64>(static_cast<u32>(v566))));
    const u64 v571 = static_cast<u64>(static_cast<u32>(v561 + v557 * 1));
    const u64 v572 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v557)) - static_cast<u64>(static_cast<u32>(v561))));
    const u64 v573 = static_cast<u64>(static_cast<u32>(v571 + v567 * 1));
    const u64 v574 = (v567 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v567)) - static_cast<u64>(static_cast<u16>(v571)) & 0xffffull);
    const u64 v575 = static_cast<u64>(static_cast<u32>(v551 + v559 * 1));
    const u64 v576 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v559)) - static_cast<u64>(static_cast<u32>(v551))));
    const u64 v577 = static_cast<u64>(static_cast<u32>(v575 + v569 * 1));
    const u64 v578 = (v569 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v569)) - static_cast<u64>(static_cast<u16>(v575)) & 0xffffull);
    const u64 v579 = static_cast<u64>(static_cast<u32>(v572 + v570 * 1));
    const u64 v580 = static_cast<u64>(static_cast<u32>(v578 + v574 * 1));
    const u64 v581 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v580)))));
    const u64 v582 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v581)) * 0x1151ull));
    const u64 v583 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v578)))))));
    const u64 v584 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v583)) * 0x187eull));
    const u64 v585 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v574)))))));
    const u64 v586 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v585)) * 0x3b21ull));
    const u64 v587 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v584)) + static_cast<u64>(static_cast<u32>(v582))));
    const u64 v588 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v582)) - static_cast<u64>(static_cast<u32>(v586))));
    const u64 v589 = static_cast<u64>(static_cast<u32>(v568 + v576 * 1));
    const u64 v590 = static_cast<u64>(static_cast<u32>(v589 + v579 * 1));
    const u64 v591 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v590)))));
    const u64 v592 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v591)) * 0x25a1ull));
    const u64 v593 = static_cast<u64>(static_cast<u32>(v570 + v576 * 1));
    const u64 v594 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v593)))));
    const u64 v595 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v594)) * 0xffffe333ull));
    const u64 v596 = static_cast<u64>(static_cast<u32>(v568 + v572 * 1));
    const u64 v597 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v596)))));
    const u64 v598 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v597)) * 0xffffadfdull));
    const u64 v599 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v589)))))));
    const u64 v600 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v592))));
    const u64 v601 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v599)) * 0x3ec5ull));
    const u64 v602 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v579)))))));
    const u64 v603 = v549;
    const u64 v604 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v600)) - static_cast<u64>(static_cast<u32>(v601))));
    const u64 v605 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v602)) * 0xc7cull));
    const u64 v606 = static_cast<u64>(static_cast<u32>(v573 + v577 * 1));
    const u64 v607 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v577)) - static_cast<u64>(static_cast<u32>(v573))));
    const u64 v608 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v606)) << 2));
    S32(v603 - 0x8ull, static_cast<u64>(static_cast<u32>(v608)));
    const u64 v609 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v570)))))));
    const u64 v610 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v609)) * 0x300bull));
    const u64 v611 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v592)) - static_cast<u64>(static_cast<u32>(v605))));
    const u64 v612 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v607)) << 2));
    S32(v603 + 0x8ull, static_cast<u64>(static_cast<u32>(v612)));
    const u64 v613 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v610)) + 0x400ull));
    const u64 v614 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v613)) + static_cast<u64>(static_cast<u32>(v611))));
    const u64 v615 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v614)) + static_cast<u64>(static_cast<u32>(v595))));
    const u64 v616 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v615))) >> 11)));
    S32(v603 - 0x4ull, static_cast<u64>(static_cast<u32>(v616)));
    const u64 v617 = static_cast<u64>(static_cast<u32>(v587 + 0x400ull));
    const u64 v618 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v617))) >> 11)));
    S32(v603, static_cast<u64>(static_cast<u32>(v618)));
    const u64 v619 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v568)))))));
    const u64 v620 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v619)) * 0x6254ull));
    const u64 v621 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v620)) + 0x400ull));
    const u64 v622 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v621)) + static_cast<u64>(static_cast<u32>(v604))));
    const u64 v623 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v622)) + static_cast<u64>(static_cast<u32>(v598))));
    const u64 v624 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v623))) >> 11)));
    S32(v603 + 0x4ull, static_cast<u64>(static_cast<u32>(v624)));
    const u64 v625 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v572)))))));
    const u64 v626 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v625)) * 0x41b3ull));
    const u64 v627 = static_cast<u64>(static_cast<u32>(v598 + 0x400ull));
    const u64 v628 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v626)) + static_cast<u64>(static_cast<u32>(v611))));
    const u64 v629 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v627)) + static_cast<u64>(static_cast<u32>(v628))));
    const u64 v630 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v629))) >> 11)));
    S32(v603 + 0xcull, static_cast<u64>(static_cast<u32>(v630)));
    const u64 v631 = static_cast<u64>(static_cast<u32>(v588 + 0x400ull));
    const u64 v632 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v631))) >> 11)));
    const u64 v633 = L32(v603 + 0x28ull);
    const u64 v634 = static_cast<u64>(static_cast<u32>(v633));
    const u64 v635 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v604)) + 0x400ull));
    const u64 v636 = L32(v603 + 0x18ull);
    const u64 v637 = static_cast<u64>(static_cast<u32>(v636));
    const u64 v638 = L32(v603 + 0x1cull);
    const u64 v639 = static_cast<u64>(static_cast<u32>(v638));
    const u64 v640 = L32(v603 + 0x20ull);
    const u64 v641 = static_cast<u64>(static_cast<u32>(v640));
    S32(v603 + 0x10ull, static_cast<u64>(static_cast<u32>(v632)));
    const u64 v642 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v576)))))));
    const u64 v643 = L32(v603 + 0x24ull);
    const u64 v644 = static_cast<u64>(static_cast<u32>(v643));
    const u64 v645 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v642)) * 0x98eull));
    const u64 v646 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v645)) + static_cast<u64>(static_cast<u32>(v635))));
    const u64 v647 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v646)) + static_cast<u64>(static_cast<u32>(v595))));
    const u64 v648 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v647))) >> 11)));
    S32(v603 + 0x14ull, static_cast<u64>(static_cast<u32>(v648)));
    const u64 v649 = L32(v603 + 0x2cull);
    const u64 v650 = static_cast<u64>(static_cast<u32>(v649));
    const u64 v651 = v549;
    const u64 v652 = L32(v651 + 0x30ull);
    const u64 v653 = static_cast<u64>(static_cast<u32>(v652));
    const u64 v654 = L32(v651 + 0x34ull);
    const u64 v655 = static_cast<u64>(static_cast<u32>(v654));
    const u64 v656 = static_cast<u64>(static_cast<u32>(v653 + v639 * 1));
    const u64 v657 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v639)) - static_cast<u64>(static_cast<u32>(v653))));
    const u64 v658 = static_cast<u64>(static_cast<u32>(v655 + v637 * 1));
    const u64 v659 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v637)) - static_cast<u64>(static_cast<u32>(v655))));
    const u64 v660 = static_cast<u64>(static_cast<u32>(v650 + v641 * 1));
    const u64 v661 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v641)) - static_cast<u64>(static_cast<u32>(v650))));
    const u64 v662 = static_cast<u64>(static_cast<u32>(v660 + v656 * 1));
    const u64 v663 = (v656 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v656)) - static_cast<u64>(static_cast<u16>(v660)) & 0xffffull);
    const u64 v664 = static_cast<u64>(static_cast<u32>(v634 + v644 * 1));
    const u64 v665 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v644)) - static_cast<u64>(static_cast<u32>(v634))));
    const u64 v666 = static_cast<u64>(static_cast<u32>(v664 + v658 * 1));
    const u64 v667 = (v658 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v658)) - static_cast<u64>(static_cast<u16>(v664)) & 0xffffull);
    const u64 v668 = static_cast<u64>(static_cast<u32>(v659 + v661 * 1));
    const u64 v669 = static_cast<u64>(static_cast<u32>(v667 + v663 * 1));
    const u64 v670 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v669)))));
    const u64 v671 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v670)) * 0x1151ull));
    const u64 v672 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v667)))))));
    const u64 v673 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v672)) * 0x187eull));
    const u64 v674 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v663)))))));
    const u64 v675 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v674)) * 0x3b21ull));
    const u64 v676 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v673)) + static_cast<u64>(static_cast<u32>(v671))));
    const u64 v677 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v671)) - static_cast<u64>(static_cast<u32>(v675))));
    const u64 v678 = static_cast<u64>(static_cast<u32>(v657 + v665 * 1));
    const u64 v679 = static_cast<u64>(static_cast<u32>(v678 + v668 * 1));
    const u64 v680 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v679)))));
    const u64 v681 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v680)) * 0x25a1ull));
    const u64 v682 = static_cast<u64>(static_cast<u32>(v659 + v665 * 1));
    const u64 v683 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v682)))));
    const u64 v684 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v683)) * 0xffffe333ull));
    const u64 v685 = static_cast<u64>(static_cast<u32>(v657 + v661 * 1));
    const u64 v686 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v685)))));
    const u64 v687 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v686)) * 0xffffadfdull));
    const u64 v688 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v678)))))));
    const u64 v689 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v681))));
    const u64 v690 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v688)) * 0x3ec5ull));
    const u64 v691 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v668)))))));
    const u64 v692 = v549;
    const u64 v693 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v689)) - static_cast<u64>(static_cast<u32>(v690))));
    const u64 v694 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v691)) * 0xc7cull));
    const u64 v695 = static_cast<u64>(static_cast<u32>(v662 + v666 * 1));
    const u64 v696 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v666)) - static_cast<u64>(static_cast<u32>(v662))));
    const u64 v697 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v695)) << 2));
    S32(v692 + 0x18ull, static_cast<u64>(static_cast<u32>(v697)));
    const u64 v698 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v659)))))));
    const u64 v699 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v681)) - static_cast<u64>(static_cast<u32>(v694))));
    const u64 v700 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v698)) * 0x300bull));
    const u64 v701 = static_cast<u64>(static_cast<u32>(v684 + 0x400ull));
    const u64 v702 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v700)) + static_cast<u64>(static_cast<u32>(v699))));
    const u64 v703 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v701)) + static_cast<u64>(static_cast<u32>(v702))));
    const u64 v704 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v703))) >> 11)));
    S32(v692 + 0x1cull, static_cast<u64>(static_cast<u32>(v704)));
    const u64 v705 = static_cast<u64>(static_cast<u32>(v676 + 0x400ull));
    const u64 v706 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v705))) >> 11)));
    S32(v692 + 0x20ull, static_cast<u64>(static_cast<u32>(v706)));
    const u64 v707 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v657)))))));
    const u64 v708 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v707)) * 0x6254ull));
    const u64 v709 = static_cast<u64>(static_cast<u32>(v687 + 0x400ull));
    const u64 v710 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v708)) + static_cast<u64>(static_cast<u32>(v693))));
    const u64 v711 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v709)) + static_cast<u64>(static_cast<u32>(v710))));
    const u64 v712 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v711))) >> 11)));
    const u64 v713 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v696)) << 2));
    S32(v692 + 0x24ull, static_cast<u64>(static_cast<u32>(v712)));
    S32(v692 + 0x28ull, static_cast<u64>(static_cast<u32>(v713)));
    const u64 v714 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v661)))))));
    const u64 v715 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v714)) * 0x41b3ull));
    const u64 v716 = static_cast<u64>(static_cast<u32>(v687 + 0x400ull));
    const u64 v717 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v715)) + static_cast<u64>(static_cast<u32>(v699))));
    const u64 v718 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v716)) + static_cast<u64>(static_cast<u32>(v717))));
    const u64 v719 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v718))) >> 11)));
    S32(v692 + 0x2cull, static_cast<u64>(static_cast<u32>(v719)));
    const u64 v720 = static_cast<u64>(static_cast<u32>(v677 + 0x400ull));
    const u64 v721 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v720))) >> 11)));
    S32(v692 + 0x30ull, static_cast<u64>(static_cast<u32>(v721)));
    const u64 v722 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v665)))))));
    const u64 v723 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v722)) * 0x98eull));
    const u64 v724 = static_cast<u64>(static_cast<u32>(v684 + 0x400ull));
    const u64 v725 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v723)) + static_cast<u64>(static_cast<u32>(v693))));
    const u64 v726 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v724)) + static_cast<u64>(static_cast<u32>(v725))));
    const u64 v727 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v726))) >> 11)));
    S32(v692 + 0x34ull, static_cast<u64>(static_cast<u32>(v727)));
    const u64 v731 = v1;
    const u64 v732 = v731 + 0x40ull;
    const u64 v733 = v732;
    const u64 v734 = L32(v732 + 0x40ull);
    const u64 v735 = static_cast<u64>(static_cast<u32>(v734));
    const u64 v736 = L32(v732 - 0x40ull);
    const u64 v737 = static_cast<u64>(static_cast<u32>(v736));
    const u64 v738 = L32(v732 - 0x20ull);
    const u64 v739 = static_cast<u64>(static_cast<u32>(v738));
    const u64 v740 = L32(v732);
    const u64 v741 = static_cast<u64>(static_cast<u32>(v740));
    const u64 v742 = L32(v732 + 0x20ull);
    const u64 v743 = static_cast<u64>(static_cast<u32>(v742));
    const u64 v744 = L32(v732 + 0x60ull);
    const u64 v745 = static_cast<u64>(static_cast<u32>(v744));
    const u64 v746 = v733;
    const u64 v747 = L32(v746 + 0x80ull);
    const u64 v748 = static_cast<u64>(static_cast<u32>(v747));
    const u64 v749 = L32(v746 + 0xa0ull);
    const u64 v750 = static_cast<u64>(static_cast<u32>(v749));
    const u64 v751 = static_cast<u64>(static_cast<u32>(v748 + v739 * 1));
    const u64 v752 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v739)) - static_cast<u64>(static_cast<u32>(v748))));
    const u64 v753 = static_cast<u64>(static_cast<u32>(v750 + v737 * 1));
    const u64 v754 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v737)) - static_cast<u64>(static_cast<u32>(v750))));
    const u64 v755 = static_cast<u64>(static_cast<u32>(v745 + v741 * 1));
    const u64 v756 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v741)) - static_cast<u64>(static_cast<u32>(v745))));
    const u64 v757 = static_cast<u64>(static_cast<u32>(v755 + v751 * 1));
    const u64 v758 = (v751 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v751)) - static_cast<u64>(static_cast<u16>(v755)) & 0xffffull);
    const u64 v759 = static_cast<u64>(static_cast<u32>(v735 + v743 * 1));
    const u64 v760 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v743)) - static_cast<u64>(static_cast<u32>(v735))));
    const u64 v761 = static_cast<u64>(static_cast<u32>(v759 + v753 * 1));
    const u64 v762 = (v753 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v753)) - static_cast<u64>(static_cast<u16>(v759)) & 0xffffull);
    const u64 v763 = static_cast<u64>(static_cast<u32>(v754 + v756 * 1));
    const u64 v764 = static_cast<u64>(static_cast<u32>(v762 + v758 * 1));
    const u64 v765 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v764)))));
    const u64 v766 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v765)) * 0x1151ull));
    const u64 v767 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v762)))))));
    const u64 v768 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v767)) * 0x187eull));
    const u64 v769 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v758)))))));
    const u64 v770 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v769)) * 0x3b21ull));
    const u64 v771 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v768)) + static_cast<u64>(static_cast<u32>(v766))));
    const u64 v772 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v766)) - static_cast<u64>(static_cast<u32>(v770))));
    const u64 v773 = static_cast<u64>(static_cast<u32>(v752 + v760 * 1));
    const u64 v774 = static_cast<u64>(static_cast<u32>(v773 + v763 * 1));
    const u64 v775 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v774)))));
    const u64 v776 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v775)) * 0x25a1ull));
    const u64 v777 = static_cast<u64>(static_cast<u32>(v754 + v760 * 1));
    const u64 v778 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v777)))));
    const u64 v779 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v778)) * 0xffffe333ull));
    const u64 v780 = static_cast<u64>(static_cast<u32>(v752 + v756 * 1));
    const u64 v781 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v780)))));
    const u64 v782 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v781)) * 0xffffadfdull));
    const u64 v783 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v773)))))));
    const u64 v784 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v776))));
    const u64 v785 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v783)) * 0x3ec5ull));
    const u64 v786 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v763)))))));
    const u64 v787 = v733;
    const u64 v788 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v784)) - static_cast<u64>(static_cast<u32>(v785))));
    const u64 v789 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v786)) * 0xc7cull));
    const u64 v790 = static_cast<u64>(static_cast<u32>(v761 + 0x10ull));
    const u64 v791 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v761)) - static_cast<u64>(static_cast<u32>(v757))));
    const u64 v792 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v790)) + static_cast<u64>(static_cast<u32>(v757))));
    const u64 v793 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v791)) + 0x10ull));
    const u64 v794 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v792))) >> 5)));
    S32(v787 - 0x40ull, static_cast<u64>(static_cast<u32>(v794)));
    const u64 v795 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v776)) - static_cast<u64>(static_cast<u32>(v789))));
    const u64 v796 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v754)))))));
    const u64 v797 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v796)) * 0x300bull));
    const u64 v798 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v793))) >> 5)));
    S32(v787 + 0x40ull, static_cast<u64>(static_cast<u32>(v798)));
    const u64 v799 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v797)) + 0x20000ull));
    const u64 v800 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v799)) + static_cast<u64>(static_cast<u32>(v795))));
    const u64 v801 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v800)) + static_cast<u64>(static_cast<u32>(v779))));
    const u64 v802 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v801))) >> 18)));
    S32(v787 - 0x20ull, static_cast<u64>(static_cast<u32>(v802)));
    const u64 v803 = static_cast<u64>(static_cast<u32>(v771 + 0x20000ull));
    const u64 v804 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v803))) >> 18)));
    S32(v787, static_cast<u64>(static_cast<u32>(v804)));
    const u64 v805 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v752)))))));
    const u64 v806 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v805)) * 0x6254ull));
    const u64 v807 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v806)) + 0x20000ull));
    const u64 v808 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v807)) + static_cast<u64>(static_cast<u32>(v788))));
    const u64 v809 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v808)) + static_cast<u64>(static_cast<u32>(v782))));
    const u64 v810 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v809))) >> 18)));
    S32(v787 + 0x20ull, static_cast<u64>(static_cast<u32>(v810)));
    const u64 v811 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v756)))))));
    const u64 v812 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v811)) * 0x41b3ull));
    const u64 v813 = static_cast<u64>(static_cast<u32>(v782 + 0x20000ull));
    const u64 v814 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v812)) + static_cast<u64>(static_cast<u32>(v795))));
    const u64 v815 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v813)) + static_cast<u64>(static_cast<u32>(v814))));
    const u64 v816 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v815))) >> 18)));
    S32(v787 + 0x60ull, static_cast<u64>(static_cast<u32>(v816)));
    const u64 v817 = L32(v787 - 0x3cull);
    const u64 v818 = static_cast<u64>(static_cast<u32>(v817));
    const u64 v819 = static_cast<u64>(static_cast<u32>(v772 + 0x20000ull));
    const u64 v820 = L32(v787 - 0x1cull);
    const u64 v821 = static_cast<u64>(static_cast<u32>(v820));
    const u64 v822 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v788)) + 0x20000ull));
    const u64 v823 = L32(v787 + 0x4ull);
    const u64 v824 = static_cast<u64>(static_cast<u32>(v823));
    const u64 v825 = L32(v787 + 0x44ull);
    const u64 v826 = static_cast<u64>(static_cast<u32>(v825));
    const u64 v827 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v819))) >> 18)));
    S32(v787 + 0x80ull, static_cast<u64>(static_cast<u32>(v827)));
    const u64 v828 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v760)))))));
    const u64 v829 = L32(v787 + 0x24ull);
    const u64 v830 = static_cast<u64>(static_cast<u32>(v829));
    const u64 v831 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v828)) * 0x98eull));
    const u64 v832 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v831)) + static_cast<u64>(static_cast<u32>(v822))));
    const u64 v833 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v832)) + static_cast<u64>(static_cast<u32>(v779))));
    const u64 v834 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v833))) >> 18)));
    S32(v787 + 0xa0ull, static_cast<u64>(static_cast<u32>(v834)));
    const u64 v835 = L32(v787 + 0x64ull);
    const u64 v836 = static_cast<u64>(static_cast<u32>(v835));
    const u64 v837 = v733;
    const u64 v838 = L32(v837 + 0x84ull);
    const u64 v839 = static_cast<u64>(static_cast<u32>(v838));
    const u64 v840 = L32(v837 + 0xa4ull);
    const u64 v841 = static_cast<u64>(static_cast<u32>(v840));
    const u64 v842 = static_cast<u64>(static_cast<u32>(v839 + v821 * 1));
    const u64 v843 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v821)) - static_cast<u64>(static_cast<u32>(v839))));
    const u64 v844 = static_cast<u64>(static_cast<u32>(v841 + v818 * 1));
    const u64 v845 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v818)) - static_cast<u64>(static_cast<u32>(v841))));
    const u64 v846 = static_cast<u64>(static_cast<u32>(v836 + v824 * 1));
    const u64 v847 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v824)) - static_cast<u64>(static_cast<u32>(v836))));
    const u64 v848 = static_cast<u64>(static_cast<u32>(v846 + v842 * 1));
    const u64 v849 = (v842 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v842)) - static_cast<u64>(static_cast<u16>(v846)) & 0xffffull);
    const u64 v850 = static_cast<u64>(static_cast<u32>(v826 + v830 * 1));
    const u64 v851 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v830)) - static_cast<u64>(static_cast<u32>(v826))));
    const u64 v852 = static_cast<u64>(static_cast<u32>(v850 + v844 * 1));
    const u64 v853 = (v844 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v844)) - static_cast<u64>(static_cast<u16>(v850)) & 0xffffull);
    const u64 v854 = static_cast<u64>(static_cast<u32>(v845 + v847 * 1));
    const u64 v855 = static_cast<u64>(static_cast<u32>(v853 + v849 * 1));
    const u64 v856 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v855)))));
    const u64 v857 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v856)) * 0x1151ull));
    const u64 v858 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v853)))))));
    const u64 v859 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v858)) * 0x187eull));
    const u64 v860 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v849)))))));
    const u64 v861 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v860)) * 0x3b21ull));
    const u64 v862 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v859)) + static_cast<u64>(static_cast<u32>(v857))));
    const u64 v863 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v857)) - static_cast<u64>(static_cast<u32>(v861))));
    const u64 v864 = static_cast<u64>(static_cast<u32>(v843 + v851 * 1));
    const u64 v865 = static_cast<u64>(static_cast<u32>(v864 + v854 * 1));
    const u64 v866 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v865)))));
    const u64 v867 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v866)) * 0x25a1ull));
    const u64 v868 = static_cast<u64>(static_cast<u32>(v845 + v851 * 1));
    const u64 v869 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v868)))));
    const u64 v870 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v869)) * 0xffffe333ull));
    const u64 v871 = static_cast<u64>(static_cast<u32>(v843 + v847 * 1));
    const u64 v872 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v871)))));
    const u64 v873 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v872)) * 0xffffadfdull));
    const u64 v874 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v864)))))));
    const u64 v875 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v867))));
    const u64 v876 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v874)) * 0x3ec5ull));
    const u64 v877 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v854)))))));
    const u64 v878 = v733;
    const u64 v879 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v875)) - static_cast<u64>(static_cast<u32>(v876))));
    const u64 v880 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v877)) * 0xc7cull));
    const u64 v881 = static_cast<u64>(static_cast<u32>(v852 + 0x10ull));
    const u64 v882 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v881)) + static_cast<u64>(static_cast<u32>(v848))));
    const u64 v883 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v882))) >> 5)));
    S32(v878 - 0x3cull, static_cast<u64>(static_cast<u32>(v883)));
    const u64 v884 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v867)) - static_cast<u64>(static_cast<u32>(v880))));
    const u64 v885 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v845)))))));
    const u64 v886 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v885)) * 0x300bull));
    const u64 v887 = static_cast<u64>(static_cast<u32>(v870 + 0x20000ull));
    const u64 v888 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v886)) + static_cast<u64>(static_cast<u32>(v884))));
    const u64 v889 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v887)) + static_cast<u64>(static_cast<u32>(v888))));
    const u64 v890 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v889))) >> 18)));
    S32(v878 - 0x1cull, static_cast<u64>(static_cast<u32>(v890)));
    const u64 v891 = static_cast<u64>(static_cast<u32>(v862 + 0x20000ull));
    const u64 v892 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v891))) >> 18)));
    S32(v878 + 0x4ull, static_cast<u64>(static_cast<u32>(v892)));
    const u64 v893 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v843)))))));
    const u64 v894 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v893)) * 0x6254ull));
    const u64 v895 = static_cast<u64>(static_cast<u32>(v873 + 0x20000ull));
    const u64 v896 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v894)) + static_cast<u64>(static_cast<u32>(v879))));
    const u64 v897 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v895)) + static_cast<u64>(static_cast<u32>(v896))));
    const u64 v898 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v897))) >> 18)));
    S32(v878 + 0x24ull, static_cast<u64>(static_cast<u32>(v898)));
    const u64 v899 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v852)) - static_cast<u64>(static_cast<u32>(v848))));
    const u64 v900 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v847)))))));
    const u64 v901 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v899)) + 0x10ull));
    const u64 v902 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v900)) * 0x41b3ull));
    const u64 v903 = static_cast<u64>(static_cast<u32>(v873 + 0x20000ull));
    const u64 v904 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v901))) >> 5)));
    S32(v878 + 0x44ull, static_cast<u64>(static_cast<u32>(v904)));
    const u64 v905 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v902)) + static_cast<u64>(static_cast<u32>(v884))));
    const u64 v906 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v903)) + static_cast<u64>(static_cast<u32>(v905))));
    const u64 v907 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v906))) >> 18)));
    S32(v878 + 0x64ull, static_cast<u64>(static_cast<u32>(v907)));
    const u64 v908 = static_cast<u64>(static_cast<u32>(v863 + 0x20000ull));
    const u64 v909 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v908))) >> 18)));
    S32(v878 + 0x84ull, static_cast<u64>(static_cast<u32>(v909)));
    const u64 v910 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v851)))))));
    const u64 v911 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v910)) * 0x98eull));
    const u64 v912 = static_cast<u64>(static_cast<u32>(v870 + 0x20000ull));
    const u64 v913 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v911)) + static_cast<u64>(static_cast<u32>(v879))));
    const u64 v914 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v912)) + static_cast<u64>(static_cast<u32>(v913))));
    const u64 v915 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v914))) >> 18)));
    S32(v878 + 0xa4ull, static_cast<u64>(static_cast<u32>(v915)));
    const u64 v916 = v878 + 0x8ull;
    const u64 v918 = v916;
    const u64 v919 = L32(v916 + 0x40ull);
    const u64 v920 = static_cast<u64>(static_cast<u32>(v919));
    const u64 v921 = L32(v916 - 0x40ull);
    const u64 v922 = static_cast<u64>(static_cast<u32>(v921));
    const u64 v923 = L32(v916 - 0x20ull);
    const u64 v924 = static_cast<u64>(static_cast<u32>(v923));
    const u64 v925 = L32(v916);
    const u64 v926 = static_cast<u64>(static_cast<u32>(v925));
    const u64 v927 = L32(v916 + 0x20ull);
    const u64 v928 = static_cast<u64>(static_cast<u32>(v927));
    const u64 v929 = L32(v916 + 0x60ull);
    const u64 v930 = static_cast<u64>(static_cast<u32>(v929));
    const u64 v931 = v918;
    const u64 v932 = L32(v931 + 0x80ull);
    const u64 v933 = static_cast<u64>(static_cast<u32>(v932));
    const u64 v934 = L32(v931 + 0xa0ull);
    const u64 v935 = static_cast<u64>(static_cast<u32>(v934));
    const u64 v936 = static_cast<u64>(static_cast<u32>(v933 + v924 * 1));
    const u64 v937 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v924)) - static_cast<u64>(static_cast<u32>(v933))));
    const u64 v938 = static_cast<u64>(static_cast<u32>(v935 + v922 * 1));
    const u64 v939 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v922)) - static_cast<u64>(static_cast<u32>(v935))));
    const u64 v940 = static_cast<u64>(static_cast<u32>(v930 + v926 * 1));
    const u64 v941 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v926)) - static_cast<u64>(static_cast<u32>(v930))));
    const u64 v942 = static_cast<u64>(static_cast<u32>(v940 + v936 * 1));
    const u64 v943 = (v936 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v936)) - static_cast<u64>(static_cast<u16>(v940)) & 0xffffull);
    const u64 v944 = static_cast<u64>(static_cast<u32>(v920 + v928 * 1));
    const u64 v945 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v928)) - static_cast<u64>(static_cast<u32>(v920))));
    const u64 v946 = static_cast<u64>(static_cast<u32>(v944 + v938 * 1));
    const u64 v947 = (v938 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v938)) - static_cast<u64>(static_cast<u16>(v944)) & 0xffffull);
    const u64 v948 = static_cast<u64>(static_cast<u32>(v939 + v941 * 1));
    const u64 v949 = static_cast<u64>(static_cast<u32>(v947 + v943 * 1));
    const u64 v950 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v949)))));
    const u64 v951 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v950)) * 0x1151ull));
    const u64 v952 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v947)))))));
    const u64 v953 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v952)) * 0x187eull));
    const u64 v954 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v943)))))));
    const u64 v955 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v954)) * 0x3b21ull));
    const u64 v956 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v953)) + static_cast<u64>(static_cast<u32>(v951))));
    const u64 v957 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v951)) - static_cast<u64>(static_cast<u32>(v955))));
    const u64 v958 = static_cast<u64>(static_cast<u32>(v937 + v945 * 1));
    const u64 v959 = static_cast<u64>(static_cast<u32>(v958 + v948 * 1));
    const u64 v960 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v959)))));
    const u64 v961 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v960)) * 0x25a1ull));
    const u64 v962 = static_cast<u64>(static_cast<u32>(v939 + v945 * 1));
    const u64 v963 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v962)))));
    const u64 v964 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v963)) * 0xffffe333ull));
    const u64 v965 = static_cast<u64>(static_cast<u32>(v937 + v941 * 1));
    const u64 v966 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v965)))));
    const u64 v967 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v966)) * 0xffffadfdull));
    const u64 v968 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v958)))))));
    const u64 v969 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v961))));
    const u64 v970 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v968)) * 0x3ec5ull));
    const u64 v971 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v948)))))));
    const u64 v972 = v918;
    const u64 v973 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v969)) - static_cast<u64>(static_cast<u32>(v970))));
    const u64 v974 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v971)) * 0xc7cull));
    const u64 v975 = static_cast<u64>(static_cast<u32>(v946 + 0x10ull));
    const u64 v976 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v946)) - static_cast<u64>(static_cast<u32>(v942))));
    const u64 v977 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v975)) + static_cast<u64>(static_cast<u32>(v942))));
    const u64 v978 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v976)) + 0x10ull));
    const u64 v979 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v977))) >> 5)));
    S32(v972 - 0x40ull, static_cast<u64>(static_cast<u32>(v979)));
    const u64 v980 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v961)) - static_cast<u64>(static_cast<u32>(v974))));
    const u64 v981 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v939)))))));
    const u64 v982 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v981)) * 0x300bull));
    const u64 v983 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v978))) >> 5)));
    S32(v972 + 0x40ull, static_cast<u64>(static_cast<u32>(v983)));
    const u64 v984 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v982)) + 0x20000ull));
    const u64 v985 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v984)) + static_cast<u64>(static_cast<u32>(v980))));
    const u64 v986 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v985)) + static_cast<u64>(static_cast<u32>(v964))));
    const u64 v987 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v986))) >> 18)));
    S32(v972 - 0x20ull, static_cast<u64>(static_cast<u32>(v987)));
    const u64 v988 = static_cast<u64>(static_cast<u32>(v956 + 0x20000ull));
    const u64 v989 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v988))) >> 18)));
    S32(v972, static_cast<u64>(static_cast<u32>(v989)));
    const u64 v990 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v937)))))));
    const u64 v991 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v990)) * 0x6254ull));
    const u64 v992 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v991)) + 0x20000ull));
    const u64 v993 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v992)) + static_cast<u64>(static_cast<u32>(v973))));
    const u64 v994 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v993)) + static_cast<u64>(static_cast<u32>(v967))));
    const u64 v995 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v994))) >> 18)));
    S32(v972 + 0x20ull, static_cast<u64>(static_cast<u32>(v995)));
    const u64 v996 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v941)))))));
    const u64 v997 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v996)) * 0x41b3ull));
    const u64 v998 = static_cast<u64>(static_cast<u32>(v967 + 0x20000ull));
    const u64 v999 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v997)) + static_cast<u64>(static_cast<u32>(v980))));
    const u64 v1000 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v998)) + static_cast<u64>(static_cast<u32>(v999))));
    const u64 v1001 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1000))) >> 18)));
    S32(v972 + 0x60ull, static_cast<u64>(static_cast<u32>(v1001)));
    const u64 v1002 = L32(v972 - 0x3cull);
    const u64 v1003 = static_cast<u64>(static_cast<u32>(v1002));
    const u64 v1004 = static_cast<u64>(static_cast<u32>(v957 + 0x20000ull));
    const u64 v1005 = L32(v972 - 0x1cull);
    const u64 v1006 = static_cast<u64>(static_cast<u32>(v1005));
    const u64 v1007 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v973)) + 0x20000ull));
    const u64 v1008 = L32(v972 + 0x4ull);
    const u64 v1009 = static_cast<u64>(static_cast<u32>(v1008));
    const u64 v1010 = L32(v972 + 0x44ull);
    const u64 v1011 = static_cast<u64>(static_cast<u32>(v1010));
    const u64 v1012 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1004))) >> 18)));
    S32(v972 + 0x80ull, static_cast<u64>(static_cast<u32>(v1012)));
    const u64 v1013 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v945)))))));
    const u64 v1014 = L32(v972 + 0x24ull);
    const u64 v1015 = static_cast<u64>(static_cast<u32>(v1014));
    const u64 v1016 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1013)) * 0x98eull));
    const u64 v1017 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1016)) + static_cast<u64>(static_cast<u32>(v1007))));
    const u64 v1018 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1017)) + static_cast<u64>(static_cast<u32>(v964))));
    const u64 v1019 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1018))) >> 18)));
    S32(v972 + 0xa0ull, static_cast<u64>(static_cast<u32>(v1019)));
    const u64 v1020 = L32(v972 + 0x64ull);
    const u64 v1021 = static_cast<u64>(static_cast<u32>(v1020));
    const u64 v1022 = v918;
    const u64 v1023 = L32(v1022 + 0x84ull);
    const u64 v1024 = static_cast<u64>(static_cast<u32>(v1023));
    const u64 v1025 = L32(v1022 + 0xa4ull);
    const u64 v1026 = static_cast<u64>(static_cast<u32>(v1025));
    const u64 v1027 = static_cast<u64>(static_cast<u32>(v1024 + v1006 * 1));
    const u64 v1028 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1006)) - static_cast<u64>(static_cast<u32>(v1024))));
    const u64 v1029 = static_cast<u64>(static_cast<u32>(v1026 + v1003 * 1));
    const u64 v1030 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1003)) - static_cast<u64>(static_cast<u32>(v1026))));
    const u64 v1031 = static_cast<u64>(static_cast<u32>(v1021 + v1009 * 1));
    const u64 v1032 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1009)) - static_cast<u64>(static_cast<u32>(v1021))));
    const u64 v1033 = static_cast<u64>(static_cast<u32>(v1031 + v1027 * 1));
    const u64 v1034 = (v1027 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1027)) - static_cast<u64>(static_cast<u16>(v1031)) & 0xffffull);
    const u64 v1035 = static_cast<u64>(static_cast<u32>(v1011 + v1015 * 1));
    const u64 v1036 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1015)) - static_cast<u64>(static_cast<u32>(v1011))));
    const u64 v1037 = static_cast<u64>(static_cast<u32>(v1035 + v1029 * 1));
    const u64 v1038 = (v1029 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1029)) - static_cast<u64>(static_cast<u16>(v1035)) & 0xffffull);
    const u64 v1039 = static_cast<u64>(static_cast<u32>(v1030 + v1032 * 1));
    const u64 v1040 = static_cast<u64>(static_cast<u32>(v1038 + v1034 * 1));
    const u64 v1041 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1040)))));
    const u64 v1042 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1041)) * 0x1151ull));
    const u64 v1043 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1038)))))));
    const u64 v1044 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1043)) * 0x187eull));
    const u64 v1045 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1034)))))));
    const u64 v1046 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1045)) * 0x3b21ull));
    const u64 v1047 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1044)) + static_cast<u64>(static_cast<u32>(v1042))));
    const u64 v1048 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1042)) - static_cast<u64>(static_cast<u32>(v1046))));
    const u64 v1049 = static_cast<u64>(static_cast<u32>(v1028 + v1036 * 1));
    const u64 v1050 = static_cast<u64>(static_cast<u32>(v1049 + v1039 * 1));
    const u64 v1051 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1050)))));
    const u64 v1052 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1051)) * 0x25a1ull));
    const u64 v1053 = static_cast<u64>(static_cast<u32>(v1030 + v1036 * 1));
    const u64 v1054 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1053)))));
    const u64 v1055 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1054)) * 0xffffe333ull));
    const u64 v1056 = static_cast<u64>(static_cast<u32>(v1028 + v1032 * 1));
    const u64 v1057 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1056)))));
    const u64 v1058 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1057)) * 0xffffadfdull));
    const u64 v1059 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1049)))))));
    const u64 v1060 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1052))));
    const u64 v1061 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1059)) * 0x3ec5ull));
    const u64 v1062 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1039)))))));
    const u64 v1063 = v918;
    const u64 v1064 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1060)) - static_cast<u64>(static_cast<u32>(v1061))));
    const u64 v1065 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1062)) * 0xc7cull));
    const u64 v1066 = static_cast<u64>(static_cast<u32>(v1037 + 0x10ull));
    const u64 v1067 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1066)) + static_cast<u64>(static_cast<u32>(v1033))));
    const u64 v1068 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1067))) >> 5)));
    S32(v1063 - 0x3cull, static_cast<u64>(static_cast<u32>(v1068)));
    const u64 v1069 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1052)) - static_cast<u64>(static_cast<u32>(v1065))));
    const u64 v1070 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1030)))))));
    const u64 v1071 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1070)) * 0x300bull));
    const u64 v1072 = static_cast<u64>(static_cast<u32>(v1055 + 0x20000ull));
    const u64 v1073 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1071)) + static_cast<u64>(static_cast<u32>(v1069))));
    const u64 v1074 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1072)) + static_cast<u64>(static_cast<u32>(v1073))));
    const u64 v1075 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1074))) >> 18)));
    S32(v1063 - 0x1cull, static_cast<u64>(static_cast<u32>(v1075)));
    const u64 v1076 = static_cast<u64>(static_cast<u32>(v1047 + 0x20000ull));
    const u64 v1077 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1076))) >> 18)));
    S32(v1063 + 0x4ull, static_cast<u64>(static_cast<u32>(v1077)));
    const u64 v1078 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1028)))))));
    const u64 v1079 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1078)) * 0x6254ull));
    const u64 v1080 = static_cast<u64>(static_cast<u32>(v1058 + 0x20000ull));
    const u64 v1081 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1079)) + static_cast<u64>(static_cast<u32>(v1064))));
    const u64 v1082 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1080)) + static_cast<u64>(static_cast<u32>(v1081))));
    const u64 v1083 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1082))) >> 18)));
    S32(v1063 + 0x24ull, static_cast<u64>(static_cast<u32>(v1083)));
    const u64 v1084 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1037)) - static_cast<u64>(static_cast<u32>(v1033))));
    const u64 v1085 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1032)))))));
    const u64 v1086 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1084)) + 0x10ull));
    const u64 v1087 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1085)) * 0x41b3ull));
    const u64 v1088 = static_cast<u64>(static_cast<u32>(v1058 + 0x20000ull));
    const u64 v1089 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1086))) >> 5)));
    S32(v1063 + 0x44ull, static_cast<u64>(static_cast<u32>(v1089)));
    const u64 v1090 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1087)) + static_cast<u64>(static_cast<u32>(v1069))));
    const u64 v1091 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1088)) + static_cast<u64>(static_cast<u32>(v1090))));
    const u64 v1092 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1091))) >> 18)));
    S32(v1063 + 0x64ull, static_cast<u64>(static_cast<u32>(v1092)));
    const u64 v1093 = static_cast<u64>(static_cast<u32>(v1048 + 0x20000ull));
    const u64 v1094 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1093))) >> 18)));
    S32(v1063 + 0x84ull, static_cast<u64>(static_cast<u32>(v1094)));
    const u64 v1095 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1036)))))));
    const u64 v1096 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1095)) * 0x98eull));
    const u64 v1097 = static_cast<u64>(static_cast<u32>(v1055 + 0x20000ull));
    const u64 v1098 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1096)) + static_cast<u64>(static_cast<u32>(v1064))));
    const u64 v1099 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1097)) + static_cast<u64>(static_cast<u32>(v1098))));
    const u64 v1100 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1099))) >> 18)));
    S32(v1063 + 0xa4ull, static_cast<u64>(static_cast<u32>(v1100)));
    const u64 v1101 = v1063 + 0x8ull;
    const u64 v1103 = v1101;
    const u64 v1104 = L32(v1101 + 0x40ull);
    const u64 v1105 = static_cast<u64>(static_cast<u32>(v1104));
    const u64 v1106 = L32(v1101 - 0x40ull);
    const u64 v1107 = static_cast<u64>(static_cast<u32>(v1106));
    const u64 v1108 = L32(v1101 - 0x20ull);
    const u64 v1109 = static_cast<u64>(static_cast<u32>(v1108));
    const u64 v1110 = L32(v1101);
    const u64 v1111 = static_cast<u64>(static_cast<u32>(v1110));
    const u64 v1112 = L32(v1101 + 0x20ull);
    const u64 v1113 = static_cast<u64>(static_cast<u32>(v1112));
    const u64 v1114 = L32(v1101 + 0x60ull);
    const u64 v1115 = static_cast<u64>(static_cast<u32>(v1114));
    const u64 v1116 = v1103;
    const u64 v1117 = L32(v1116 + 0x80ull);
    const u64 v1118 = static_cast<u64>(static_cast<u32>(v1117));
    const u64 v1119 = L32(v1116 + 0xa0ull);
    const u64 v1120 = static_cast<u64>(static_cast<u32>(v1119));
    const u64 v1121 = static_cast<u64>(static_cast<u32>(v1118 + v1109 * 1));
    const u64 v1122 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1109)) - static_cast<u64>(static_cast<u32>(v1118))));
    const u64 v1123 = static_cast<u64>(static_cast<u32>(v1120 + v1107 * 1));
    const u64 v1124 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1107)) - static_cast<u64>(static_cast<u32>(v1120))));
    const u64 v1125 = static_cast<u64>(static_cast<u32>(v1115 + v1111 * 1));
    const u64 v1126 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1111)) - static_cast<u64>(static_cast<u32>(v1115))));
    const u64 v1127 = static_cast<u64>(static_cast<u32>(v1125 + v1121 * 1));
    const u64 v1128 = (v1121 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1121)) - static_cast<u64>(static_cast<u16>(v1125)) & 0xffffull);
    const u64 v1129 = static_cast<u64>(static_cast<u32>(v1105 + v1113 * 1));
    const u64 v1130 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1113)) - static_cast<u64>(static_cast<u32>(v1105))));
    const u64 v1131 = static_cast<u64>(static_cast<u32>(v1129 + v1123 * 1));
    const u64 v1132 = (v1123 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1123)) - static_cast<u64>(static_cast<u16>(v1129)) & 0xffffull);
    const u64 v1133 = static_cast<u64>(static_cast<u32>(v1124 + v1126 * 1));
    const u64 v1134 = static_cast<u64>(static_cast<u32>(v1132 + v1128 * 1));
    const u64 v1135 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1134)))));
    const u64 v1136 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1135)) * 0x1151ull));
    const u64 v1137 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1132)))))));
    const u64 v1138 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1137)) * 0x187eull));
    const u64 v1139 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1128)))))));
    const u64 v1140 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1139)) * 0x3b21ull));
    const u64 v1141 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1138)) + static_cast<u64>(static_cast<u32>(v1136))));
    const u64 v1142 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1136)) - static_cast<u64>(static_cast<u32>(v1140))));
    const u64 v1143 = static_cast<u64>(static_cast<u32>(v1122 + v1130 * 1));
    const u64 v1144 = static_cast<u64>(static_cast<u32>(v1143 + v1133 * 1));
    const u64 v1145 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1144)))));
    const u64 v1146 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1145)) * 0x25a1ull));
    const u64 v1147 = static_cast<u64>(static_cast<u32>(v1124 + v1130 * 1));
    const u64 v1148 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1147)))));
    const u64 v1149 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1148)) * 0xffffe333ull));
    const u64 v1150 = static_cast<u64>(static_cast<u32>(v1122 + v1126 * 1));
    const u64 v1151 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1150)))));
    const u64 v1152 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1151)) * 0xffffadfdull));
    const u64 v1153 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1143)))))));
    const u64 v1154 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1146))));
    const u64 v1155 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1153)) * 0x3ec5ull));
    const u64 v1156 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1133)))))));
    const u64 v1157 = v1103;
    const u64 v1158 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1154)) - static_cast<u64>(static_cast<u32>(v1155))));
    const u64 v1159 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1156)) * 0xc7cull));
    const u64 v1160 = static_cast<u64>(static_cast<u32>(v1131 + 0x10ull));
    const u64 v1161 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1131)) - static_cast<u64>(static_cast<u32>(v1127))));
    const u64 v1162 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1160)) + static_cast<u64>(static_cast<u32>(v1127))));
    const u64 v1163 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1161)) + 0x10ull));
    const u64 v1164 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1162))) >> 5)));
    S32(v1157 - 0x40ull, static_cast<u64>(static_cast<u32>(v1164)));
    const u64 v1165 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1146)) - static_cast<u64>(static_cast<u32>(v1159))));
    const u64 v1166 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1124)))))));
    const u64 v1167 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1166)) * 0x300bull));
    const u64 v1168 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1163))) >> 5)));
    S32(v1157 + 0x40ull, static_cast<u64>(static_cast<u32>(v1168)));
    const u64 v1169 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1167)) + 0x20000ull));
    const u64 v1170 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1169)) + static_cast<u64>(static_cast<u32>(v1165))));
    const u64 v1171 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1170)) + static_cast<u64>(static_cast<u32>(v1149))));
    const u64 v1172 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1171))) >> 18)));
    S32(v1157 - 0x20ull, static_cast<u64>(static_cast<u32>(v1172)));
    const u64 v1173 = static_cast<u64>(static_cast<u32>(v1141 + 0x20000ull));
    const u64 v1174 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1173))) >> 18)));
    S32(v1157, static_cast<u64>(static_cast<u32>(v1174)));
    const u64 v1175 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1122)))))));
    const u64 v1176 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1175)) * 0x6254ull));
    const u64 v1177 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1176)) + 0x20000ull));
    const u64 v1178 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1177)) + static_cast<u64>(static_cast<u32>(v1158))));
    const u64 v1179 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1178)) + static_cast<u64>(static_cast<u32>(v1152))));
    const u64 v1180 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1179))) >> 18)));
    S32(v1157 + 0x20ull, static_cast<u64>(static_cast<u32>(v1180)));
    const u64 v1181 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1126)))))));
    const u64 v1182 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1181)) * 0x41b3ull));
    const u64 v1183 = static_cast<u64>(static_cast<u32>(v1152 + 0x20000ull));
    const u64 v1184 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1182)) + static_cast<u64>(static_cast<u32>(v1165))));
    const u64 v1185 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1183)) + static_cast<u64>(static_cast<u32>(v1184))));
    const u64 v1186 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1185))) >> 18)));
    S32(v1157 + 0x60ull, static_cast<u64>(static_cast<u32>(v1186)));
    const u64 v1187 = L32(v1157 - 0x3cull);
    const u64 v1188 = static_cast<u64>(static_cast<u32>(v1187));
    const u64 v1189 = static_cast<u64>(static_cast<u32>(v1142 + 0x20000ull));
    const u64 v1190 = L32(v1157 - 0x1cull);
    const u64 v1191 = static_cast<u64>(static_cast<u32>(v1190));
    const u64 v1192 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1158)) + 0x20000ull));
    const u64 v1193 = L32(v1157 + 0x4ull);
    const u64 v1194 = static_cast<u64>(static_cast<u32>(v1193));
    const u64 v1195 = L32(v1157 + 0x44ull);
    const u64 v1196 = static_cast<u64>(static_cast<u32>(v1195));
    const u64 v1197 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1189))) >> 18)));
    S32(v1157 + 0x80ull, static_cast<u64>(static_cast<u32>(v1197)));
    const u64 v1198 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1130)))))));
    const u64 v1199 = L32(v1157 + 0x24ull);
    const u64 v1200 = static_cast<u64>(static_cast<u32>(v1199));
    const u64 v1201 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1198)) * 0x98eull));
    const u64 v1202 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1201)) + static_cast<u64>(static_cast<u32>(v1192))));
    const u64 v1203 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1202)) + static_cast<u64>(static_cast<u32>(v1149))));
    const u64 v1204 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1203))) >> 18)));
    S32(v1157 + 0xa0ull, static_cast<u64>(static_cast<u32>(v1204)));
    const u64 v1205 = L32(v1157 + 0x64ull);
    const u64 v1206 = static_cast<u64>(static_cast<u32>(v1205));
    const u64 v1207 = v1103;
    const u64 v1208 = L32(v1207 + 0x84ull);
    const u64 v1209 = static_cast<u64>(static_cast<u32>(v1208));
    const u64 v1210 = L32(v1207 + 0xa4ull);
    const u64 v1211 = static_cast<u64>(static_cast<u32>(v1210));
    const u64 v1212 = static_cast<u64>(static_cast<u32>(v1209 + v1191 * 1));
    const u64 v1213 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1191)) - static_cast<u64>(static_cast<u32>(v1209))));
    const u64 v1214 = static_cast<u64>(static_cast<u32>(v1211 + v1188 * 1));
    const u64 v1215 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1188)) - static_cast<u64>(static_cast<u32>(v1211))));
    const u64 v1216 = static_cast<u64>(static_cast<u32>(v1206 + v1194 * 1));
    const u64 v1217 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1194)) - static_cast<u64>(static_cast<u32>(v1206))));
    const u64 v1218 = static_cast<u64>(static_cast<u32>(v1216 + v1212 * 1));
    const u64 v1219 = (v1212 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1212)) - static_cast<u64>(static_cast<u16>(v1216)) & 0xffffull);
    const u64 v1220 = static_cast<u64>(static_cast<u32>(v1196 + v1200 * 1));
    const u64 v1221 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1200)) - static_cast<u64>(static_cast<u32>(v1196))));
    const u64 v1222 = static_cast<u64>(static_cast<u32>(v1220 + v1214 * 1));
    const u64 v1223 = (v1214 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1214)) - static_cast<u64>(static_cast<u16>(v1220)) & 0xffffull);
    const u64 v1224 = static_cast<u64>(static_cast<u32>(v1215 + v1217 * 1));
    const u64 v1225 = static_cast<u64>(static_cast<u32>(v1223 + v1219 * 1));
    const u64 v1226 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1225)))));
    const u64 v1227 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1226)) * 0x1151ull));
    const u64 v1228 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1223)))))));
    const u64 v1229 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1228)) * 0x187eull));
    const u64 v1230 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1219)))))));
    const u64 v1231 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1230)) * 0x3b21ull));
    const u64 v1232 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1229)) + static_cast<u64>(static_cast<u32>(v1227))));
    const u64 v1233 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1227)) - static_cast<u64>(static_cast<u32>(v1231))));
    const u64 v1234 = static_cast<u64>(static_cast<u32>(v1213 + v1221 * 1));
    const u64 v1235 = static_cast<u64>(static_cast<u32>(v1234 + v1224 * 1));
    const u64 v1236 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1235)))));
    const u64 v1237 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1236)) * 0x25a1ull));
    const u64 v1238 = static_cast<u64>(static_cast<u32>(v1215 + v1221 * 1));
    const u64 v1239 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1238)))));
    const u64 v1240 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1239)) * 0xffffe333ull));
    const u64 v1241 = static_cast<u64>(static_cast<u32>(v1213 + v1217 * 1));
    const u64 v1242 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1241)))));
    const u64 v1243 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1242)) * 0xffffadfdull));
    const u64 v1244 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1234)))))));
    const u64 v1245 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1237))));
    const u64 v1246 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1244)) * 0x3ec5ull));
    const u64 v1247 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1224)))))));
    const u64 v1248 = v1103;
    const u64 v1249 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1245)) - static_cast<u64>(static_cast<u32>(v1246))));
    const u64 v1250 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1247)) * 0xc7cull));
    const u64 v1251 = static_cast<u64>(static_cast<u32>(v1222 + 0x10ull));
    const u64 v1252 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1251)) + static_cast<u64>(static_cast<u32>(v1218))));
    const u64 v1253 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1252))) >> 5)));
    S32(v1248 - 0x3cull, static_cast<u64>(static_cast<u32>(v1253)));
    const u64 v1254 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1237)) - static_cast<u64>(static_cast<u32>(v1250))));
    const u64 v1255 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1215)))))));
    const u64 v1256 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1255)) * 0x300bull));
    const u64 v1257 = static_cast<u64>(static_cast<u32>(v1240 + 0x20000ull));
    const u64 v1258 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1256)) + static_cast<u64>(static_cast<u32>(v1254))));
    const u64 v1259 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1257)) + static_cast<u64>(static_cast<u32>(v1258))));
    const u64 v1260 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1259))) >> 18)));
    S32(v1248 - 0x1cull, static_cast<u64>(static_cast<u32>(v1260)));
    const u64 v1261 = static_cast<u64>(static_cast<u32>(v1232 + 0x20000ull));
    const u64 v1262 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1261))) >> 18)));
    S32(v1248 + 0x4ull, static_cast<u64>(static_cast<u32>(v1262)));
    const u64 v1263 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1213)))))));
    const u64 v1264 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1263)) * 0x6254ull));
    const u64 v1265 = static_cast<u64>(static_cast<u32>(v1243 + 0x20000ull));
    const u64 v1266 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1264)) + static_cast<u64>(static_cast<u32>(v1249))));
    const u64 v1267 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1265)) + static_cast<u64>(static_cast<u32>(v1266))));
    const u64 v1268 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1267))) >> 18)));
    S32(v1248 + 0x24ull, static_cast<u64>(static_cast<u32>(v1268)));
    const u64 v1269 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1222)) - static_cast<u64>(static_cast<u32>(v1218))));
    const u64 v1270 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1217)))))));
    const u64 v1271 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1269)) + 0x10ull));
    const u64 v1272 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1270)) * 0x41b3ull));
    const u64 v1273 = static_cast<u64>(static_cast<u32>(v1243 + 0x20000ull));
    const u64 v1274 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1271))) >> 5)));
    S32(v1248 + 0x44ull, static_cast<u64>(static_cast<u32>(v1274)));
    const u64 v1275 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1272)) + static_cast<u64>(static_cast<u32>(v1254))));
    const u64 v1276 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1273)) + static_cast<u64>(static_cast<u32>(v1275))));
    const u64 v1277 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1276))) >> 18)));
    S32(v1248 + 0x64ull, static_cast<u64>(static_cast<u32>(v1277)));
    const u64 v1278 = static_cast<u64>(static_cast<u32>(v1233 + 0x20000ull));
    const u64 v1279 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1278))) >> 18)));
    S32(v1248 + 0x84ull, static_cast<u64>(static_cast<u32>(v1279)));
    const u64 v1280 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1221)))))));
    const u64 v1281 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1280)) * 0x98eull));
    const u64 v1282 = static_cast<u64>(static_cast<u32>(v1240 + 0x20000ull));
    const u64 v1283 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1281)) + static_cast<u64>(static_cast<u32>(v1249))));
    const u64 v1284 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1282)) + static_cast<u64>(static_cast<u32>(v1283))));
    const u64 v1285 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1284))) >> 18)));
    S32(v1248 + 0xa4ull, static_cast<u64>(static_cast<u32>(v1285)));
    const u64 v1286 = v1248 + 0x8ull;
    const u64 v1288 = v1286;
    const u64 v1289 = L32(v1286 + 0x40ull);
    const u64 v1290 = static_cast<u64>(static_cast<u32>(v1289));
    const u64 v1291 = L32(v1286 - 0x40ull);
    const u64 v1292 = static_cast<u64>(static_cast<u32>(v1291));
    const u64 v1293 = L32(v1286 - 0x20ull);
    const u64 v1294 = static_cast<u64>(static_cast<u32>(v1293));
    const u64 v1295 = L32(v1286);
    const u64 v1296 = static_cast<u64>(static_cast<u32>(v1295));
    const u64 v1297 = L32(v1286 + 0x20ull);
    const u64 v1298 = static_cast<u64>(static_cast<u32>(v1297));
    const u64 v1299 = L32(v1286 + 0x60ull);
    const u64 v1300 = static_cast<u64>(static_cast<u32>(v1299));
    const u64 v1301 = v1288;
    const u64 v1302 = L32(v1301 + 0x80ull);
    const u64 v1303 = static_cast<u64>(static_cast<u32>(v1302));
    const u64 v1304 = L32(v1301 + 0xa0ull);
    const u64 v1305 = static_cast<u64>(static_cast<u32>(v1304));
    const u64 v1306 = static_cast<u64>(static_cast<u32>(v1303 + v1294 * 1));
    const u64 v1307 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1294)) - static_cast<u64>(static_cast<u32>(v1303))));
    const u64 v1308 = static_cast<u64>(static_cast<u32>(v1305 + v1292 * 1));
    const u64 v1309 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1292)) - static_cast<u64>(static_cast<u32>(v1305))));
    const u64 v1310 = static_cast<u64>(static_cast<u32>(v1300 + v1296 * 1));
    const u64 v1311 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1296)) - static_cast<u64>(static_cast<u32>(v1300))));
    const u64 v1312 = static_cast<u64>(static_cast<u32>(v1310 + v1306 * 1));
    const u64 v1313 = (v1306 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1306)) - static_cast<u64>(static_cast<u16>(v1310)) & 0xffffull);
    const u64 v1314 = static_cast<u64>(static_cast<u32>(v1290 + v1298 * 1));
    const u64 v1315 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1298)) - static_cast<u64>(static_cast<u32>(v1290))));
    const u64 v1316 = static_cast<u64>(static_cast<u32>(v1314 + v1308 * 1));
    const u64 v1317 = (v1308 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1308)) - static_cast<u64>(static_cast<u16>(v1314)) & 0xffffull);
    const u64 v1318 = static_cast<u64>(static_cast<u32>(v1309 + v1311 * 1));
    const u64 v1319 = static_cast<u64>(static_cast<u32>(v1317 + v1313 * 1));
    const u64 v1320 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1319)))));
    const u64 v1321 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1320)) * 0x1151ull));
    const u64 v1322 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1317)))))));
    const u64 v1323 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1322)) * 0x187eull));
    const u64 v1324 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1313)))))));
    const u64 v1325 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1324)) * 0x3b21ull));
    const u64 v1326 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1323)) + static_cast<u64>(static_cast<u32>(v1321))));
    const u64 v1327 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1321)) - static_cast<u64>(static_cast<u32>(v1325))));
    const u64 v1328 = static_cast<u64>(static_cast<u32>(v1307 + v1315 * 1));
    const u64 v1329 = static_cast<u64>(static_cast<u32>(v1328 + v1318 * 1));
    const u64 v1330 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1329)))));
    const u64 v1331 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1330)) * 0x25a1ull));
    const u64 v1332 = static_cast<u64>(static_cast<u32>(v1309 + v1315 * 1));
    const u64 v1333 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1332)))));
    const u64 v1334 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1333)) * 0xffffe333ull));
    const u64 v1335 = static_cast<u64>(static_cast<u32>(v1307 + v1311 * 1));
    const u64 v1336 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1335)))));
    const u64 v1337 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1336)) * 0xffffadfdull));
    const u64 v1338 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1328)))))));
    const u64 v1339 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1331))));
    const u64 v1340 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1338)) * 0x3ec5ull));
    const u64 v1341 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1318)))))));
    const u64 v1342 = v1288;
    const u64 v1343 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1339)) - static_cast<u64>(static_cast<u32>(v1340))));
    const u64 v1344 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1341)) * 0xc7cull));
    const u64 v1345 = static_cast<u64>(static_cast<u32>(v1316 + 0x10ull));
    const u64 v1346 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1316)) - static_cast<u64>(static_cast<u32>(v1312))));
    const u64 v1347 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1345)) + static_cast<u64>(static_cast<u32>(v1312))));
    const u64 v1348 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1346)) + 0x10ull));
    const u64 v1349 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1347))) >> 5)));
    S32(v1342 - 0x40ull, static_cast<u64>(static_cast<u32>(v1349)));
    const u64 v1350 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1331)) - static_cast<u64>(static_cast<u32>(v1344))));
    const u64 v1351 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1309)))))));
    const u64 v1352 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1351)) * 0x300bull));
    const u64 v1353 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1348))) >> 5)));
    S32(v1342 + 0x40ull, static_cast<u64>(static_cast<u32>(v1353)));
    const u64 v1354 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1352)) + 0x20000ull));
    const u64 v1355 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1354)) + static_cast<u64>(static_cast<u32>(v1350))));
    const u64 v1356 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1355)) + static_cast<u64>(static_cast<u32>(v1334))));
    const u64 v1357 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1356))) >> 18)));
    S32(v1342 - 0x20ull, static_cast<u64>(static_cast<u32>(v1357)));
    const u64 v1358 = static_cast<u64>(static_cast<u32>(v1326 + 0x20000ull));
    const u64 v1359 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1358))) >> 18)));
    S32(v1342, static_cast<u64>(static_cast<u32>(v1359)));
    const u64 v1360 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1307)))))));
    const u64 v1361 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1360)) * 0x6254ull));
    const u64 v1362 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1361)) + 0x20000ull));
    const u64 v1363 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1362)) + static_cast<u64>(static_cast<u32>(v1343))));
    const u64 v1364 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1363)) + static_cast<u64>(static_cast<u32>(v1337))));
    const u64 v1365 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1364))) >> 18)));
    S32(v1342 + 0x20ull, static_cast<u64>(static_cast<u32>(v1365)));
    const u64 v1366 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1311)))))));
    const u64 v1367 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1366)) * 0x41b3ull));
    const u64 v1368 = static_cast<u64>(static_cast<u32>(v1337 + 0x20000ull));
    const u64 v1369 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1367)) + static_cast<u64>(static_cast<u32>(v1350))));
    const u64 v1370 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1368)) + static_cast<u64>(static_cast<u32>(v1369))));
    const u64 v1371 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1370))) >> 18)));
    S32(v1342 + 0x60ull, static_cast<u64>(static_cast<u32>(v1371)));
    const u64 v1372 = L32(v1342 - 0x3cull);
    const u64 v1373 = static_cast<u64>(static_cast<u32>(v1372));
    const u64 v1374 = static_cast<u64>(static_cast<u32>(v1327 + 0x20000ull));
    const u64 v1375 = L32(v1342 - 0x1cull);
    const u64 v1376 = static_cast<u64>(static_cast<u32>(v1375));
    const u64 v1377 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1343)) + 0x20000ull));
    const u64 v1378 = L32(v1342 + 0x4ull);
    const u64 v1379 = static_cast<u64>(static_cast<u32>(v1378));
    const u64 v1380 = L32(v1342 + 0x44ull);
    const u64 v1381 = static_cast<u64>(static_cast<u32>(v1380));
    const u64 v1382 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1374))) >> 18)));
    S32(v1342 + 0x80ull, static_cast<u64>(static_cast<u32>(v1382)));
    const u64 v1383 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1315)))))));
    const u64 v1384 = L32(v1342 + 0x24ull);
    const u64 v1385 = static_cast<u64>(static_cast<u32>(v1384));
    const u64 v1386 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1383)) * 0x98eull));
    const u64 v1387 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1386)) + static_cast<u64>(static_cast<u32>(v1377))));
    const u64 v1388 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1387)) + static_cast<u64>(static_cast<u32>(v1334))));
    const u64 v1389 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1388))) >> 18)));
    S32(v1342 + 0xa0ull, static_cast<u64>(static_cast<u32>(v1389)));
    const u64 v1390 = L32(v1342 + 0x64ull);
    const u64 v1391 = static_cast<u64>(static_cast<u32>(v1390));
    const u64 v1392 = v1288;
    const u64 v1393 = L32(v1392 + 0x84ull);
    const u64 v1394 = static_cast<u64>(static_cast<u32>(v1393));
    const u64 v1395 = L32(v1392 + 0xa4ull);
    const u64 v1396 = static_cast<u64>(static_cast<u32>(v1395));
    const u64 v1397 = static_cast<u64>(static_cast<u32>(v1394 + v1376 * 1));
    const u64 v1398 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1376)) - static_cast<u64>(static_cast<u32>(v1394))));
    const u64 v1399 = static_cast<u64>(static_cast<u32>(v1396 + v1373 * 1));
    const u64 v1400 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1373)) - static_cast<u64>(static_cast<u32>(v1396))));
    const u64 v1401 = static_cast<u64>(static_cast<u32>(v1391 + v1379 * 1));
    const u64 v1402 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1379)) - static_cast<u64>(static_cast<u32>(v1391))));
    const u64 v1403 = static_cast<u64>(static_cast<u32>(v1401 + v1397 * 1));
    const u64 v1404 = (v1397 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1397)) - static_cast<u64>(static_cast<u16>(v1401)) & 0xffffull);
    const u64 v1405 = static_cast<u64>(static_cast<u32>(v1381 + v1385 * 1));
    const u64 v1406 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1385)) - static_cast<u64>(static_cast<u32>(v1381))));
    const u64 v1407 = static_cast<u64>(static_cast<u32>(v1405 + v1399 * 1));
    const u64 v1408 = (v1399 & ~0xffffull) | (static_cast<u64>(static_cast<u16>(v1399)) - static_cast<u64>(static_cast<u16>(v1405)) & 0xffffull);
    const u64 v1409 = static_cast<u64>(static_cast<u32>(v1400 + v1402 * 1));
    const u64 v1410 = static_cast<u64>(static_cast<u32>(v1408 + v1404 * 1));
    const u64 v1411 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1410)))));
    const u64 v1412 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1411)) * 0x1151ull));
    const u64 v1413 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1408)))))));
    const u64 v1414 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1413)) * 0x187eull));
    const u64 v1415 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1404)))))));
    const u64 v1416 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1415)) * 0x3b21ull));
    const u64 v1417 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1414)) + static_cast<u64>(static_cast<u32>(v1412))));
    const u64 v1418 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1412)) - static_cast<u64>(static_cast<u32>(v1416))));
    const u64 v1419 = static_cast<u64>(static_cast<u32>(v1398 + v1406 * 1));
    const u64 v1420 = static_cast<u64>(static_cast<u32>(v1419 + v1409 * 1));
    const u64 v1421 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1420)))));
    const u64 v1422 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1421)) * 0x25a1ull));
    const u64 v1423 = static_cast<u64>(static_cast<u32>(v1400 + v1406 * 1));
    const u64 v1424 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1423)))));
    const u64 v1425 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1424)) * 0xffffe333ull));
    const u64 v1426 = static_cast<u64>(static_cast<u32>(v1398 + v1402 * 1));
    const u64 v1427 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(v1426)))));
    const u64 v1428 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1427)) * 0xffffadfdull));
    const u64 v1429 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1419)))))));
    const u64 v1430 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1422))));
    const u64 v1431 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1429)) * 0x3ec5ull));
    const u64 v1432 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1409)))))));
    const u64 v1433 = v1288;
    const u64 v1434 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1430)) - static_cast<u64>(static_cast<u32>(v1431))));
    const u64 v1435 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1432)) * 0xc7cull));
    const u64 v1436 = static_cast<u64>(static_cast<u32>(v1407 + 0x10ull));
    const u64 v1437 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1436)) + static_cast<u64>(static_cast<u32>(v1403))));
    const u64 v1438 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1437))) >> 5)));
    S32(v1433 - 0x3cull, static_cast<u64>(static_cast<u32>(v1438)));
    const u64 v1439 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1422)) - static_cast<u64>(static_cast<u32>(v1435))));
    const u64 v1440 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1400)))))));
    const u64 v1441 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1440)) * 0x300bull));
    const u64 v1442 = static_cast<u64>(static_cast<u32>(v1425 + 0x20000ull));
    const u64 v1443 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1441)) + static_cast<u64>(static_cast<u32>(v1439))));
    const u64 v1444 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1442)) + static_cast<u64>(static_cast<u32>(v1443))));
    const u64 v1445 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1444))) >> 18)));
    S32(v1433 - 0x1cull, static_cast<u64>(static_cast<u32>(v1445)));
    const u64 v1446 = static_cast<u64>(static_cast<u32>(v1417 + 0x20000ull));
    const u64 v1447 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1446))) >> 18)));
    S32(v1433 + 0x4ull, static_cast<u64>(static_cast<u32>(v1447)));
    const u64 v1448 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1398)))))));
    const u64 v1449 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1448)) * 0x6254ull));
    const u64 v1450 = static_cast<u64>(static_cast<u32>(v1428 + 0x20000ull));
    const u64 v1451 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1449)) + static_cast<u64>(static_cast<u32>(v1434))));
    const u64 v1452 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1450)) + static_cast<u64>(static_cast<u32>(v1451))));
    const u64 v1453 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1452))) >> 18)));
    S32(v1433 + 0x24ull, static_cast<u64>(static_cast<u32>(v1453)));
    const u64 v1454 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1407)) - static_cast<u64>(static_cast<u32>(v1403))));
    const u64 v1455 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1402)))))));
    const u64 v1456 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1454)) + 0x10ull));
    const u64 v1457 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1455)) * 0x41b3ull));
    const u64 v1458 = static_cast<u64>(static_cast<u32>(v1428 + 0x20000ull));
    const u64 v1459 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1456))) >> 5)));
    S32(v1433 + 0x44ull, static_cast<u64>(static_cast<u32>(v1459)));
    const u64 v1460 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1457)) + static_cast<u64>(static_cast<u32>(v1439))));
    const u64 v1461 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1458)) + static_cast<u64>(static_cast<u32>(v1460))));
    const u64 v1462 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1461))) >> 18)));
    S32(v1433 + 0x64ull, static_cast<u64>(static_cast<u32>(v1462)));
    const u64 v1463 = static_cast<u64>(static_cast<u32>(v1418 + 0x20000ull));
    const u64 v1464 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1463))) >> 18)));
    S32(v1433 + 0x84ull, static_cast<u64>(static_cast<u32>(v1464)));
    const u64 v1465 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int16_t>(static_cast<u64>(static_cast<u16>(v1406)))))));
    const u64 v1466 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1465)) * 0x98eull));
    const u64 v1467 = static_cast<u64>(static_cast<u32>(v1425 + 0x20000ull));
    const u64 v1468 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1466)) + static_cast<u64>(static_cast<u32>(v1434))));
    const u64 v1469 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<u32>(v1467)) + static_cast<u64>(static_cast<u32>(v1468))));
    const u64 v1470 = static_cast<u64>(static_cast<u32>(static_cast<u64>(static_cast<std::int32_t>(static_cast<u64>(static_cast<u32>(v1469))) >> 18)));
    S32(v1433 + 0xa4ull, static_cast<u64>(static_cast<u32>(v1470)));
}

// --- lote 7 ---
inline void troca_se_menor(char* a, char* b) {  // if (*b < *a) swap
    const u32 va_ = g32(a), vb = g32(b);
    if (static_cast<i32>(vb) < static_cast<i32>(va_)) { p32(b, 0, va_); p32(a, 0, vb); }
}
inline void med3(char* a, char* b, char* c) {
    troca_se_menor(a, b);
    const u32 vc = g32(c), vb = g32(b);
    if (static_cast<i32>(vc) < static_cast<i32>(vb)) {
        p32(c, 0, vb);
        p32(b, 0, vc);
        const u32 va_ = g32(a);
        if (static_cast<i32>(vc) < static_cast<i32>(va_)) { p32(b, 0, va_); p32(a, 0, vc); }
    }
}
void mediana_pivo(char* pri, char* meio_, char* ult) {  // e3a590
    const std::int64_t n = static_cast<std::int64_t>(end_de(ult) - end_de(pri)) >> 2;
    if (n <= 0x28) { med3(pri, meio_, ult); return; }
    const std::int64_t passo = (n + 1) >> 3;
    const std::int64_t d1 = passo * 4, d2 = passo * 8;
    med3(pri, pri + d1, pri + d2);
    med3(meio_ - d1, meio_, meio_ + d1);
    med3(ult - d2, ult - d1, ult);
    med3(pri + d1, meio_, ult - d1);
}
void ycc_tiras(char* o) {  // ea3c50
    const u32 pos = g32(o, 0x278) - g32(o, 0x2b8);
    const u32 sub = (pos & 7) << 3;
    const u32 bloco = static_cast<u32>(static_cast<i32>(pos) / 8) * g32(o, 0x1d0);
    std::int64_t base = static_cast<i32>(bloco << 6);
    char* out = gp(o, 0x3570);
    base += static_cast<std::int64_t>(static_cast<u64>(sub));
    i32 linhas = gi32(o, 0x2508);
    const char* src = gp(o, 0x2568) + base;
    if (linhas <= 0) return;
    do {
        i32 x = 0;
        if (gi32(o, 0x274) > 0) {
            std::int64_t ly = 0;
            u32 esi = 0;
            do {
                const u32 passo = g32(o, 0x2518);
                const char* c2 = src + static_cast<i32>((passo << 6) + esi);
                const char* c1 = src + static_cast<i32>((passo << 7) + esi);
                const char* y = src + ly;
                for (int g = 0; g < 2; g++) {
                    for (int i = 0; i < 4; i++) {
                        const Croma k(o, g8(c1, g * 4 + i), g8(c2, g * 4 + i));
                        pixel(out + i * 4, g8(y, g * 4 + i), k);
                    }
                    out += 0x10;
                }
                x = static_cast<i32>(static_cast<u32>(x) + 8);
                esi += 0x40;
                ly += 0x40;
            } while (x < gi32(o, 0x274));
        }
        src += static_cast<std::int64_t>(static_cast<i32>(g32(o, 0x2510) << 6));
        linhas--;
    } while (linhas > 0);
}

void run7(long N, u64 seed) {
    {
        using F = void(MS*)(char*);
        auto f = reinterpret_cast<F>(ar.at(0x140e98e90));
        rodaG("t_e98e90", N, seed,
              [](Rng& r, char* m) {
                  const u32 modo = rnd(r, 4);
                  if (modo == 0) return;
                  for (int k = 0; k < 0x140; k += 4)
                      p32(m, 0x100 + k, modo == 1 ? rnd(r, 513) - 256
                                        : modo == 2 ? rnd(r, 33) - 16
                                                    : (rnd(r, 4) == 0 ? rnd(r, 4097) - 2048 : 0));
              },
              [&](char* m) { f(m + 0x100); return u64{0}; },
              [&](char* m) { t_e98e90(end_de(m + 0x100)); return u64{0}; });
    }
    {
        using F = void(MS*)(char*, char*, char*);
        auto f = reinterpret_cast<F>(ar.at(0x140e3a590));
        u32 n = 0, md = 0;
        rodaG("med_e3a590", N, seed,
              [&](Rng& r, char* m) {
                  n = rnd(r, 2) ? rnd(r, 40) : 40 + rnd(r, 120);
                  md = rnd(r, 4) == 0 ? rnd(r, n + 1) : n / 2;
                  if (n > 40 && (md < (n + 1) / 8 || md + (n + 1) / 8 > n)) md = n / 2;
                  const u32 faixa = 2 + rnd(r, 50);
                  for (int k = 0; k <= 170; k++)
                      p32(m, 0x100 + 4 * k, rnd(r, 8) == 0 ? static_cast<u32>(r.g()) : rnd(r, faixa) - faixa / 2);
              },
              [&](char* m) { f(m + 0x100, m + 0x100 + 4 * md, m + 0x100 + 4 * n); return u64{0}; },
              [&](char* m) { mediana_pivo(m + 0x100, m + 0x100 + 4 * md, m + 0x100 + 4 * n); return u64{0}; });
    }
    {
        auto f = reinterpret_cast<V1>(ar.at(0x140ea3c50));
        rodaG<kX>("ycc_ea3c50", N / 8, seed,
              [](Rng& r, char* m) {
                  const u32 pos = rnd(r, 20), b = rnd(r, 100);
                  p32(m, 0x278, b + pos);
                  p32(m, 0x2b8, b);
                  p32(m, 0x1d0, rnd(r, 4));
                  p32(m, 0x274, rnd(r, 26) - 1);
                  p32(m, 0x2518, rnd(r, 5));
                  p32(m, 0x2510, rnd(r, 5));
                  p32(m, 0x2508, rnd(r, 5) - 1);
                  pp(m, 0x2568, m + 0x4000);
                  pp(m, 0x3570, m + 0x6000);
                  if (rnd(r, 4) != 0)
                      for (int k = 0; k < 256; k++) {
                          p32(m, 0x2570 + 4 * k, rnd(r, 513) - 256);
                          p32(m, 0x2970 + 4 * k, rnd(r, 513) - 256);
                          p32(m, 0x2d70 + 4 * k, (rnd(r, 257) - 128) << 16 | rnd(r, 0x10000));
                          p32(m, 0x3170 + 4 * k, (rnd(r, 257) - 128) << 16 | rnd(r, 0x10000));
                      }
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { ycc_tiras(m); return u64{0}; });
    }
}

void run(long N, u64 seed) {
    for (const Lista& L : kListas) {
        auto f = reinterpret_cast<V1>(ar.at(L.va));
        rodaG(L.nome, N, seed,
              [&](Rng& r, char* m) {
                  const long base = 0x40;
                  long n = (kG - base - 0x100) / L.S;
                  if (n > 12) n = 12;
                  pp(m, 0, m + base);
                  const u32 cap = rnd(r, n + 1);
                  const i32 b = static_cast<i32>(rnd(r, n + 1));
                  p32(m, 0xc, cap);
                  p32(m, 0x10, rnd(r, n + 1));
                  p32(m, 0x18, b);
                  const i32 a = rnd(r, 8) == 0 ? static_cast<i32>(rnd(r, n)) : static_cast<i32>(rnd(r, b + 1)) - 1;
                  p32(m, 0x14, a);
                  const u32 modo = rnd(r, 4);
                  for (long i = 0; i <= n; i++) {
                      const bool igual = modo == 0 || (rnd(r, 4) < modo);
                      p32(m, base + i * L.S + L.D, igual ? static_cast<u32>(i) : rnd(r, n + 2) - 1);
                  }
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { lista_livre(m, L.S, L.D); return u64{0}; });
    }

    using VCC = void(MS*)(char*, char*);
    struct Idct { const char* nome; u64 va; void (*fn)(char*, const char*); };
    const Idct idcts[] = {
        {"idct_ea45e0", 0x140ea45e0, idct3}, {"idct_ea4770", 0x140ea4770, idct4},
        {"idct_ea4930", 0x140ea4930, idct5}, {"idct_ea4b00", 0x140ea4b00, idct6},
        {"idct_ea4d00", 0x140ea4d00, idct7}, {"idct_ea4f10", 0x140ea4f10, idct8},
        {"idct_ea5130", 0x140ea5130, idct_w4},
    };
    for (const Idct& d : idcts) {
        auto f = reinterpret_cast<VCC>(ar.at(d.va));
        rodaG(d.nome, N, seed,
              [](Rng& r, char* m) {
                  // metade dos casos: coeficientes pequenos (exercita a faixa sem saturar)
                  const u32 modo = rnd(r, 4);
                  if (modo == 0) return;
                  for (int k = 0; k < 0x100; k += 4) {
                      if (modo == 1) p32(m, G1 + k, rnd(r, 513) - 256);
                      else if (modo == 2) p32(m, G1 + k, rnd(r, 65) - 32);
                      else p32(m, G1 + k, rnd(r, 3) == 0 ? rnd(r, 4097) - 2048 : 0);
                  }
              },
              [&](char* m) { f(m, m + G1); return u64{0}; },
              [&](char* m) { d.fn(m, m + G1); return u64{0}; });
    }

    using BUSCA = u64(MS*)(char*, u32);
    struct Busca { const char* nome; u64 va; int passo; u64 (*fn)(char*, u32); };
    const Busca buscas[] = {{"cmap_dae600", 0x140dae600, 11, busca11},
                            {"cmap_dae400", 0x140dae400, 4, busca4},
                            {"cmap_dae4a0", 0x140dae4a0, 5, busca5}};
    for (const Busca& b : buscas) {
        auto f = reinterpret_cast<BUSCA>(ar.at(b.va));
        u32 chave = 0;
        rodaG(b.nome, N, seed,
              [&](Rng& r, char* m) {
                  const u32 n = rnd(r, 40);
                  pbe32(m, n);
                  u32 k = rnd(r, 50), alvo = k;
                  for (u32 i = 0; i < n; i++) {
                      char* e = m + 4 + i * b.passo;
                      p8(e, 0, k >> 16); p8(e, 1, k >> 8); p8(e, 2, k);
                      if (b.passo == 4) p8(e, 3, rnd(r, 8));
                      if (rnd(r, 8) == 0) alvo = k + rnd(r, 5) - 2;
                      k += 1 + rnd(r, 12);
                  }
                  chave = rnd(r, 4) == 0 ? rnd(r, k + 20) : alvo;
                  if (rnd(r, 32) == 0) chave = static_cast<u32>(r.g());
              },
              // só o caso em que o retorno é um valor (dae400/4a0) ou ponteiro (dae600)
              [&](char* m) { const u64 x = f(m, chave); return b.passo == 5 ? (x & 0xffffffffu) : x; },
              [&](char* m) { return b.fn(m, chave); });
    }

    for (int fmt13 = 0; fmt13 < 2; fmt13++) {
        auto f = reinterpret_cast<V1>(ar.at(fmt13 ? 0x140dae300 : 0x140dae080));
        rodaG(fmt13 ? "cmap_dae300" : "cmap_dae080", N, seed,
              [](Rng& r, char* m) {
                  pp(m, 0x18, m + 0x100);
                  const u32 n = rnd(r, 7);
                  p32(m, 0x38, n);
                  p32(m, 0x34, rnd(r, 8));
                  u32 k = rnd(r, 20);
                  p32(m, 0x2c, rnd(r, 32) == 0 ? 0xffffffffu : rnd(r, 60));
                  for (u32 i = 0; i < n + 1; i++) {
                      char* g = m + 0x110 + 12 * i;
                      const u32 fim = k + rnd(r, 10);
                      pbe32(g, k);
                      pbe32(g + 4, rnd(r, 16) == 0 ? k - 1 : fim);
                      const u32 modo = rnd(r, 4);
                      pbe32(g + 8, modo == 0 ? 0 : modo == 1 ? static_cast<u32>(-static_cast<i32>(rnd(r, 8))) : rnd(r, 100));
                      k = fim + rnd(r, 5);
                  }
              },
              [&](char* m) { f(m); return u64{0}; },
              [&](char* m) { prox_grupo(m, fmt13 != 0); return u64{0}; });
    }

    // cópias: célula src@0x00, célula dst@0x08, dados em 0x40 (src) e 0x200 (dst)
    {
        using CP = void(MS*)(void*, void*, const char*, void*, const char*);
        struct Copia { const char* nome; u64 va; int tipo; };
        const Copia copias[] = {{"copia_e8cce0", 0x140e8cce0, 0}, {"copia_e8cfe0", 0x140e8cfe0, 1},
                                {"copia_e8c7a0", 0x140e8c7a0, 2}};
        for (const Copia& c : copias) {
            auto f = reinterpret_cast<CP>(ar.at(c.va));
            u32 len = 0, cap = 0;
            rodaG(c.nome, N, seed,
                  [&](Rng& r, char* m) {
                      len = rnd(r, 40);
                      cap = rnd(r, 48);
                      if (c.tipo != 2) { len &= ~1u; if (rnd(r, 4) != 0) cap &= ~1u; else cap |= 1u; }
                      // destino ímpar não termina por igualdade: só com folga sobre a origem
                      if (c.tipo != 2 && (cap & 1u) && cap <= len) cap = len + 3;
                      pp(m, 0, m + 0x40);
                      pp(m, 8, m + 0x200);
                      for (int k = 0x3c; k < 0x80; k++)
                          if (rnd(r, 3) == 0) p8(m, k, 0xd8 + rnd(r, 8));
                          else if (rnd(r, 3) == 0) p8(m, k, 0x80 + rnd(r, 0x40));
                  },
                  [&](char* m) { f(nullptr, m, m + 0x40 + len, m + 8, m + 0x200 + cap); return u64{0}; },
                  [&](char* m) {
                      const char** s = reinterpret_cast<const char**>(m);
                      char** d = reinterpret_cast<char**>(m + 8);
                      if (c.tipo == 2) copia8(s, m + 0x40 + len, d, m + 0x200 + cap);
                      else copia16(s, m + 0x40 + len, d, m + 0x200 + cap, c.tipo == 1);
                      return u64{0};
                  });
        }
    }
    {
        using HX = u64(MS*)(char*, char*, u64);
        auto f = reinterpret_cast<HX>(ar.at(0x140ebf9f0));
        rodaG("hex4_ebf9f0", N, seed,
              [](Rng& r, char* m) {
                  static const char alf[] = "0123456789abcdefABCDEF0123456789abcdefABCDEFg/:@G`";
                  pp(m, 0x80, m + 0xa0);
                  pp(m, 0xa0, m + 0x100);
                  pp(m, 0xb0, m + 0x100 + rnd(r, 8));
                  const bool livre = rnd(r, 8) == 0;
                  for (int k = 0; k < 8; k++)
                      p8(m, 0x100 + k, livre ? static_cast<u8>(r.g()) : alf[rnd(r, sizeof(alf) - 1)]);
              },
              [&](char* m) { return f(m, m + 0x80, 0x1122334455667788ull) & 0xffffffffu; },
              [&](char* m) { return hex4(m, reinterpret_cast<char**>(m + 0x80), 0x1122334455667788ull); });
    }
    {
        auto tabela = [](Rng& r, char* m) {
            const u32 n = rnd(r, 20);
            p32(m, 0x18, n);
            pp(m, 0x20, m + 0x100);
            u32 k = rnd(r, 8);
            for (u32 i = 0; i < n; i++) {
                p32(m, 0x100 + 8 * i, k);
                if (rnd(r, 8) == 0) p16(m, 0x104 + 8 * i, 0xffff);
                k += 1 + rnd(r, 4);
            }
            p32(m, 0x80, rnd(r, 16) == 0 ? 0xffffffffu : rnd(r, 60));
        };
        using MB = u64(MS*)(char*, u32);
        auto f1 = reinterpret_cast<MB>(ar.at(0x140db2c60));
        u32 chave = 0;
        rodaG("mapa_db2c60", N, seed,
              [&](Rng& r, char* m) { tabela(r, m); chave = rnd(r, 60); },
              [&](char* m) { return f1(m, chave) & 0xffffffffu; },
              [&](char* m) { return mapa_bin(m, chave); });
        using MP = u64(MS*)(char*, char*);
        auto f2 = reinterpret_cast<MP>(ar.at(0x140db2cc0));
        rodaG("mapa_db2cc0", N, seed, tabela,
              [&](char* m) { return f2(m, m + 0x80) & 0xffffffffu; },
              [&](char* m) { return mapa_prox(m, m + 0x80); });
    }
    {
        using DF = void(MS*)(char*, u32);
        auto f = reinterpret_cast<DF>(ar.at(0x140db3850));
        u32 k = 0;
        rodaG("descarta_db3850", N, seed,
              [&](Rng& r, char* m) {
                  pp(m, 0, m + 0x100);
                  p32(m, 0xc, rnd(r, 20));
                  k = rnd(r, 24);
              },
              [&](char* m) { f(rnd_nulo(m), k); return u64{0}; },
              [&](char* m) { descarta_frente(rnd_nulo(m), k); return u64{0}; });
    }
    {
        using ES = void(MS*)(char*, u32);
        auto f = reinterpret_cast<ES>(ar.at(0x140da5740));
        u32 lado = 0;
        rodaG("espalha_da5740", N, seed,
              [&](Rng& r, char* m) {
                  p32(m, 0, rnd(r, 8));
                  pp(m, 0x8, m + 0x100);
                  pp(m, 0x20, m + 0x40);
                  pp(m, 0x48, m + 0x400);
                  pp(m, 0x50, m + 0x500);
                  lado = rnd(r, 2) ? 0 : static_cast<u32>(r.g());
              },
              [&](char* m) { f(m, lado); return u64{0}; },
              [&](char* m) { espalha(m, lado); return u64{0}; });
    }
    {
        auto f = reinterpret_cast<VCC>(ar.at(0x140e508f0));
        u32 qual = 0;
        rodaG("desliga_e508f0", N, seed,
              [&](Rng& r, char* m) {
                  // nós em 0x100 + i*0x40; cabeças em 0x400 + i*0x40; dono em 0
                  auto no = [&](bool nulo) -> char* {
                      if (nulo && rnd(r, 3) == 0) return nullptr;
                      return m + 0x100 + 0x40 * rnd(r, 4);
                  };
                  for (int i = 0; i < 4; i++) {
                      char* n = m + 0x100 + 0x40 * i;
                      pp(n, 0x18, no(true));
                      pp(n, 0x20, no(true));
                      pp(n, 0x28, m + 0x400 + 0x40 * rnd(r, 2));
                  }
                  for (int i = 0; i < 2; i++) pp(m, 0x408 + 0x40 * i, no(true));
                  pp(m, 0xc38, no(true));
                  qual = rnd(r, 4);
              },
              [&](char* m) { f(m, m + 0x100 + 0x40 * qual); return u64{0}; },
              [&](char* m) { desliga(m, m + 0x100 + 0x40 * qual); return u64{0}; });
    }
    {
        using CT = u64(MS*)(char*);
        struct Ctor { const char* nome; u64 va; u64 (*fn)(char*); };
        const Ctor ctors[] = {{"ctor_eccff0", 0x140eccff0, ctor_eccff0}, {"ctor_eb2ae0", 0x140eb2ae0, ctor_eb2ae0},
                              {"ctor_ed1da0", 0x140ed1da0, ctor_ed1da0}, {"ctor_ebe390", 0x140ebe390, ctor_ebe390}};
        for (const Ctor& c : ctors) {
            auto f = reinterpret_cast<CT>(ar.at(c.va));
            rodaG(c.nome, N, seed, [](Rng&, char*) {},
                  [&](char* m) { return f(m); }, [&](char* m) { return c.fn(m); });
        }
        auto f = reinterpret_cast<V1>(ar.at(0x140e78c60));
        rodaG("vtbl_e78c60", N, seed, [](Rng&, char*) {},
              [&](char* m) { f(m); return u64{0}; }, [&](char* m) { vtbl_e78c60(m); return u64{0}; });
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
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) {
        run(N, s);
        run2(N, s);
        run3(N, s);
        run4(N, s);
        run5(N, s);
        run6(N, s);
        run7(N, s);
    }
    std::printf("\n=== F4BC int C: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

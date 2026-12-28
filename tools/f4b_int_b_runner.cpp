// F4B runner da frente TIER B FLAT int — LOTE B (últimas ~57 do pool int).
// Molde: harness arena reusável em f4b_arena.hpp. Auto-contido (zero colisão
// com as outras frentes: edite SÓ este arquivo e o CSV docs/data/f4b-flat-int.csv).
//
// COMO ADICIONAR UMA FUNÇÃO (pool: docs/data/f4b-flat-int.csv, metade de baixo):
//  1. objdump da função (via .pdata begin/end) e decodifique a semântica.
//  2. reimplemente PORTÁVEL em C++ aqui (função estática local reimpl_<nome>).
//     Regra anti-cheat: nada de chamar a original / inline asm / truque. Ordem FP
//     = ordem do disassembly. Para int, comparação estrita.
//  3. acrescente um bloco em run() chamando roda(...) com original vs reimpl.
//  4. compile (cmake --build build --target f4b_int_b_runner) e rode como d3rea;
//     só marque status=feito no CSV quando difs=0 em 3 sementes.
//   uso: f4b_int_b_runner <exe> [N]
#include "f4b_arena.hpp"

using namespace f4b;

namespace {

// Harness local (mesmo modelo do f4b::roda) com buffer de tamanho por função:
// várias funções daqui escrevem/leem além dos 512 bytes de kBuf. Ponteiros de
// 8 bytes (alinhados) que apontam p/ dentro do próprio buffer viram offset
// antes da comparação (ctors que gravam ponteiro para si mesmos).
template <int SZ, class Setup, class Orig, class Nossa>
void rodaG(const char* nome, long N, u64 seed, Setup setup, Orig o, Nossa nv) {
    Rng rng(seed);
    alignas(16) static char base[SZ], mo[SZ], mn[SZ];
    long casos = 0, difs = 0;
    for (long i = 0; i < N; i++) {
        for (int k = 0; k < SZ; k += 8) {
            u64 v = rng.g();
            if ((v & 7) == 0) v = 0;
            else if ((v & 7) == 1) v = ~0ull;
            std::memcpy(base + k, &v, 8);
        }
        setup(rng, base);
        std::memcpy(mo, base, SZ);
        std::memcpy(mn, base, SZ);
        u64 ro = o(mo), rn = nv(mn);
        auto norm = [](u64 x, const char* buf) {
            const u64 b = reinterpret_cast<u64>(buf);
            return (x >= b && x < b + SZ) ? x - b : x;
        };
        ro = norm(ro, mo);
        rn = norm(rn, mn);
        for (int k = 0; k < SZ; k += 8) {
            u64 x, y;
            std::memcpy(&x, mo + k, 8);
            std::memcpy(&y, mn + k, 8);
            x = norm(x, mo);
            y = norm(y, mn);
            std::memcpy(mo + k, &x, 8);
            std::memcpy(mn + k, &y, 8);
        }
        casos++;
        if (ro != rn || std::memcmp(mo, mn, SZ) != 0) {
            if (difs < 5) {
                int onde = -1;
                for (int k = 0; k < SZ && onde < 0; k++)
                    if (mo[k] != mn[k]) onde = k;
                std::printf("  DIF %s caso=%ld ret=%llu/%llu off=0x%x\n", nome, i,
                            (unsigned long long)ro, (unsigned long long)rn, onde);
            }
            difs++;
            g_total++;
        }
    }
    std::printf("%-16s casos=%ld difs=%ld %s\n", nome, casos, difs, difs == 0 ? "OK" : "XX");
}

using u16 = std::uint16_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

inline void w8(char* p, int o, u8 v) { std::memcpy(p + o, &v, 1); }
inline void w16(char* p, int o, u16 v) { std::memcpy(p + o, &v, 2); }
inline void w32(char* p, int o, u32 v) { std::memcpy(p + o, &v, 4); }
inline void w64(char* p, int o, u64 v) { std::memcpy(p + o, &v, 8); }
inline u32 r32(const char* p, int o) { u32 v; std::memcpy(&v, p + o, 4); return v; }
inline u64 r64(const char* p, int o) { u64 v; std::memcpy(&v, p + o, 8); return v; }
inline u64 P(const void* p) { return reinterpret_cast<u64>(p); }
inline u64 VT(u64 va) { return P(ar.at(va)); }
inline i32 sar(u32 v, int n) { return static_cast<i32>(v) >> n; }

// ---- reimpls portáveis ----

// 0x140ed0250 / ed3f90 / ed4000 / ed4030 / ed4060 / ed5fa0 (corpos idênticos)
char* reimpl_init_id(char* t) {
    w64(t, 0, 8);
    w64(t, 0x10, 0);
    w64(t, 0x8, 0);
    w32(t, 0x18, 0x3f800000);
    return t;
}
char* reimpl_ctor_12d2e0(char* t, u32 b, u64 c) {
    w64(t, 0, VT(0x140fc8dd8ull));
    w8(t, 8, 0);
    w64(t, 0, VT(0x140fc8e38ull));
    w32(t, 0x10, b);
    w64(t, 0x18, c);
    return t;
}
char* reimpl_ctor_3a0cb0(char* t) {
    w64(t, 0, VT(0x14104d638ull));
    for (int o = 8; o <= 0x20; o += 8) w64(t, o, 0);
    return t;
}
char* reimpl_ctor_5230e0(char* t) {
    w64(t, 0, VT(0x140fea7b0ull));
    for (int o = 8; o <= 0x18; o += 8) w64(t, o, 0);
    w32(t, 0x20, 0xffffffffu);
    return t;
}
void reimpl_ctor_57bca0(char* t) {
    w64(t, 0, VT(0x141064e20ull));
    w64(t, 8, VT(0x141064eb0ull));
    w64(t, 8, VT(0x141064d58ull));
    w64(t, 0, VT(0x141064d90ull));
}
char* reimpl_clear_591290(char* t) {
    char* s = t + 0x10;
    w32(s, 8, 0);
    w64(s, 0, P(s + 0xc));
    w64(s, 0, 0);
    return s + 0xc;
}
char* reimpl_zero20(char* t) {
    w64(t, 0, 0);
    w64(t, 8, 0);
    for (int o = 0; o <= 0x18; o += 8) w64(t, o, 0);
    return t;
}
char* reimpl_ctor_abef10(char* t, u32 b) {
    w64(t, 0, VT(0x1410ba848ull));
    w64(t, 0, VT(0x141160f60ull));
    w64(t, 0, VT(0x141160fa0ull));
    w32(t, 8, b);
    return t;
}
char* reimpl_ctor_6d5a60(char* t, u32 b, u64 c) {
    w64(t, 0, c);
    w32(t, 8, 1);
    w16(t, 0xc, 0);
    w32(t, 0x10, b);
    w32(t, 0x14, 0);
    w64(t, 0x18, 0);
    w64(t, 0x20, 0);
    w64(t, 0x28, 0);
    return t;
}
char* reimpl_ctor_b7fcd0(char* t, u64 b, u64 c, u64 d, u64 e) {
    w64(t, 0, VT(0x141170c40ull));
    w64(t, 0, VT(0x141170c58ull));
    w64(t, 8, b);
    w64(t, 0x10, c);
    w64(t, 0x18, d);
    w64(t, 0x20, e);
    return t;
}
char* reimpl_ctor_57baf0(char* t, u64 b) {
    w64(t, 0, VT(0x141064d90ull));
    w64(t, 8, VT(0x141064d58ull));
    w64(t, 0, VT(0x141064e20ull));
    w64(t, 8, VT(0x141064eb0ull));
    w64(t, 0x10, b);
    w8(t, 0x18, 0);
    return t;
}
char* reimpl_ctor_b19(char* t, u64 b, u32 c, u32 d, u64 vt1, u64 vt2) {
    w64(t, 0, VT(vt1));
    w64(t, 0, VT(vt2));
    w64(t, 8, b);
    w32(t, 0x10, c);
    if (static_cast<i32>(d) > 0) c = d;
    w32(t, 0x14, c);
    w64(t, 0x18, 0);
    return t;
}
char* reimpl_ctor_bb4740(char* t, u64 b, u64 c, u64 d, u64 e, u64 f) {
    w64(t, 0, VT(0x141175f68ull));
    w64(t, 8, b);
    w64(t, 0, VT(0x141176f00ull));
    w64(t, 0x10, c);
    w64(t, 0x18, d);
    w64(t, 0x20, e);
    w64(t, 0x28, f);
    return t;
}
char* reimpl_ctor_903640(char* t) {
    w64(t, 0, 0);
    const u64 vt = VT(0x140fce128ull);
    w64(t, 8, vt);
    w32(t, 0x20, 1);
    w16(t, 0x24, 1);
    w64(t, 0x28, 0);
    w64(t, 0x30, vt);
    w64(t, 0x48, 0);
    w64(t, 0x50, vt);
    w32(t, 0x68, 0);
    w64(t, 0x70, 0);
    return t;
}
char* reimpl_ctor_907a30(char* t) {
    w64(t, 0, 8);
    w64(t, 0x10, 0);
    w64(t, 8, 0);
    w32(t, 0x18, 0x3f800000);
    w32(t, 0x20, 0);
    w64(t, 0x28, 0);
    w64(t, 0x30, VT(0x140fce128ull));
    w64(t, 0x48, 0);
    w32(t, 0x50, 0);
    return t;
}
char* reimpl_ctor_92c980(char* t, u64 b, u32 c, u32 d) {
    w64(t, 0, VT(0x141126408ull));
    w64(t, 8, b);
    w64(t, 0x10, ~0ull);
    w32(t, 0x18, c);
    w32(t, 0x1c, d);
    w32(t, 0x20, 0);
    w64(t, 0x24, 3);
    w32(t, 0x2c, 0);
    w64(t, 0x30, 0);
    w64(t, 0x38, 0);
    return t;
}
char* reimpl_zero60(char* t) {
    for (int o = 0; o <= 0x58; o += 8) w64(t, o, 0);
    return t;
}
char* reimpl_str_9243(char* t, bool ult64) {
    w64(t, 8, 0);
    w64(t, 0, P(t + 0x18));
    u64 v = r64(t, 0x10);
    v &= 0x800000000000000full;
    v |= 0xf;
    v |= 0x8000000000000000ull;
    w64(t, 0x10, v);
    w8(t, 0x18, 0);
    w64(t, 0x28, 0);
    if (ult64) w64(t, 0x30, 0);
    else w32(t, 0x30, 0);
    return t;
}
char* reimpl_zero_be9fb0(char* t) {
    for (int o = 0x18; o <= 0x38; o += 8) w64(t, o, 0);
    for (int o = 0; o <= 0x30; o += 8) w64(t, o, 0);
    w32(t, 0x38, 0);
    return t;
}
int reimpl_busca_9e8320(i32 chave, const char* tab) {
    i32 lo = 0, hi = 0x100;
    do {
        i32 mid = (hi + lo) >> 1;
        if (chave < static_cast<i32>(r32(tab, mid * 4))) {
            hi = mid;
            mid = lo;
        }
        lo = mid;
    } while (hi - lo != 1);
    return lo;
}
char* reimpl_ctor_e66200(char* t) {
    w64(t, 0, VT(0x141204738ull));
    w64(t, 8, 5);
    w64(t, 0, VT(0x141207478ull));
    w64(t, 0x10, 2);
    w64(t, 0, VT(0x141207508ull));
    w32(t, 8, 4);
    w64(t, 0x10, 1);
    w64(t, 0x1c, 0);
    w32(t, 0x18, 0);
    w64(t, 0x30, 0);
    w64(t, 0x24, 0);
    return t;
}
char* reimpl_ctor_e60a80(char* t) {
    w64(t, 0, VT(0x141204738ull));
    w64(t, 8, 5);
    w64(t, 0, VT(0x1412071b8ull));
    w32(t, 8, 3);
    w64(t, 0x44, 0);
    w64(t, 0x38, 0);
    w32(t, 0x40, 0);
    w64(t, 0x20, 0);
    w64(t, 0x30, 0);
    w64(t, 0x28, 0);
    w32(t, 0xc, 0x3d066219);
    w64(t, 0x58, 0);
    w8(t, 0x60, 0);
    return t;
}
char* reimpl_ctor_114240(char* t, u32 b) {
    w64(t, 0, VT(0x140fc7288ull));
    w32(t, 8, 0);
    w64(t, 0, VT(0x140fc7298ull));
    w32(t, 0x10, b);
    w64(t, 0x38, 0);
    w64(t, 0x40, 0);
    w32(t, 0x48, 0);
    w16(t, 0x4c, 0x100);
    w8(t, 0x4e, 0);
    if (static_cast<i32>(r32(t, 0x10)) > 4) w32(t, 0x10, 4);
    for (int o = 0x18; o <= 0x30; o += 8) w64(t, o, 0);
    return t;
}
void reimpl_set_150fb0(char* obj, char* x, u8 f1, u8 f2) {
    w64(x, 0, VT(0x140fca310ull));
    if (f1) {
        w64(x, 0, VT(0x140fca360ull));
        w64(x, 8, 0);
        w64(x, 0x10, 0);
        w64(x, 0x18, 0);
        w64(obj, 0x70, P(x));
        return;
    }
    if (f2) w64(x, 0, VT(0x140fca3b0ull));
    w64(obj, 0x70, P(x));
}
int reimpl_varint_c5b900(char* dst, u64 v) {
    int n = 0;
    if (v != 0) {
        u64 i = 0;
        do {
            if (static_cast<i64>(i) >= 4) break;
            const u8 b = static_cast<u8>(v & 0x7f);
            v >>= 7;
            const u8 out = v == 0 ? b : static_cast<u8>(b | 0x80);
            n++;
            dst[i] = static_cast<char>(out);
            i++;
        } while (v != 0);
    }
    return n;
}
// ctors de array de {qword 0, vtable} a cada 0x20 bytes
char* reimpl_arr_ctor(char* t, int ultimo) {
    const u64 vt = VT(0x140fce128ull);
    for (int k = 0; k <= ultimo; k += 0x20) {
        w64(t, k, 0);
        w64(t, k + 8, vt);
    }
    return t;
}
char* reimpl_ctor_bab5a0(char* t) {
    w32(t, 0, 0xffffffffu);
    w8(t, 0x10, 0);
    w8(t, 0x27, 0x17);
    const u64 p = VT(0x1414124b0ull) | 1;
    w64(t, 8, p);
    w8(t, 0x30, 0);
    w8(t, 0x47, 0x17);
    w64(t, 0x28, p);
    w8(t, 0x50, 0);
    w8(t, 0x67, 0x17);
    w64(t, 0x48, p);
    w32(t, 0x68, 0);
    for (int o : {0x70, 0x78, 0x80, 0x88, 0x90, 0xa8, 0xb0, 0xb8, 0xc0}) w64(t, o, 0);
    w32(t, 0xc8, 0);
    w64(t, 0xd0, 0);
    w32(t, 0xd8, 0);
    w16(t, 0xdc, 0);
    w64(t, 0xe0, 0);
    w64(t, 0xe8, 0);
    w64(t, 0xf0, 0);
    return t;
}
u64 reimpl_u64toa_c6e160(char* buf, u64 cap, u32 v) {
    const u32 q = v / 10;
    u64 pos = 0;
    u32 d = v;
    if (q != 0) {
        pos = reimpl_u64toa_c6e160(buf, cap, q);
        d += q * 0xfffffff6u;
    }
    if (pos < cap) buf[pos] = static_cast<char>(static_cast<u8>(d + 0x30));
    pos++;
    if (pos < cap) buf[pos] = 0;
    return pos;
}
void reimpl_bounds_90ea10(char* t, u64 a, u64 b) {
    const u32 f = r32(t, 0x60);
    u64 r8 = 0, rdx = 0, rax = 0;
    if (f & 8) {
        r8 = r64(t, 0x38);
        rdx = r64(t, 0x40) + r8;
        rax = r8 + a;
    }
    w64(t, 8, r8);
    w64(t, 0x10, rax);
    w64(t, 0x18, rdx);
    if (f & 0x10) {
        const u64 x = r64(t, 0x38);
        u64 r9 = r64(t, 0x48) & 0x7fffffffffffffffull;
        w64(t, 0x20, x);
        r9 += x;
        w64(t, 0x28, x + b);
        w64(t, 0x30, r9);
        return;
    }
    w64(t, 0x20, 0);
    w64(t, 0x28, 0);
    w64(t, 0x30, 0);
}
// parser de quantificador "n}" / "n,m}"
const u8* reimpl_quant_a0eed0(const u8* p, char* pmin, char* pmax, char* perr) {
    i32 n = 0, m = -1;
    auto digito = [](u8 c) { return c >= 0x30 && c <= 0x39; };
    // acumula dígitos; false = estourou 0xffff
    auto acumula = [&](i32& acc) {
        u8 c = *p;
        while (digito(c)) {
            c = *p;
            acc = static_cast<i32>(static_cast<u32>(c) + (static_cast<u32>(acc) * 5u - 0x18u) * 2u);
            p++;
            if (acc > 0xffff) return false;
            c = *p;
        }
        return true;
    };
    auto fim = [&]() {
        w32(pmin, 0, static_cast<u32>(n));
        w32(pmax, 0, static_cast<u32>(m));
        return p;
    };
    if (!acumula(n)) {
        w32(perr, 0, 5);
        return p;
    }
    if (*p == 0x7d) {
        m = n;
        return fim();
    }
    const u8 c = p[1];
    p++;
    if (c == 0x7d) return fim();
    m = 0;
    if (!acumula(m)) {
        w32(perr, 0, 5);
        return p;
    }
    if (m >= n) return fim();
    w32(perr, 0, 4);
    return p;
}
u64 reimpl_tempo_c55020(i32 seg, i32 min, i32 hora, i32 dia, i32 mes, i32 ano) {
    // tabela const .rdata 0x14118e430 (dias acumulados por mês)
    static const i32 acum[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    const i32 y = static_cast<i32>(static_cast<u32>(ano) - (mes <= 1 ? 1u : 0u));
    const i32 bissextos = y / 4 + (y / 400 - y / 100) - 477;
    i64 d = bissextos;
    d += acum[mes];
    d += static_cast<i64>(static_cast<i32>(static_cast<u32>(ano) - 1970u)) * 365;
    d += static_cast<i64>(dia) - 1;
    const u64 h = static_cast<u64>(static_cast<i64>(hora)) + static_cast<u64>(d) * 24;
    const u64 mi = h * 60 + static_cast<u64>(static_cast<i64>(min));
    return mi * 60 + static_cast<u64>(static_cast<i64>(seg));
}
void reimpl_rgb_ycc_e994e0(u8* dst, const u8* src, u32 n) {
    auto sat = [](i32 v) {
        if (static_cast<u32>(v) > 255u) v = v < 0 ? 0 : (v > 255 ? 255 : v);
        return static_cast<u8>(v);
    };
    for (; n != 0; n--, src += 4, dst += 3) {
        const i32 r = src[0], g = src[1], b = src[2];
        const u32 y = static_cast<u32>(r * 0x4c8b + b * 0x1d2f + g * 0x9646 + 0x8000);
        dst[0] = static_cast<u8>(y >> 16);
        dst[1] = sat((((((b + 1) << 15) - g * 0x54cd) - r * 0x2b33) >> 16) + 128);
        dst[2] = sat(((((r + 1) << 15) - g * 0x6b2f - b * 0x14d1) >> 16) + 128);
    }
}
char* reimpl_ctor_b22da0(char* t) {
    w64(t, 0, VT(0x14116a858ull));
    w64(t, 8, 0);
    const u64 vt = VT(0x140fce128ull);
    for (int k = 0x10; k <= 0x3d0; k += 0x20) {
        w64(t, k, vt);
        if (k + 0x18 <= 0x3c8) w64(t, k + 0x18, 0);
    }
    return t;
}
int reimpl_utf16_c1b830(u32 cp, char* out, char* estado) {
    u32 s = r32(estado, 0);
    if (s & 0x3000000) {
        s &= 0xccffffffu;
        w32(estado, 0, s);
        w16(out, 0, static_cast<u16>((s & 0x3ff) | 0xdc00));
        return 0;
    }
    if (cp >= 0x110000) return 3;
    if (cp < 0x10000 && (cp & 0xf800) == 0xd800) return 3;
    if ((cp & 0xfffe) == 0xfffe) return 3;
    if (cp - 0xfdd0u <= 0x1f) return 3;
    if (cp < 0x10000) {
        w16(out, 0, static_cast<u16>(cp));
        return 0;
    }
    u32 c = ((s ^ cp) & 0xffffff) ^ s;
    c &= ~(1u << 0x19);
    c |= 1u << 0x18;
    c &= ~(1u << 0x1d);
    c |= 1u << 0x1c;
    w32(estado, 0, c);
    u16 a = static_cast<u16>((c >> 16) - 1);
    a = static_cast<u16>(a | 0xff60);
    a = static_cast<u16>(a << 6);
    a = static_cast<u16>(a | ((c >> 10) & 0x3f));
    w16(out, 0, a);
    return 2;
}
constexpr u64 kOuro = 0x9e3779b9ull;
u64 mistura(u64 x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdull;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ull;
    return x ^ (x >> 33);
}
u64 comb(u64 s, u64 v) { return s ^ ((s << 6) + v + kOuro + (s >> 2)); }
u64 reimpl_hash_6bb140(const char* k) {
    u64 h = mistura(r32(k, 0x18)) + kOuro;
    h = comb(h, mistura(r32(k, 0x1c)));
    h = comb(h, mistura(r32(k, 0x28)));
    return comb(h, mistura(r64(k, 0x20)));
}
u64 reimpl_hash_ed0820(const char* k) {
    const u64 a = mistura(r32(k, 0x18)) + 0x13c6ef372ull;
    u64 h = mistura(r32(k, 0x38)) + kOuro;
    h = comb(h, mistura(r32(k, 0x3c)));
    h = comb(h, mistura(r32(k, 0x40)));
    return comb(a, h);
}
void reimpl_pack_dc2020(u8* dst, i32 passo, const char* src) {
    for (int l = 0; l < 8; l++, dst += passo, src += 16)
        for (int c = 0; c < 8; c++) {
            i16 v;
            std::memcpy(&v, src + 2 * c, 2);
            const u8 alto = v > 0x7f ? 0xff : static_cast<u8>(static_cast<u16>(v) + 0x80);
            const u8 masc = v < -128 ? 0 : 0xff;
            dst[c] = static_cast<u8>(alto & masc);
        }
}
u8 satura_idct(u32 x) {
    i32 v = sar(x, 18);
    if (static_cast<u32>(v) > 0xff) v = (~v) >> 31;
    return static_cast<u8>(v);
}
void reimpl_idct_ea4480(char* dst, const char* src) {
    const u32 x = r32(src, 0x20);
    u32 dc = r32(src, 0);
    const u32 a = x * 0x25a1u, b = x * 0xc7cu, c = x * 0xffffe333u;
    dc <<= 13;
    const u32 d = a - b;
    const u32 e = x * 0x300bu + d + c;
    const u32 f = c + a;
    const u32 k = 0x2020000u;
    w8(dst, 0x00, satura_idct(dc + k + e));
    w8(dst, 0x38, satura_idct(dc - e + k));
    w8(dst, 0x08, satura_idct(dc + k + a));
    w8(dst, 0x30, satura_idct(dc - a + k));
    w8(dst, 0x10, satura_idct(dc + k + d));
    w8(dst, 0x28, satura_idct(dc - d + k));
    w8(dst, 0x18, satura_idct(dc + k + f));
    w8(dst, 0x20, satura_idct(dc - f + k));
}
void reimpl_idct_ea5280(char* out, const char* in) {
    u32 s[8];
    for (int i = 0; i < 8; i++) {
        i16 v;
        std::memcpy(&v, in + 2 * i, 2);
        s[i] = static_cast<u32>(static_cast<i32>(v));
    }
    const u32 z = (s[6] + s[2]) * 0x1151u;
    const u32 t2 = z - s[6] * 0x3b21u;
    const u32 t3 = s[2] * 0x187eu + z;
    const u32 e0 = (s[0] + s[4]) << 13;
    const u32 e1 = (s[0] - s[4]) << 13;
    const u32 p1 = e1 + t2, p2 = e1 - t2;
    const u32 p0 = t3 + e0, p3 = e0 - t3;
    const u32 s15 = s[1] + s[5], s37 = s[3] + s[7];
    const u32 z5 = (s15 + s37) * 0x25a1u;
    const u32 z1 = (s[1] + s[7]) * 0xffffe333u;
    const u32 z2 = (s[3] + s[5]) * 0xffffadfdu;
    const u32 z3 = z5 - s37 * 0x3ec5u;
    const u32 z4 = z5 - s15 * 0xc7cu;
    const u32 o7 = s[7] * 0x98eu + z3 + z1;
    const u32 o3 = s[3] * 0x6254u + z3 + z2;
    const u32 o5 = s[5] * 0x41b3u + z4 + z2;
    const u32 o1 = s[1] * 0x300bu + z4 + z1;
    auto d = [](u32 v) { return static_cast<u32>(sar(v + 0x400u, 11)); };
    w32(out, 0x00, d(p0 + o1));
    w32(out, 0x04, d(p1 + o3));
    w32(out, 0x1c, d(p0 - o1));
    w32(out, 0x08, d(p2 + o5));
    w32(out, 0x18, d(p1 - o3));
    w32(out, 0x14, d(p2 - o5));
    w32(out, 0x10, d(p3 - o7));
    w32(out, 0x0c, d(p3 + o7));
}
// tabela const .rdata 0x14117f180
constexpr u32 kTabBf6220[16] = {0x049396b8, 0x72a82a9b, 0xee626cca, 0x9917754f, 0x15de40b1,
    0xf5a8a9b6, 0x421eac7e, 0xa9d55c9a, 0x317fd40c, 0x04faf80d, 0x3d6be971, 0x52933cfd,
    0x27f64b7d, 0xc6f5c11b, 0xd5757e3a, 0x6c388745};
u8 reimpl_check_bf6220(const u8* p, u64 seed) {
    u8 t[4] = {0, 0, 0, 0};
    for (int i = 0; i < 30; i++) t[(seed + i) & 3] ^= p[i];
    const u64 fim = seed + 30;
    const u32 got = static_cast<u32>(t[0]) | (static_cast<u32>(t[1]) << 8) |
                    (static_cast<u32>(t[2]) << 16) | (static_cast<u32>(t[3]) << 24);
    const u32 want = static_cast<u32>(fim) ^ kTabBf6220[fim & 0xf];
    return got == want ? 1 : 0;
}

template <class F>
F orig(u64 va) {
    return reinterpret_cast<F>(ar.at(va));
}

// args escalares do caso corrente (mesmos nos dois lados)
struct Args {
    u64 a, b, c, d, e, f;
};

void run(long N, u64 seed) {
    static Args g;
    auto sorteia = [](Rng& r, char*) {
        u64* v[] = {&g.a, &g.b, &g.c, &g.d, &g.e, &g.f};
        for (u64* x : v) {
            *x = r.g();
            if (r.g() % 4 == 0) *x = r.g() % 16;
        }
    };
    using P1 = char*(MS*)(char*);
    auto ctor1 = [&](const char* nome, u64 va, auto fn) {
        auto o = orig<P1>(va);
        rodaG<1536>(
            nome, N, seed, sorteia, [&](char* m) { return P(o(m)); },
            [&](char* m) { return P(fn(m)); });
    };

    ctor1("init_ed0250", 0x140ed0250ull, reimpl_init_id);
    ctor1("init_ed3f90", 0x140ed3f90ull, reimpl_init_id);
    ctor1("init_ed4000", 0x140ed4000ull, reimpl_init_id);
    ctor1("init_ed4030", 0x140ed4030ull, reimpl_init_id);
    ctor1("init_ed4060", 0x140ed4060ull, reimpl_init_id);
    ctor1("init_ed5fa0", 0x140ed5fa0ull, reimpl_init_id);
    ctor1("ctor_3a0cb0", 0x1403a0cb0ull, reimpl_ctor_3a0cb0);
    ctor1("ctor_5230e0", 0x1405230e0ull, reimpl_ctor_5230e0);
    ctor1("clear_591290", 0x140591290ull, reimpl_clear_591290);
    ctor1("zero_72e680", 0x14072e680ull, reimpl_zero20);
    ctor1("ctor_903640", 0x140903640ull, reimpl_ctor_903640);
    ctor1("ctor_907a30", 0x140907a30ull, reimpl_ctor_907a30);
    ctor1("zero_ecaf00", 0x140ecaf00ull, reimpl_zero60);
    ctor1("str_9243b0", 0x1409243b0ull, [](char* t) { return reimpl_str_9243(t, false); });
    ctor1("str_9255d0", 0x1409255d0ull, [](char* t) { return reimpl_str_9243(t, true); });
    ctor1("zero_be9fb0", 0x140be9fb0ull, reimpl_zero_be9fb0);
    ctor1("ctor_e66200", 0x140e66200ull, reimpl_ctor_e66200);
    ctor1("ctor_e60a80", 0x140e60a80ull, reimpl_ctor_e60a80);
    ctor1("arr_b32c70", 0x140b32c70ull, [](char* t) { return reimpl_arr_ctor(t, 0x160); });
    ctor1("ctor_bab5a0", 0x140bab5a0ull, reimpl_ctor_bab5a0);
    ctor1("arr_b5a4b0", 0x140b5a4b0ull, [](char* t) { return reimpl_arr_ctor(t, 0x200); });
    ctor1("arr_b32a40", 0x140b32a40ull, [](char* t) { return reimpl_arr_ctor(t, 0x2a0); });
    ctor1("arr_b3ce10", 0x140b3ce10ull, [](char* t) { return reimpl_arr_ctor(t, 0x340); });
    ctor1("ctor_b22da0", 0x140b22da0ull, reimpl_ctor_b22da0);

    {
        auto o = orig<char*(MS*)(char*, u32, u64)>(0x14012d2e0ull);
        rodaG<512>(
            "ctor_12d2e0", N, seed, sorteia,
            [&](char* m) { return P(o(m, (u32)g.b, g.c)); },
            [&](char* m) { return P(reimpl_ctor_12d2e0(m, (u32)g.b, g.c)); });
    }
    {
        auto o = orig<void(MS*)(char*)>(0x14057bca0ull);
        rodaG<512>(
            "ctor_57bca0", N, seed, sorteia, [&](char* m) { o(m); return 0ull; },
            [&](char* m) { reimpl_ctor_57bca0(m); return 0ull; });
    }
    {
        auto o = orig<char*(MS*)(char*, u32)>(0x140abef10ull);
        rodaG<512>(
            "ctor_abef10", N, seed, sorteia, [&](char* m) { return P(o(m, (u32)g.b)); },
            [&](char* m) { return P(reimpl_ctor_abef10(m, (u32)g.b)); });
    }
    {
        auto o = orig<char*(MS*)(char*, u32, u64)>(0x1406d5a60ull);
        rodaG<512>(
            "ctor_6d5a60", N, seed, sorteia,
            [&](char* m) { return P(o(m, (u32)g.b, g.c)); },
            [&](char* m) { return P(reimpl_ctor_6d5a60(m, (u32)g.b, g.c)); });
    }
    {
        auto o = orig<char*(MS*)(char*, u64, u64, u64, u64)>(0x140b7fcd0ull);
        rodaG<512>(
            "ctor_b7fcd0", N, seed, sorteia,
            [&](char* m) { return P(o(m, g.b, g.c, g.d, g.e)); },
            [&](char* m) { return P(reimpl_ctor_b7fcd0(m, g.b, g.c, g.d, g.e)); });
    }
    {
        auto o = orig<char*(MS*)(char*, u64)>(0x14057baf0ull);
        rodaG<512>(
            "ctor_57baf0", N, seed, sorteia, [&](char* m) { return P(o(m, g.b)); },
            [&](char* m) { return P(reimpl_ctor_57baf0(m, g.b)); });
    }
    {
        auto o = orig<char*(MS*)(char*, u64, u32, u32)>(0x140b19290ull);
        rodaG<512>(
            "ctor_b19290", N, seed, sorteia,
            [&](char* m) { return P(o(m, g.b, (u32)g.c, (u32)g.d)); },
            [&](char* m) {
                return P(reimpl_ctor_b19(m, g.b, (u32)g.c, (u32)g.d, 0x1411695d0ull,
                                         0x141169638ull));
            });
    }
    {
        auto o = orig<char*(MS*)(char*, u64, u32, u32)>(0x140b192d0ull);
        rodaG<512>(
            "ctor_b192d0", N, seed, sorteia,
            [&](char* m) { return P(o(m, g.b, (u32)g.c, (u32)g.d)); },
            [&](char* m) {
                return P(reimpl_ctor_b19(m, g.b, (u32)g.c, (u32)g.d, 0x141169600ull,
                                         0x141169668ull));
            });
    }
    {
        auto o = orig<char*(MS*)(char*, u64, u64, u64, u64, u64)>(0x140bb4740ull);
        rodaG<512>(
            "ctor_bb4740", N, seed, sorteia,
            [&](char* m) { return P(o(m, g.b, g.c, g.d, g.e, g.f)); },
            [&](char* m) { return P(reimpl_ctor_bb4740(m, g.b, g.c, g.d, g.e, g.f)); });
    }
    {
        auto o = orig<char*(MS*)(char*, u64, u32, u32)>(0x14092c980ull);
        rodaG<512>(
            "ctor_92c980", N, seed, sorteia,
            [&](char* m) { return P(o(m, g.b, (u32)g.c, (u32)g.d)); },
            [&](char* m) { return P(reimpl_ctor_92c980(m, g.b, (u32)g.c, (u32)g.d)); });
    }
    {
        auto o = orig<int(MS*)(i32, const char*)>(0x1409e8320ull);
        rodaG<1536>(
            "busca_9e8320", N, seed,
            [](Rng& r, char* m) {
                i32 v = -1000;
                const bool ordenada = r.g() % 4 != 0;
                for (int i = 0; i < 256; i++) {
                    v += static_cast<i32>(r.g() % 9);
                    if (ordenada) w32(m, 4 * i, static_cast<u32>(v));
                }
                g.a = r.g() % 4 == 0 ? r.g() : static_cast<u64>(static_cast<i64>(r.g() % 2400) - 1100);
            },
            [&](char* m) { return (u64)(u32)o((i32)g.a, m); },
            [&](char* m) { return (u64)(u32)reimpl_busca_9e8320((i32)g.a, m); });
    }
    {
        auto o = orig<char*(MS*)(char*, u32)>(0x140114240ull);
        rodaG<512>(
            "ctor_114240", N, seed, sorteia, [&](char* m) { return P(o(m, (u32)g.b)); },
            [&](char* m) { return P(reimpl_ctor_114240(m, (u32)g.b)); });
    }
    {
        auto o = orig<void(MS*)(char*, char*, u64, u64)>(0x140150fb0ull);
        rodaG<512>(
            "set_150fb0", N, seed,
            [](Rng& r, char*) {
                g.c = r.g() % 3 == 0 ? r.g() : (r.g() % 2) << 8;
                g.d = r.g() % 3 == 0 ? r.g() : (r.g() % 2) << 8;
            },
            [&](char* m) { o(m, m + 0x100, g.c, g.d); return 0ull; },
            [&](char* m) {
                reimpl_set_150fb0(m, m + 0x100, (u8)g.c, (u8)g.d);
                return 0ull;
            });
    }
    {
        auto o = orig<int(MS*)(char*, u64)>(0x140c5b900ull);
        rodaG<64>(
            "varint_c5b900", N, seed,
            [](Rng& r, char*) { g.b = r.g() % 8 == 0 ? 0 : r.g() >> (r.g() % 64); },
            [&](char* m) { return (u64)(u32)o(m, g.b); },
            [&](char* m) { return (u64)(u32)reimpl_varint_c5b900(m, g.b); });
    }
    {
        auto o = orig<u64(MS*)(char*, u64, u32)>(0x140c6e160ull);
        rodaG<64>(
            "u32toa_c6e160", N, seed,
            [](Rng& r, char*) {
                g.b = r.g() % 16;
                g.c = static_cast<u32>(r.g()) >> (r.g() % 32);
            },
            [&](char* m) { return o(m, g.b, (u32)g.c); },
            [&](char* m) { return reimpl_u64toa_c6e160(m, g.b, (u32)g.c); });
    }
    {
        auto o = orig<void(MS*)(char*, u64, u64)>(0x14090ea10ull);
        rodaG<512>(
            "bounds_90ea10", N, seed, sorteia, [&](char* m) { o(m, g.b, g.c); return 0ull; },
            [&](char* m) { reimpl_bounds_90ea10(m, g.b, g.c); return 0ull; });
    }
    {
        auto o = orig<const u8*(MS*)(const u8*, char*, char*, char*)>(0x140a0eed0ull);
        rodaG<512>(
            "quant_a0eed0", N, seed,
            [](Rng& r, char* m) {
                static const char alfa[] = "0000123456789999,,}}}{ x/:";
                const int len = static_cast<int>(r.g() % 24);
                for (int i = 0; i < 64; i++)
                    m[i] = i < len ? alfa[r.g() % (sizeof(alfa) - 1)] : 0;
            },
            [&](char* m) {
                return P(o(reinterpret_cast<const u8*>(m), m + 0x100, m + 0x110, m + 0x120));
            },
            [&](char* m) {
                return P(reimpl_quant_a0eed0(reinterpret_cast<const u8*>(m), m + 0x100,
                                             m + 0x110, m + 0x120));
            });
    }
    {
        auto o = orig<u64(MS*)(i32, i32, i32, i32, i32, i32)>(0x140c55020ull);
        rodaG<8>(
            "tempo_c55020", N, seed,
            [&](Rng& r, char* m) {
                sorteia(r, m);
                g.e = r.g() % 12;
                if (r.g() % 4 != 0) g.f = 1600 + r.g() % 900;
                else g.f = r.g();
            },
            [&](char*) {
                return o((i32)g.a, (i32)g.b, (i32)g.c, (i32)g.d, (i32)g.e, (i32)g.f);
            },
            [&](char*) {
                return reimpl_tempo_c55020((i32)g.a, (i32)g.b, (i32)g.c, (i32)g.d, (i32)g.e,
                                           (i32)g.f);
            });
    }
    {
        auto o = orig<void(MS*)(char*, const char*, u32)>(0x140e994e0ull);
        rodaG<1024>(
            "rgb_ycc_e994e0", N, seed, [](Rng& r, char*) { g.c = r.g() % 33; },
            [&](char* m) { o(m, m + 0x200, (u32)g.c); return 0ull; },
            [&](char* m) {
                reimpl_rgb_ycc_e994e0(reinterpret_cast<u8*>(m),
                                      reinterpret_cast<const u8*>(m + 0x200), (u32)g.c);
                return 0ull;
            });
    }
    {
        auto o = orig<int(MS*)(u32, char*, char*)>(0x140c1b830ull);
        rodaG<64>(
            "utf16_c1b830", N, seed,
            [](Rng& r, char* m) {
                const u64 k = r.g() % 6;
                g.a = k == 0   ? r.g()
                      : k == 1 ? 0xd700 + r.g() % 0x900
                      : k == 2 ? 0xfdc0 + r.g() % 0x250
                      : k == 3 ? 0x10fff0 + r.g() % 0x20
                               : r.g() % 0x120000;
                if (r.g() % 3 != 0) w32(m, 0x20, static_cast<u32>(r.g()) & ~0x3000000u);
            },
            [&](char* m) { return (u64)(u32)o((u32)g.a, m, m + 0x20); },
            [&](char* m) { return (u64)(u32)reimpl_utf16_c1b830((u32)g.a, m, m + 0x20); });
    }
    {
        auto o = orig<u64(MS*)(u64, const char*)>(0x1406bb140ull);
        rodaG<128>(
            "hash_6bb140", N, seed, sorteia, [&](char* m) { return o(g.a, m); },
            [&](char* m) { return reimpl_hash_6bb140(m); });
    }
    {
        auto o = orig<u64(MS*)(u64, const char*)>(0x140ed0820ull);
        rodaG<128>(
            "hash_ed0820", N, seed, sorteia, [&](char* m) { return o(g.a, m); },
            [&](char* m) { return reimpl_hash_ed0820(m); });
    }
    {
        auto o = orig<void(MS*)(char*, i32, const char*)>(0x140dc2020ull);
        rodaG<1536>(
            "pack_dc2020", N, seed,
            [](Rng& r, char* m) {
                g.b = static_cast<u64>(static_cast<i64>(r.g() % 57) - 16);
                for (int i = 0; i < 64; i++)
                    if (r.g() % 2) w16(m, 0x400 + 2 * i, static_cast<u16>(r.g() % 600 - 300));
            },
            [&](char* m) { o(m + 0x100, (i32)g.b, m + 0x400); return 0ull; },
            [&](char* m) {
                reimpl_pack_dc2020(reinterpret_cast<u8*>(m + 0x100), (i32)g.b, m + 0x400);
                return 0ull;
            });
    }
    {
        auto o = orig<void(MS*)(char*, const char*)>(0x140ea4480ull);
        rodaG<256>(
            "idct_ea4480", N, seed,
            [](Rng& r, char* m) {
                if (r.g() % 4 != 0) {
                    w32(m, 0x80, static_cast<u32>(r.g() % 600) - 100);
                    w32(m, 0xa0, static_cast<u32>(r.g() % 400) - 200);
                }
            },
            [&](char* m) { o(m, m + 0x80); return 0ull; },
            [&](char* m) { reimpl_idct_ea4480(m, m + 0x80); return 0ull; });
    }
    {
        auto o = orig<void(MS*)(char*, const char*)>(0x140ea5280ull);
        rodaG<128>(
            "idct_ea5280", N, seed, [](Rng&, char*) {},
            [&](char* m) { o(m, m + 0x40); return 0ull; },
            [&](char* m) { reimpl_idct_ea5280(m, m + 0x40); return 0ull; });
    }
    {
        // retorno é bool (só AL é definido)
        auto o = orig<u8(MS*)(const u8*, u64)>(0x140bf6220ull);
        static long verdadeiros;
        verdadeiros = 0;
        rodaG<64>(
            "check_bf6220", N, seed,
            [](Rng& r, char* m) {
                g.b = r.g();
                if (r.g() % 2) {  // força casamento em metade dos casos
                    const u64 fim = g.b + 30;
                    const u32 want = static_cast<u32>(fim) ^ kTabBf6220[fim & 0xf];
                    u8 t[4] = {0, 0, 0, 0};
                    for (int i = 4; i < 30; i++) t[(g.b + i) & 3] ^= static_cast<u8>(m[i]);
                    for (int i = 0; i < 4; i++) {
                        const int k = static_cast<int>((g.b + i) & 3);
                        m[i] = static_cast<char>(t[k] ^ static_cast<u8>(want >> (8 * k)));
                    }
                }
            },
            [&](char* m) { return (u64)o(reinterpret_cast<const u8*>(m), g.b); },
            [&](char* m) {
                const u8 v = reimpl_check_bf6220(reinterpret_cast<const u8*>(m), g.b);
                verdadeiros += v;
                return (u64)v;
            });
        std::printf("  check_bf6220 casos verdadeiros=%ld\n", verdadeiros);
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
    std::printf("\n=== F4B int lote B: total difs=%ld ===\n", g_total);
    return g_total == 0 ? 0 : 1;
}

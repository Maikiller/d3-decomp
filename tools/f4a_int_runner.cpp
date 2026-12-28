// F4A runner — TIER A int (escalar, SEM arg-ponteiro). Molde arena só p/ mmap+Rng.
// Auto-contido: edite SÓ este arquivo + docs/data/f4a-int.csv.
//
// TIER A = função escalar (int/uint in, int out), sem ponteiro. Chame a original
// com args sorteados (padrão de bits completo p/ cobrir o domínio) e compare o
// retorno bit a bit (int = estrito). Reimplemente PORTÁVEL em C++.
// Regras (docs/f4-layout.md): PROIBIDO chamar a original / inline asm / truque;
// ordem das operações = ordem do disasm.
// Disasm (exe r-------- do d3rea):
//   objdump -d --start-address=0xVA --stop-address=0x(VA+tam) D3_280_x64.exe
//   uso: f4a_int_runner <exe> [N]
#include <cstddef>

#include "f4b_arena.hpp"

using namespace f4b;

namespace {

long g_dif = 0;

using i32 = std::int32_t;
using i64 = std::int64_t;

template <class Fn> Fn* orig(u64 va) { return reinterpret_cast<Fn*>(ar.at(va)); }

void relata(const char* nome, long casos, long dif) {
    std::printf("%-22s casos=%ld difs=%ld %s\n", nome, casos, dif, dif ? "FALHOU" : "OK");
    g_dif += dif;
}

// Torna gravável (só no harness) a faixa de DADOS [va, va+n) p/ armar tabelas globais.
bool libera(u64 va, u64 n) {
    const u64 ini = va & ~0xfffull, fim = (va + n + 0xfff) & ~0xfffull;
    return mprotect(ar.at(ini), fim - ini, PROT_READ | PROT_WRITE) == 0;
}

// int32 com mistura de valores pequenos, extremos e aleatórios.
u32 mix(Rng& r) {
    static const u32 e[] = {0, 1, 2, 0xffffffffu, 0x7fffffffu, 0x80000000u, 0x80000001u, 0x7ffffffeu};
    switch (r.g() % 4) {
        case 0: return static_cast<u32>(static_cast<i32>(r.g() % 201) - 100);
        case 1: return e[r.g() % 8];
        default: return r.w();
    }
}

// ---- reimpls portáveis ----

// 0x14011bdf0: preenche 32 qwords; retorna o valor (ou p+0xf8 se o ponteiro der wrap).
u64 fill32q(u64* p, u64 v) {
    const u64 b = reinterpret_cast<u64>(p), fim = b + 0xf8;
    if (b > fim) return fim;
    for (int i = 0; i < 32; i++) p[i] = v;
    return v;
}

// 0x140123950: popcount 64 bits (4 bits por iteração, a partir do topo).
u32 popcnt64(u64 x) {
    u32 a = 0, b = 0, c = 0, d = 0;
    u64 m = 0x8000000000000000ull;
    for (int i = 0; i < 16; i++) {
        a += (x & m) != 0; m >>= 1;
        b += (x & m) != 0; m >>= 1;
        c += (x & m) != 0; m >>= 1;
        d += (x & m) != 0; m >>= 1;
    }
    return d + c + b + a;
}

// preço de um bit (range coder LZMA): tabela de 512 entradas.
inline u32 preco(const u32* T, u32 v, u32 b) { return T[(((v - b) ^ (0u - b)) >> 2) & 0x1ff]; }

// 0x1401682c0: preço de árvore reversa.
u32 preco_reverso(const u32* probs, u32 n, u32 sym, const u32* T) {
    u32 soma = 0, m = 1;
    for (; n != 0; n--) {
        const u32 idx = m, b = sym & 1;
        sym >>= 1;
        m = (m + m) | b;
        soma += preco(T, probs[idx], b);
    }
    return soma;
}

// 0x14016a320: tabela de 16 preços de alinhamento (4 bits reversos).
void preenche_align(char* ctx, const u32* T) {
    auto prob = [&](u32 i) { u32 v; std::memcpy(&v, ctx + 0x28dd0 + 4ull * i, 4); return v; };
    for (u32 i = 0; i < 16; i++) {
        u32 s = i;
        const u32 b0 = s & 1; s >>= 1;
        const u32 b1 = s & 1; s >>= 1;
        const u32 b2 = s & 1; s >>= 1;
        const u32 b3 = s & 1;
        const u32 n1 = 2 | b0;
        const u32 n2 = (n1 + n1) | b1;
        const u32 n3 = (n2 + n2) | b2;
        const u32 v = preco(T, prob(n3), b3) + preco(T, prob(1), b0) + preco(T, prob(n1), b1) +
                      preco(T, prob(n2), b2);
        std::memcpy(ctx + 0x33b74 + 4ull * i, &v, 4);
    }
    const u32 z = 0;
    std::memcpy(ctx + 0x33bb4, &z, 4);
}

// 0x14016c560: preço de literal (com/sem byte de match).
u32 preco_literal(const u32* probs, u8 usa_match, u8 match, u8 sym, const u32* T) {
    u32 soma = 0, m = 1, k = 8;
    if (usa_match != 0) {
        for (;;) {
            --k;
            const u32 mb = (static_cast<u32>(match) >> k) & 1;
            const u32 b = (static_cast<u32>(sym) >> k) & 1;
            const u32 idx = (mb << 8) + 0x100 + m;
            m = (m + m) | b;
            soma += preco(T, probs[idx], b);
            if (mb != b) break;
            if (k == 0) return soma;
        }
        if (k == 0) return soma;
    }
    do {
        const u32 idx = m;
        --k;
        const u32 b = (static_cast<u32>(sym) >> k) & 1;
        m += m;
        soma += preco(T, probs[idx], b);
        m |= b;
    } while (k != 0);
    return soma;
}

// 0x14016f280: GetMatchesSpec1 (match finder BT do LZMA).
u32* bt_get_matches(u32 lenLimit, u32 curMatch, u32 pos, const u8* cur, u32* son, u32 cbp, u32 cbs,
                    u32 cut, u32* dist, u32 maxLen) {
    u32* ptr0 = son + static_cast<u32>(cbp * 2) + 1;
    u32* ptr1 = son + static_cast<u32>(cbp * 2);
    u32 len0 = 0, len1 = 0;
    u32 delta = pos - curMatch;
    for (;;) {
        if (cut == 0) break;
        --cut;
        if (delta >= cbs) break;
        u32* pair = son + static_cast<u32>(((delta > cbp ? cbs : 0u) - delta + cbp) * 2u);
        const u8* pb = cur - delta;
        u32 len = len0 < len1 ? len0 : len1;
        if (pb[len] == cur[len]) {
            while (++len != lenLimit)
                if (pb[len] != cur[len]) break;
            if (maxLen < len) {
                dist[0] = len;
                dist[1] = delta - 1;
                maxLen = len;
                dist += 2;
                if (len == lenLimit) {
                    *ptr1 = pair[0];
                    *ptr0 = pair[1];
                    return dist;
                }
            }
        }
        if (pb[len] < cur[len]) {
            *ptr1 = curMatch;
            ptr1 = pair + 1;
            pair = ptr1;
            len1 = len;
        } else {
            *ptr0 = curMatch;
            ptr0 = pair;
            len0 = len;
        }
        curMatch = *pair;
        delta = pos - curMatch;
    }
    *ptr1 = 0;
    *ptr0 = 0;
    return dist;
}

// 0x140170a50: SkipMatchesSpec.
void bt_skip(u32 lenLimit, u32 curMatch, u32 pos, const u8* cur, u32* son, u32 cbp, u32 cbs, u32 cut) {
    u32* ptr1 = son + static_cast<u32>(cbp * 2);
    u32* ptr0 = ptr1 + 1;
    u32 len0 = 0, len1 = 0;
    u32 delta = pos - curMatch;
    for (;;) {
        if (cut == 0) break;
        --cut;
        if (delta >= cbs) break;
        u32* pair = son + static_cast<u32>(((delta > cbp ? cbs : 0u) - delta + cbp) * 2u);
        const u8* pb = cur - delta;
        u32 len = len0 < len1 ? len0 : len1;
        if (pb[len] == cur[len]) {
            while (++len != lenLimit)
                if (pb[len] != cur[len]) break;
            if (len == lenLimit) {
                *ptr1 = pair[0];
                *ptr0 = pair[1];
                return;
            }
        }
        if (pb[len] < cur[len]) {
            *ptr1 = curMatch;
            len1 = len;
            ptr1 = pair + 1;
            pair = ptr1;
        } else {
            *ptr0 = curMatch;
            len0 = len;
            ptr0 = pair;
        }
        curMatch = *pair;
        delta = pos - curMatch;
    }
    *ptr1 = 0;
    *ptr0 = 0;
}

// 0x140250b50 (domínio tipo 0..6; fora disso a original lê lixo de pilha).
u32 tipo_mais(u32 tipo, u32 flag) {
    const u32 z = (flag == 0);
    if (tipo - 5u <= 1u) return z;
    static const u32 tab[5] = {2, 0, 8, 6, 4};
    return z + tab[tipo];
}

// 0x1403961c0: busca binária em registros de 0xa0 bytes.
const char* busca160(const char* tab, i32 n, i32 chave) {
    if (tab == nullptr) return nullptr;
    i32 hi = static_cast<i32>(static_cast<u32>(n) - 1u), lo = 0;
    if (hi < 0) return nullptr;
    do {
        const i32 meio = static_cast<i32>(static_cast<u32>(hi) + static_cast<u32>(lo)) >> 1;
        const char* e = tab + static_cast<i64>(meio) * 0xa0;
        i32 k;
        std::memcpy(&k, e, 4);
        if (chave > k) lo = meio + 1;
        else if (chave < k) hi = meio - 1;
        else return e;
    } while (lo <= hi);
    return nullptr;
}

// 0x1404a35a0: compara dois ids pelo grupo (2 tabelas de grupos de 3 ids, stride 0x40).
int cmp_grupo(const u32* a, const u32* b, const char* tabA, i32 na, const char* tabB, i32 nb) {
    auto acha = [](u32 v, const char* t, i32 n, i32& res) {
        for (i32 i = 0; i < n && res == 0x7fffffff; i++) {
            for (int j = 0; j < 3; j++) {
                u32 x;
                std::memcpy(&x, t + static_cast<i64>(i) * 0x40 + j * 4, 4);
                if (x == v) { res = i; break; }
            }
        }
    };
    i32 pa = 0x7fffffff, pb = 0x7fffffff;
    acha(*a, tabA, na, pa);
    acha(*a, tabB, nb, pa);
    acha(*b, tabA, na, pb);
    acha(*b, tabB, nb, pb);
    if (pa < pb) return -1;
    return pa > pb ? 1 : 0;
}

// 0x140560380
int indice_cento(int, int v) {
    static const int t[5] = {0, 100, 200, 300, 400};
    for (int i = 0; i < 5; i++)
        if (v == t[i]) return i + 1;
    return -1;
}

// 0x1409f0a10: códigos Huffman canônicos.
void huff_codigos(u32* out, const u8* lens, i32 mn, i32 mx, i32 n) {
    u32 code = 0;
    if (mn > mx) return;
    for (i64 len = mn; len <= mx; len++) {
        for (i64 i = 0; i < n; i++)
            if (static_cast<i32>(lens[i]) == static_cast<i32>(len)) out[i] = code++;
        code += code;
    }
}

// 0x140a60300: transform(first, last, out, fn).
using Mapa = u8(MS*)(int);
u8* transforma(const u8* f, const u8* l, u8* o, Mapa fn) {
    if (f != l) {
        do {
            *o = fn(*f);
            ++f;
            ++o;
        } while (f != l);
    }
    return o;
}

// 0x140b19dd0: par substituto UTF-16 -> codepoint.
u32 surrogate(u32 hi, u32 lo) { return (((hi - 0xd800u) << 10) | (lo - 0xdc00u)) + 0x10000u; }

// 0x140c15a20: mistura 128 bits (fmix64 do Murmur3).
u64 fmix64(u64 k) {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}
void mistura128(u64* out, u64 a, u64 b, u64 seed) {
    const u64 x = b ^ seed;
    u64 h1 = (a ^ seed) + x;
    u64 h2 = h1 + x;
    h1 = fmix64(h1);
    h2 = fmix64(h2);
    u64 v = h1 + h2;
    out[0] = v;
    v += h2;
    out[1] = v;
}

// 0x140c1bfc0: ns desde epoch + offset (min) -> struct tm estendida (10 ints).
void ns_para_tm(i32* tm, u64 ns, i32 offMin) {
    const u64 q = ns / 1000000000ull;
    const u32 nsec = static_cast<u32>(ns) - static_cast<u32>(q) * 1000000000u;
    const i32 off = static_cast<i32>(static_cast<u32>(offMin) * 60u);
    const i64 t = static_cast<i64>(off) + static_cast<i64>(q);
    const i64 dq = t / 86400;
    const i32 rem = static_cast<i32>(static_cast<u32>(t) - static_cast<u32>(dq) * 86400u);
    i32 days = static_cast<i32>(static_cast<u32>(dq));
    const i32 sod = rem >= 0 ? rem : static_cast<i32>(static_cast<u32>(rem) + 86400u);
    if (rem < 0) days = static_cast<i32>(static_cast<u32>(days) - 1u);
    const i32 z = static_cast<i32>(static_cast<u32>(days) + 719468u);
    const i32 sec = sod - (sod / 60) * 60;
    const i32 hora = sod / 3600;
    const i32 min = (sod - hora * 3600) / 60;
    const i32 zz = z >= 0 ? z : static_cast<i32>(static_cast<u32>(z) - 146096u);
    const i32 era = zz / 146097;
    const i32 doe = static_cast<i32>(static_cast<u32>(z) - static_cast<u32>(era) * 146097u);
    const i32 yoe = (doe / 36524 - doe / 146096 - doe / 1460 + doe) / 365;
    const i32 doy = doe - 365 * yoe - yoe / 4 + yoe / 100;
    const i32 mp = (5 * doy + 2) / 153;
    const i32 mday = doy - (153 * mp + 2) / 5 + 1;
    const i32 mon = mp + (mp < 10 ? 2 : -10);
    const i32 ano = era * 400 + yoe + (mon <= 1 ? 1 : 0);
    const i32 wd = static_cast<i32>(static_cast<u32>(days) + 4u) % 7;
    i32 yday;
    if (doy >= 0x132) {
        yday = doy - 306;
    } else {
        const bool bissexto = (ano % 4 == 0) && (ano % 100 != 0 || ano % 400 == 0);
        yday = doy + (bissexto ? 60 : 59);
    }
    tm[0] = static_cast<i32>(nsec);
    tm[1] = sec;
    tm[2] = min;
    tm[3] = hora;
    tm[4] = mday;
    tm[5] = mon;
    tm[6] = ano - 1900;
    tm[7] = wd;
    tm[8] = yday;
    tm[9] = offMin;
}

inline bool eh_hex(u8 c) {
    return static_cast<u8>(c - 0x30) <= 9 || static_cast<u8>(c - 0x61) <= 5 ||
           static_cast<u8>(c - 0x41) <= 5;
}
// combina dois dígitos hex (o 1º dígito decimal fica sem ajuste: some no shl 4).
inline u8 junta_hex(u8 a, u8 d) {
    if (static_cast<u8>(a - 0x30) > 9) {
        if (static_cast<u8>(a - 0x61) <= 5) a = static_cast<u8>(a - 0x57);
        else if (static_cast<u8>(a - 0x41) <= 5) a = static_cast<u8>(a - 0x37);
        else a = 0;
    }
    u8 c;
    if (static_cast<u8>(d - 0x30) <= 9) c = static_cast<u8>(d - 0x30);
    else if (static_cast<u8>(d - 0x61) <= 5) c = static_cast<u8>(d - 0x57);
    else if (static_cast<u8>(d - 0x41) <= 5) c = static_cast<u8>(d - 0x37);
    else c = 0;
    return static_cast<u8>(static_cast<u8>(a << 4) + c);
}

// 0x140c1d790: hex -> bytes.
i64 hex_decode(u8* out, u64 cap, const u8* in, u64 len) {
    if (in == nullptr || len == 0) return 0;
    const u8* p = in;
    if (cap != 0) {
        const u64 lim = len - 1;
        u64 n = 0;
        do {
            if (static_cast<u64>(p - in) >= lim) break;
            const u8 a = p[0];
            if (a == 0 || !eh_hex(a)) break;
            const u8 d = p[1];
            if (!eh_hex(d)) break;
            p += 2;
            out[n] = junta_hex(a, d);
            n++;
        } while (n < cap);
    }
    return static_cast<i64>(p - in) / 2;
}

// 0x140c20990: percent-decode; retorna o tamanho total necessário ou -1.
i64 percent_decode(u8* out, u64 cap, const u8* in, u64 len) {
    u64 n = 0, total = 0, i = 0;
    bool cheio = false;
    if (len == 0) return 0;
    do {
        u8 a = in[i];
        if (n >= cap) cheio = true;
        if (a == '%') {
            a = in[i + 1];
            if (!eh_hex(a)) return -1;
            const u8 d = in[i + 2];
            if (!eh_hex(d)) return -1;
            if (!cheio) out[n++] = junta_hex(a, d);
            i += 2;
        } else if (!cheio) {
            out[n++] = a;
        }
        ++total;
        ++i;
    } while (i < len);
    return static_cast<i64>(total);
}

// 0x140c24b70: CRC-32 slicing-by-4.
struct CrcTab {
    u32 t[4][256];
    CrcTab() {
        for (u32 i = 0; i < 256; i++) {
            u32 c = i;
            for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xedb88320u & (0u - (c & 1)));
            t[0][i] = c;
        }
        for (int s = 1; s < 4; s++)
            for (u32 i = 0; i < 256; i++) t[s][i] = (t[s - 1][i] >> 8) ^ t[0][t[s - 1][i] & 0xff];
    }
};
u32 crc32_s4(u32 crc, const u8* p, u64 len) {
    static const CrcTab T;
    auto passo4 = [&](u32 c) {
        return T.t[1][(c >> 16) & 0xff] ^ T.t[2][(c >> 8) & 0xff] ^ T.t[0][c >> 24] ^ T.t[3][c & 0xff];
    };
    auto le32 = [](const u8* q) { u32 v; std::memcpy(&v, q, 4); return v; };
    u32 c = ~crc;
    while (len != 0 && (reinterpret_cast<u64>(p) & 3) != 0) {
        c = (c >> 8) ^ T.t[0][(c ^ *p++) & 0xff];
        --len;
    }
    for (u64 blocos = len >> 5; blocos != 0; --blocos) {
        for (int w = 0; w < 8; w++) c = passo4(c ^ le32(p + 4 * w));
        p += 32;
    }
    len &= 31;
    for (u64 q = len >> 2; q != 0; --q) {
        c = passo4(c ^ le32(p));
        p += 4;
    }
    len &= 3;
    for (; len != 0; --len) c = (c >> 8) ^ T.t[0][(c ^ *p++) & 0xff];
    return ~c;
}

// 0x140c7a740: procura n bits zero consecutivos.
struct Bitmap {
    const u8* bits;
    u8 pad[0x338];
    i32 nbits;
};
int acha_zeros(const Bitmap* bm, i32 pos, i32 fim, i32 n) {
    u32 mask = 1u << (static_cast<u32>(pos) & 7);
    i32 run = 0;
    if (n > 0) {
        i64 by = static_cast<i64>(pos) >> 3;
        do {
            if (pos >= fim || pos >= bm->nbits) break;
            u32 dw;
            std::memcpy(&dw, bm->bits + by, 4);
            if (bm->bits[by] & static_cast<u8>(mask)) run = 0;
            else if ((pos & 0x1f) == 0 && dw == 0xffffffffu) run = 0;
            else ++run;
            if ((pos & 0x1f) == 0 && dw == 0xffffffffu) {
                by += 4;
                pos += 32;
            } else {
                ++pos;
                mask += mask;
                if ((pos & 7) == 0) {
                    mask = 1;
                    ++by;
                }
            }
        } while (run < n);
    }
    if (run == n) return static_cast<i32>(static_cast<u32>(pos) - static_cast<u32>(n));
    return -1;
}

// 0x140ca6ed0: strnicmp (ASCII, minúsculas).
int strnicmp_min(const u8* a, const u8* b, i32 n) {
    auto baixa = [](u8 c) { return static_cast<u8>(c - 0x41) <= 0x19 ? static_cast<u8>(c + 0x20) : c; };
    i32 i = 0;
    u8 x, y;
    do {
        x = baixa(*a++);
        y = baixa(*b++);
        ++i;
    } while (x != 0 && x == y && i < n);
    return static_cast<int>(static_cast<signed char>(x)) - static_cast<int>(static_cast<signed char>(y));
}

// 0x140cbcd30: permutação split-radix (recursiva).
void split_radix(u32* out, u32 a, u32 passo, i32 n, u32 mask) {
    if (n != 1) {
        for (;;) {
            const u32 prox = a + passo;
            if (n == 2) {
                out[0] = a & mask;
                out[1] = prox & mask;
                return;
            }
            const i32 meio = n / 2;
            const i32 quarto = n / 4;
            split_radix(out, a, passo * 2, meio, mask);
            split_radix(out + meio, prox, passo * 4, quarto, mask);
            a += static_cast<u32>(n - 1) * passo;
            n = quarto;
            passo *= 4;
            out += static_cast<i32>(quarto * 3);
            if (quarto == 1) break;
        }
    }
    out[0] = a & mask;
}

// 0x140d52920: intercala canais (planar -> interleaved).
void intercala(const u32* const* canais, u32* out, i32 nch, u32 frames) {
    if (frames == 0) return;
    u32 f = 0;
    do {
        for (i32 c = 0; c < nch; c++)
            out[static_cast<u32>(f * static_cast<u32>(nch) + static_cast<u32>(c))] = canais[c][f];
        ++f;
    } while (f < frames);
}

// 0x140d71af0
int teste_delta(u32 a, u32 b, u32 c, u32 d) {
    auto ab = [](u32 x) { return static_cast<i32>(x) < 0 ? 0u - x : x; };
    const u32 s1 = ab(a) + ab(b);
    const u32 s2 = ab(c) + ab(d);
    const u32 s3 = ab(a + c) + ab(b + d);
    const i32 l = static_cast<i32>(s2 - s3 + s1);
    const i32 r = static_cast<i32>(s3) >> 4;
    return l < r;
}

// 0x140d725b0: mul 32x32 -> 64 em meias-palavras.
void mul64(u32 a, u32 b, u32* out) {
    const u32 bl = b & 0xffff, bh = b >> 16, al = a & 0xffff, ah = a >> 16;
    const u32 p1 = bl * ah;
    const u32 meio = bh * al + p1;
    const u32 carry = meio < p1;
    u32 hi = (carry << 16) + bh * ah + (meio >> 16);
    u32 lo = bl * al;
    const u32 ms = meio << 16;
    lo += ms;
    out[0] = lo;
    hi += (lo < ms);
    out[1] = hi;
}

// 0x140d79120: insertion sort (int crescente).
void ordena(u32 n, i32* a) {
    for (u32 i = 1; i < n; i++) {
        u32 j = i;
        do {
            const i32 atual = a[j];
            --j;
            const i32 ant = a[j];
            if (atual >= ant) break;
            a[j + 1] = ant;
            a[j] = atual;
        } while (j != 0);
    }
}

// 0x140d7da30: (x*z + y*w + 0x2000) >> 14 em meias-palavras.
u32 sar32(u32 v, int s) { return static_cast<u32>(static_cast<i32>(v) >> s); }
u32 dot_q14(u32 x, u32 y, u32 z, u32 w) {
    u32 yl = y & 0xffff;
    u32 hx = sar32(x, 16) * z;
    const u32 lx = (x & 0xffff) * z;
    const u32 lo1 = (hx << 16) + lx;
    hx = sar32(hx, 16);
    hx += (lo1 < lx);
    yl *= w;
    const u32 hy = sar32(y, 16) * w;
    hx += sar32(lx, 31);
    const u32 t = (hy << 16) + yl;
    u32 c = t < yl;
    const u32 lo = t + lo1;
    c += (lo < lo1);
    u32 hi = sar32(yl, 31) + (sar32(hy, 16) + hx + c);
    const u32 s = sar32(hi, 31);
    const u32 l2 = s + lo;
    hi += s + (l2 < lo);
    const u32 l3 = l2 + 0x2000;
    hi += (l3 < l2);
    return (hi << 18) | (l3 >> 14);
}

// 0x140dba6d0: filtro de deblocking, 8 colunas na borda horizontal.
void deblock8(u8* src, i32 stride, const i32* tab) {
    const i64 s = stride;
    for (int x = 0; x < 8; x++) {
        u8* pc = src + x;
        u8* pb = pc - s;
        const int C = *pc;
        const int B = *pb;
        const int D = pb[2 * s];
        const int A = pc[-2 * s];
        const i32 d = static_cast<i32>((static_cast<i64>((C - B) * 3 - D + A) + 4) >> 3);
        const u32 v = static_cast<u32>(tab[d]);
        auto satura = [](u32 soma) {
            const u8 teto = static_cast<i32>(soma) > 255 ? 255 : static_cast<u8>(soma);
            return static_cast<u8>(teto & static_cast<u8>((soma >> 31) - 1u));
        };
        *pb = satura(static_cast<u32>(B) + v);
        const u32 C2 = *pc;
        *pc = satura(C2 - v);
    }
}

// 0x140e44530: ordena 3 chaves com comparador.
using Menor = u8(MS*)(const u64*, const u64*);
void ordena3(u64* a, u64* b, u64* c, Menor menor) {
    auto troca = [](u64* p, u64* q) { const u64 t = *p; const u64 u = *q; *q = t; *p = u; };
    if (menor(b, a)) troca(a, b);
    if (menor(c, b)) {
        troca(b, c);
        if (menor(b, a)) troca(a, b);
    }
}

// 0x140e97260: igualdade case-insensitive (maiúsculas).
int iguais_ci(const u8* a, const u8* b) {
    auto alta = [](u8 c) { return static_cast<u8>(c - 0x61) <= 0x19 ? static_cast<u8>(c - 0x20) : c; };
    for (;;) {
        const u8 x = alta(*a++), y = alta(*b++);
        if (x != y) return 0;
        if (x == 0) return 1;
    }
}

// callbacks próprios do harness (passados às duas versões).
MS u8 cb_mapa(int c) { return static_cast<u8>(c * 7 + 3); }
MS u8 cb_menor(const u64* x, const u64* y) { return (*x & 7) < (*y & 7); }

// ---- comparações ----

u32 T_preco[512];

void arma_tabela_preco(Rng& r) {
    for (u32& v : T_preco) v = r.w();
    std::memcpy(ar.at(0x14146a850), T_preco, sizeof(T_preco));
}

// bytes "de texto": enviesado p/ letras, hex, '%' e NUL.
u8 ch(Rng& r) {
    static const char s[] = "aAbBfFgGzZ0129%@[`{_ ";
    const u32 k = r.w();
    if (k % 16 == 0) return 0;
    if (k % 16 == 1) return static_cast<u8>(k >> 8);
    return static_cast<u8>(s[(k >> 8) % (sizeof(s) - 1)]);
}
u8 hx(Rng& r) {
    static const char* s = "0123456789abcdefABCDEF";
    const u32 k = r.w();
    if (k % 40 == 0) return static_cast<u8>(k >> 8);
    return static_cast<u8>(s[(k >> 8) % 22]);
}

void run_escalares(long N, u64 seed) {
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<u32 MS(u64)>(0x140123950);
        for (long i = 0; i < N; i++) {
            u64 x = r.g();
            if (i % 8 == 0) x &= r.g() & r.g();
            if (i % 101 == 0) x = (i & 1) ? ~0ull : 0;
            d += o(x) != popcnt64(x);
        }
        relata("popcnt64@140123950", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<u32 MS(u32, u32)>(0x140250b50);
        for (long i = 0; i < N; i++) {
            const u32 t = r.w() % 7, f = (r.w() & 1) ? 0 : r.w();
            d += o(t, f) != tipo_mais(t, f);
        }
        relata("tipo_mais@140250b50", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<int MS(int, int)>(0x140560380);
        for (long i = 0; i < N; i++) {
            const int a = static_cast<int>(r.w());
            int v = static_cast<int>(mix(r));
            if (r.g() & 1) v = static_cast<int>(r.g() % 7) * 100 - 100;
            d += o(a, v) != indice_cento(a, v);
        }
        relata("indice@140560380", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<u32 MS(u32, u32)>(0x140b19dd0);
        for (long i = 0; i < N; i++) {
            const u32 a = mix(r), b = mix(r);
            d += o(a, b) != surrogate(a, b);
        }
        relata("surrogate@140b19dd0", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u64*, u64, u64, u64)>(0x140c15a20);
        for (long i = 0; i < N; i++) {
            const u64 a = r.g(), b = r.g(), s = (i & 7) ? r.g() : 0;
            u64 x[2], y[2];
            o(x, a, b, s);
            mistura128(y, a, b, s);
            d += x[0] != y[0] || x[1] != y[1];
        }
        relata("mistura@140c15a20", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<i32* MS(i32*, u64, i32)>(0x140c1bfc0);
        for (long i = 0; i < N; i++) {
            u64 ns = r.g();
            if (i % 3 == 1) ns %= 4000000000ull * 1000000000ull;
            if (i % 3 == 2) ns %= 200000ull * 1000000000ull;
            const i32 off = (i & 1) ? static_cast<i32>(mix(r)) : static_cast<i32>(r.g() % 2881) - 1440;
            i32 x[10], y[10];
            const bool ret = o(x, ns, off) == x;
            ns_para_tm(y, ns, off);
            d += !ret || std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("ns_tm@140c1bfc0", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<int MS(u32, u32, u32, u32)>(0x140d71af0);
        for (long i = 0; i < N; i++) {
            const u32 a = mix(r), b = mix(r), c = mix(r), e = mix(r);
            d += o(a, b, c, e) != teste_delta(a, b, c, e);
        }
        relata("delta@140d71af0", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u32, u32, u32*)>(0x140d725b0);
        for (long i = 0; i < N; i++) {
            const u32 a = mix(r), b = mix(r);
            u32 x[2], y[2];
            o(a, b, x);
            mul64(a, b, y);
            d += x[0] != y[0] || x[1] != y[1];
        }
        relata("mul64@140d725b0", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<u32 MS(u32, u32, u32, u32)>(0x140d7da30);
        for (long i = 0; i < N; i++) {
            const u32 a = mix(r), b = mix(r), c = mix(r), e = mix(r);
            d += o(a, b, c, e) != dot_q14(a, b, c, e);
        }
        relata("dot_q14@140d7da30", N, d);
    }
}

void run_lzma(long N, u64 seed) {
    {
        Rng r(seed);
        arma_tabela_preco(r);
        long d = 0;
        static u32 probs[1024];
        for (u32& v : probs) v = r.w();
        auto o = orig<u32 MS(const u32*, u32, u32)>(0x1401682c0);
        for (long i = 0; i < N; i++) {
            probs[r.g() % 1024] = (i & 1) ? r.w() : r.w() % 2048;
            const u32 n = r.w() % 11, s = r.w();
            d += o(probs, n, s) != preco_reverso(probs, n, s, T_preco);
        }
        relata("preco_rev@1401682c0", N, d);
    }
    {
        Rng r(seed);
        arma_tabela_preco(r);
        long d = 0;
        static u32 probs[0x400];
        for (u32& v : probs) v = r.w() % 2048;
        auto o = orig<u32 MS(const u32*, u32, u32, u32)>(0x14016c560);
        for (long i = 0; i < N; i++) {
            probs[r.g() % 0x400] = (i & 1) ? r.w() : r.w() % 2048;
            const u32 flag = (r.w() & 1) ? 0 : r.w();
            const u32 sym = r.w();
            const u32 m = (r.w() & 1) ? sym ^ (r.w() & (0xffu >> (r.w() % 9))) : r.w();
            d += o(probs, flag, m, sym) !=
                 preco_literal(probs, static_cast<u8>(flag), static_cast<u8>(m), static_cast<u8>(sym), T_preco);
        }
        relata("preco_lit@14016c560", N, d);
    }
    {
        Rng r(seed);
        arma_tabela_preco(r);
        long d = 0;
        constexpr std::size_t kCtx = 0x34000;
        std::vector<char> x(kCtx), y(kCtx);
        for (std::size_t k = 0; k < kCtx; k += 4) {
            const u32 v = r.w();
            std::memcpy(&x[k], &v, 4);
        }
        y = x;
        auto o = orig<void MS(char*)>(0x14016a320);
        const long M = N / 4;
        for (long i = 0; i < M; i++) {
            for (int k = 0; k < 40; k++) {
                const u32 v = r.w();
                const std::size_t off = (k < 32) ? 0x28dd0 + 4 * static_cast<std::size_t>(k)
                                                 : 0x33b74 + 4 * static_cast<std::size_t>(r.w() % 17);
                std::memcpy(&x[off], &v, 4);
                std::memcpy(&y[off], &v, 4);
            }
            o(x.data());
            preenche_align(y.data(), T_preco);
            // faixa de entrada+saída em todo caso; buffer inteiro periodicamente.
            bool dif = std::memcmp(&x[0x33b00], &y[0x33b00], 0x100) != 0 ||
                       std::memcmp(&x[0x28d00], &y[0x28d00], 0x200) != 0;
            if (i % 1000 == 0) dif = dif || x != y;
            d += dif;
        }
        d += x != y;
        relata("align@14016a320", M, d);
    }
    {
        Rng r(seed);
        long d1 = 0, d2 = 0;
        auto o1 = orig<u32* MS(u32, u32, u32, const u8*, u32*, u32, u32, u32, u32*, u32)>(0x14016f280);
        auto o2 = orig<void MS(u32, u32, u32, const u8*, u32*, u32, u32, u32)>(0x140170a50);
        static u8 hist[256];
        for (long i = 0; i < N; i++) {
            const u32 cbs = 1 + r.w() % 24, cbp = r.w() % cbs;
            const u32 lenLimit = 1 + r.w() % 32, cut = r.w() % 20;
            const u32 alfa = 1 + r.w() % 4;
            for (u8& b : hist) b = static_cast<u8>(r.w() % alfa);
            const u8* cur = hist + 64;
            const u32 pos = (i & 1) ? 1000 + r.w() % 1000 : r.w();
            auto casa = [&] { return pos - r.w() % (cbs + 3); };
            u32 son0[52], sx[52], sy[52];
            for (u32& v : son0) v = casa();
            const u32 cm = casa();
            u32 dx[80], dy[80];
            for (int k = 0; k < 80; k++) dx[k] = dy[k] = 0xabababab;
            const u32 maxLen = r.w() % lenLimit;
            std::memcpy(sx, son0, sizeof(son0));
            std::memcpy(sy, son0, sizeof(son0));
            u32* px = o1(lenLimit, cm, pos, cur, sx, cbp, cbs, cut, dx, maxLen);
            u32* py = bt_get_matches(lenLimit, cm, pos, cur, sy, cbp, cbs, cut, dy, maxLen);
            d1 += (px - dx) != (py - dy) || std::memcmp(sx, sy, sizeof(sx)) || std::memcmp(dx, dy, sizeof(dx));
            std::memcpy(sx, son0, sizeof(son0));
            std::memcpy(sy, son0, sizeof(son0));
            o2(lenLimit, cm, pos, cur, sx, cbp, cbs, cut);
            bt_skip(lenLimit, cm, pos, cur, sy, cbp, cbs, cut);
            d2 += std::memcmp(sx, sy, sizeof(sx)) != 0;
        }
        relata("bt_get@14016f280", N, d1);
        relata("bt_skip@140170a50", N, d2);
    }
}

void run_cmp_grupo(long N, u64 seed) {
    if (!libera(0x14109d760, 8) || !libera(0x1417605cc, 0x3000)) {
        relata("cmp_grupo@1404a35a0", 0, 1);
        return;
    }
    Rng r(seed);
    long d = 0;
    char* gA = static_cast<char*>(ar.at(0x1417605cc));
    char* gB = static_cast<char*>(ar.at(0x14176278c));
    i32* cnt = static_cast<i32*>(ar.at(0x14109d760));
    const i32 salvo0 = cnt[0], salvo1 = cnt[1];
    auto o = orig<int MS(const u32*, const u32*)>(0x1404a35a0);
    for (long i = 0; i < N; i++) {
        const i32 na = static_cast<i32>(r.w() % 8) - 1, nb = static_cast<i32>(r.w() % 8) - 1;
        const u32 dom = 2 + r.w() % 30;
        for (int e = 0; e < 8; e++)
            for (int j = 0; j < 3; j++) {
                const u32 va = r.w() % dom, vb = r.w() % dom;
                std::memcpy(gA + e * 0x40 + j * 4, &va, 4);
                std::memcpy(gB + e * 0x40 + j * 4, &vb, 4);
            }
        cnt[0] = na;
        cnt[1] = nb;
        const u32 a = r.w() % dom, b = r.w() % dom;
        d += o(&a, &b) != cmp_grupo(&a, &b, gA, na, gB, nb);
    }
    cnt[0] = salvo0;
    cnt[1] = salvo1;
    relata("cmp_grupo@1404a35a0", N, d);
}

void run_buffers(long N, u64 seed) {
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<u64 MS(u64*, u64)>(0x14011bdf0);
        for (long i = 0; i < N; i++) {
            u64 x[36], y[36];
            for (int k = 0; k < 36; k++) x[k] = y[k] = 0x1111111111111111ull * (k % 7);
            const u64 v = r.g();
            const u64 a = o(x + 2, v), b = fill32q(y + 2, v);
            d += a != b || std::memcmp(x, y, sizeof(x));
        }
        relata("fill32q@14011bdf0", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        static char tab[64 * 0xa0];
        auto o = orig<const char* MS(const char*, i32, i32)>(0x1403961c0);
        for (long i = 0; i < N; i++) {
            const i32 n = static_cast<i32>(r.w() % 66) - 2;
            i32 k = static_cast<i32>(r.w() % 50) - 100;
            const bool ordenado = (r.w() & 7) != 0;
            for (int e = 0; e < 64; e++) {
                k = ordenado ? k + static_cast<i32>(r.w() % 4) : static_cast<i32>(mix(r));
                std::memcpy(tab + e * 0xa0, &k, 4);
            }
            i32 chave = static_cast<i32>(mix(r));
            if (r.w() & 3) std::memcpy(&chave, tab + (r.w() % 64) * 0xa0, 4);
            const char* t = (i % 97 == 0) ? nullptr : tab;
            d += o(t, n, chave) != busca160(t, n, chave);
        }
        relata("busca160@1403961c0", N, d);
    }
    run_cmp_grupo(N, seed);
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u32*, const u8*, i32, i32, i32)>(0x1409f0a10);
        for (long i = 0; i < N; i++) {
            u8 lens[40];
            u32 x[40], y[40];
            const i32 n = static_cast<i32>(r.w() % 43) - 2;
            const i32 mn = static_cast<i32>(r.w() % 20) - 2, mx = static_cast<i32>(r.w() % 24) - 2;
            for (int k = 0; k < 40; k++) {
                lens[k] = static_cast<u8>(r.w() % 22);
                x[k] = y[k] = 0xcdcdcdcd;
            }
            o(x, lens, mn, mx, n);
            huff_codigos(y, lens, mn, mx, n);
            d += std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("huff@1409f0a10", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<u8* MS(const u8*, const u8*, u8*, Mapa)>(0x140a60300);
        for (long i = 0; i < N; i++) {
            u8 in[32], x[40], y[40];
            for (u8& b : in) b = static_cast<u8>(r.w());
            std::memset(x, 0x5a, sizeof(x));
            std::memset(y, 0x5a, sizeof(y));
            const u32 n = r.w() % 33;
            const u8* a = o(in, in + n, x, cb_mapa);
            const u8* b = transforma(in, in + n, y, cb_mapa);
            d += (a - x) != (b - y) || std::memcmp(x, y, sizeof(x));
        }
        relata("transforma@140a60300", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<i64 MS(u8*, u64, const u8*, u64)>(0x140c1d790);
        for (long i = 0; i < N; i++) {
            u8 in[72], x[48], y[48];
            for (u8& b : in) b = hx(r);
            if (r.w() & 1) in[r.w() % 72] = static_cast<u8>(r.w() & 1 ? 0 : r.w());
            std::memset(x, 0x5a, sizeof(x));
            std::memset(y, 0x5a, sizeof(y));
            const u64 cap = r.w() % 40, len = r.w() % 70;
            const u8* p = (i % 89 == 0) ? nullptr : in;
            const i64 a = o(x, cap, p, len), b = hex_decode(y, cap, p, len);
            d += a != b || std::memcmp(x, y, sizeof(x));
        }
        relata("hex_dec@140c1d790", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<i64 MS(u8*, u64, const u8*, u64)>(0x140c20990);
        for (long i = 0; i < N; i++) {
            u8 in[48], x[48], y[48];
            const u32 pp = 1 + r.w() % 12;
            for (u8& b : in) b = (r.w() % pp == 0) ? '%' : hx(r);
            std::memset(x, 0x5a, sizeof(x));
            std::memset(y, 0x5a, sizeof(y));
            const u64 cap = r.w() % 44, len = r.w() % 40;
            const i64 a = o(x, cap, in, len), b = percent_decode(y, cap, in, len);
            d += a != b || std::memcmp(x, y, sizeof(x));
        }
        relata("pct_dec@140c20990", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        static u8 buf[1024];
        for (u8& b : buf) b = static_cast<u8>(r.w());
        auto o = orig<u32 MS(u32, const u8*, u64)>(0x140c24b70);
        for (long i = 0; i < N; i++) {
            buf[r.w() % 1024] = static_cast<u8>(r.w());
            const u32 off = r.w() % 16, len = (i % 16 == 0) ? r.w() % 1000 : r.w() % 100;
            const u32 c = mix(r);
            d += o(c, buf + off, len) != crc32_s4(c, buf + off, len);
        }
        relata("crc32@140c24b70", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<int MS(const Bitmap*, i32, i32, i32)>(0x140c7a740);
        static u8 bits[80];
        static Bitmap bm;
        static_assert(offsetof(Bitmap, nbits) == 0x340);
        bm.bits = bits;
        for (long i = 0; i < N; i++) {
            const u32 modo = r.w() % 4;
            for (int k = 0; k < 80; k += 4) {
                u32 v = r.w();
                if (modo == 1) v &= r.w() & r.w() & r.w();
                if (modo == 2) v = (r.w() % 3 == 0) ? 0xffffffffu : (r.w() & 1 ? 0u : v);
                if (modo == 3) v |= r.w() | r.w();
                std::memcpy(bits + k, &v, 4);
            }
            bm.nbits = static_cast<i32>(r.w() % 512);
            const i32 pos = static_cast<i32>(r.w() % ((r.w() & 1) ? 512 : 64));
            const i32 fim = static_cast<i32>(r.w() % 512);
            const i32 n = static_cast<i32>(r.w() % ((r.w() & 1) ? 10 : 80)) - 2;
            d += o(&bm, pos, fim, n) != acha_zeros(&bm, pos, fim, n);
        }
        relata("acha_zeros@140c7a740", N, d);
    }
    {
        Rng r(seed);
        long d1 = 0, d2 = 0;
        auto o1 = orig<int MS(const u8*, const u8*, i32)>(0x140ca6ed0);
        auto o2 = orig<int MS(const u8*, const u8*)>(0x140e97260);
        for (long i = 0; i < N; i++) {
            u8 a[24], b[24];
            for (int k = 0; k < 24; k++) {
                a[k] = ch(r);
                b[k] = a[k];
                const u32 m = r.w() % 16;
                if (m < 5 && ((a[k] | 0x20) >= 'a' && (a[k] | 0x20) <= 'z')) b[k] ^= 0x20;
                else if (m == 5) b[k] = ch(r);
                else if (m == 6) b[k] ^= 0x20;
            }
            a[23] = b[23] = 0;
            const i32 n = static_cast<i32>(r.w() % 28) - 2;
            d1 += o1(a, b, n) != strnicmp_min(a, b, n);
            d2 += o2(a, b) != iguais_ci(a, b);
        }
        relata("strnicmp@140ca6ed0", N, d1);
        relata("iguais_ci@140e97260", N, d2);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u32*, u32, u32, i32, u32)>(0x140cbcd30);
        for (long i = 0; i < N / 4; i++) {
            u32 x[264], y[264];
            for (int k = 0; k < 264; k++) x[k] = y[k] = 0xcdcdcdcd;
            const i32 n = 1 << (r.w() % ((i % 16 == 0) ? 9 : 6));
            const u32 a = mix(r), s = mix(r), m = (r.w() & 1) ? static_cast<u32>(n - 1) : mix(r);
            o(x, a, s, n, m);
            split_radix(y, a, s, n, m);
            d += std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("split_radix@140cbcd30", N / 4, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(const u32* const*, u32*, i32, u32)>(0x140d52920);
        static u32 planos[12][16];
        const u32* canais[12];
        for (int c = 0; c < 12; c++) {
            canais[c] = planos[c];
            for (u32& v : planos[c]) v = r.w();
        }
        for (long i = 0; i < N; i++) {
            planos[r.w() % 12][r.w() % 16] = r.w();
            const i32 nch = static_cast<i32>(r.w() % 14) - 1;
            const u32 fr = r.w() % 17;
            u32 x[200], y[200];
            for (int k = 0; k < 200; k++) x[k] = y[k] = 0xcdcdcdcd;
            o(canais, x, nch, fr);
            intercala(canais, y, nch, fr);
            d += std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("intercala@140d52920", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u32, i32*)>(0x140d79120);
        for (long i = 0; i < N; i++) {
            i32 x[24], y[24];
            for (int k = 0; k < 24; k++) x[k] = y[k] = static_cast<i32>(mix(r));
            const u32 n = r.w() % 25;
            o(n, x);
            ordena(n, y);
            d += std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("ordena@140d79120", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u8*, i32, const i32*)>(0x140dba6d0);
        static i32 tab[1024];
        for (long i = 0; i < N; i++) {
            if (i % 64 == 0)
                for (i32& v : tab) v = (i & 64) ? static_cast<i32>(mix(r)) : static_cast<i32>(r.w() % 601) - 300;
            u8 x[256], y[256];
            const u32 modo = r.w() % 3;
            for (int k = 0; k < 256; k++)
                x[k] = y[k] = static_cast<u8>(modo == 0 ? r.w() : modo == 1 ? (r.w() & 1 ? 255 : 0) : 120 + r.w() % 16);
            const i32 mag = static_cast<i32>(r.w() % 33);
            const i32 stride = (r.w() & 1) ? mag : -mag;
            o(x + 128, stride, tab + 512);
            deblock8(y + 128, stride, tab + 512);
            d += std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("deblock@140dba6d0", N, d);
    }
    {
        Rng r(seed);
        long d = 0;
        auto o = orig<void MS(u64*, u64*, u64*, Menor)>(0x140e44530);
        for (long i = 0; i < N; i++) {
            u64 x[3], y[3];
            for (int k = 0; k < 3; k++) x[k] = y[k] = r.g();
            // às vezes com ponteiros repetidos (aliasing).
            const int p = (i % 8 == 0) ? static_cast<int>(r.w() % 3) : 0;
            const int q = (i % 8 == 0) ? static_cast<int>(r.w() % 3) : 1;
            const int s = (i % 8 == 0) ? static_cast<int>(r.w() % 3) : 2;
            o(x + p, x + q, x + s, cb_menor);
            ordena3(y + p, y + q, y + s, cb_menor);
            d += std::memcmp(x, y, sizeof(x)) != 0;
        }
        relata("ordena3@140e44530", N, d);
    }
}

void run(long N, u64 seed) {
    std::printf("--- semente 0x%llx ---\n", (unsigned long long)seed);
    run_escalares(N, seed);
    // páginas de dados usadas como tabelas globais precisam ser graváveis no harness.
    if (!libera(0x14146a850, sizeof(T_preco))) {
        relata("mprotect_tabela", 0, 1);
        return;
    }
    run_lzma(N, seed);
    run_buffers(N, seed);
}

}  // namespace

int main(int argc, char** argv) {
    const char* exe = argc > 1 ? argv[1] : "D3_280_x64.exe";
    long N = argc > 2 ? std::atol(argv[2]) : 400000;
    if (!ar.carrega(exe)) {
        std::fprintf(stderr, "falha ao carregar %s\n", exe);
        return 2;
    }
    for (u64 s : {1ull, 2ull, 0x5eed1234ull}) run(N, s);
    std::printf("\n=== F4A int: total difs=%ld ===\n", g_dif);
    return g_dif == 0 ? 0 : 1;
}

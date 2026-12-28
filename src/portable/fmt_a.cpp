// fmt_a front (0xc00000-0xc2ffff): port of the pure hash/text functions. See fmt_a.hpp.
#include "d3priv/fmt_a.hpp"
#include "d3priv/rnd_b.hpp"

#include <cstring>

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

template <class T>
T le(const void* p, std::size_t o) {
    T v;
    std::memcpy(&v, static_cast<const u8*>(p) + o, sizeof v);
    return v;
}
template <class T>
void grava(void* p, std::size_t o, T v) {
    std::memcpy(static_cast<u8*>(p) + o, &v, sizeof v);
}
u32 rotl32(u32 v, int s) { return (v << s) | (v >> (32 - s)); }
u64 fmix_passo(u64 x, u64 k) {
    x ^= x >> 33;
    return x * k;
}
bool eh_digito(u8 c) { return static_cast<u8>(c - '0') <= 9; }
bool eh_hex(u8 c) {
    return eh_digito(c) || static_cast<u8>(c - 'a') <= 5 || static_cast<u8>(c - 'A') <= 5;
}
u8 hex_alto(u8 c) {  // the digit stays in ASCII: the shl 4 discards the 0x3
    if (eh_digito(c)) return c;
    if (static_cast<u8>(c - 'a') <= 5) return static_cast<u8>(c - 0x57);
    return static_cast<u8>(c - 0x37);
}
u8 hex_baixo(u8 c) { return eh_digito(c) ? static_cast<u8>(c - '0') : hex_alto(c); }
u8 hex_byte(u8 a, u8 b) { return static_cast<u8>((hex_alto(a) << 4) + hex_baixo(b)); }
bool eh_sep(char c) { return c == '/' || c == '\\'; }
bool eh_espaco(u8 c) { return c == 0x20 || static_cast<u8>(c - 9) <= 4; }

unsigned digitos(u32 v) {
    unsigned n = 1;
    while (v >= 10) {
        v /= 10;
        n++;
    }
    return n;
}
void escreve_decimal(char* p, u32 v, unsigned n) {
    for (unsigned k = n; k-- > 0;) {
        p[k] = static_cast<char>('0' + v % 10);
        v /= 10;
    }
}

template <class T>
u64 parse_digitos(const u8* s, u64 n, T* out, u8* estouro) {
    T acc = 0;
    *estouro = 0;
    u64 i = 0;
    for (; i < n; i++) {
        const u64 d = static_cast<u64>(static_cast<std::int64_t>(static_cast<std::int8_t>(s[i])) - '0');
        if (d >= 10) break;
        const T novo = static_cast<T>(d + static_cast<u64>(acc) * 10);
        if (novo < acc) *estouro = 1;
        acc = novo;
    }
    *out = acc;
    return i;
}

template <class T>
u64 parse_com_sinal(const u8* s, u64 n, T* out, u8* estouro) {
    *out = 0;
    *estouro = 0;
    u64 i = 0;
    while (i < n && eh_espaco(s[i])) i++;
    if (i >= n) return 0;
    const u8 c = s[i];
    if (c == '+' || c == '-') i++;
    T mag = 0;
    u8 ovf = 0;
    const u64 lidos = parse_digitos<T>(s + i, n - i, &mag, &ovf);
    if (!lidos) return 0;
    if (c == '-') {
        // unsigned: "-0" is 0; any other negative is overflow with 0
        if (ovf || mag) *estouro = 1;
        *out = 0;
    } else if (ovf) {
        *estouro = 1;
        *out = static_cast<T>(~static_cast<T>(0));
    } else {
        *out = mag;
    }
    return lidos + i;
}

template <class Aceita>
bool valida_url(const u8* s, u64 n, Aceita aceita) {
    for (u64 i = 0; i < n; i++) {
        const u8 c = s[i];
        if (c == '%' && i < n - 2 && eh_hex(s[i + 1]) && eh_hex(s[i + 2])) {
            i += 2;
            continue;
        }
        if (!aceita(c)) return false;
    }
    return true;
}

}  // namespace

// ---- hash ----
void murmur3_32_corpo(u32* h, const u32* blocos, u64 n) {
    if (!n) return;
    u32 acc = *h;
    for (u64 i = 0; i < n; i++) {
        const u32 k = rotl32(blocos[i] * 0xcc9e2d51u, 15) * 0x1b873593u;
        acc = rotl32(acc ^ k, 13) * 5 + 0xe6546b64u;
        *h = acc;
    }
}
void murmur3_32_cauda(u32* h, const u8* t, u64 len) {
    u32 k = 0;
    switch (len & 3) {
        case 3: k = static_cast<u32>(t[2]) << 16; [[fallthrough]];
        case 2: k ^= static_cast<u32>(t[1]) << 8; [[fallthrough]];
        case 1:
            k ^= t[0];
            *h ^= rotl32(k * 0xcc9e2d51u, 15) * 0x1b873593u;
            break;
        default: break;
    }
}
u32 murmur3_fmix32(u32 h, u32 len) {
    u32 x = h ^ len;
    x = (x ^ (x >> 16)) * 0x85ebca6bu;
    x = (x ^ (x >> 13)) * 0xc2b2ae35u;
    return x ^ (x >> 16);
}
u32 murmur3_32(const void* k, u64 len, u32 semente) {
    u32 h = semente;
    const u32* b = static_cast<const u32*>(k);
    const u64 n = len >> 2;
    murmur3_32_corpo(&h, b, n);
    murmur3_32_cauda(&h, reinterpret_cast<const u8*>(b + n), len);
    return murmur3_fmix32(h, static_cast<u32>(len));
}
void murmur3_128_final(u64* out, u64 h1, u64 h2, u64 len) {
    constexpr u64 c1 = 0xff51afd7ed558ccdull, c2 = 0xc4ceb9fe1a85ec53ull;
    const u64 b = h2 ^ len;
    const u64 a = (h1 ^ len) + b;
    const u64 soma = a + b;
    u64 x = fmix_passo(a, c1);
    x = fmix_passo(x, c2);
    x ^= x >> 33;
    u64 y = fmix_passo(soma, c1);
    y = fmix_passo(y, c2);
    y ^= y >> 33;
    out[0] = x + y;
    out[1] = x + y + y;
}

// ---- number <-> text ----
u32 u32_para_texto(char* buf, u64 cap, u32 v) {
    const unsigned n = digitos(v);
    if (cap >= n) escreve_decimal(buf, v, n);
    return n;
}
bool multiplo_de_pow5(u64 v, u32 p) {
    u32 n = 0;
    while (v % 5 == 0) {
        v /= 5;
        n++;
    }
    return n >= p;
}
u64 texto_para_u8_digitos(const u8* s, u64 n, u8* out, u8* estouro) {
    u8 acc = 0;
    *estouro = 0;
    u64 i = 0;
    for (; i < n; i++) {
        const u8 d = static_cast<u8>(s[i] - '0');  // c1f6e0: only the low byte
        if (d >= 10) break;
        const u8 novo = static_cast<u8>(d + acc * 10);
        if (novo < acc) *estouro = 1;
        acc = novo;
    }
    *out = acc;
    return i;
}
u64 texto_para_u32_digitos(const u8* s, u64 n, u32* out, u8* estouro) {
    return parse_digitos<u32>(s, n, out, estouro);
}
u64 texto_para_u64_digitos(const u8* s, u64 n, u64* out, u8* estouro) {
    return parse_digitos<u64>(s, n, out, estouro);
}
u64 texto_para_u8(const u8* s, u64 n, u8* out, u8* estouro) {
    *out = 0;
    *estouro = 0;
    u64 i = 0;
    while (i < n && eh_espaco(s[i])) i++;
    if (i >= n) return 0;
    const u8 c = s[i];
    if (c == '+' || c == '-') i++;
    u8 mag = 0, ovf = 0;
    const u64 lidos = texto_para_u8_digitos(s + i, n - i, &mag, &ovf);
    if (!lidos) return 0;
    if (c == '-') {
        if (ovf || mag) *estouro = 1;
        *out = 0;
    } else if (ovf) {
        *estouro = 1;
        *out = 0xff;
    } else {
        *out = mag;
    }
    return lidos + i;
}
u64 texto_para_u32(const u8* s, u64 n, u32* out, u8* estouro) {
    return parse_com_sinal<u32>(s, n, out, estouro);
}
u64 texto_para_u64(const u8* s, u64 n, u64* out, u8* estouro) {
    return parse_com_sinal<u64>(s, n, out, estouro);
}
u64 hex_decodifica(u8* dst, u64 cap, const u8* src, u64 n) {
    if (!src || !n) return 0;
    u64 pos = 0, k = 0;
    if (cap) {
        while (pos < n - 1) {
            const u8 a = src[pos];
            if (!a || !eh_hex(a)) break;
            const u8 b = src[pos + 1];
            if (!eh_hex(b)) break;
            pos += 2;
            dst[k++] = hex_byte(a, b);
            if (k >= cap) break;
        }
    }
    return static_cast<u64>(static_cast<std::int64_t>(pos) / 2);
}
u64 percent_decodifica(u8* dst, u64 cap, const u8* src, u64 n) {
    u64 escrito = 0, total = 0;
    bool cheio = false;
    for (u64 i = 0; i < n; i++) {
        const u8 c = src[i];
        if (escrito >= cap) cheio = true;
        if (c == '%') {
            const u8 a = src[i + 1];
            if (!eh_hex(a)) return ~0ull;
            const u8 b = src[i + 2];
            if (!eh_hex(b)) return ~0ull;
            if (!cheio) dst[escrito++] = hex_byte(a, b);
            i += 2;
        } else if (!cheio) {
            dst[escrito++] = c;
        }
        total++;
    }
    return total;
}

// ---- UTF-8 ----
bool utf8_byte_inicial(u8 c, u32* est) {
    if (c < 0x80) {
        *est = ((*est & 0xff000000u) | c) & 0xcfffffffu;
        return true;
    }
    if ((c & 0xe0) == 0xc0) {
        if (c < 0xc2) return false;
        *est = (((c & 0x1fu) | (*est & 0xff000000u)) & ~(1u << 29)) | (1u << 28);
        return true;
    }
    if ((c & 0xf0) == 0xe0) {
        *est = (((c & 0xfu) | (*est & 0xff000000u)) & ~(1u << 28)) | (1u << 29);
        return true;
    }
    if ((c & 0xf8) == 0xf0 && c < 0xf5) {
        *est = (c & 7u) | (*est & 0xff000000u) | 0x30000000u;
        return true;
    }
    return false;
}
bool utf8_byte_continua(u8 c, u32* est) {
    const u32 s = *est;
    if ((c & 0xc0) != 0x80) {
        *est = s & 0xcfffffffu;
        return false;
    }
    *est = (((s & 0x3ffffu) << 6) | (c & 0x3fu)) | (s & 0xff000000u);
    return true;
}
bool utf8_valida_segundo(u8 c, u32* est) {
    const u32 s = *est, k = (s >> 28) & 3, low = s & 0xffffffu;
    bool ok = true;
    if (k == 1) ok = low >= 2;
    else if (k == 2) ok = low == 0 ? c >= 0xa0 : low == 0xd ? c < 0xa0 : true;
    else if (k == 3) ok = low == 0 ? c >= 0x90 : low == 4 ? c < 0x90 : true;
    if (!ok) *est = s & 0xcfffffffu;
    return ok;
}
int utf8_passo(u8 c, u32* cp, u32* est) {
    const u32 cont = (*est >> 26) & 3;
    u32 s;
    if (cont == 0) {
        if (!utf8_byte_inicial(c, est)) return 3;
        s = *est;
        if (!(s & 0x30000000u)) {
            *cp = s & 0xffffffu;
            return 0;
        }
        *est = (s & ~(1u << 27)) | (1u << 26);
        return 1;
    }
    if (cont == 1 && !utf8_valida_segundo(c, est)) {
        *est &= 0xf3ffffffu;
        return 3;
    }
    s = *est;
    if (s & 0x30000000u) {
        if (!utf8_byte_continua(c, est)) {
            *est &= 0xf3ffffffu;
            return 3;
        }
        s = *est;
        const u32 novo = ((s + 0x4000000u) ^ s) & 0x0c000000u;
        const u32 ecx = novo ^ s;
        const u32 rem = (ecx >> 28) - 1;
        const u32 edx = (((rem << 28) ^ ecx) & 0x30000000u) ^ ecx;
        *est = edx;
        s = edx;
        if (rem & 3) return 1;
    }
    s &= 0xf3ffffffu;
    *est = s;
    const u32 v = s & 0xffffffu;
    if (v < 0x110000 && ((v & 0xfffe) == 0xfffe || v - 0xfdd0 <= 0x1f)) return 3;
    *cp = v;
    return 0;
}
int utf8_para_utf16(u8 c, u16* out, u32* est) {
    u32 s = *est;
    if (!(s & 0x3000000u)) {
        u32 cp = 0;
        const int r = utf8_passo(c, &cp, est);
        if (r) return r;
        s = (cp & 0xffffffu) | (*est & 0xff000000u);
        *est = s;
    }
    return utf32_para_utf16(s & 0xffffffu, out, est);  // 0x140c1b830 (rnd_b)
}
u32 utf8_inicio_do_char(const u8* p, i32 i) {
    const u8* q = p + i;
    if ((*q & 0xc0) == 0x80) {
        do {
            --q;
        } while ((*q & 0xc0) == 0x80);
    }
    return static_cast<u32>(q - p);
}

// ---- paths ----
bool nome_e_ponto(const char* s) { return s[0] == '.' && (!s[1] || (s[1] == '.' && !s[2])); }
const char* caminho_ultimo_componente(const char* s) {
    const char* ult = nullptr;
    for (const char* p = s; *p; p++)
        if (eh_sep(*p)) ult = p;
    return ult ? ult + 1 : s;
}
const char* caminho_ponto_extensao(const char* s) {
    const char* ext = nullptr;
    bool inicio = true;
    const char* p = s;
    for (; *p; p++) {
        if (eh_sep(*p)) {
            ext = nullptr;
            inicio = true;
        } else if (*p == '.' && !inicio) {
            ext = p;
        } else {
            inicio = false;
        }
    }
    return ext ? ext : p;
}
bool caminho_absoluto(const char* s) {
    if (eh_sep(s[0])) return true;
    if (!s[0]) return false;
    u64 i = 1;
    bool sep = false;
    for (; s[i] && s[i] != ':'; i++)
        if (eh_sep(s[i])) sep = true;
    if (s[i] != ':' || sep) return false;
    return eh_sep(s[i + 1]);
}
void caminho_normaliza(char* dst, u64 cap, const char* src) {
    const u64 base = reinterpret_cast<u64>(dst);
    const u64 lim = base + cap - 1;
    char* d = dst;
    const char* seg = src;
    const char* cur = src;
    i32 fundo = 0, sobe = 0;
    auto poe = [&](char c) {
        if (reinterpret_cast<u64>(d) < lim) *d++ = c;
    };
    for (;;) {
        const char c = *cur;
        const char* fim = cur++;
        if (!eh_sep(c) && c) continue;
        u64 len = static_cast<u64>(fim - seg);
        bool dois = false;
        if (len == 1 && *seg == '.') {
            len = 0;
        } else if (len == 2 && seg[0] == '.' && seg[1] == '.') {
            if (fundo) {
                len = 0;
                if (d > dst) {
                    do {
                        --d;
                    } while (*d != '/' && d > dst);
                }
                --fundo;
            }
            dois = true;
        }
        // empty segment: advances, except in the cases that still ask for a slash
        const bool pula = len == 0 && d != dst && !(d == dst + 1 && *dst == '/') && c;
        if (!pula) {
            if ((seg == src && fim == src && c) ||
                (seg == src + 1 && fim == src + 1 && d == dst + 1 && *dst == '/' && c)) {
                poe('/');
                seg = cur;
                continue;
            }
            if (fundo || sobe) poe('/');
            if (len) {
                for (u64 k = 0; k < len; k++)
                    if (reinterpret_cast<u64>(d) < lim) *d++ = seg[k];
                if (dois) ++sobe;
                else ++fundo;
            }
        }
        seg = cur;
        if (!c) break;
    }
    *d = 0;
    if (dst[0] && dst[1] == ':' && dst[2] == '/' && static_cast<u32>(dst[0] - 'A') <= 0x19)
        dst[0] = static_cast<char>(dst[0] + 0x20);
}

// ---- URL ----
bool url_char_base64(u8 c) {
    if (static_cast<u8>(c - 'a') <= 25) return true;
    const u8 d = static_cast<u8>(c - 0x2b);
    return d <= 0x2f && ((0xffffffc07fedull >> d) & 1);
}
bool url_char_nao_reservado(u8 c) {
    if (static_cast<u8>(c - 'a') <= 25) return true;
    const u32 d = static_cast<u32>(c) - 0x2d;
    if (d <= 0x32 && ((0x43ffffff01ffbull >> d) & 1)) return true;
    return c == '~';
}
bool url_char_subdelim(u8 c) { return c <= 0x3d && ((0x28001fd200000000ull >> c) & 1); }
bool url_char_pchar(u8 c) {
    return url_char_nao_reservado(c) || url_char_subdelim(c) || c == ':' || c == '@';
}
bool url_valida_caminho(const u8* s, u64 n) {
    return valida_url(s, n, [](u8 c) { return url_char_pchar(c) || c == '/' || c == ' '; });
}
bool url_valida_userinfo(const u8* s, u64 n) {
    return valida_url(s, n, [](u8 c) {
        return url_char_nao_reservado(c) || url_char_subdelim(c) || c == ':' || c == ' ';
    });
}
bool url_valida_reg_name(const u8* s, u64 n) {
    return valida_url(s, n,
                      [](u8 c) { return url_char_nao_reservado(c) || url_char_subdelim(c); });
}
bool url_valida_pchar_esp(const u8* s, u64 n) {
    return valida_url(s, n, [](u8 c) { return url_char_pchar(c) || c == ' '; });
}
bool query_busca_param(const void* obj, const char* nome, FatiaTexto* out) {
    out->p = nullptr;
    out->len = 0;
    const char* p = le<const char*>(obj, 0x28);
    if (!p) return false;
    // prefix: the n bytes of the key (without NUL) equal to those of the name
    auto igual = [nome](const char* chave, u64 n) {
        for (u64 k = 0; k < n; k++) {
            if (chave[k] != nome[k]) return false;
        }
        return true;
    };
    for (;;) {
        const char* valor = nullptr;
        const char* chave = p;
        while (*p && *p != '&') {
            if (*p++ == '=') {
                if (igual(chave, static_cast<u64>(p - 1 - chave))) valor = p;
            }
        }
        if (valor) {
            out->p = valor;
            out->len = static_cast<u64>(p - valor);
            return true;
        }
        if (igual(chave, static_cast<u64>(p - chave))) return true;
        if (!*p) return false;
        ++p;
    }
}

// ---- writer ----
namespace {
template <class T>
void escreve_n(void* w, const T* s, T c, u64 n) {
    while (n) {
        const u64 cur = le<u64>(w, 0x10);
        std::int64_t usado = static_cast<std::int64_t>(cur - le<u64>(w, 8));
        usado >>= sizeof(T) - 1;
        --n;
        if (static_cast<u64>(usado) >= le<u64>(w, 0x18)) break;
        const T v = s ? *s++ : c;
        std::memcpy(reinterpret_cast<void*>(cur), &v, sizeof v);
        grava<u64>(w, 0x10, le<u64>(w, 0x10) + sizeof(T));
    }
}
}  // namespace
void escritor_enche(void* w, u8 c, u64 n) {
    grava<u64>(w, 0x20, le<u64>(w, 0x20) + n);
    if (le<u64>(w, 8)) escreve_n<u8>(w, nullptr, c, n);
}
void escritor_copia(void* w, const u8* s, u64 n) {
    grava<u64>(w, 0x20, le<u64>(w, 0x20) + n);
    if (le<u64>(w, 8)) escreve_n<u8>(w, s, 0, n);
}
void escritor_enche_sem_total(void* w, u8 c, u64 n) { escreve_n<u8>(w, nullptr, c, n); }
void escritor_copia_sem_total(void* w, const u8* s, u64 n) { escreve_n<u8>(w, s, 0, n); }
void escritor_copia_w(void* w, const u16* s, u64 n) { escreve_n<u16>(w, s, 0, n); }
void escritor_enche_w(void* w, u16 c, u64 n) { escreve_n<u16>(w, nullptr, c, n); }
u32 escritor_termina_total(void* w) {
    const u64 cap = le<u64>(w, 0x18);
    if (cap) {
        if (le<u64>(w, 0x20) >= cap) grava<u64>(w, 0x10, cap - 1 + le<u64>(w, 8));
        *reinterpret_cast<u8*>(le<u64>(w, 0x10)) = 0;
    }
    return le<u32>(w, 0x20);
}
u64 escritor_termina(void* w) {
    u64 cur = le<u64>(w, 0x10);
    const u64 buf = le<u64>(w, 8), cap = le<u64>(w, 0x18);
    u64 r = cur - buf;
    if (r >= cap) {
        cur = buf - 1 + cap;
        r = cap - 1;
        grava<u64>(w, 0x10, cur);
    }
    *reinterpret_cast<u8*>(cur) = 0;
    return r;
}
u64 escritor_termina_w(void* w) {
    u64 cur = le<u64>(w, 0x10);
    const u64 buf = le<u64>(w, 8), cap = le<u64>(w, 0x18);
    u64 r = static_cast<u64>(static_cast<std::int64_t>(cur - buf) >> 1);
    if (r >= cap) {
        cur = buf + (cap - 1) * 2;
        grava<u64>(w, 0x10, cur);
        r = cap - 1;
    }
    const u16 z = 0;
    std::memcpy(reinterpret_cast<void*>(cur), &z, 2);
    return r;
}
int texto_copia_um_char(char* dst, u64 cap, const char* src) {
    if (cap > 1) {
        dst[0] = *src;
        dst[1] = 0;
    } else if (cap) {
        dst[0] = 0;
    }
    if (cap > 1) dst[1] = 0;  // the original rewrites the terminator
    return 1;
}

// ---- printf arguments ----
void fmt_arg_estende(i32 tipo, u64 v, u64* out) {
    *out = 0;
    switch (tipo) {
        case 1: *out = static_cast<u8>(v); break;
        case 2: case 3: *out = static_cast<u16>(v); break;
        case 4: case 5: case 7: *out = static_cast<u32>(v); break;
        case 6: case 8: case 9: case 13: case 14: case 15: *out = v; break;
        default: break;
    }
}
bool fmt_args_numera(void* lista) {
    u8* no = le<u8*>(lista, 0x300);
    if (!no) return true;
    const u8 primeiro = no[0x38];
    u8 seq = primeiro == 0xff ? 0 : 0xff;
    for (; no; no = le<u8*>(no, 0x18)) {
        if (primeiro == 0xff) {
            if (le<i32>(no, 0) == -2) {
                const i32 v = static_cast<std::int8_t>(seq++);
                no[0x14] |= 0x40;
                grava<i32>(no, 0, v);
            }
            if (le<i32>(no, 4) == -2) {
                const i32 v = static_cast<std::int8_t>(seq++);
                no[0x14] |= 0x80;
                grava<i32>(no, 4, v);
            }
            no[0x38] = seq++;
        } else {
            const i32 pos = static_cast<std::int8_t>(no[0x38]);
            if (pos - static_cast<std::int8_t>(seq) > 1) return false;
            seq = static_cast<u8>(pos);
        }
    }
    return true;
}
bool fmt_args_insere(void* lista, void* pno) {
    u8* no = static_cast<u8*>(pno);
    if (!le<u64>(lista, 0x310)) grava(lista, 0x310, no);
    else grava(le<u8*>(lista, 0x318), 0x20, no);
    grava(lista, 0x318, no);
    grava<u64>(no, 0x20, 0);
    u32 n = le<u32>(lista, 0x324) + 1;
    grava(lista, 0x324, n);
    if (no[0x14] & 0x40) grava(lista, 0x324, ++n);
    if (no[0x14] & 0x80) grava(lista, 0x324, ++n);
    if (no[8] == '%') return false;
    u8* at = le<u8*>(lista, 0x300);
    if (!at) {
        grava(lista, 0x300, no);
        grava(lista, 0x308, no);
        grava<u64>(no, 0x18, 0);
        return false;
    }
    const u8 pos = no[0x38];
    if ((at[0x38] != 0xff) != (pos != 0xff)) return true;
    if (pos == 0xff) {
        grava(le<u8*>(lista, 0x308), 0x18, no);
        grava(lista, 0x308, no);
        grava<u64>(no, 0x18, 0);
        return false;
    }
    u8* ant = nullptr;
    while (at && static_cast<std::int8_t>(at[0x38]) < static_cast<std::int8_t>(pos)) {
        ant = at;
        at = le<u8*>(at, 0x18);
    }
    if (ant) grava(ant, 0x18, no);
    else grava(lista, 0x300, no);
    grava(no, 0x18, at);
    if (!at) grava(lista, 0x308, no);
    return false;
}

// ---- classification / maps ----
int double_classifica(double d) {
    u64 b;
    std::memcpy(&b, &d, 8);
    const u32 lo = static_cast<u32>(b), hi = static_cast<u32>(b >> 32);
    if (!(hi & 0x7ff00000u)) {
        if (hi & 0xfffffu) return -2;
        return lo ? -2 : 0;
    }
    if ((hi & 0x7ff00000u) != 0x7ff00000u) return -1;
    const u32 m = hi & 0xfffffu;
    if (!m && !lo) return 1;
    if (!(hi & 0x80000u)) return 3;
    if (static_cast<i32>(hi) < 0 && !lo) return m == 0x80000u ? 4 : 2;
    return 2;
}
int erro_win32_para_codigo(u32 e) {
    switch (e) {
        case 0: return 0;
        case 2: case 3: return 5;
        case 5: return 2;
        case 0x70: return 4;
        case 0xb7: return 3;
        case 0xe8: return 6;
        default: return 1;
    }
}
u8 codigo_para_grupo(u32 c) {
    static const u8 t[9] = {0, 1, 2, 2, 2, 2, 3, 4, 5};
    return c <= 8 ? t[c] : 2;
}
bool erro_socket_para_codigo(i32 e, i32* out) {
    switch (e) {
        case 0: *out = 0; return true;
        case 8: case 0x2afb: *out = 5; return true;
        case 0x2726: case 0x273c: case 0x273f: *out = 4; return true;
        case 0x277d: *out = 3; return true;
        case 0x2af9: *out = 2; return true;
        case 0x2afa: *out = 1; return true;
        default: return false;
    }
}
int codigo_para_erro_win32(i32 c) { return c == 0 ? 0 : c == 1 ? 0x7a : c == 2 ? 0x57 : 1; }
u32 flags_remapeia(u32 f) {
    u32 r = f & 0xf;
    if (f & 0x10) r |= 0x100;
    if (f & 0x20) r |= 0x400;
    if (f & 0x40) r |= 0x800;
    if (f & 0x80) r |= 0x20000;
    return r;
}
int proto_para_enum(i32 p) {
    switch (p) {
        case 6: return 0;
        case 0x11: return 1;
        case 0: return 2;
        case 1: return 3;
        case 0xff: return 4;
        default: return -1;
    }
}
int tipo_socket_para_enum(i32 t) { return t == 1 ? 0 : t == 2 ? 1 : t == 3 ? 2 : -1; }
int familia_para_enum(i32 f) { return f == 2 ? 2 : f == 0x17 ? 3 : f ? -1 : 0; }

}  // namespace d3priv

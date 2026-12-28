// Fase 3 TXT-3: ver include/d3priv/txt_c.hpp. Fiel ao assembly, inclusive nas peculiaridades.
#include "d3priv/txt_c.hpp"

#include "d3priv/txt_a.hpp"

#include <cstring>

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

const char* acha(const char* conjunto, char c) noexcept { return std::strchr(conjunto, c); }

// soma/subtração em 32 bits com volta, como os registradores da original
i32 soma32(i32 a, i32 b) noexcept { return static_cast<i32>(static_cast<u32>(a) + static_cast<u32>(b)); }

struct SaidaData {
    char* buf;
    u64 cap;
    u64 pos;
    const TempoCalendario* t;

    void poe(char c) noexcept {
        if (pos < cap) buf[pos] = c;
        pos++;
    }
    void texto(const char* s) noexcept {
        for (; *s; s++) poe(*s);
    }
    void num(i32 v, i32 largura) noexcept {
        EscritorFixo e{buf, cap, pos};
        escritor_int_zeros(&e, v, largura);
        pos = e.pos;
    }
    // 0x140c1b940
    void sub(const char* fmt) noexcept {
        pos += fmt_data_hora(buf + pos, cap > pos ? cap - pos : 0, fmt, t);
    }
};

const char* nome_tabela(const char* const* tab, i32 n, i32 i) noexcept {
    return i >= 0 && i < n ? tab[i] : "XXX";
}

u64 tam_lider(u8 c) noexcept {
    if (c < 0x80) return 1;
    if ((c & 0xe0) == 0xc0) return 2;
    if ((c & 0xf0) == 0xe0) return 3;
    return (c & 0xf8) == 0xf0 ? 4 : 1;
}

}  // namespace

void fmt_copia_literal(Escritor* e) noexcept {
    char* p = e->buf + e->len;
    char* const fim = e->buf + e->cap;
    const char* f = e->fmt;
    if (f) {
        for (;;) {
            const char c = *f;
            if (!c) break;
            if (c != '%') {
                if (p < fim) *p++ = c;
                f++;
                continue;
            }
            const char* s = f + 1;
            char d = *s;
            if (d == '%') {
                if (p < fim) *p++ = d;
                f += 2;
                continue;
            }
            while (d && !acha("sdxf", d)) d = *++s;
            if (*s) e->fmt = s + 1;
            else e->fmt = nullptr;
            break;
        }
        // *f == 0: formato acabou; *f == '%': parou num especificador
        if (!*f) e->fmt = nullptr;
    }
    if (!e->fmt) {
        if (p < fim) *p++ = ';';
        if (p < fim) *p++ = ' ';
    }
    e->len = static_cast<u64>(p - e->buf);
}

void escritor_anexa(Escritor* e, const char* s, u64 n) noexcept {
    char* p = e->buf + e->len;
    char* const fim = e->buf + e->cap;
    for (u64 i = 0; i < n && s[i]; i++) {
        const char c = s[i];
        if (p < fim) *p++ = c;
    }
    e->len = static_cast<u64>(p - e->buf);
}

void fmt_arg_int(Escritor* e, i64 v, const char* s) noexcept {
    char tmp[64] = {};
    u64 n = 0;
    fmt_copia_literal(e);
    const char tipo = e->fmt ? e->fmt[-1] : 0;
    if (tipo == 's' && s) {
        escritor_anexa(e, s, str_len(s));
    } else {
        u64 (*const conv)(u64, char*) noexcept = tipo == 'x' ? u64_para_hex : u64_para_dec;
        if (v < 0) {
            tmp[0] = '-';
            n = conv(0 - static_cast<u64>(v), tmp + 1) + 1;
        } else {
            n = conv(static_cast<u64>(v), tmp);
        }
    }
    escritor_anexa(e, tmp, n);
}

void fmt_arg_str(Escritor* e, const char* s) noexcept {
    fmt_copia_literal(e);
    if (s) escritor_anexa(e, s, str_len(s));
    else escritor_anexa(e, "(null)", 6);
}

void bytes_inverte(char* ini, char* fim) noexcept {
    if (ini == fim) return;
    for (--fim; ini < fim; ++ini, --fim) {
        const char c = *fim;
        const char d = *ini;
        *ini = c;
        *fim = d;
    }
}

u64 u64_para_dec(u64 v, char* out) noexcept {
    char* p = out;
    do {
        *p++ = static_cast<char>('0' + v % 10);
        v /= 10;
    } while (v);
    bytes_inverte(out, p);
    return static_cast<u64>(p - out);
}

u64 u64_para_hex(u64 v, char* out) noexcept {
    char* p = out;
    do {
        *p++ = "0123456789abcdef"[v & 15];
        v >>= 4;
    } while (v);
    bytes_inverte(out, p);
    return static_cast<u64>(p - out);
}

void escritor_int_zeros(EscritorFixo* e, i32 v, i32 largura) noexcept {
    char tmp[32];
    char* p = tmp + 31;
    *p = 0;
    do {
        *--p = static_cast<char>('0' + v % 10);
        v /= 10;
    } while (v);
    const i32 n = static_cast<i32>(tmp + 31 - p);
    auto poe = [e](char c) {
        if (e->pos < e->cap) e->buf[e->pos] = c;
        e->pos++;
    };
    if (n < largura)
        for (u32 i = static_cast<u32>(largura - n); i; i--) poe('0');
    for (; *p; p++) poe(*p);
}

TempoCalendario* tempo_epoch_para_calendario(TempoCalendario* out, u64 nanos,
                                             i32 offset_min) noexcept {
    const u64 segundos = nanos / 1000000000u;
    const i32 resto_ns = static_cast<i32>(nanos - segundos * 1000000000u);
    const i64 t = static_cast<i64>(segundos) +
                  static_cast<i32>(static_cast<u32>(offset_min) * 60u);
    i32 dias = static_cast<i32>(t / 86400);
    i32 sod = static_cast<i32>(t % 86400);
    if (sod < 0) {
        sod += 86400;
        dias--;
    }
    const i32 z = dias + 719468;
    const i32 era = (z < 0 ? z - 146096 : z) / 146097;
    const i32 doe = z - era * 146097;
    const i32 yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const i32 doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const i32 mp = (5 * doy + 2) / 153;
    const i32 mes = mp + (mp < 10 ? 2 : -10);
    const i32 ano = yoe + era * 400 + (mes <= 1 ? 1 : 0);
    const bool bissexto = ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0);

    out->nanos = resto_ns;
    out->seg = sod % 60;
    out->hora = sod / 3600;
    out->min = sod % 3600 / 60;
    out->dia = doy - (153 * mp + 2) / 5 + 1;
    out->mes = mes;
    out->ano = ano - 1900;
    out->dia_semana = (dias + 4) % 7;
    out->dia_ano = doy + (doy >= 306 ? -306 : bissexto ? 60 : 59);
    out->offset_min = offset_min;
    return out;
}

u64 fmt_data_hora(char* dst, u64 cap, const char* fmt, const TempoCalendario* t) noexcept {
    static const char* const dia[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    static const char* const dia_l[] = {"Sunday",   "Monday", "Tuesday", "Wednesday",
                                        "Thursday", "Friday", "Saturday"};
    static const char* const mes[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                      "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    static const char* const mes_l[] = {"January",   "February", "March",    "April",
                                        "May",       "June",     "July",     "August",
                                        "September", "October",  "November", "December"};
    SaidaData s{dst, cap, 0, t};
    while (const char c = *fmt++) {
        if (c != '%') {
            s.poe(c);
            continue;
        }
        const char e = *fmt++;
        if (!e) break;
        switch (e) {
            case '%': s.poe('%'); break;
            case 'a': s.texto(nome_tabela(dia, 7, t->dia_semana)); break;
            case 'A': s.texto(nome_tabela(dia_l, 7, t->dia_semana)); break;
            case 'b': s.texto(nome_tabela(mes, 12, t->mes)); break;
            case 'B': s.texto(nome_tabela(mes_l, 12, t->mes)); break;
            case 'c': s.sub("%a, %d %b %Y %H:%M:%S %z"); break;
            case 'D': s.sub("%m/%d/%y"); break;
            case 'F': s.sub("%Y-%m-%d"); break;
            case 'T': s.sub("%H:%M:%S"); break;
            case 'd': s.num(t->dia, 2); break;
            case 'H': s.num(t->hora, 2); break;
            case 'I': s.num(t->hora % 12 ? t->hora % 12 : 12, 2); break;
            case 'M': s.num(t->min, 2); break;
            case 'S': s.num(t->seg, 2); break;
            case 'j': s.num(soma32(t->dia_ano, 1), 3); break;
            case 'm': s.num(soma32(t->mes, 1), 2); break;
            case 'p': s.texto(t->hora >= 12 ? "PM" : "AM"); break;
            case 'q': s.num(t->nanos / 1000, 6); break;
            case 'w':
                s.poe(static_cast<char>(static_cast<u8>(static_cast<u32>(t->dia_semana) + '0')));
                break;
            case 'y': s.num(t->ano % 100, 2); break;
            case 'Y': s.num(soma32(t->ano, 1900), 0); break;
            case 'z': {
                const i32 off = t->offset_min;
                const u32 a = off < 0 ? 0u - static_cast<u32>(off) : static_cast<u32>(off);
                s.poe(off < 0 ? '-' : '+');
                s.num(static_cast<i32>(a / 60), 2);
                s.num(static_cast<i32>(a % 60), 2);
                break;
            }
            default: break;  // especificador desconhecido some
        }
    }
    if (cap) dst[s.pos < cap ? s.pos : cap - 1] = 0;
    return s.pos;
}

char* utf8_abrevia_meio(const char* src, char* dst, u64 cap, u64 max_chars) noexcept {
    if (!dst || !src || !cap || max_chars < 3 || cap < max_chars) return nullptr;
    u64 n = 0;
    if (!utf8_valida_conta(reinterpret_cast<const u8*>(src), std::strlen(src), &n)) return nullptr;
    if (n <= max_chars) {
        str_copy_n(dst, src, cap);
        return dst;
    }
    const u64 resto = max_chars - 3;
    const u64 cabeca = resto >> 1;
    u64 pula_ate = n - cabeca;
    if (resto & 1) pula_ate--;

    const char* p = src;
    char* d = dst;
    auto passa = [&p, &d](bool copia) {
        u64 k = utf8_tam_char(reinterpret_cast<const u8*>(p));
        for (; k; k--, p++)
            if (copia) *d++ = *p;
    };
    for (u64 i = cabeca; i; i--) passa(true);
    std::memcpy(d, "...", 3);
    d += 3;
    u64 i = cabeca;
    if (i < pula_ate) {
        for (u64 k = pula_ate - i; k; k--) passa(false);
        i = pula_ate;
    }
    if (i < n)
        for (u64 k = n - i; k; k--) passa(true);
    *d = 0;
    return dst;
}

char* fmt_troca_cifrao(char* s) noexcept {
    if (char* p = std::strchr(s, '$')) {
        *p = '%';
        return p;
    }
    return s;
}

void fmt_ll_para_i64(char* s) noexcept {
    char* p = std::strstr(s, "ll");
    if (!p) return;
    std::memmove(p + 3, p + 2, std::strlen(p) - 1);
    std::memcpy(p, "I64", 3);
}

std::int32_t fmt_le_especificador(const char** fmt, i32* tipo, i32* pos) noexcept {
    const char* p = *fmt;
    i32 ret = 1;
    u32 num = 0;
    *tipo = 1;
    for (;;) {
        const signed char c = static_cast<signed char>(*p++);
        if (c >= '0' && c <= '9') {
            num = num * 10 + static_cast<u32>(c - '0');
            continue;
        }
        if (c == '$') {
            if (static_cast<i32>(num) <= 0) return -1;
            *pos = static_cast<i32>(num - 1);
            continue;
        }
        num = 0;
        switch (c) {
            case ' ': case '#': case '+': case '-': case '.':
                continue;
            case '%':
                ret = 0;
                *tipo = 5;
                break;
            case 'c': case 'd': case 'i': case 'o': case 'u': case 'x':
            case 'C': case 'D': case 'O': case 'U': case 'X':
                break;
            case 'e': case 'f': case 'g': case 'E': case 'F': case 'G':
                *tipo = 4;
                break;
            case 'p': case 's': case 'P': case 'S':
                *tipo = 2;
                break;
            case 'I':
                if (p[0] != '6' || p[1] != '4') return -1;
                p += 2;
                *tipo = 3;
                continue;
            case 'l':
                if (*p != 'l') return -1;
                p++;
                *tipo = 3;
                continue;
            default:
                return -1;
        }
        if (p - *fmt + 1 >= 0x40) return -1;
        *fmt = p;
        return ret;
    }
}

void float_texto_apara_zeros(char* s, i32 n) noexcept {
    char* p = s + (static_cast<i64>(n) - 1);
    while (p >= s && *p == '0') *p-- = 0;
    if (*p == '.' && p >= s) *p = 0;
}

u64 str_copia_ou_null(char* dst, u64 cap, const char* src) noexcept {
    const char* s = src ? src : "{null}";
    const u64 n = std::strlen(s);
    if (cap) {  // a original testa cap, não dst
        const u64 k = cap - 1 < n ? cap - 1 : n;
        std::memcpy(dst, s, k);
        dst[k] = 0;
    }
    return n;
}

u32 surrogate_junta(u32 alto, u32 baixo) noexcept {
    return (((alto - 0xd800u) << 10) | (baixo - 0xdc00u)) + 0x10000u;
}

const char* json_escape_unicode(const char* p, u32* cp) noexcept {
    const i32 n = *p == 'u' ? 4 : *p == 'U' ? 8 : 0;
    const char* q = p + 1;
    if (!hex_parse_u32(q, n, cp)) return p;
    q += n;
    u32 baixo = 0;
    if (*cp - 0xd800u <= 0x3ffu && q[0] == '\\' && q[1] == 'u' && hex_parse_u32(q + 2, 4, &baixo) &&
        baixo - 0xdc00u <= 0x3ffu) {
        *cp = surrogate_junta(*cp, baixo);
        q += 6;
    }
    return q;
}

u64 u32_para_dec_limitado(char* dst, u64 cap, u32 v) noexcept {
    const u32 q = v / 10;
    u64 n = q ? u32_para_dec_limitado(dst, cap, q) : 0;
    if (n < cap) dst[n] = static_cast<char>('0' + v % 10);
    n++;
    if (n < cap) dst[n] = 0;
    return n;
}

u64 oid_para_texto(char* dst, u64 cap, const u8* ini, const u8* fim) noexcept {
    u64 n = 0;
    auto ponto = [&] {
        if (n < cap) dst[n] = '.';
        n++;
    };
    auto numero = [&](u32 v) {
        n += n < cap ? u32_para_dec_limitado(dst + n, cap - n, v)
                     : u32_para_dec_limitado(nullptr, 0, v);
    };
    const u8* p = ini;
    const u32 b = *p++;
    n = u32_para_dec_limitado(dst, cap, b / 40);
    ponto();
    numero(b % 40);
    while (p < fim) {
        ponto();
        u32 v = 0;
        u8 c;
        do {
            if (v & 0xff000000u) return 0;
            c = *p++;
            v = (v << 7) | (c & 0x7fu);
        } while (c & 0x80);
        numero(v);
    }
    if (n < cap) dst[n] = 0;
    return n;
}

char* latin1_para_utf8(char* dst, i32 cap, const u8* src) noexcept {
    i32 n = 0;
    if (*src) {
        const i32 lim = static_cast<i32>(static_cast<u32>(cap) - 2u);
        u64 w = 0;
        do {
            if (n >= lim) break;
            const u8 c = *src++;
            char* d = dst + w++;
            if (c < 0x80) {
                *d = static_cast<char>(c);
            } else {
                *d = static_cast<char>((c >> 6) | 0xc0);
                dst[w++] = static_cast<char>((c & 0x3f) | 0x80);
                n++;
            }
            n++;
        } while (*src);
    }
    dst[n] = 0;
    return dst;
}

char* utf8_copia_chars_inteiros(char* dst, const char* src, i32 cap) noexcept {
    if (cap <= 0) return dst;
    char* d = dst;
    i32 k = static_cast<i32>(tam_lider(static_cast<u8>(*src)));
    if (k < cap) {
        for (;;) {
            if (--cap == 0) break;
            const char c = src[d - dst];
            if (!c) break;
            *d++ = c;
            if (k > 1) k--;
            else k = static_cast<i32>(tam_lider(static_cast<u8>(src[d - dst])));
            if (k >= cap) break;
        }
    }
    *d = 0;
    return dst;
}

char* utf8_anexa(char* dst, const char* src, i32 cap) noexcept {
    char* p = dst;
    if (*p) {
        do {
            if (!cap) break;
            p++;
            cap = soma32(cap, -1);
        } while (*p);
    }
    utf8_copia_chars_inteiros(p, src, cap);
    return dst;
}

char* str_maiuscula_ascii(char* s) noexcept {
    for (char* p = s; *p; p++)
        if (*p >= 'a' && *p <= 'z') *p = static_cast<char>(*p - 0x20);
    return s;
}

}  // namespace d3priv

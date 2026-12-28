#include "d3priv/txt_a.hpp"

#include <bit>

namespace d3priv {

namespace {

// tabelas .rdata 0x140fc6ee0 (comprimento), fc6eb8 (offset), fc6fe0 (prefixo)
constexpr std::uint32_t tam_lider(std::uint8_t b) {
    if (b == 0) return 0;
    if (b < 0xc0) return 1;
    if (b < 0xe0) return 2;
    if (b < 0xf0) return 3;
    if (b < 0xf8) return 4;
    if (b < 0xfc) return 5;
    return 6;
}
constexpr std::uint32_t kOffset[7] = {0,          0,          0x3080,    0xE2080,
                                      0x3C82080,  0xFA082080, 0x82082080};
constexpr std::uint8_t kPrefixo[7] = {0, 0, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc};

// endereços como inteiro: a original soma cap-1 ao ponteiro e deixa dar a volta
std::uintptr_t end_de(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }

std::uint32_t bytes_de(std::uint32_t c) {
    if (c < 0x80) return 1;
    if (c < 0x800) return 2;
    if (c < 0x10000) return 3;
    if (c < 0x200000) return 4;
    if (c < 0x4000000) return 5;
    if (c <= 0x7fffffff) return 6;
    return 2;
}

// grava len bytes de trás para frente
void grava_utf8(std::uint8_t* o, std::uint32_t c, std::uint32_t len) {
    for (std::uint32_t i = len - 1; i > 0; i--) {
        o[i] = static_cast<std::uint8_t>((c & 0x3f) | 0x80);
        c >>= 6;
    }
    o[0] = static_cast<std::uint8_t>(c | kPrefixo[len]);
}

template <class U>
char* decimal_de_tras(U u, bool neg, char* fim) {
    *fim = 0;
    char* p = fim;
    do {
        *--p = static_cast<char>('0' + u % 10);
        u /= 10;
    } while (u);
    if (neg) *--p = '-';
    return p;
}

char* decimal_para_frente(std::uint64_t v, char* buf) {
    char tmp[24];
    char* ini = decimal_de_tras(v, false, tmp + 23);
    while (*ini) *buf++ = *ini++;
    *buf = 0;
    return buf;
}

}  // namespace

std::uint64_t str_len(const char* s) noexcept {
    if (!s) return 0;
    std::uint64_t n = 0;
    while (s[n]) n++;
    return n;
}

std::int32_t str_cmp(const char* a, const char* b) noexcept {
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    for (;; a++, b++) {
        const auto x = static_cast<std::uint8_t>(*a), y = static_cast<std::uint8_t>(*b);
        if (x != y) return x < y ? -1 : 1;
        if (!x) return 0;
    }
}

std::uint64_t str_copy_n(char* dst, const char* src, std::uint64_t cap) noexcept {
    if (!cap || !dst) return 0;
    if (!src) {
        *dst = 0;
        return 0;
    }
    const std::uintptr_t fim = end_de(dst) + (cap - 1);
    char* p = dst;
    while (end_de(p) < fim) {
        const char c = *src++;
        if (!c) break;
        *p++ = c;
    }
    *p = 0;
    return static_cast<std::uint64_t>(p - dst);
}

std::uint64_t str_cat_n(char* dst, const char* src, std::uint64_t cap) noexcept {
    if (!cap || !dst) return 0;
    const std::uintptr_t fim = end_de(dst) + (cap - 1);
    char* p = dst;
    if (end_de(p) > fim) return 0;
    while (*p) {
        p++;
        if (end_de(p) > fim) return static_cast<std::uint64_t>(p - dst);
    }
    if (src) {
        while (end_de(p) < fim) {
            const char c = *src++;
            if (!c) break;
            *p++ = c;
        }
        *p = 0;
    }
    return static_cast<std::uint64_t>(p - dst);
}

bool str_igual_n(const char* a, const char* b, std::uint64_t n) noexcept {
    if (!a || !b) return false;
    for (; n; n--, a++, b++) {
        if (*a != *b) return false;
        if (!*a) break;
    }
    return true;
}

const char* str_str_n(const char* palheiro, const char* agulha, std::int64_t n) noexcept {
    if (!*agulha) return palheiro;
    const std::uint64_t la = str_len(agulha);
    std::int64_t resta = static_cast<std::int64_t>(static_cast<std::uint64_t>(n) - la + 1);
    if (resta < 0) resta = 0;
    if (!*palheiro) return nullptr;
    do {
        if (resta <= 0) break;
        if (str_igual_n(palheiro, agulha, la)) return palheiro;
        palheiro++;
        resta--;
    } while (*palheiro);
    return nullptr;
}

const char* str_rstr_n(const char* palheiro, const char* agulha, std::uint64_t n) noexcept {
    const std::uint64_t la = str_len(agulha);
    std::uint64_t lp = str_len(palheiro);
    if (lp < n) n = lp;
    const std::uintptr_t antes = end_de(palheiro) - 1;
    for (std::uintptr_t p = n - la + end_de(palheiro); p > antes; p--) {
        const char* c = reinterpret_cast<const char*>(p);
        if (str_igual_n(c, agulha, la)) return c;
    }
    return nullptr;
}

const char* str_pbrk_n(const char* s, const char* conjunto, std::int32_t n) noexcept {
    if (!s || !conjunto || !*conjunto || n < 1 || !*s) return nullptr;
    const char* fim = s + n;
    do {
        if (s >= fim) break;
        for (const char* c = conjunto; *c; c++)
            if (*c == *s) return s;
        s++;
    } while (*s);
    return nullptr;
}

char* utf8_codifica(char* out, std::uint32_t cp) noexcept {
    auto* o = reinterpret_cast<std::uint8_t*>(out);
    const std::uint32_t len = bytes_de(cp);
    if (cp > 0x7fffffff) cp = 0xfffd;
    o[len] = 0;
    if (len == 1)
        o[0] = static_cast<std::uint8_t>(cp);
    else
        grava_utf8(o, cp, len);
    return out;
}

std::uint32_t utf8_decodifica(const std::uint8_t** pp) noexcept {
    const std::uint8_t* p = *pp;
    std::uint32_t c = *p;
    const std::uint32_t len = tam_lider(static_cast<std::uint8_t>(c));
    *pp = p + len;
    if (!len) return 0;
    std::uint32_t acc = 0;
    for (std::uint32_t i = 1; i < len; i++) {
        acc += c;
        c = p[i];
        acc <<= 6;
        if ((c & 0xc0) != 0x80) return 0xfffd;
    }
    return acc + (c - kOffset[len]);
}

std::uint64_t utf8_tam_char(const std::uint8_t* p) noexcept {
    const std::uint8_t b = *p;
    if (b < 0x80) return b ? 1 : 0;
    if ((b & 0xe0) == 0xc0) return 2;
    if ((b & 0xf0) == 0xe0) return 3;
    return (b & 0xf8) == 0xf0 ? 4 : 0;
}

bool utf8_valida_conta(const std::uint8_t* s, std::uint64_t max_bytes,
                       std::uint64_t* n_chars) noexcept {
    *n_chars = 0;
    if (!max_bytes) return true;
    while (s && *s) {
        const std::uint64_t len = utf8_tam_char(s);
        s++;
        if (!len) return false;
        max_bytes--;
        for (std::uint64_t i = len - 1; i; i--) {
            if (!max_bytes) return false;
            const std::uint8_t b = *s++;
            max_bytes--;
            if ((b & 0xc0) != 0x80) return false;
        }
        ++*n_chars;
        if (!max_bytes) break;
    }
    return true;
}

std::int32_t utf16_tam_em_utf8(const std::uint16_t* s, std::int32_t n_unid,
                               std::uint32_t* consumidas) noexcept {
    if (!n_unid || !s) {
        if (consumidas) *consumidas = 0;
        return -1;
    }
    const std::uintptr_t fim =
        n_unid < 0 ? ~std::uintptr_t{0}
                   : end_de(s) + 2ull * static_cast<std::uint32_t>(n_unid);
    const std::uint16_t* p = s;
    std::uint32_t total = 0;
    std::int32_t ret = -1;
    while (end_de(p) < fim) {
        std::uint32_t c = *p++;
        if (c - 0xd800u <= 0x3ff) {
            if (end_de(p) >= fim) break;
            const std::uint32_t b = *p;
            if (b - 0xdc00u <= 0x3ff) {
                c = (c << 10) + 0xfca02400u + b;
                p++;
            }
        }
        total += bytes_de(c);
        if (!c) {
            ret = static_cast<std::int32_t>(total);
            break;
        }
    }
    if (consumidas) *consumidas = static_cast<std::uint32_t>(p - s);
    return ret;
}

std::int32_t utf16_para_utf8(char* dst, std::uint32_t cap, const std::uint16_t* src,
                             std::int32_t n, std::uint32_t* usados_dst,
                             std::uint32_t* usados_src) noexcept {
    const std::uintptr_t fim_src =
        n < 0 ? ~std::uintptr_t{0} : end_de(src) + 2ull * static_cast<std::uint32_t>(n);
    const std::uintptr_t fim_dst = end_de(dst) + cap;
    const std::uint16_t* p = src;
    auto* o = reinterpret_cast<std::uint8_t*>(dst);
    std::int32_t ret = -1;
    while (end_de(p) < fim_src) {
        std::uint32_t c = *p;
        std::uint32_t unid = 1;
        if (c >= 0xd800 && c <= 0xdbff) {
            if (end_de(p + 1) >= fim_src) break;
            const std::uint32_t b = p[1];
            if (b >= 0xdc00 && b <= 0xdfff) {
                c = (c << 10) + 0xfca02400u + b;
                unid = 2;
            }
        }
        if (!c) {
            if (end_de(o) >= fim_dst) {
                ret = 1;
            } else {
                *o++ = 0;
                ret = 0;
            }
            break;
        }
        const std::uint32_t len = bytes_de(c);
        if (end_de(o) + len > fim_dst) {
            ret = static_cast<std::int32_t>(len);
            break;
        }
        if (len == 1)
            *o = static_cast<std::uint8_t>(c);
        else
            grava_utf8(o, c, len);
        o += len;
        p += unid;
    }
    if (usados_src) *usados_src = static_cast<std::uint32_t>(p - src);
    if (usados_dst)
        *usados_dst = static_cast<std::uint32_t>(end_de(o) - end_de(dst));
    return ret;
}

std::int32_t utf8_para_utf16(std::uint16_t* dst, std::uint32_t cap_unid, const std::uint8_t* src,
                             std::int32_t n, std::uint32_t* usados_dst,
                             std::uint32_t* usados_src) noexcept {
    const std::uintptr_t fim_src =
        n < 0 ? ~std::uintptr_t{0} : end_de(src) + static_cast<std::uint32_t>(n);
    const std::uintptr_t fim_dst = end_de(dst) + 2ull * cap_unid;
    const std::uint8_t* p = src;
    std::uint16_t* o = dst;
    std::int32_t ret = -1;
    while (end_de(p) < fim_src) {
        const std::uint32_t len = tam_lider(*p);
        if (end_de(p) + len > fim_src) {
            ret = -static_cast<std::int32_t>(len);
            break;
        }
        std::uint32_t c = 0;
        for (std::uint32_t i = 0; i < len; i++) c = (c << 6) + p[i];
        if (len) c -= kOffset[len];
        if (end_de(o) >= fim_dst) {
            ret = 1;
            break;
        }
        if (c <= 0xffff) {
            *o++ = static_cast<std::uint16_t>(c);
            if (!c) {
                ret = 0;
                break;
            }
        } else if (c > 0x10ffff) {
            *o++ = 0xfffd;
        } else {
            if (end_de(o + 1) >= fim_dst) {
                ret = 1;
                break;
            }
            const std::uint32_t v = c - 0x10000;
            o[0] = static_cast<std::uint16_t>((v >> 10) + 0xd800);
            o[1] = static_cast<std::uint16_t>((v & 0x3ff) + 0xdc00);
            o += 2;
        }
        p += len;
    }
    if (usados_src) *usados_src = static_cast<std::uint32_t>(end_de(p) - end_de(src));
    if (usados_dst) *usados_dst = static_cast<std::uint32_t>(o - dst);
    return ret;
}

char* i32_para_texto(std::int32_t v, char* buf12) noexcept {
    const std::uint32_t u = static_cast<std::uint32_t>(v);
    return decimal_de_tras(v < 0 ? 0u - u : u, v < 0, buf12 + 11);
}

char* i64_para_texto(std::int64_t v, char* buf22) noexcept {
    const std::uint64_t u = static_cast<std::uint64_t>(v);
    return decimal_de_tras(v < 0 ? 0ull - u : u, v < 0, buf22 + 21);
}

char* u32_para_texto(std::uint32_t v, char* buf) noexcept { return decimal_para_frente(v, buf); }

char* u64_para_texto(std::uint64_t v, char* buf) noexcept { return decimal_para_frente(v, buf); }

std::uint64_t hex_codifica(char* dst, std::uint64_t cap, const std::uint8_t* src, std::uint64_t n,
                           std::int32_t minusculo) noexcept {
    const std::uint64_t ret = n + n;
    if (!dst || !cap) return ret;
    const char* tab = minusculo == 1 ? "0123456789abcdef" : "0123456789ABCDEF";
    const std::uintptr_t fim = end_de(dst) + (cap - 1);
    char* o = dst;
    if (end_de(o) < fim) {
        for (std::uint64_t i = 0; i < n; i++) {
            *o++ = tab[src[i] >> 4];
            if (end_de(o) == fim) break;
            *o++ = tab[src[i] & 0xf];
            if (end_de(o) >= fim) break;
        }
    }
    *o = 0;
    return ret;
}

bool hex_parse_u32(const char* s, std::int32_t n, std::uint32_t* out) noexcept {
    *out = 0;
    if (!n) return false;
    const std::uintptr_t fim = end_de(s) + static_cast<std::uint64_t>(static_cast<std::int64_t>(n));
    std::uint32_t acc = 0;
    for (; end_de(s) < fim; s++) {
        const std::uint8_t c = static_cast<std::uint8_t>(*s);
        if (!c) return false;
        std::uint32_t d = 0xffffffffu;
        if (c >= '0' && c <= '9')
            d = c - '0';
        else if (c >= 'a' && c <= 'z')
            d = c - 'a' + 10;
        else if (c >= 'A' && c <= 'Z')
            d = c - 'A' + 10;
        acc = (acc << 4) + d;
        *out = acc;
    }
    return true;
}

std::int64_t log2_piso_u64(std::uint64_t v) noexcept {
    return static_cast<std::int64_t>(std::bit_width(v)) - 1;
}

}  // namespace d3priv

#include "d3priv/txt_b.hpp"

#include "d3priv/txt_a.hpp"

namespace d3priv {

namespace {

bool separador(char c) { return c == '/' || c == '\\'; }

// end as integer: the original adds n to the pointer and lets it wrap
std::uintptr_t end_de(const void* p) { return reinterpret_cast<std::uintptr_t>(p); }

const char* extensao(const char* s, int pula) {  // 0x14010fdc0
    if (!s) return "";
    const char* ponto = nullptr;
    for (; *s; s++) {
        if (*s == '.') ponto = s + pula;
        else if (separador(*s)) ponto = nullptr;
    }
    return ponto ? ponto : s;
}

template <class U>
U parse_nucleo(char c, const char* resto, const char** fim, std::uint32_t base, bool* estouro,
               U max) {
    const U lim = max / base;
    const U sobra = max % base;
    U v = 0;
    auto d = static_cast<std::uint32_t>(digito_base36(c));
    while (d < base) {
        if (v < lim || (v == lim && d <= sobra)) v = static_cast<U>(v * base + d);
        else *estouro = true;
        d = static_cast<std::uint32_t>(digito_base36(*resto++));
    }
    if (fim) *fim = resto - 1;
    return v;
}

struct Prefixo {
    char c;             // first character of the number
    const char* resto;  // following byte
    std::uint32_t base;
    bool menos;
};

// space, sign and 0x/0 common to the three variants
Prefixo parse_prefixo(const char* s, std::int32_t base) {
    char c;
    do {
        c = *s++;
    } while (c == ' ' || (c >= 9 && c <= 13));
    const bool menos = c == '-';
    if (c == '-' || c == '+') c = *s++;
    auto b = static_cast<std::uint32_t>(base);
    if (b == 0) {
        if (c != '0') b = 10;
        else if (*s == 'x' || *s == 'X') {
            b = 16;
            c = s[1];
            s += 2;
        } else b = 8;
    } else if (b == 16 && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
    }
    return {c, s, b, menos};
}

}  // namespace

bool str_igual(const char* a, const char* b) noexcept {
    if (!a || !b) return false;
    for (;; a++, b++) {
        if (*a != *b) return false;
        if (!*b) return true;
    }
}

const char* str_str_n_guarda(const char* palheiro, const char* agulha, std::int64_t n) noexcept {
    return palheiro && agulha ? str_str_n(palheiro, agulha, n) : nullptr;
}

const char* str_rstr_n_guarda(const char* palheiro, const char* agulha, std::uint64_t n) noexcept {
    return palheiro && agulha ? str_rstr_n(palheiro, agulha, n) : nullptr;
}

const char* str_chr_n(const char* s, char c, std::uint64_t n) noexcept {
    if (!s || !c) return nullptr;
    for (const std::uintptr_t fim = end_de(s) + n; end_de(s) != fim && *s; s++)
        if (*s == c) return s;
    return nullptr;
}

const char* str_rchr_n(const char* s, char c, std::uint64_t n) noexcept {
    if (!s || !c) return nullptr;
    const char* achou = nullptr;
    for (const std::uintptr_t fim = end_de(s) + n; end_de(s) != fim && *s; s++)
        if (*s == c) achou = s;
    return achou;
}

const char* caminho_extensao(const char* s) noexcept { return extensao(s, 0); }
const char* caminho_extensao_apos_ponto(const char* s) noexcept { return extensao(s, 1); }

const char* caminho_nome_base(const char* s) noexcept {
    if (!s) return "";
    const char* nome = s;
    for (; *s; s++)
        if (separador(*s)) nome = s + 1;
    return nome;
}

const char* caminho_ultimo_separador(const char* s, std::uint64_t n) noexcept {
    if (!s) return nullptr;
    const char* achou = nullptr;
    for (const std::uintptr_t fim = end_de(s) + n; end_de(s) != fim && *s; s++)
        if (separador(*s)) achou = s;
    return achou;
}

char caminho_detecta_separador(const char* s) noexcept {
    if (s)
        for (; *s; s++)
            if (separador(*s)) return *s;
    return '\\';
}

void caminho_poe_separador(char* s, std::int32_t cap, char sep) noexcept {
    if (!s) return;
    if (!sep) sep = caminho_detecta_separador(s);
    if (cap < 2) return;
    const auto len = static_cast<std::int32_t>(str_len(s));
    std::int32_t pos = len;
    if (len != 0) {
        const char ultimo = len > 0 ? s[len - 1] : 0;
        if (ultimo == sep) return;
        if (separador(ultimo)) pos = len - 1;
    }
    if (pos > cap - 2) pos = cap - 2;
    s[pos] = sep;
    s[static_cast<std::int64_t>(pos) + 1] = 0;
}

void caminho_tira_separador(char* s) noexcept {
    const std::uint64_t len = str_len(s);
    if (static_cast<std::uint32_t>(len) == 0) return;
    const auto n = static_cast<std::int32_t>(len);
    if (separador(s[n - 1])) s[n - 1] = 0;
}

char* caminho_copia_barra_invertida(const char* src, char* dst, std::int32_t cap) noexcept {
    if (!dst || cap <= 0) return dst;
    char* d = dst;
    if (!src) {
        *d = 0;
        return dst;
    }
    for (;;) {
        const char c = *src++;
        cap--;
        if (!c) {
            *d = 0;
            return dst;
        }
        *d = c == '/' ? '\\' : c;
        if (!cap) {
            *d = 0;
            return dst;
        }
        d++;
    }
}

char* caminho_normaliza_separador(const char* src, char* dst, std::int32_t cap) noexcept {
    if (!dst || cap <= 0) return nullptr;
    if (!src || cap == 1) {
        *dst = 0;
        return dst;
    }
    char* d = dst;
    char sep = 0;  // 0 until the first separator appears
    for (;;) {
        char c = *src++;
        cap--;
        if (!c) {
            *d = 0;
            return dst;
        }
        const bool primeiro = !sep && separador(c);
        if (primeiro) sep = c;
        else if (sep && separador(c)) c = sep;
        *d = c;
        if (primeiro) {
            if (cap <= 0) return dst;  // original does not terminate here
        } else if (!cap) {
            *d = 0;
            return dst;
        }
        d++;
    }
}

void caminho_junta(char* dst, std::int32_t cap, const char* base, const char* sufixo) noexcept {
    if (!dst) return;
    const auto cap64 = static_cast<std::uint64_t>(static_cast<std::int64_t>(cap));
    str_copy_n(dst, base, cap64);
    if (*dst) caminho_poe_separador(dst, cap, 0);
    if (sufixo)
        while (separador(*sufixo)) sufixo++;
    str_cat_n(dst, sufixo, cap64);
    caminho_normaliza_separador(dst, dst, cap);
}

void caminho_separa(const char* p, char* dir, std::int32_t cap_dir, char* nome,
                    std::int32_t cap_nome) noexcept {
    if (!p) {
        if (dir && cap_dir > 0) *dir = 0;
        if (nome && cap_nome > 0) *nome = 0;
        return;
    }
    const char* base = caminho_nome_base(p);
    if (dir) {
        auto n = static_cast<std::int32_t>(static_cast<std::uint32_t>(end_de(base) - end_de(p)) + 1u);
        if (cap_dir < n) n = cap_dir;
        str_copy_n(dir, p, static_cast<std::uint64_t>(static_cast<std::int64_t>(n)));
    }
    if (nome)
        str_copy_n(nome, base, static_cast<std::uint64_t>(static_cast<std::int64_t>(cap_nome)));
}

std::int32_t char_no_conjunto(char c, const char* conjunto) noexcept {
    for (; *conjunto; conjunto++)
        if (*conjunto == c) return 1;
    return 0;
}

namespace {

// common part of cat_cap/cat_cap_n: 32-bit math, signed comparison
std::uint64_t cat_cap(char* dst, std::uint64_t cap, const char* src, const std::int32_t* n) {
    std::uint64_t len = 0;
    while (dst[len]) len++;
    const auto len32 = static_cast<std::uint32_t>(len);
    if (static_cast<std::uint64_t>(len32) + 1 >= cap) return len;
    auto livre = static_cast<std::int32_t>(static_cast<std::uint32_t>(cap) - len32 - 1u);
    std::int32_t quer;
    if (n) {
        quer = *n;
    } else {
        std::uint64_t ls = 0;
        while (src[ls]) ls++;
        quer = static_cast<std::int32_t>(ls);
    }
    if (quer < livre) livre = quer;
    livre = static_cast<std::int32_t>(static_cast<std::uint32_t>(livre) + 1u);
    return str_copy_n(dst + len32, src,
                      static_cast<std::uint64_t>(static_cast<std::int64_t>(livre)));
}

}  // namespace

std::uint64_t str_cat_cap(char* dst, std::uint64_t cap, const char* src) noexcept {
    return cat_cap(dst, cap, src, nullptr);
}

std::uint64_t str_cat_cap_n(char* dst, std::uint64_t cap, const char* src,
                            std::int32_t n) noexcept {
    return cat_cap(dst, cap, src, &n);
}

std::int32_t str_prefixo_comum(char* out, const char* a, const char* b) noexcept {
    std::int32_t n = 0;
    if (*a) {
        for (std::int64_t i = 0;;) {
            const char cb = b[i];
            if (!cb) break;
            const char ca = a[i];
            if (ca != cb) break;
            out[i] = ca;
            n++;
            if (!a[++i]) break;
        }
    }
    out[n] = 0;
    return n;
}

bool str_token(TokenEstado* estado, char* out, std::uint32_t cap) noexcept {
    const char* p = estado->p;
    if (!*p) return false;  // writes nothing
    std::uint32_t n = 0;
    do {
        if (char_no_conjunto(*p, estado->delim)) {
            estado->p = ++p;
            if (n) break;
        } else {
            if (n < cap - 1) {
                *out++ = *p;
                n++;
            }
            p = ++estado->p;
        }
    } while (*p);
    *out = 0;
    return n != 0;
}

std::int32_t digito_base36(char c) noexcept {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

std::uint32_t parse_u32_base(char c0, const char* resto, const char** fim, std::uint32_t base,
                             bool* estouro, std::uint32_t max) noexcept {
    return parse_nucleo<std::uint32_t>(c0, resto, fim, base, estouro, max);
}

std::uint64_t parse_u64_base(char c0, const char* resto, const char** fim, std::uint32_t base,
                             bool* estouro, std::uint64_t max) noexcept {
    return parse_nucleo<std::uint64_t>(c0, resto, fim, base, estouro, max);
}

std::int32_t parse_i32(const char* s, const char** fim, std::int32_t base, bool* estouro) noexcept {
    const Prefixo p = parse_prefixo(s, base);
    bool e = false;
    std::uint32_t v =
        parse_u32_base(p.c, p.resto, fim, p.base, &e, 0x7fffffffu + (p.menos ? 1u : 0u));
    if (e) v = p.menos ? 0x80000000u : 0x7fffffffu;
    if (estouro) *estouro = e;
    if (p.menos && !e) v = 0u - v;
    return static_cast<std::int32_t>(v);
}

std::uint32_t parse_u32(const char* s, const char** fim, std::int32_t base,
                        bool* estouro) noexcept {
    const Prefixo p = parse_prefixo(s, base);
    bool e = false;
    std::uint32_t v = parse_u32_base(p.c, p.resto, fim, p.base, &e, 0xffffffffu);
    if (e) v = 0xffffffffu;
    if (estouro) *estouro = e;
    if (p.menos && !e) v = 0u - v;
    return v;
}

std::int64_t parse_i64(const char* s, const char** fim, std::int32_t base, bool* estouro) noexcept {
    const Prefixo p = parse_prefixo(s, base);
    bool e = false;
    const std::uint64_t max = 0x7fffffffffffffffull + (p.menos ? 1u : 0u);
    std::uint64_t v = parse_u64_base(p.c, p.resto, fim, p.base, &e, max);
    if (e) v = max;
    if (estouro) *estouro = e;
    if (p.menos && !e) v = 0u - v;
    return static_cast<std::int64_t>(v);
}

}  // namespace d3priv

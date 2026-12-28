// Phase 3 TXT-4. See include/d3priv/txt_d.hpp.
#include "d3priv/txt_d.hpp"

#include <cstring>
#include <initializer_list>

namespace d3priv {
namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;

template <class T>
T le(const void* p, std::size_t off = 0) noexcept {
    T v;
    std::memcpy(&v, static_cast<const u8*>(p) + off, sizeof v);
    return v;
}

template <class T>
i32 tres(T a, T b) noexcept {
    return a < b ? -1 : a > b ? 1 : 0;
}

// subtraction with defined overflow
i32 sub32(u32 a, u32 b) noexcept { return static_cast<i32>(a - b); }

u8 baixa(u8 c) noexcept { return c >= 'A' && c <= 'Z' ? static_cast<u8>(c + 0x20) : c; }

u64 prefixo_hex(const char* s) noexcept {
    u64 i = 0;
    while ((s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'f') ||
           (s[i] >= 'A' && s[i] <= 'F'))
        i++;
    return i;
}

// ASCII case-insensitive equality up to NUL; ref in lowercase
bool igual_sem_caixa(const char* s, const char* ref) noexcept {
    for (;; s++, ref++) {
        if (baixa(static_cast<u8>(*s)) != static_cast<u8>(*ref)) return false;
        if (!*ref) return true;
    }
}

}  // namespace

std::int32_t view_compara(const char* a, u64 na, u64 de, u64 n, const char* b, u64 nb) noexcept {
    u64 resto = na - de;
    if (n < resto) resto = n;
    const u64 comum = nb < resto ? nb : resto;
    if (comum) {
        const int r = std::memcmp(a + de, b, comum);
        if (r) return r < 0 ? -1 : 1;  // the original's CRT returns -1/1
    }
    return sub32(static_cast<u32>(resto), static_cast<u32>(nb));
}

bool view_menor(const View* a, const View* b) noexcept {
    return view_compara(a->ptr, a->len, 0, a->len, b->ptr, b->len) < 0;
}

u64 view_acha(const char* s, u64 n, const char* agulha, u64 de, u64 m) noexcept {
    constexpr u64 kNada = ~0ull;
    if (de > n) return kNada;
    if (!m) return de;
    for (u64 fim = de + m; fim <= n; fim++, de++) {
        u64 i = 0;
        while (i < m && s[de + i] == agulha[i]) i++;
        if (i == m) return de;
    }
    return kNada;
}

bool array_min_max(i32* mn, i32* mx, const ItemValor* itens) noexcept {
    if (!itens) return false;
    *mn = INT32_MAX;
    i32 ultimo = INT32_MIN;
    *mx = ultimo;
    for (const ItemValor* it = itens; it->p; it++) {
        const i32 v = it->v;
        *mn = *mn < v ? *mn : v;
        const i32 w = it->v;
        ultimo = *mx > w ? *mx : w;
        *mx = ultimo;
    }
    return *mn <= ultimo;
}

const void* faixa_busca(const void* tab, u64 addr) noexcept {
    const u32 n = le<u32>(tab);
    for (u32 i = 0; i < n; i++) {
        const u8* it = static_cast<const u8*>(tab) + i * 0x230ull;
        const u64 base = le<u64>(it, 8);
        if (addr >= base && addr < base + le<u32>(it, 0x10)) return it + 8;
    }
    return nullptr;
}

bool nome_e_lru_hex16(const char* s) noexcept {
    if (std::strlen(s) < 0x14) return false;
    return prefixo_hex(s) == 16 && igual_sem_caixa(s + 16, ".lru");
}

bool nome_e_idx_hex10(const char* s, bool* temp) noexcept {
    if (prefixo_hex(s) != 10 || s[10] != '.') return false;
    std::size_t off = 11;
    if (s[11] == '_') {
        *temp = true;
        off = 12;
    }
    return igual_sem_caixa(s + off, "idx");
}

const char* str_pula_espaco(const char* s) noexcept {
    while (*s == ' ' || *s == '\t' || *s == '\n') s++;
    return s;
}

i32 str_len_b(const char* s) noexcept { return static_cast<i32>(std::strlen(s)); }

i32 str_cmp_b(const char* a, const char* b) noexcept {
    while (*a && *a == *b) a++, b++;
    return static_cast<signed char>(*a) - static_cast<signed char>(*b);
}

i32 str_cmp_n_b(const char* a, const char* b, i32 n) noexcept {
    for (i32 i = 1; *a && *a == *b && i < n; i++) a++, b++;
    return static_cast<signed char>(*a) - static_cast<signed char>(*b);
}

i32 str_icmp_ascii(const char* a, const char* b) noexcept {
    for (;; a++, b++) {
        const u8 x = baixa(static_cast<u8>(*a)), y = baixa(static_cast<u8>(*b));
        if (!x || x != y) return static_cast<signed char>(x) - static_cast<signed char>(y);
    }
}

i32 str_nicmp_ascii(const char* a, const char* b, i32 n) noexcept {
    for (i32 i = 1;; i++, a++, b++) {
        const u8 x = baixa(static_cast<u8>(*a)), y = baixa(static_cast<u8>(*b));
        if (!x || x != y || i >= n)
            return static_cast<signed char>(x) - static_cast<signed char>(y);
    }
}

const char* str_rchr_b(const char* s, i32 c) noexcept {
    for (i32 i = static_cast<i32>(std::strlen(s)); i; i--)
        if (static_cast<signed char>(s[i - 1]) == c) return s + i - 1;
    return nullptr;
}

const char* str_str_b(const char* s, const char* agulha) noexcept {
    const i32 m = static_cast<i32>(std::strlen(agulha));
    if (!m) return s;
    for (i32 n = static_cast<i32>(std::strlen(s)); n >= m; n--, s++)
        if (!std::memcmp(s, agulha, static_cast<std::size_t>(m))) return s;
    return nullptr;
}

i32 obj_str_compara(const void* a, const void* b) noexcept {
    const int r = std::strcmp(le<const char*>(a, 0x10), le<const char*>(b, 0x10));
    return r < 0 ? -1 : r > 0 ? 1 : 0;
}

i32 cmp_i32_off4(const void* a, const void* b) noexcept {
    return sub32(le<u32>(a, 4), le<u32>(b, 4));
}
i32 cmp_i32_off20(const void* a, const void* b) noexcept {
    return sub32(le<u32>(a, 0x20), le<u32>(b, 0x20));
}
i32 cmp_ptr_i32(const void* a, const void* b) noexcept {
    return sub32(le<u32>(le<const void*>(a)), le<u32>(le<const void*>(b)));
}
i32 cmp_ptr_u32(const void* a, const void* b) noexcept {
    return tres(le<u32>(le<const void*>(a)), le<u32>(le<const void*>(b)));
}
// comparisons with NaN are false -> 0, like comiss + seta
i32 cmp_ptr_f32(const void* a, const void* b) noexcept {
    return cmp_f32(le<const void*>(a), le<const void*>(b));
}
i32 cmp_f32(const void* a, const void* b) noexcept {
    const float x = le<float>(a), y = le<float>(b);
    return static_cast<i32>(y > x) - static_cast<i32>(x > y);
}
i32 cmp_i32_off8(const void* a, const void* b) noexcept {
    return tres(le<i32>(a, 8), le<i32>(b, 8));
}
i32 cmp_chave_dupla(const void* a, const void* b) noexcept {
    return tres((le<u32>(a) << 16) | le<u32>(a, 4), (le<u32>(b) << 16) | le<u32>(b, 4));
}
i32 cmp_u31_bit(const void* a, const void* b) noexcept {
    const u32 x = le<u32>(a), y = le<u32>(b);
    const u32 bx = x & 0x7fffffffu, by = y & 0x7fffffffu;
    return bx != by ? tres(bx, by) : tres(x, y);
}
i32 cmp_multichave(const void* a, const void* b) noexcept {
    for (const std::size_t off : {0x20u, 0x24u, 0x2cu})
        if (const i32 r = tres(le<u32>(a, off), le<u32>(b, off))) return r;
    return tres(le<i32>(a, 0x28), le<i32>(b, 0x28));
}

}  // namespace d3priv

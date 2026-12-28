// PURE-CORE: pool of objects with id (layout in include/d3priv/pano_a.hpp). Internal.
#ifndef D3PRIV_CORE_POOL_HPP
#define D3PRIV_CORE_POOL_HPP

#include "core_apoio.hpp"

namespace d3priv {
namespace core {
namespace pool {

constexpr u32 kLivre = 0xffffffffu;

template <i64 Passo>
struct Blocos {
    static u8* em(const void* p, u16 i) noexcept {
        const u32 s = D(p, 0x168) & 31;
        const u64 masc = (1u << s) - 1;
        const u8* const* tab = le<const u8* const*>(p, 0x120);
        return const_cast<u8*>(tab[static_cast<u64>(i) >> (le<u8>(p, 0x168) & 63)]) +
               (i & masc) * Passo;
    }
};
template <i64 Passo>
struct Plano {
    static u8* em(const void* p, u16 i) noexcept { return le<u8*>(p, 0x120) + i * Passo; }
};

template <class E>
void zera(void* p) noexcept {
    if (p == nullptr) return;
    gr<u16>(p, 0x108, 0xffff);
    gr<u32>(p, 0x10c, 0);
    gr<u16>(p, 0x112, 0);
    gr<u32>(p, 0x114, D(p, 0x100));
    if (D(p, 0x100) != 0) {
        u16 i = 0;
        do {
            u8* e = E::em(p, i);
            i++;
            gr<u32>(e, 0, kLivre);
            gr<u16>(e, 4, i);
        } while (i < D(p, 0x100));
    }
    gr<u16>(E::em(p, static_cast<u16>(D(p, 0x100) - 1)), 4, 0xffff);
}

template <class E>
void libera(void* p, void* e) noexcept {
    const u32 id = D(e);
    if (id == kLivre) return;
    gr<u32>(e, 0, kLivre);
    gr<u16>(e, 4, le<u16>(p, 0x112));
    gr<u32>(p, 0x114, D(p, 0x114) + 1);
    u16 maior = le<u16>(p, 0x108);
    u16 i = static_cast<u16>(id);
    gr<u16>(p, 0x112, i);
    if (i == maior) {
        const u8* x = nullptr;
        do {
            maior--;
            i--;
            gr<u16>(p, 0x108, maior);
            if (maior == 0xffff) break;
            x = E::em(p, i);
        } while (D(x) == kLivre);
    }
    gr<u32>(p, 0x10c, D(p, 0x10c) - 1);
}

template <class E>
void* busca(const void* p, u32 id) noexcept {
    if (id == kLivre || static_cast<u16>(id) >= D(p, 0x100)) return nullptr;
    u8* e = E::em(p, static_cast<u16>(id));
    return D(e) == id ? e : nullptr;
}

template <class E>
void libera_id(void* p, u32 id) noexcept {
    if (void* e = busca<E>(p, id)) libera<E>(p, e);
}

template <i64 Passo>
void* proximo(const void* p, u16* it, void** cur) noexcept {
    if (*it == 0xffff) {
        *it = 0;
        *cur = le<void*>(p, 0x120);
    } else {
        *cur = desl(*cur, Passo);
        ++*it;
    }
    if (le<u16>(p, 0x108) == 0xffff) return nullptr;
    while (*it <= le<u16>(p, 0x108)) {
        if (D(*cur) != kLivre) return *cur;
        *cur = desl(*cur, Passo);
        ++*it;
    }
    return nullptr;
}

template <class E>
void* proximo_blocos(const void* p, u16* it, void** cur) noexcept {
    *it = *it != 0xffff ? static_cast<u16>(*it + 1) : static_cast<u16>(0);
    if (le<u16>(p, 0x108) == 0xffff) return nullptr;
    while (*it <= le<u16>(p, 0x108)) {
        u8* e = E::em(p, *it);
        *cur = e;
        if (D(e) != kLivre) return e;
        ++*it;
    }
    return nullptr;
}

}  // namespace pool
}  // namespace core
}  // namespace d3priv

#endif

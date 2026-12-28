#pragma once

// Support for the generated detours (tabela.inc) — portable, so that the generator
// test on Linux can also use it. The detours live in namespace d3priv::win.

#include <bit>
#include <cstddef>
#include <cstdint>

#include "d3priv/registry.hpp"
#include "d3priv/report.hpp"

namespace d3priv::win {

using d3priv::Entry;
using d3priv::Mode;

// Marks our function as active on this thread while the detour runs and restores the
// previous one on exit (RAII). The crash handler reads this mark.
struct MarcaAtiva {
    const char* anterior;
    explicit MarcaAtiva(const char* nome) noexcept : anterior(d3priv::report().current()) {
        d3priv::report().set_current(nome);
    }
    ~MarcaAtiva() { d3priv::report().set_current(anterior); }
};

inline bool bits_iguais(float x, float y) noexcept {
    return std::bit_cast<std::uint32_t>(x) == std::bit_cast<std::uint32_t>(y);
}

inline void registra_dif(Entry* e, const char* nome) noexcept {
    const auto dif = e->diferencas.fetch_add(1, std::memory_order_relaxed) + 1;
    if (dif <= 5) d3priv::report().line("%s DIFERE (bits)", nome);
}

// Do two regions [p,p+sp) and [q,q+sq) touch?
inline bool sobrepoe(const void* p, std::size_t sp, const void* q, std::size_t sq) noexcept {
    const auto a = static_cast<const char*>(p);
    const auto b = static_cast<const char*>(q);
    return a < b + sq && b < a + sp;
}

}  // namespace d3priv::win

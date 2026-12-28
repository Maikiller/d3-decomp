// F4 INT-MEDIUM front (neo). Portable reimplementations of TIER A int functions of the
// D3_280_x64 exe. Pure C++, no asm and without calling the original. Verified by
// tools/f4_runner (difs=0, 3 seeds).
#include <cstdint>

#include "d3priv/f4.hpp"

namespace d3priv {
namespace {

// 0x140560380 : int(ecx ignored, int v) — position (1-based) of v in the local table
//   {0,100,200,300,400} (xmm from .rdata 0x141062ba0 + immediate 0x190); -1 if absent.
int indice_centena(int /*ignored*/, int v) {
    const int tab[5] = {0, 100, 200, 300, 400};
    for (int i = 0; i < 5; i++) {
        if (v == tab[i]) return i + 1;
    }
    return -1;
}

// 0x140250b50 : int(int k, int f) — tab[k] + (f==0); k in {5,6} returns only (f==0).
//   tab = {2,0,8,6} (.rdata 0x14103b010) + 4. Defined domain: k in [0,6]; outside
//   it the original reads the stack past the table (garbage), with no behavior to copy.
int tabela_mais_zero(int k, int f) {
    const int zero = f == 0 ? 1 : 0;
    if (static_cast<std::uint32_t>(k) - 5u <= 1u) return zero;
    const int tab[5] = {2, 0, 8, 6, 4};
    return zero + tab[k];
}

}  // namespace

void registrar_f4_int_med() {
    f4_add(0x140560380ull, "indice_centena", SIG_I_II, reinterpret_cast<void*>(&indice_centena));
    f4_add(0x140250b50ull, "tabela_mais_zero", SIG_I_K7I,
           reinterpret_cast<void*>(&tabela_mais_zero));
}

}  // namespace d3priv

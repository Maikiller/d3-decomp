#include "d3priv/netdesc.hpp"

#include <cstddef>
#include <cstring>

namespace d3priv {
namespace {

// ponteiro global (.data) gravado em +8 e +0x38; lido a cada chamada
constexpr std::uintptr_t kGlobalPadrao = 0x1413e0380ull;

template <class T>
void grava(void* base, std::size_t off, T v) {
    std::memcpy(static_cast<char*>(base) + off, &v, sizeof v);
}

// 0x14010fb00 com n = 0x40 e ponteiros nao nulos: copia limitada de string.
// Nao le alem do NUL nem do 63o byte, e nao preenche o resto do destino.
void copia_nome(char* dst, const char* src) {
    char* const fim = dst + 0x3f;
    while (dst < fim) {
        const char c = *src++;
        if (c == 0) break;
        *dst++ = c;
    }
    *dst = 0;
}

}  // namespace

void D3_MSABI field_reader_init(void* r) {
    std::uint64_t global;
    std::memcpy(&global, reinterpret_cast<const void*>(kGlobalPadrao), sizeof global);
    const std::uint64_t z64 = 0;
    const std::uint32_t z32 = 0, menos1 = 0xffffffffu;

    grava(r, 0x00, z64);
    grava(r, 0x7c, std::uint8_t{0});
    grava(r, 0x08, global);
    grava(r, 0x10, z32);
    grava(r, 0x18, z64);
    grava(r, 0x20, z64);
    grava(r, 0x28, z64);
    grava(r, 0x30, z32);
    grava(r, 0x38, global);
    grava(r, 0x40, z32);
    grava(r, 0x44, menos1);
    grava(r, 0x48, z32);
    grava(r, 0x4c, z32);
    grava(r, 0x50, menos1);
    grava(r, 0x54, z32);
    grava(r, 0x58, z64);
    grava(r, 0x60, z32);
    grava(r, 0x68, z64);
    grava(r, 0x70, z64);
    grava(r, 0x78, menos1);
}

void* D3_MSABI field_reader_raiz(void* r, const void* tipo, const void* extra) {
    field_reader_init(r);
    if (extra) copia_nome(static_cast<char*>(r) + 0x7c, static_cast<const char*>(extra));
    grava(r, 0x08, tipo);
    grava(r, 0x30, std::uint32_t{1});
    grava(r, 0x48, std::uint32_t{0xffffffffu});
    grava(r, 0x40, std::uint32_t{0xffffffffu});
    return r;
}

}  // namespace d3priv

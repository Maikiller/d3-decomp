#ifndef D3PRIV_ATTR_HPP
#define D3PRIV_ATTR_HPP

#include <cstdint>

#include "d3priv/bits.hpp"

// Phase 2 L2g: AttributeCompressor (attribute quantizers) and dispatch.

namespace d3priv {

struct AttrVal {
    std::uint32_t param;      // 0x00
    std::uint32_t tem_param;  // 0x04
    std::uint32_t id;         // 0x08
    union {                   // 0x0C
        std::uint32_t u;
        std::int32_t i;
        float f;
    } val;
};
static_assert(sizeof(AttrVal) == 0x10);

// p18: bits (Uncompressed/Float16) or min (BoundedInt); p1c: max; p20: bits
// (BoundedInt). FloatVariable has no parameters.
struct AttrCompressor {
    void* const* vtbl;     // 0x00: dtor, write, read
    std::int32_t tipo;     // 0x08: 0, 1, 3, 4
    std::int32_t _pad0c;   // 0x0C
    AttrCompressor* prox;  // 0x10
    std::int32_t p18;      // 0x18
    std::int32_t p1c;      // 0x1C
    std::uint32_t p20;     // 0x20
};
static_assert(sizeof(AttrCompressor) == 0x28);

// read: 0 ok, 1 end of buffer, 2 invalid. write: 1 ok, 0 no space.
int attr_uncompressed_ler(const AttrCompressor* self, BitStream* s, AttrVal* v);    // 0x1408c0510
int attr_boundedint_ler(const AttrCompressor* self, BitStream* s, AttrVal* v);      // 0x1408c03a0
int attr_float16_ler(const AttrCompressor* self, BitStream* s, AttrVal* v);         // 0x1408c0430
int attr_floatvar_ler(const AttrCompressor* self, BitStream* s, AttrVal* v);        // 0x1408c0480
int attr_uncompressed_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v);  // 0x1408c06c0
// value outside [min,max] is fatal (g_bits_abort / std::abort).
int attr_boundedint_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v);  // 0x1408c0530
int attr_float16_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v);     // 0x1408c05a0
int attr_floatvar_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v);    // 0x1408c0600

// Attribute table of the exe (0x14176ac30): stride 0x40, compressor at +0x30.
// The host points it there before using the dispatch.
extern const unsigned char* g_attr_tabela;

const AttrCompressor* attr_compressor_de(std::uint32_t chave);  // 0x14077c4f0
std::uint32_t* attr_chave(std::uint32_t* out, const AttrVal* v);  // 0x1408c0080
int attr_ler(BitStream* s, AttrVal* v);           // 0x1408c00c0
int attr_gravar(BitStream* s, const AttrVal* v);  // 0x1408c0160 (does not validate id)

}  // namespace d3priv

#endif

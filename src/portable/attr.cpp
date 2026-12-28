#include "d3priv/attr.hpp"

#include "d3priv/abi.hpp"

#include <cstdlib>
#include <cstring>

namespace d3priv {

const unsigned char* g_attr_tabela = nullptr;

namespace {

// Unsigned 64-bit comparison, with wraparound, as in the original.
bool sem_espaco(const BitStream* s, std::uint32_t n) { return s->limite_bits < s->pos_bits + n; }

int ler_half(BitStream* s, AttrVal* v, std::uint64_t n) {
    std::uint32_t t;
    int r = bits_ler(s, &t, n);
    if (r) return r;
    std::uint16_t h = static_cast<std::uint16_t>(t);
    v->val.f = half_para_float(&h);
    return 0;
}

}  // namespace

// Writes to val even on error: bits_ler zeroes and accumulates directly in it.
int attr_uncompressed_ler(const AttrCompressor* self, BitStream* s, AttrVal* v) {
    return bits_ler(s, &v->val.u, static_cast<std::uint32_t>(self->p18));
}

int attr_boundedint_ler(const AttrCompressor* self, BitStream* s, AttrVal* v) {
    std::uint32_t t;
    int r = bits_ler(s, &t, self->p20);
    if (r) return r;
    const std::int32_t x = static_cast<std::int32_t>(t + static_cast<std::uint32_t>(self->p18));
    if (x < self->p18 || x > self->p1c) {
        ++g_bits_log_range;
        return 2;
    }
    v->val.i = x;
    return 0;
}

int attr_float16_ler(const AttrCompressor* self, BitStream* s, AttrVal* v) {
    return ler_half(s, v, static_cast<std::uint32_t>(self->p18));
}

int attr_floatvar_ler(const AttrCompressor*, BitStream* s, AttrVal* v) {
    std::int32_t meio;
    int r = bits_ler_bool(s, &meio);
    if (r) return r;
    if (meio) return ler_half(s, v, 16);
    std::uint32_t t;
    r = bits_ler(s, &t, 32);
    if (r) return r;
    v->val.u = t;
    return 0;
}

int attr_uncompressed_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v) {
    const std::uint32_t n = static_cast<std::uint32_t>(self->p18);
    if (sem_espaco(s, n)) return 0;
    bits_gravar(s, v->val.u, n);
    return 1;
}

int attr_boundedint_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v) {
    if (sem_espaco(s, self->p20)) return 0;
    const std::int32_t x = v->val.i;
    if (x < self->p18 || x > self->p1c) {
        if (g_bits_abort) g_bits_abort();
        std::abort();
    }
    bits_gravar(s, static_cast<std::uint32_t>(x) - static_cast<std::uint32_t>(self->p18), self->p20);
    return 1;
}

int attr_float16_gravar(const AttrCompressor* self, BitStream* s, const AttrVal* v) {
    const std::uint32_t n = static_cast<std::uint32_t>(self->p18);
    if (sem_espaco(s, n)) return 0;
    std::uint16_t h;
    float_para_half(&h, v->val.f);
    bits_gravar(s, h, n);
    return 1;
}

// NaN and |f| >= 65536 go in 32 bits.
int attr_floatvar_gravar(const AttrCompressor*, BitStream* s, const AttrVal* v) {
    const float f = v->val.f;
    const std::uint32_t n = (f < 65536.0f && f > -65536.0f) ? 16 : 32;
    if (sem_espaco(s, n + 1)) return 0;
    bits_gravar_bool(s, n == 16);
    std::uint32_t u = v->val.u;
    if (n == 16) {
        std::uint16_t h;
        float_para_half(&h, f);
        u = h;
    }
    bits_gravar(s, u, n);
    return 1;
}

const AttrCompressor* attr_compressor_de(std::uint32_t chave) {
    const AttrCompressor* c;
    std::memcpy(&c, g_attr_tabela + std::size_t{chave & 0xfff} * 0x40 + 0x30, sizeof c);
    return c;
}

std::uint32_t* attr_chave(std::uint32_t* out, const AttrVal* v) {
    const std::uint32_t p = v->tem_param ? v->param : 0xffffffffu;
    *out = (p << 12) | v->id;
    return out;
}

int attr_ler(BitStream* s, AttrVal* v) {
    if (v->id > 0x5cc) return 2;
    const AttrCompressor* c = attr_compressor_de(v->id | 0xfffff000u);
    if (!c) return 2;
    using Fn = int(D3_MSABI*)(const AttrCompressor*, BitStream*, AttrVal*);
    return reinterpret_cast<Fn>(c->vtbl[2])(c, s, v);
}

int attr_gravar(BitStream* s, const AttrVal* v) {
    const AttrCompressor* c = attr_compressor_de(v->id | 0xfffff000u);
    using Fn = int(D3_MSABI*)(const AttrCompressor*, BitStream*, const AttrVal*);
    return reinterpret_cast<Fn>(c->vtbl[1])(c, s, v);
}

}  // namespace d3priv

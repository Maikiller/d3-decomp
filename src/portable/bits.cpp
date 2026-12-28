#include "d3priv/bits.hpp"

#include <cstddef>
#include <cstdlib>
#include <cstring>

namespace d3priv {

std::uint64_t g_bits_log_range = 0;

static inline int refill(BitStream* s) { return s->vtbl->refill(s); }

void bits_iniciar(BitStream* s, const std::uint8_t* buf, std::uint64_t n_bytes) {
    s->dados = buf;
    s->limite_bits = n_bytes * 8;
    s->pos_bits = 0;
}

int bits_alinhar_byte(BitStream* s) {
    s->pos_bits = (s->pos_bits + 7) & ~std::uint64_t{7};
    return 0;
}

int bits_ler(BitStream* s, std::uint32_t* out, std::uint64_t n) {
    *out = 0;
    while (n > 0) {
        if (s->pos_bits >= s->limite_bits) {
            int r = refill(s);
            if (r) return r;
        }
        std::uint64_t livre = 8 - (s->pos_bits & 7);
        std::uint64_t k = n < livre ? n : livre;
        n -= k;
        std::uint32_t byte = s->dados[s->pos_bits >> 3];
        std::uint32_t pedaco = (byte >> (s->pos_bits & 7)) & ((1u << k) - 1u);
        *out |= pedaco << n;
        s->pos_bits += k;
    }
    return 0;
}

int bits_ler_bytes_be(BitStream* s, std::uint32_t* out, std::uint64_t n_bits) {
    *out = 0;
    while (n_bits != 0) {
        if (s->pos_bits >= s->limite_bits) {
            int r = refill(s);
            if (r) return r;
        }
        *out = (*out << 8) | s->dados[s->pos_bits >> 3];
        s->pos_bits += 8;
        n_bits -= 8;
    }
    return 0;
}

int bits_ler_bool(BitStream* s, std::int32_t* out) {
    std::uint32_t t;
    int r = bits_ler(s, &t, 1);
    if (r) return r;
    *out = t ? 1 : 0;
    return 0;
}

int bits_ler64(BitStream* s, std::uint64_t* out, std::uint64_t n) {
    *out = 0;
    while (n > 0) {
        std::uint64_t k = n < 32 ? n : 32;
        std::uint32_t t;
        int r = bits_ler(s, &t, k);
        if (r) return r;
        *out = (*out << k) | t;
        n -= k;
    }
    return 0;
}

int bits_ler_blob(BitStream* s, std::uint8_t* out, std::uint64_t n_bytes) {
    bits_alinhar_byte(s);
    std::uint64_t bits = n_bytes * 8;
    std::uint64_t i = 0;
    while (bits >= 32) {
        std::uint32_t t;
        int r = bits_ler_bytes_be(s, &t, 32);
        if (r) return r;
        out[i] = t >> 24;
        out[i + 1] = t >> 16;
        out[i + 2] = t >> 8;
        out[i + 3] = t;
        i += 4;
        bits -= 32;
    }
    if (bits) {
        std::uint32_t t;
        int r = bits_ler_bytes_be(s, &t, bits);
        if (r) return r;
        for (std::uint64_t j = 0; j < bits / 8; ++j)
            out[i + j] = t >> (bits - 8 - 8 * j);
    }
    return 0;
}

int bits_ler_string(BitStream* s, char* out, std::uint64_t len) {
    bits_alinhar_byte(s);
    std::uint64_t i = 0;
    while (len > 4) {
        std::uint32_t t;
        int r = bits_ler_bytes_be(s, &t, 32);
        if (r) return r;
        for (int j = 3; j >= 0; --j) {
            char b = static_cast<char>(t >> (8 * j));
            if (b == 0) return 2;
            out[i++] = b;
        }
        len -= 4;
    }
    while (len > 0) {
        std::uint32_t t;
        int r = bits_ler_bytes_be(s, &t, 8);
        if (r) return r;
        char b = static_cast<char>(t);
        if (b == 0) return 2;
        out[i++] = b;
        len--;
    }
    out[i] = '\0';
    return 0;
}

float half_para_float(const std::uint16_t* h) {
    std::uint16_t v = *h;
    if (v == 0) return 0.0f;
    std::uint32_t bits = (static_cast<std::uint32_t>((v >> 10) & 0x1f) << 23) + 0x38000000u |
                         (static_cast<std::uint32_t>(v & 0x3ff) << 13) |
                         (static_cast<std::uint32_t>(v & 0x8000) << 16);
    float f;
    std::memcpy(&f, &bits, 4);
    return f;
}

int bits_ler_int_minmax(std::int32_t* out, const CampoDesc* d, BitStream* s) {
    std::uint32_t t;
    int r = bits_ler(s, &t, static_cast<std::uint64_t>(d->bits));
    if (r) return r;
    std::int32_t v = static_cast<std::int32_t>(t);
    if (d->flags & 0x10) {
        v = static_cast<std::int32_t>(static_cast<std::uint32_t>(v) +
                                      static_cast<std::uint32_t>(d->min_i));
        if (v < d->min_i || v > d->max_i) {
            ++g_bits_log_range;
            return 2;
        }
    }
    *out = v;
    return 0;
}

int bits_ler_float(float* out, const CampoDesc* d, BitStream* s) {
    std::uint32_t t;
    int r = bits_ler(s, &t, static_cast<std::uint64_t>(d->bits));
    if (r) return r;
    float v;
    if (d->flags & 0x80) {
        std::uint16_t hv = static_cast<std::uint16_t>(t & 0xffff);
        v = half_para_float(&hv);
    } else {
        std::memcpy(&v, &t, 4);
    }
    if (d->flags & 0x10) {
        bool aceita = (v >= d->min_f()) && !(v > d->max_f());
        if (!aceita) {
            ++g_bits_log_range;
            return 2;
        }
    }
    *out = v;
    return 0;
}

int dt_float(void*, float* out, const CampoDesc* d, BitStream* s) {
    return bits_ler_float(out, d, s);
}

int dt_int(void*, std::int32_t* out, const CampoDesc* d, BitStream* s) {
    return bits_ler_int_minmax(out, d, s);
}

int dt_uint_sem_minmax(void*, std::uint32_t* out, const CampoDesc* d, BitStream* s) {
    return bits_ler(s, out, static_cast<std::uint64_t>(d->bits));
}

int dt_byte(void*, std::uint8_t* out, const CampoDesc* d, BitStream* s) {
    std::int32_t v;
    int r = bits_ler_int_minmax(&v, d, s);
    if (r) return r;
    *out = static_cast<std::uint8_t>(v);
    return 0;
}

int dt_word(void*, std::uint16_t* out, const CampoDesc* d, BitStream* s) {
    std::int32_t v;
    int r = bits_ler_int_minmax(&v, d, s);
    if (r) return r;
    *out = static_cast<std::uint16_t>(v);
    return 0;
}

int dt_int64(void*, std::int64_t* out, const CampoDesc* d, BitStream* s) {
    std::uint64_t t;
    int r = bits_ler64(s, &t, static_cast<std::uint64_t>(d->bits));
    if (r) return r;
    std::int64_t v = static_cast<std::int64_t>(t);
    if (d->flags & 0x10) {
        v = static_cast<std::int64_t>(static_cast<std::uint64_t>(v) +
                                      static_cast<std::uint64_t>(d->min_i64()));
        if (v < d->min_i64() || v > d->max_i64()) {
            ++g_bits_log_range;
            return 2;
        }
    }
    *out = v;
    return 0;
}

int dt_float_raw(void*, float* out, const CampoDesc* d, BitStream* s) {
    std::uint32_t t;
    int r = bits_ler(s, &t, static_cast<std::uint64_t>(d->bits));
    if (r) return r;
    float v;
    std::memcpy(&v, &t, 4);
    if (d->flags & 0x10) {
        bool aceita = (v >= d->min_f()) && !(v > d->max_f());
        if (!aceita) {
            ++g_bits_log_range;
            return 2;
        }
    }
    *out = v;
    return 0;
}

int dt_flag(void*, std::uint32_t* out, const CampoDesc* d, BitStream* s) {
    std::int32_t b;
    int r = bits_ler_bool(s, &b);
    if (r) return r;
    std::uint32_t bit = d->flag_bit & 31;
    if (b)
        *out |= (1u << bit);
    else
        *out &= ~(1u << bit);
    return 0;
}

int dt_chararray(void*, char* out, const CampoDesc* d, BitStream* s) {
    std::uint32_t len;
    int r = bits_ler(s, &len, static_cast<std::uint64_t>(d->bits));
    if (r) return r;
    if (d->max_count <= static_cast<std::int32_t>(len)) {
        ++g_bits_log_range;
        return 2;
    }
    return bits_ler_string(s, out, static_cast<std::uint64_t>(len));
}

namespace {

constexpr int kSlotTamanho = 0x10 / 8;
constexpr int kSlotLer = 0x108 / 8;

int ler_elemento(const TipoDesc* t, char* out, const CampoDesc* d, BitStream* s) {
    using Fn = int(D3_MSABI*)(const TipoDesc*, char*, const CampoDesc*, BitStream*);
    return reinterpret_cast<Fn>(t->vtbl[kSlotLer])(t, out, d, s);
}

std::int32_t tamanho_de(const TipoDesc* t) {
    using Fn = std::int32_t(D3_MSABI*)(const TipoDesc*);
    return reinterpret_cast<Fn>(t->vtbl[kSlotTamanho])(t);
}

}  // namespace

// 0x1406f7e30. unsigned n_campos-1: n_campos == 0 gives a huge loop, as in the original.
int dt_struct(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    const std::uint32_t n = static_cast<std::uint32_t>(self->n_campos) - 1u;
    if (n == 0) return 0;
    std::uint32_t i = 0;
    do {
        const CampoDesc* f = self->campos + static_cast<std::int32_t>(i);
        int r = ler_elemento(f->tipo, out + f->offset, f, s);
        if (r) return r;
        ++i;
    } while (i < n);
    return 0;
}

// 0x1406f8090. Count greater than the maximum (signed) returns 2 without log.
int dt_fixedarray(const TipoDesc*, char* out, const CampoDesc* d, BitStream* s) {
    const TipoDesc* e = d->elemento;
    std::int32_t n = d->max_count;
    const std::int32_t tam = tamanho_de(e);
    if (d->flags & 8) {
        std::uint32_t t;
        int r = bits_ler(s, &t, static_cast<std::uint64_t>(static_cast<std::int64_t>(d->count_bits)));
        if (r) return r;
        const std::int32_t lido = static_cast<std::int32_t>(t);
        if (lido > n) return 2;
        n = lido;
        std::memcpy(out + d->count_off, &lido, 4);
    }
    std::uint32_t desl = 0;
    for (std::int32_t i = 0; i < n; ++i) {
        int r = ler_elemento(e, out + static_cast<std::int32_t>(desl), d, s);
        if (r) return r;
        desl += static_cast<std::uint32_t>(tam);
    }
    return 0;
}

// 0x1406f82b0. The marker stays at out+tam(E); if the read fails, its old value
// applies (but the return is still the read error).
int dt_optional(const TipoDesc*, char* out, const CampoDesc* d, BitStream* s) {
    const TipoDesc* e = d->elemento;
    char* marcador = out + tamanho_de(e);
    int r = bits_ler_bool(s, reinterpret_cast<std::int32_t*>(marcador));
    std::int32_t m;
    std::memcpy(&m, marcador, 4);
    if (m != 0 && r == 0) return ler_elemento(e, out, d, s);
    return r;
}

// 0x1406f8370 (DT_VARIABLEARRAY and DT_CSTRING). out holds the block pointer,
// read BEFORE the count; count always with 8 bits.
int dt_variablearray(const TipoDesc*, char* out, const CampoDesc* d, BitStream* s) {
    char* bloco;
    std::memcpy(&bloco, out, 8);
    const TipoDesc* e = d->elemento;
    std::uint32_t n;
    int r = bits_ler(s, &n, 8);
    if (r) return r;
    char* serialize = out + d->serialize_off;
    const std::uint32_t tam = static_cast<std::uint32_t>(tamanho_de(e));
    const std::uint32_t total = tam * n;
    std::memcpy(serialize + 4, &total, 4);
    for (std::uint32_t i = 0; i < n; ++i) {
        r = ler_elemento(e, bloco + i * tam, d, s);
        if (r) return r;
    }
    return 0;
}

// 0x1406f84f0. Discriminator read once (self+0x60 = its offset in out);
// runs ALL branches with an equal tag or -1, until the sentinel.
int dt_variant(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    std::int32_t disc;
    std::memcpy(&disc, out + self->disc_off, 4);
    std::int32_t i = 0;
    for (const CampoDesc* f = self->campos; f->nome; f = self->campos + ++i) {
        if (f->tag == -1 || f->tag == disc) {
            int r = ler_elemento(f->tipo, out + f->offset, f, s);
            if (r) return r;
        }
    }
    return 0;
}

// ---- Vector ones ----

GlobaisVetor g_vetor = {};

namespace {

// Reads ALL components, even after an error; returns the 1st error in read order.
// Component i = self->campos[i] (FUN_140188d10); desl[i] = its position in out.
template <int N>
int ler_vetor(const TipoDesc* self, char* out, BitStream* s, bool real, const int (&desl)[N]) {
    int ret = 0;
    for (int i = 0; i < N; ++i) {
        const CampoDesc* f = self->campos + i;
        char* p = out + desl[i];
        const int r = real ? bits_ler_float(reinterpret_cast<float*>(p), f, s)
                           : bits_ler_int_minmax(reinterpret_cast<std::int32_t*>(p), f, s);
        if (!ret) ret = r;
    }
    return ret;
}

bool e_float(const std::uint64_t* global) { return *global == *g_vetor.tipo_float; }

}  // namespace

// 0x140185c80
int dt_ivector2d(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    return ler_vetor(self, out, s, e_float(g_vetor.ivector2d), {0, 4});
}

// 0x140186020
int dt_vector2d(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    return ler_vetor(self, out, s, e_float(g_vetor.vector2d), {0, 4});
}

// 0x140186480
int dt_vector3d(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    return ler_vetor(self, out, s, e_float(g_vetor.vector3d), {0, 4, 8});
}

// 0x1401869c0
int dt_vector4d(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    return ler_vetor(self, out, s, e_float(g_vetor.vector4d), {0, 4, 8, 12});
}

// 0x140188070: the 1st component goes to +0xC.
int dt_rgbacolor(const TipoDesc* self, char* out, const CampoDesc*, BitStream* s) {
    return ler_vetor(self, out, s, true, {12, 0, 4, 8});
}

// ---- Batch 2d: encoders ----

void (*g_bits_abort)() = nullptr;

[[noreturn]] static void abortar_faixa() {
    if (g_bits_abort) g_bits_abort();
    std::abort();
}

static inline std::uint8_t* destino(BitStream* s) { return const_cast<std::uint8_t*>(s->dados); }

// 0x14018a060
void bits_definir_pos(BitStream* s, std::uint64_t pos_bits) { s->pos_bits = pos_bits; }

// 0x14018a070: writes zeros up to the next byte.
void bits_alinhar_gravando(BitStream* s) {
    bits_gravar(s, 0, ((s->pos_bits + 7) & ~std::uint64_t{7}) - s->pos_bits);
}

// 0x14018a0c0
void bits_gravar32(BitStream* s, std::uint32_t v) { bits_gravar(s, v, 32); }

// 0x14018a0d0: the 1st piece takes the high bits of v; preserves the rest of the byte.
void bits_gravar(BitStream* s, std::uint32_t v, std::uint64_t n) {
    while (n != 0) {
        if (s->pos_bits >= s->limite_bits) refill(s);
        std::uint32_t desl = s->pos_bits & 7;
        std::uint64_t livre = 8 - desl;
        std::uint64_t k = n < livre ? n : livre;
        std::uint8_t* p = destino(s) + (s->pos_bits >> 3);
        n -= k;
        std::uint8_t m = static_cast<std::uint8_t>((1u << k) - 1u);
        std::uint8_t pedaco = static_cast<std::uint8_t>(v >> (n & 31)) & m;
        *p = static_cast<std::uint8_t>((pedaco << desl) | (~(m << desl) & *p));
        s->pos_bits += k;
    }
}

// 0x14018a170: big-endian, whole byte at pos>>3. n_bits not a multiple of 8
// overflows the counter and ends in the buffer error, as in the original.
void bits_gravar_bytes_be(BitStream* s, std::uint32_t v, std::uint64_t n_bits) {
    while (n_bits != 0) {
        if (s->pos_bits >= s->limite_bits) refill(s);
        n_bits -= 8;
        destino(s)[s->pos_bits >> 3] = static_cast<std::uint8_t>(v >> (n_bits & 31));
        s->pos_bits += 8;
    }
}

// Common tail of string/blob: packs `n` bytes in BE into a single call.
static void gravar_resto(BitStream* s, const std::uint8_t* p, std::uint64_t n,
                         std::uint64_t n_bits) {
    std::uint32_t v = 0;
    do {
        v = (v << 8) | *p++;
    } while (--n != 0);
    bits_gravar_bytes_be(s, v, n_bits);
}

static std::uint32_t ler_be32(const std::uint8_t* p) {
    return (std::uint32_t{p[0]} << 24) | (std::uint32_t{p[1]} << 16) |
           (std::uint32_t{p[2]} << 8) | p[3];
}

// 0x14018a1e0: no terminator and no rejection of byte 0. 1 to 4 bytes remain in the tail.
void bits_gravar_string(BitStream* s, const std::uint8_t* str, std::uint64_t len) {
    bits_alinhar_gravando(s);
    while (len > 4) {
        bits_gravar_bytes_be(s, ler_be32(str), 32);
        str += 4;
        len -= 4;
    }
    if (len) gravar_resto(s, str, len, len * 8);
}

// 0x14018a2a0
void bits_gravar_bool(BitStream* s, std::uint32_t v) { bits_gravar(s, v != 0, 1); }

// 0x14018a2c0: 32-bit pieces + remainder (0 to 3 bytes).
void bits_gravar_blob(BitStream* s, const std::uint8_t* buf, std::uint64_t n_bytes) {
    std::uint64_t bits = n_bytes * 8;
    bits_alinhar_gravando(s);
    while (bits >= 32) {
        bits_gravar_bytes_be(s, ler_be32(buf), 32);
        buf += 4;
        bits -= 32;
    }
    if (bits) gravar_resto(s, buf, ((bits - 1) >> 3) + 1, bits);
}

// 0x14018a380
void bits_gravar64(BitStream* s, std::uint64_t v, std::uint64_t n) {
    while (n != 0) {
        std::uint64_t k = n < 32 ? n : 32;
        n -= k;
        bits_gravar(s, static_cast<std::uint32_t>(v >> (n & 63)), k);
    }
}

// 0x14018a3f0: zeroes to the end of the byte and restores pos.
void bits_fechar_byte(BitStream* s) {
    std::uint64_t pos = s->pos_bits;
    bits_alinhar_gravando(s);
    s->pos_bits = pos;
}

// 0x140189b70: truncates; exponent < 0x70 becomes 0 (mantissa stays); no saturation.
std::uint16_t* float_para_half(std::uint16_t* out, float v) {
    std::uint32_t x;
    std::memcpy(&x, &v, 4);
    std::uint32_t e = (x >> 23) & 0xff;
    std::uint32_t eh = e >= 0x70 ? e - 0x70 : 0;
    *out = static_cast<std::uint16_t>((eh << 10) | ((x >> 13) & 0x3ff) | ((x >> 16) & 0x8000));
    return out;
}

static bool sem_espaco(const CampoDesc* d, const BitStream* s) {
    return s->pos_bits + static_cast<std::uint64_t>(std::int64_t{d->bits}) > s->limite_bits;
}

// 0x140188c20
int bits_gravar_int_minmax(const std::int32_t* v, const CampoDesc* d, BitStream* s) {
    if (sem_espaco(d, s)) return 0;
    std::int32_t x = *v;
    std::uint32_t u = static_cast<std::uint32_t>(x);
    if (d->flags & 0x10) {
        if (x < d->min_i || x > d->max_i) abortar_faixa();
        u -= static_cast<std::uint32_t>(d->min_i);
    }
    bits_gravar(s, u, static_cast<std::uint64_t>(std::int64_t{d->bits}));
    return 1;
}

// 0x140188a60: the space check uses d->bits, but always writes 32 bits.
int bits_gravar_float(const float* v, const CampoDesc* d, BitStream* s) {
    if (sem_espaco(d, s)) return 0;
    float x = *v;
    // NaN min or NaN v abort; NaN max passes.
    if ((d->flags & 0x10) && !((x >= d->min_f()) && !(x > d->max_f()))) abortar_faixa();
    if (d->flags & 0x80) {
        std::uint16_t h;
        float_para_half(&h, x);
        bits_gravar32(s, h);
    } else {
        std::uint32_t u;
        std::memcpy(&u, v, 4);
        bits_gravar32(s, u);
    }
    return 1;
}

}  // namespace d3priv

static_assert(offsetof(d3priv::CampoDesc, min_i) == 0x20);
static_assert(offsetof(d3priv::CampoDesc, max_i) == 0x28);
static_assert(offsetof(d3priv::CampoDesc, flags) == 0x30);
static_assert(offsetof(d3priv::CampoDesc, bits) == 0x4c);

static_assert(offsetof(d3priv::CampoDesc, max_count) == 0x44);
static_assert(offsetof(d3priv::CampoDesc, flag_bit) == 0x60);
static_assert(offsetof(d3priv::CampoDesc, offset) == 0x10);
static_assert(offsetof(d3priv::CampoDesc, elemento) == 0x38);
static_assert(offsetof(d3priv::CampoDesc, serialize_off) == 0x40);
static_assert(offsetof(d3priv::CampoDesc, count_off) == 0x48);
static_assert(offsetof(d3priv::CampoDesc, count_bits) == 0x4e);
static_assert(offsetof(d3priv::CampoDesc, tag) == 0x78);
static_assert(offsetof(d3priv::TipoDesc, campos) == 0x18);
static_assert(offsetof(d3priv::TipoDesc, n_campos) == 0x20);
static_assert(offsetof(d3priv::TipoDesc, disc_off) == 0x60);

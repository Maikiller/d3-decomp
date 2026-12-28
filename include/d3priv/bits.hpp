#ifndef D3PRIV_BITS_HPP
#define D3PRIV_BITS_HPP

#include <cstdint>
#include <cstring>

#include "d3priv/abi.hpp"

namespace d3priv {

struct BitStream;

struct BitStreamVtbl {
    void* dtor;
    int(D3_MSABI * refill)(BitStream*);
};

struct BitStream {
    const BitStreamVtbl* vtbl;
    const std::uint8_t* dados;
    std::uint64_t limite_bits;
    std::uint64_t pos_bits;
};

struct TipoDesc;

// Campo de um descritor (passo 0xC0; FUN_140188d10).
struct CampoDesc {
    const char* nome;  // 0x00 (NULL = sentinela)
    TipoDesc* tipo;    // 0x08
    std::int32_t offset;  // 0x10
    unsigned char _pad14[0x20 - 0x14];
    std::int32_t min_i;  // 0x20
    unsigned char _pad24[0x28 - 0x24];
    std::int32_t max_i;  // 0x28
    unsigned char _pad2c[0x30 - 0x2c];
    unsigned char flags;  // 0x30
    unsigned char _pad31[0x38 - 0x31];
    TipoDesc* elemento;          // 0x38 (arrays e opcional)
    std::int32_t serialize_off;  // 0x40 (array variavel: SerializeData)
    std::int32_t max_count;      // 0x44 (DT_CHARARRAY, DT_FIXEDARRAY)
    std::int32_t count_off;      // 0x48 (DT_FIXEDARRAY com flags&8)
    std::int16_t bits;           // 0x4c
    std::int16_t count_bits;     // 0x4e
    unsigned char _pad50[0x60 - 0x50];
    std::uint32_t flag_bit;  // 0x60 (DT_FLAG)
    unsigned char _pad64[0x78 - 0x64];
    std::int32_t tag;  // 0x78 (ramo de variante; -1 = sempre)
    unsigned char _pad7c[0xc0 - 0x7c];

    float min_f() const {
        float v;
        std::memcpy(&v, &min_i, 4);
        return v;
    }
    float max_f() const {
        float v;
        std::memcpy(&v, &max_i, 4);
        return v;
    }
    std::int64_t min_i64() const {
        std::int64_t v;
        std::memcpy(&v, &min_i, 8);
        return v;
    }
    std::int64_t max_i64() const {
        std::int64_t v;
        std::memcpy(&v, reinterpret_cast<const char*>(&min_i) + 8, 8);
        return v;
    }
};
static_assert(sizeof(CampoDesc) == 0xc0);

// Instancia de TypeDescriptor. Primitivas tem so 0x38 bytes: os campos abaixo
// de `nome` so existem em compostos (e disc_off so na variante).
struct TipoDesc {
    void* const* vtbl;  // 0x00
    const char* nome;   // 0x08
    unsigned char _pad10[0x18 - 0x10];
    CampoDesc* campos;     // 0x18
    std::int32_t n_campos;  // 0x20 (inclui a sentinela)
    unsigned char _pad24[0x60 - 0x24];
    std::int32_t disc_off;  // 0x60 (variante)
};

extern std::uint64_t g_bits_log_range;

void bits_iniciar(BitStream* s, const std::uint8_t* buf, std::uint64_t n_bytes);
int bits_alinhar_byte(BitStream* s);
int bits_ler(BitStream* s, std::uint32_t* out, std::uint64_t n);
int bits_ler_bytes_be(BitStream* s, std::uint32_t* out, std::uint64_t n_bits);
int bits_ler_bool(BitStream* s, std::int32_t* out);
int bits_ler64(BitStream* s, std::uint64_t* out, std::uint64_t n);
int bits_ler_blob(BitStream* s, std::uint8_t* out, std::uint64_t n_bytes);
int bits_ler_string(BitStream* s, char* out, std::uint64_t len);
float half_para_float(const std::uint16_t* h);
int bits_ler_int_minmax(std::int32_t* out, const CampoDesc* d, BitStream* s);
int bits_ler_float(float* out, const CampoDesc* d, BitStream* s);

// Lote 2 (clones escalares do slot +0x108): recebem o TypeDesc* como 1o arg (ignorado).
int dt_float(void* self, float* out, const CampoDesc* d, BitStream* s);
int dt_int(void* self, std::int32_t* out, const CampoDesc* d, BitStream* s);
int dt_uint_sem_minmax(void* self, std::uint32_t* out, const CampoDesc* d, BitStream* s);
int dt_byte(void* self, std::uint8_t* out, const CampoDesc* d, BitStream* s);
int dt_word(void* self, std::uint16_t* out, const CampoDesc* d, BitStream* s);
int dt_int64(void* self, std::int64_t* out, const CampoDesc* d, BitStream* s);
int dt_float_raw(void* self, float* out, const CampoDesc* d, BitStream* s);
int dt_flag(void* self, std::uint32_t* out, const CampoDesc* d, BitStream* s);
int dt_chararray(void* self, char* out, const CampoDesc* d, BitStream* s);

// Agregadas (slot +0x108). A recursao sai pela vtable do tipo do elemento.
int dt_struct(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_fixedarray(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_optional(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_variablearray(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_variant(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);

// Vetoriais (slot +0x108): chamam direto as primitivas (sem virtual); d e ignorado.
// Int x float: global do exe por tipo, comparado em tempo de execucao com o descritor
// de float. Quem hospeda aponta para os globais (o RGBA e sempre float).
struct GlobaisVetor {
    const std::uint64_t* tipo_float;  // 0x1413e03b8
    const std::uint64_t* ivector2d;   // 0x14146e280
    const std::uint64_t* vector2d;    // 0x14146e290
    const std::uint64_t* vector3d;    // 0x14146e2a0
    const std::uint64_t* vector4d;    // 0x14146e2b0
};
extern GlobaisVetor g_vetor;

int dt_ivector2d(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_vector2d(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_vector3d(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_vector4d(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);
int dt_rgbacolor(const TipoDesc* self, char* out, const CampoDesc* d, BitStream* s);

// Lote 2d: codificadores (espelho do lote 1). O mesmo BitStream; `dados` e escrito.
// vtbl+8 (XEncoder) e chamado no estouro e o retorno e ignorado, como na original.
// Valor fora de [min,max] em int_minmax/float e fatal: chama g_bits_abort e, se ele
// voltar, std::abort().
extern void (*g_bits_abort)();

void bits_definir_pos(BitStream* s, std::uint64_t pos_bits);
void bits_alinhar_gravando(BitStream* s);
void bits_gravar32(BitStream* s, std::uint32_t v);
void bits_gravar(BitStream* s, std::uint32_t v, std::uint64_t n);
void bits_gravar_bytes_be(BitStream* s, std::uint32_t v, std::uint64_t n_bits);
void bits_gravar_string(BitStream* s, const std::uint8_t* str, std::uint64_t len);
void bits_gravar_bool(BitStream* s, std::uint32_t v);
void bits_gravar_blob(BitStream* s, const std::uint8_t* buf, std::uint64_t n_bytes);
void bits_gravar64(BitStream* s, std::uint64_t v, std::uint64_t n);
void bits_fechar_byte(BitStream* s);
std::uint16_t* float_para_half(std::uint16_t* out, float v);
// 1 = gravou, 0 = sem espaco (invertido em relacao aos decoders).
int bits_gravar_int_minmax(const std::int32_t* v, const CampoDesc* d, BitStream* s);
int bits_gravar_float(const float* v, const CampoDesc* d, BitStream* s);

}  // namespace d3priv

#endif

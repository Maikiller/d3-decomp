// Fase 3 TXT-3: formatador / escritor / conversão de texto do D3 2.8.0 x64 (exe SHA 753d5f79...).
// Portadas do assembly; validadas por tools/txtc_runner. Nomes são sugestões.
// Como na original, quase nada valida ponteiro. Reaproveita txt_a.

#ifndef D3PRIV_TXT_C_HPP
#define D3PRIV_TXT_C_HPP

#include <cstdint>

namespace d3priv {

// ---- escritor do formatador próprio ----
struct Escritor {
    std::uint64_t reservado;  // +0x00 (não usado por estas funções)
    const char* fmt;          // +0x08, NULL quando o formato acabou
    char* buf;                // +0x10
    std::uint64_t cap;        // +0x18
    std::uint64_t len;        // +0x20, sem NUL
};
// 0x140b75280: copia literais (e "%%") até o próximo especificador [sdxf]; sem formato, anexa "; ".
void fmt_copia_literal(Escritor* e) noexcept;
void escritor_anexa(Escritor* e, const char* s, std::uint64_t n) noexcept;  // 0x140b75380
void fmt_arg_int(Escritor* e, std::int64_t v, const char* s) noexcept;      // 0x140b753d0
void fmt_arg_str(Escritor* e, const char* s) noexcept;  // 0x140b754e0, NULL -> "(null)"

void bytes_inverte(char* ini, char* fim) noexcept;                  // 0x140b75f30, [ini, fim)
std::uint64_t u64_para_dec(std::uint64_t v, char* out) noexcept;    // 0x140b75f60, sem NUL
std::uint64_t u64_para_hex(std::uint64_t v, char* out) noexcept;    // 0x140b75ff0, sem NUL

// ---- escritor de buffer fixo / data e hora ----
struct EscritorFixo {
    char* buf;          // +0
    std::uint64_t cap;  // +8
    std::uint64_t pos;  // +0x10, avança mesmo sem caber
};
// 0x140c1b980. Negativo sai com bytes abaixo de '0', como na original.
void escritor_int_zeros(EscritorFixo* e, std::int32_t v, std::int32_t largura) noexcept;

struct TempoCalendario {
    std::int32_t nanos;        // +0x00
    std::int32_t seg;          // +0x04
    std::int32_t min;          // +0x08
    std::int32_t hora;         // +0x0c
    std::int32_t dia;          // +0x10, 1..31
    std::int32_t mes;          // +0x14, 0..11
    std::int32_t ano;          // +0x18, ano-1900
    std::int32_t dia_semana;   // +0x1c, resto em C: negativo antes de 1970
    std::int32_t dia_ano;      // +0x20
    std::int32_t offset_min;   // +0x24
};
TempoCalendario* tempo_epoch_para_calendario(TempoCalendario* out, std::uint64_t nanos,
                                             std::int32_t offset_min) noexcept;  // 0x140c1bfc0
// 0x140c1ba60 (tipo strftime). Devolve o comprimento total, mesmo truncado.
// %a %A %b %B com índice negativo leem fora da tabela na original; aqui saem "XXX".
std::uint64_t fmt_data_hora(char* dst, std::uint64_t cap, const char* fmt,
                            const TempoCalendario* t) noexcept;

// ---- conversões de string em buffer ----
// 0x140110720. cap só é respeitado quando a string cabe em max_chars.
char* utf8_abrevia_meio(const char* src, char* dst, std::uint64_t cap,
                        std::uint64_t max_chars) noexcept;
char* fmt_troca_cifrao(char* s) noexcept;  // 0x140110b10, devolve o '%' posto ou s
void fmt_ll_para_i64(char* s) noexcept;    // 0x1401101b0, precisa de 1 byte de folga
// 0x140110980: lê um especificador após o '%'. 1 = ok, 0 = "%%", -1 = erro (não avança).
std::int32_t fmt_le_especificador(const char** fmt, std::int32_t* tipo,
                                  std::int32_t* pos) noexcept;
void float_texto_apara_zeros(char* s, std::int32_t n) noexcept;  // 0x1401892b0
// 0x140c1d950. NULL copia "{null}"; devolve o comprimento da origem.
std::uint64_t str_copia_ou_null(char* dst, std::uint64_t cap, const char* src) noexcept;

// ---- escape JSON / UTF-16 ----
std::uint32_t surrogate_junta(std::uint32_t alto, std::uint32_t baixo) noexcept;  // 0x140b19dd0
// 0x140b1afb0: p aponta para o 'u'/'U'. Devolve p se o hex falhar.
const char* json_escape_unicode(const char* p, std::uint32_t* cp) noexcept;

// ---- decimal limitado / OID ----
std::uint64_t u32_para_dec_limitado(char* dst, std::uint64_t cap,
                                    std::uint32_t v) noexcept;  // 0x140c6e160
std::uint64_t oid_para_texto(char* dst, std::uint64_t cap, const std::uint8_t* ini,
                             const std::uint8_t* fim) noexcept;  // 0x140c6e060

// ---- biblioteca de strings ca6xxx ----
char* latin1_para_utf8(char* dst, std::int32_t cap, const std::uint8_t* src) noexcept;  // 0x140ca6d90
char* utf8_copia_chars_inteiros(char* dst, const char* src, std::int32_t cap) noexcept;  // 0x140ca6c30
char* utf8_anexa(char* dst, const char* src, std::int32_t cap) noexcept;  // 0x140ca6bd0
char* str_maiuscula_ascii(char* s) noexcept;                              // 0x140ca7050

}  // namespace d3priv

#endif

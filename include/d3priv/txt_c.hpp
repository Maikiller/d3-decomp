// Phase 3 TXT-3: formatter / writer / text conversion of D3 2.8.0 x64 (exe SHA 753d5f79...).
// Ported from the assembly; validated by tools/txtc_runner. Names are suggestions.
// As in the original, almost nothing validates pointers. Reuses txt_a.

#ifndef D3PRIV_TXT_C_HPP
#define D3PRIV_TXT_C_HPP

#include <cstdint>

namespace d3priv {

// ---- writer of the in-house formatter ----
struct Escritor {
    std::uint64_t reservado;  // +0x00 (not used by these functions)
    const char* fmt;          // +0x08, NULL when the format is exhausted
    char* buf;                // +0x10
    std::uint64_t cap;        // +0x18
    std::uint64_t len;        // +0x20, without NUL
};
// 0x140b75280: copies literals (and "%%") up to the next specifier [sdxf]; with no format, appends "; ".
void fmt_copia_literal(Escritor* e) noexcept;
void escritor_anexa(Escritor* e, const char* s, std::uint64_t n) noexcept;  // 0x140b75380
void fmt_arg_int(Escritor* e, std::int64_t v, const char* s) noexcept;      // 0x140b753d0
void fmt_arg_str(Escritor* e, const char* s) noexcept;  // 0x140b754e0, NULL -> "(null)"

void bytes_inverte(char* ini, char* fim) noexcept;                  // 0x140b75f30, [ini, fim)
std::uint64_t u64_para_dec(std::uint64_t v, char* out) noexcept;    // 0x140b75f60, without NUL
std::uint64_t u64_para_hex(std::uint64_t v, char* out) noexcept;    // 0x140b75ff0, without NUL

// ---- fixed buffer writer / date and time ----
struct EscritorFixo {
    char* buf;          // +0
    std::uint64_t cap;  // +8
    std::uint64_t pos;  // +0x10, advances even when it does not fit
};
// 0x140c1b980. Negative comes out with bytes below '0', as in the original.
void escritor_int_zeros(EscritorFixo* e, std::int32_t v, std::int32_t largura) noexcept;

struct TempoCalendario {
    std::int32_t nanos;        // +0x00
    std::int32_t seg;          // +0x04
    std::int32_t min;          // +0x08
    std::int32_t hora;         // +0x0c
    std::int32_t dia;          // +0x10, 1..31
    std::int32_t mes;          // +0x14, 0..11
    std::int32_t ano;          // +0x18, year-1900
    std::int32_t dia_semana;   // +0x1c, C remainder: negative before 1970
    std::int32_t dia_ano;      // +0x20
    std::int32_t offset_min;   // +0x24
};
TempoCalendario* tempo_epoch_para_calendario(TempoCalendario* out, std::uint64_t nanos,
                                             std::int32_t offset_min) noexcept;  // 0x140c1bfc0
// 0x140c1ba60 (strftime-like). Returns the total length, even when truncated.
// %a %A %b %B with a negative index read outside the table in the original; here they print "XXX".
std::uint64_t fmt_data_hora(char* dst, std::uint64_t cap, const char* fmt,
                            const TempoCalendario* t) noexcept;

// ---- string conversions into a buffer ----
// 0x140110720. cap is only honored when the string fits in max_chars.
char* utf8_abrevia_meio(const char* src, char* dst, std::uint64_t cap,
                        std::uint64_t max_chars) noexcept;
char* fmt_troca_cifrao(char* s) noexcept;  // 0x140110b10, returns the '%' placed or s
void fmt_ll_para_i64(char* s) noexcept;    // 0x1401101b0, needs 1 byte of slack
// 0x140110980: reads a specifier after the '%'. 1 = ok, 0 = "%%", -1 = error (does not advance).
std::int32_t fmt_le_especificador(const char** fmt, std::int32_t* tipo,
                                  std::int32_t* pos) noexcept;
void float_texto_apara_zeros(char* s, std::int32_t n) noexcept;  // 0x1401892b0
// 0x140c1d950. NULL copies "{null}"; returns the length of the source.
std::uint64_t str_copia_ou_null(char* dst, std::uint64_t cap, const char* src) noexcept;

// ---- JSON / UTF-16 escape ----
std::uint32_t surrogate_junta(std::uint32_t alto, std::uint32_t baixo) noexcept;  // 0x140b19dd0
// 0x140b1afb0: p points to the 'u'/'U'. Returns p if the hex fails.
const char* json_escape_unicode(const char* p, std::uint32_t* cp) noexcept;

// ---- bounded decimal / OID ----
std::uint64_t u32_para_dec_limitado(char* dst, std::uint64_t cap,
                                    std::uint32_t v) noexcept;  // 0x140c6e160
std::uint64_t oid_para_texto(char* dst, std::uint64_t cap, const std::uint8_t* ini,
                             const std::uint8_t* fim) noexcept;  // 0x140c6e060

// ---- ca6xxx string library ----
char* latin1_para_utf8(char* dst, std::int32_t cap, const std::uint8_t* src) noexcept;  // 0x140ca6d90
char* utf8_copia_chars_inteiros(char* dst, const char* src, std::int32_t cap) noexcept;  // 0x140ca6c30
char* utf8_anexa(char* dst, const char* src, std::int32_t cap) noexcept;  // 0x140ca6bd0
char* str_maiuscula_ascii(char* s) noexcept;                              // 0x140ca7050

}  // namespace d3priv

#endif

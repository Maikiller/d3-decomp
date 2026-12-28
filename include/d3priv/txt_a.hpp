// Phase 3 TXT-1: pure text/string/util leaves of D3 2.8.0 x64 (exe SHA 753d5f79...).
// Ported from the assembly; validated by tools/txta_runner. Names are suggestions.
// As in the original, almost nothing validates pointers: input must end in NUL.

#ifndef D3PRIV_TXT_A_HPP
#define D3PRIV_TXT_A_HPP

#include <cstdint>

namespace d3priv {

// ---- C string ----
std::uint64_t str_len(const char* s) noexcept;                      // 0x140110500, NULL -> 0
std::int32_t str_cmp(const char* a, const char* b) noexcept;        // 0x14010f460, -1/0/1
std::uint64_t str_copy_n(char* dst, const char* src, std::uint64_t cap) noexcept;  // 0x14010fb00
std::uint64_t str_cat_n(char* dst, const char* src, std::uint64_t cap) noexcept;   // 0x14010f400
// 0x14010fcc0: strncmp(a,b,n)==0; NULL -> false. (helper of the searches)
bool str_igual_n(const char* a, const char* b, std::uint64_t n) noexcept;
const char* str_str_n(const char* palheiro, const char* agulha, std::int64_t n) noexcept;   // 0x14010ef30
const char* str_rstr_n(const char* palheiro, const char* agulha, std::uint64_t n) noexcept;  // 0x14010f070
const char* str_pbrk_n(const char* s, const char* conjunto, std::int32_t n) noexcept;       // 0x14010fe80

// ---- UTF-8 / UTF-16 (old form of up to 6 bytes) ----
// 0x14010f100. out with >= 7 bytes; writes NUL. cp > 0x7fffffff comes out as FF BD (2 bytes).
char* utf8_codifica(char* out, std::uint32_t cp) noexcept;
std::uint32_t utf8_decodifica(const std::uint8_t** p) noexcept;  // 0x1401102e0
std::uint64_t utf8_tam_char(const std::uint8_t* p) noexcept;     // 0x140110400
bool utf8_valida_conta(const std::uint8_t* s, std::uint64_t max_bytes,
                       std::uint64_t* n_chars) noexcept;  // 0x14010fb50
std::int32_t utf16_tam_em_utf8(const std::uint16_t* s, std::int32_t n_unid,
                               std::uint32_t* consumidas) noexcept;  // 0x14010f800
std::int32_t utf16_para_utf8(char* dst, std::uint32_t cap, const std::uint16_t* src,
                             std::int32_t n, std::uint32_t* usados_dst,
                             std::uint32_t* usados_src) noexcept;  // 0x14010f5e0
// 0x14010f910. Does NOT validate continuation bytes.
std::int32_t utf8_para_utf16(std::uint16_t* dst, std::uint32_t cap_unid, const std::uint8_t* src,
                             std::int32_t n, std::uint32_t* usados_dst,
                             std::uint32_t* usados_src) noexcept;

// ---- number <-> text ----
char* i32_para_texto(std::int32_t v, char* buf12) noexcept;  // 0x140b1c5e0, returns the start
char* i64_para_texto(std::int64_t v, char* buf22) noexcept;  // 0x140b1c6c0, returns the start
char* u32_para_texto(std::uint32_t v, char* buf) noexcept;   // 0x140b1c7c0, returns the final NUL
char* u64_para_texto(std::uint64_t v, char* buf) noexcept;   // 0x140b1c970, returns the final NUL
std::uint64_t hex_codifica(char* dst, std::uint64_t cap, const std::uint8_t* src, std::uint64_t n,
                           std::int32_t minusculo) noexcept;  // 0x140c1d8b0, returns 2*n
bool hex_parse_u32(const char* s, std::int32_t n, std::uint32_t* out) noexcept;  // 0x140b1be50
std::int64_t log2_piso_u64(std::uint64_t v) noexcept;  // 0x140180cb0, v=0 -> -1

}  // namespace d3priv

#endif

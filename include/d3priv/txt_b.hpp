// Phase 3 TXT-2: pure text leaves (path, string variants, integer parse) of
// D3 2.8.0 x64 (exe SHA 753d5f79...). Ported from the assembly; validated by tools/txtb_runner.
// Names are suggestions. As in the original, almost nothing validates pointers.

#ifndef D3PRIV_TXT_B_HPP
#define D3PRIV_TXT_B_HPP

#include <cstdint>

namespace d3priv {

// ---- string variants ----
bool str_igual(const char* a, const char* b) noexcept;  // 0x14010fc90, NULL -> false
const char* str_str_n_guarda(const char* palheiro, const char* agulha,
                             std::int64_t n) noexcept;  // 0x14010fd50
const char* str_rstr_n_guarda(const char* palheiro, const char* agulha,
                              std::uint64_t n) noexcept;  // 0x14010ff70
const char* str_chr_n(const char* s, char c, std::uint64_t n) noexcept;   // 0x14010fd70, c=0 -> 0
const char* str_rchr_n(const char* s, char c, std::uint64_t n) noexcept;  // 0x14010ff30, c=0 -> 0

// ---- path ('/' and '\\' count as separator) ----
const char* caminho_extensao(const char* s) noexcept;             // 0x14010fdb0 (on '.')
const char* caminho_extensao_apos_ponto(const char* s) noexcept;  // 0x14010fda0
const char* caminho_nome_base(const char* s) noexcept;            // 0x14010fe20
// 0x14010fee0: last separator character within n bytes.
const char* caminho_ultimo_separador(const char* s, std::uint64_t n) noexcept;
char caminho_detecta_separador(const char* s) noexcept;  // 0x140110b40, default '\\'
void caminho_poe_separador(char* s, std::int32_t cap, char sep) noexcept;  // 0x140110210
void caminho_tira_separador(char* s) noexcept;                             // 0x140110c10
char* caminho_copia_barra_invertida(const char* src, char* dst,
                                    std::int32_t cap) noexcept;  // 0x140110520
// 0x1401105a0: uses the first separator seen. If it falls on the last byte of cap, it exits WITHOUT NUL.
char* caminho_normaliza_separador(const char* src, char* dst, std::int32_t cap) noexcept;
void caminho_junta(char* dst, std::int32_t cap, const char* base,
                   const char* sufixo) noexcept;  // 0x140110460
void caminho_separa(const char* p, char* dir, std::int32_t cap_dir, char* nome,
                    std::int32_t cap_nome) noexcept;  // 0x140110b70

// ---- character set / token / concatenation ----
std::int32_t char_no_conjunto(char c, const char* conjunto) noexcept;  // 0x140178a30, 0/1
// 0x140178a50 / 0x140178ab0: return bytes copied, or the length of dst if already full.
std::uint64_t str_cat_cap(char* dst, std::uint64_t cap, const char* src) noexcept;
std::uint64_t str_cat_cap_n(char* dst, std::uint64_t cap, const char* src,
                            std::int32_t n) noexcept;
std::int32_t str_prefixo_comum(char* out, const char* a, const char* b) noexcept;  // 0x140178b00

struct TokenEstado {
    const char* p;      // +0, advances
    const char* delim;  // +8
};
// 0x1401789a0. cap=0 does not limit; cap=1 consumes the whole input and returns false.
bool str_token(TokenEstado* estado, char* out, std::uint32_t cap) noexcept;

// ---- integer parse (no locale) ----
std::int32_t digito_base36(char c) noexcept;  // 0x140c1c2b0, -1 if not a digit
// Cores 0x140c1c940 / 0x140c1ca50: c0 already read, resto points to the next byte.
// On overflow stores *estouro=1 (never zeroes it). base=0 is a division by zero, as in the original.
std::uint32_t parse_u32_base(char c0, const char* resto, const char** fim, std::uint32_t base,
                             bool* estouro, std::uint32_t max) noexcept;
std::uint64_t parse_u64_base(char c0, const char* resto, const char** fim, std::uint32_t base,
                             bool* estouro, std::uint64_t max) noexcept;
// 0x140c1c650 / c1c730 / c1c810. The last argument (optional) receives 1 if it OVERFLOWED.
std::int32_t parse_i32(const char* s, const char** fim, std::int32_t base, bool* estouro) noexcept;
std::uint32_t parse_u32(const char* s, const char** fim, std::int32_t base,
                        bool* estouro) noexcept;
std::int64_t parse_i64(const char* s, const char** fim, std::int32_t base, bool* estouro) noexcept;

}  // namespace d3priv

#endif

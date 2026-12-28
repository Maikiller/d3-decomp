// Phase 3 TXT-4: views, cache names, ca6xxx strings and qsort comparators of
// D3 2.8.0 x64 (exe SHA 753d5f79...). Ported from the assembly; validated by tools/txtd_runner.
// Names are suggestions. As in the original, almost nothing validates pointers.

#ifndef D3PRIV_TXT_D_HPP
#define D3PRIV_TXT_D_HPP

#include <cstdint>

namespace d3priv {

// ---- view (ptr, len) ----
struct View {
    const char* ptr;    // +0
    std::uint64_t len;  // +8
};
// 0x140175c80: like string_view::compare(de, n, b). Does not validate de <= na. Equal in the
// prefix: returns the difference of the lengths truncated to 32 bits.
std::int32_t view_compara(const char* a, std::uint64_t na, std::uint64_t de, std::uint64_t n,
                          const char* b, std::uint64_t nb) noexcept;
bool view_menor(const View* a, const View* b) noexcept;  // 0x140175c50
// 0x140175cd0: like string_view::find(agulha, de); -1 if not found.
std::uint64_t view_acha(const char* s, std::uint64_t n, const char* agulha, std::uint64_t de,
                        std::uint64_t m) noexcept;

// ---- tables ----
struct ItemValor {
    std::int32_t v;  // +0
    const void* p;   // +8, NULL ends the list
};
// 0x140189990. NULL itens -> false without writing. Returns *mn <= *mx.
bool array_min_max(std::int32_t* mn, std::int32_t* mx, const ItemValor* itens) noexcept;

// Table: u32 n at +0; 0x230-byte items starting at +0, each with a u64 base at +8
// and a u32 size at +0x10. Returns the pointer to the item's base field (or NULL).
const void* faixa_busca(const void* tab, std::uint64_t addr) noexcept;  // 0x140177b90

// ---- cache file names ----
bool nome_e_lru_hex16(const char* s) noexcept;  // 0x140bfd650, 16 hex + ".lru"
// 0x140c01ff0: 10 hex + ".idx" or "._idx" (this one stores *temp=true; never zeroes it).
bool nome_e_idx_hex10(const char* s, bool* temp) noexcept;

// ---- strings ca6xxx ----
const char* str_pula_espaco(const char* s) noexcept;              // 0x140ca6b80
std::int32_t str_len_b(const char* s) noexcept;                   // 0x140ca6e70
std::int32_t str_cmp_b(const char* a, const char* b) noexcept;    // 0x140ca6c00, signed
std::int32_t str_cmp_n_b(const char* a, const char* b, std::int32_t n) noexcept;  // 0x140ca6e90
std::int32_t str_icmp_ascii(const char* a, const char* b) noexcept;               // 0x140ca6e10
std::int32_t str_nicmp_ascii(const char* a, const char* b, std::int32_t n) noexcept;  // ca6ed0
const char* str_rchr_b(const char* s, std::int32_t c) noexcept;    // 0x140ca6f50, c=0 -> NULL
const char* str_str_b(const char* s, const char* agulha) noexcept;  // 0x140ca6fa0

// ---- object string comparison ----
// 0x1403e0300: strcmp (-1/0/1, unsigned bytes) of the strings at obj+0x10.
std::int32_t obj_str_compara(const void* a, const void* b) noexcept;

// ---- qsort comparators ----
std::int32_t cmp_i32_off4(const void* a, const void* b) noexcept;     // 0x14041d970, a-b
std::int32_t cmp_i32_off20(const void* a, const void* b) noexcept;    // 0x140830fa0, a-b (+0x20)
std::int32_t cmp_ptr_i32(const void* a, const void* b) noexcept;      // 0x1401d8340, **a-**b
std::int32_t cmp_ptr_u32(const void* a, const void* b) noexcept;      // 0x140d5e3e0, ascending
std::int32_t cmp_ptr_f32(const void* a, const void* b) noexcept;      // 0x140dcdc70, DESCENDING
std::int32_t cmp_f32(const void* a, const void* b) noexcept;          // 0x140de05f0, DESCENDING
std::int32_t cmp_i32_off8(const void* a, const void* b) noexcept;     // 0x140db5d20
std::int32_t cmp_chave_dupla(const void* a, const void* b) noexcept;  // 0x140d88920
std::int32_t cmp_u31_bit(const void* a, const void* b) noexcept;      // 0x140da2990
std::int32_t cmp_multichave(const void* a, const void* b) noexcept;   // 0x140191b40

}  // namespace d3priv

#endif

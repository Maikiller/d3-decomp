// Fase 3 TXT-2: folhas puras de texto (caminho, variantes de string, parse de inteiro) do
// D3 2.8.0 x64 (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/txtb_runner.
// Nomes são sugestões. Como na original, quase nada valida ponteiro.

#ifndef D3PRIV_TXT_B_HPP
#define D3PRIV_TXT_B_HPP

#include <cstdint>

namespace d3priv {

// ---- variantes de string ----
bool str_igual(const char* a, const char* b) noexcept;  // 0x14010fc90, NULL -> false
const char* str_str_n_guarda(const char* palheiro, const char* agulha,
                             std::int64_t n) noexcept;  // 0x14010fd50
const char* str_rstr_n_guarda(const char* palheiro, const char* agulha,
                              std::uint64_t n) noexcept;  // 0x14010ff70
const char* str_chr_n(const char* s, char c, std::uint64_t n) noexcept;   // 0x14010fd70, c=0 -> 0
const char* str_rchr_n(const char* s, char c, std::uint64_t n) noexcept;  // 0x14010ff30, c=0 -> 0

// ---- caminho ('/' e '\\' valem como separador) ----
const char* caminho_extensao(const char* s) noexcept;             // 0x14010fdb0 (no '.')
const char* caminho_extensao_apos_ponto(const char* s) noexcept;  // 0x14010fda0
const char* caminho_nome_base(const char* s) noexcept;            // 0x14010fe20
// 0x14010fee0: último caractere separador dentro de n bytes.
const char* caminho_ultimo_separador(const char* s, std::uint64_t n) noexcept;
char caminho_detecta_separador(const char* s) noexcept;  // 0x140110b40, padrão '\\'
void caminho_poe_separador(char* s, std::int32_t cap, char sep) noexcept;  // 0x140110210
void caminho_tira_separador(char* s) noexcept;                             // 0x140110c10
char* caminho_copia_barra_invertida(const char* src, char* dst,
                                    std::int32_t cap) noexcept;  // 0x140110520
// 0x1401105a0: usa o primeiro separador visto. Se ele cair no último byte de cap, sai SEM NUL.
char* caminho_normaliza_separador(const char* src, char* dst, std::int32_t cap) noexcept;
void caminho_junta(char* dst, std::int32_t cap, const char* base,
                   const char* sufixo) noexcept;  // 0x140110460
void caminho_separa(const char* p, char* dir, std::int32_t cap_dir, char* nome,
                    std::int32_t cap_nome) noexcept;  // 0x140110b70

// ---- conjunto de caracteres / token / concatenação ----
std::int32_t char_no_conjunto(char c, const char* conjunto) noexcept;  // 0x140178a30, 0/1
// 0x140178a50 / 0x140178ab0: devolvem bytes copiados, ou o comprimento de dst se já está cheio.
std::uint64_t str_cat_cap(char* dst, std::uint64_t cap, const char* src) noexcept;
std::uint64_t str_cat_cap_n(char* dst, std::uint64_t cap, const char* src,
                            std::int32_t n) noexcept;
std::int32_t str_prefixo_comum(char* out, const char* a, const char* b) noexcept;  // 0x140178b00

struct TokenEstado {
    const char* p;      // +0, avança
    const char* delim;  // +8
};
// 0x1401789a0. cap=0 não limita; cap=1 consome a entrada inteira e devolve false.
bool str_token(TokenEstado* estado, char* out, std::uint32_t cap) noexcept;

// ---- parse de inteiro (sem locale) ----
std::int32_t digito_base36(char c) noexcept;  // 0x140c1c2b0, -1 se não for dígito
// Núcleos 0x140c1c940 / 0x140c1ca50: c0 já lido, resto aponta para o byte seguinte.
// Em estouro grava *estouro=1 (nunca zera). base=0 é divisão por zero, como na original.
std::uint32_t parse_u32_base(char c0, const char* resto, const char** fim, std::uint32_t base,
                             bool* estouro, std::uint32_t max) noexcept;
std::uint64_t parse_u64_base(char c0, const char* resto, const char** fim, std::uint32_t base,
                             bool* estouro, std::uint64_t max) noexcept;
// 0x140c1c650 / c1c730 / c1c810. O último argumento (opcional) recebe 1 se ESTOUROU.
std::int32_t parse_i32(const char* s, const char** fim, std::int32_t base, bool* estouro) noexcept;
std::uint32_t parse_u32(const char* s, const char** fim, std::int32_t base,
                        bool* estouro) noexcept;
std::int64_t parse_i64(const char* s, const char** fim, std::int32_t base, bool* estouro) noexcept;

}  // namespace d3priv

#endif

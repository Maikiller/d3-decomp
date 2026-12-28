#pragma once
// Frente codec: puras da faixa 0xa00000-0xa0ffff (regex/codec).
// Quase tudo e PCRE 8.x (8 bits, UTF-8) embutido no exe -- middleware de terceiros,
// incluido por ser a frente pedida. Mais base64. SHA-1 (a047f0 e cia.) fica fora.
// Nomes do PCRE sao inferidos pelo assembly [SUPOSICAO]; RVA sem o prefixo 0x140.
// As tabelas .rdata do exe sao injetadas (PcreTab), nao copiadas para o fonte.
#include <cstdint>

namespace d3priv {

struct PcreTab {
    const std::uint8_t* op_len;       // 11457d0  _pcre_OP_lengths
    const std::uint8_t* utf8_extra;   // 1144e80  utf8_table4
    const std::uint8_t* ucd_stage1;   // 11475e0
    const std::uint8_t* ucd_stage2;   // 11497e0  (u16)
    const std::uint8_t* ucd_records;  // 1145f60  {script, chartype, gbprop, caseset, i32 other_case}
    const std::uint8_t* caseless;     // 1145e20  (u32)
    const std::uint8_t* gentype;      // 11458f0  (u32)
    const std::uint8_t* ctypes;       // 11447e0
    const std::uint8_t* escapes;      // 1144680  (i16)
    const std::uint8_t* utt;          // 11453d0  {u16 nome, u16 tipo, u16 valor}
    const std::uint8_t* utt_names;    // 1144ec0
    const std::uint8_t* utt_size;     // 1144e4c  (i32)
    const std::uint8_t* utf8_t1;      // 1144e30  (i32)
    const std::uint8_t* utf8_t1_size; // 1144e48  (i32)
    const std::uint8_t* utf8_t2;      // 1144e50  (i32)
    const char* erros;                // 1143940  textos de erro
    const char* erro_ausente;         // 1144c28
    const std::uint8_t* b64dec;       // 11435f0
};

using u8 = std::uint8_t;
using u32 = std::uint32_t;

// a04390: decodifica base64; *outlen = capacidade na entrada, bytes escritos na saida.
u8 base64_decodifica(const PcreTab&, u8* out, std::uint64_t* outlen, const u8* in, std::uint64_t n);
// a04300: grava 5 no campo +0xf8.
void campo_f8_recebe_5(void* obj);
// a05170: find_bracket(code, utf, numero) -> grupo capturante (ou 1o REVERSE se numero<0).
const u8* pcre_find_bracket(const PcreTab&, const u8* code, int utf, int numero);
// a05360: add_list_to_class.
u32 pcre_add_list_to_class(const PcreTab&, u8* bits, u8** extra, u32 opts, const u8* cd,
                           const u32* lista, u32 exceto);
// a05410: add_name (tabela de nomes de grupo ordenada).
void pcre_add_name(u8* cd, const u8* nome, int len, u32 grupo);
// a054e0: add_not_list_to_class.
u32 pcre_add_not_list_to_class(const PcreTab&, u8* bits, u8** extra, u32 opts, const u8* cd,
                               const u32* lista);
// a055b0: add_to_class(faixa ini..fim).
u32 pcre_add_to_class(const PcreTab&, u8* bits, u8** extra, u32 opts, const u8* cd, u32 ini, u32 fim);
// a05800: adjust_recurse.
void pcre_adjust_recurse(const PcreTab&, u8* grupo, int ajuste, int utf, const u8* cd, std::uint64_t hwm_off);
// a05910: auto_callout.
u8* pcre_auto_callout(u8* code, const u8* ptr, const u8* cd);
// a05d10: check_char_prop.
int pcre_check_char_prop(const PcreTab&, u32 c, u32 ptype, u32 pdata, int negado);
// a06030: check_escape.
int pcre_check_escape(const PcreTab&, const u8** ptrptr, u32* chptr, int* errptr, int bracount,
                      u32 opts, int isclass);
// a06990: check_posix_syntax.
int pcre_check_posix_syntax(const u8* ptr, const u8** fim);
// a0c610: complete_callout.
void pcre_complete_callout(u8* anterior, const u8* ptr, const u8* cd);
// a0c640: could_be_empty (cadeia de branches).
int pcre_could_be_empty(const PcreTab&, const u8* code, const u8* fim, const void* bc, int utf, const u8* cd);
// a0c6c0: could_be_empty_branch.
int pcre_could_be_empty_branch(const PcreTab&, const u8* code, const u8* fim, int utf, const u8* cd,
                               const void* recursoes);
// a0cc60: find_error_text.
const char* pcre_find_error_text(const PcreTab&, int n);
// a0cc90: find_firstassertedchar.
u32 pcre_find_firstassertedchar(const PcreTab&, const u8* code, int* flags, int em_assert);
// a0ce50: find_minlength (study).
int pcre_find_minlength(const PcreTab&, const u8* code, int utf, int permite_recurse, const u8* cd,
                        const void* recursoes);
// a0d2b0: find_recurse.
const u8* pcre_find_recurse(const PcreTab&, const u8* code, int utf);
// a0d440: first_significant_code.
const u8* pcre_first_significant_code(const PcreTab&, const u8* code, int pula_assert);
// a0d560: get_chr_property_list.
const u8* pcre_get_chr_property_list(const PcreTab&, const u8* code, int utf, const u8* fcc, u32* lista);
// a0db50: get_othercase_range.
int pcre_get_othercase_range(const PcreTab&, u32* cptr, u32 d, u32* ocp, u32* odp);
// a0dc90: get_repeat_base.
u8 pcre_get_repeat_base(u8 c);
// a0dcd0: get_ucp (\p{..}).
int pcre_get_ucp(const PcreTab&, const u8** ptrptr, int* neg, u32* ptype, u32* pdata, int* errptr);
// a0de50: is_anchored.
int pcre_is_anchored(const PcreTab&, const u8* code, u32 mapa, const u8* cd, int atomicos);
// a0dfa0: is_counted_repeat.
int pcre_is_counted_repeat(const u8* p);
// a0e010: is_startline.
int pcre_is_startline(const PcreTab&, const u8* code, u32 mapa, const u8* cd, int atomicos, int em_assert);
// a0eed0: read_repeat_counts.
const u8* pcre_read_repeat_counts(const u8* p, int* minp, int* maxp, int* errptr);

}  // namespace d3priv

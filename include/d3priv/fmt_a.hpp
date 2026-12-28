#pragma once
// fmt_a front: pure functions of range 0xc00000-0xc2ffff (hash/formatting A).
// Byte-for-byte vs original (D3_280_x64.exe), validated offline by tools/fmt_a_runner.cpp.
// Names and semantics are assumptions; the RVA identifies the original.
#include <cstddef>
#include <cstdint>

namespace d3priv {

// ---- hash (MurmurHash3) ----
void murmur3_32_corpo(std::uint32_t* h, const std::uint32_t* blocos, std::uint64_t n);  // c1e790
void murmur3_32_cauda(std::uint32_t* h, const std::uint8_t* cauda, std::uint64_t len);  // c1e800
std::uint32_t murmur3_fmix32(std::uint32_t h, std::uint32_t len);                       // c1e7d0
std::uint32_t murmur3_32(const void* k, std::uint64_t len, std::uint32_t semente);      // c1e850
void murmur3_128_final(std::uint64_t* out, std::uint64_t h1, std::uint64_t h2,
                       std::uint64_t len);                                              // c15a20

// ---- number <-> text ----
std::uint32_t u32_para_texto(char* buf, std::uint64_t cap, std::uint32_t v);  // c1e290
bool multiplo_de_pow5(std::uint64_t v, std::uint32_t p);                      // c23d40 (v != 0)
std::uint64_t texto_para_u8_digitos(const std::uint8_t* s, std::uint64_t n, std::uint8_t* out,
                                    std::uint8_t* estouro);  // c1fa00
std::uint64_t texto_para_u32_digitos(const std::uint8_t* s, std::uint64_t n, std::uint32_t* out,
                                     std::uint8_t* estouro);  // c1fa70
std::uint64_t texto_para_u64_digitos(const std::uint8_t* s, std::uint64_t n, std::uint64_t* out,
                                     std::uint8_t* estouro);  // c1fad0
std::uint64_t texto_para_u8(const std::uint8_t* s, std::uint64_t n, std::uint8_t* out,
                            std::uint8_t* estouro);  // c1f710
std::uint64_t texto_para_u32(const std::uint8_t* s, std::uint64_t n, std::uint32_t* out,
                             std::uint8_t* estouro);  // c1f7f0
std::uint64_t texto_para_u64(const std::uint8_t* s, std::uint64_t n, std::uint64_t* out,
                             std::uint8_t* estouro);  // c1f8f0
std::uint64_t hex_decodifica(std::uint8_t* dst, std::uint64_t cap, const std::uint8_t* src,
                             std::uint64_t n);  // c1d790
std::uint64_t percent_decodifica(std::uint8_t* dst, std::uint64_t cap, const std::uint8_t* src,
                                 std::uint64_t n);  // c20990

// ---- incremental UTF-8 -> UTF-16 (32-bit state) ----
bool utf8_byte_inicial(std::uint8_t c, std::uint32_t* est);       // c1b550
bool utf8_byte_continua(std::uint8_t c, std::uint32_t* est);      // c1b600
bool utf8_valida_segundo(std::uint8_t c, std::uint32_t* est);     // c1b640
int utf8_passo(std::uint8_t c, std::uint32_t* cp, std::uint32_t* est);            // c1b710
int utf8_para_utf16(std::uint8_t c, std::uint16_t* out, std::uint32_t* est);      // c1b6b0
std::uint32_t utf8_inicio_do_char(const std::uint8_t* p, std::int32_t i);         // c246f0

// ---- paths ----
bool nome_e_ponto(const char* s);                  // c16c30  "." or ".."
const char* caminho_ultimo_componente(const char* s);      // c176d0
const char* caminho_ponto_extensao(const char* s);       // c17720
bool caminho_absoluto(const char* s);              // c17770
void caminho_normaliza(char* dst, std::uint64_t cap, const char* src);  // c177d0 (cap >= 1)

// ---- URL ----
bool url_char_base64(std::uint8_t c);      // c20820
bool url_char_nao_reservado(std::uint8_t c);  // c20870
bool url_char_subdelim(std::uint8_t c);    // c20850
bool url_char_pchar(std::uint8_t c);       // c207f0
bool url_valida_caminho(const std::uint8_t* s, std::uint64_t n);    // c1fb70
bool url_valida_userinfo(const std::uint8_t* s, std::uint64_t n);   // c1fc10
bool url_valida_reg_name(const std::uint8_t* s, std::uint64_t n);   // c1fcb0
bool url_valida_pchar_esp(const std::uint8_t* s, std::uint64_t n);  // c1fd40
struct FatiaTexto {
    const char* p;
    std::uint64_t len;
};
// obj+0x28 = const char* of the query string.
bool query_busca_param(const void* obj, const char* nome, FatiaTexto* out);  // c206c0

// ---- text writer into buffer {?, +8 buf, +0x10 cur, +0x18 cap, +0x20 total} ----
void escritor_enche(void* w, std::uint8_t c, std::uint64_t n);                  // c1a980
void escritor_copia(void* w, const std::uint8_t* s, std::uint64_t n);           // c1a9d0
void escritor_enche_sem_total(void* w, std::uint8_t c, std::uint64_t n);        // c1aa20
void escritor_copia_sem_total(void* w, const std::uint8_t* s, std::uint64_t n);  // c1aa60
void escritor_copia_w(void* w, const std::uint16_t* s, std::uint64_t n);        // c1aaa0
void escritor_enche_w(void* w, std::uint16_t c, std::uint64_t n);               // c1aae0
std::uint32_t escritor_termina_total(void* w);                                  // c1ab20
std::uint64_t escritor_termina(void* w);                                        // c1ab50
std::uint64_t escritor_termina_w(void* w);                                      // c1ab80
int texto_copia_um_char(char* dst, std::uint64_t cap, const char* src);         // c21ca0

// ---- printf-style arguments ----
void fmt_arg_estende(std::int32_t tipo, std::uint64_t v, std::uint64_t* out);  // c1ac80
bool fmt_args_numera(void* lista);                                             // c1ac00
bool fmt_args_insere(void* lista, void* no);                                   // c1a820

// ---- classification / code maps ----
int double_classifica(double d);                   // c235e0
int erro_win32_para_codigo(std::uint32_t e);       // c162f0
std::uint8_t codigo_para_grupo(std::uint32_t c);   // c0f070
bool erro_socket_para_codigo(std::int32_t e, std::int32_t* out);  // c20c20
int codigo_para_erro_win32(std::int32_t c);        // c1b400
std::uint32_t flags_remapeia(std::uint32_t f);     // c21030
int proto_para_enum(std::int32_t p);               // c20e40
int tipo_socket_para_enum(std::int32_t t);         // c20e80
int familia_para_enum(std::int32_t f);             // c20d20

}  // namespace d3priv

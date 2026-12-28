// Frente nav_a: folhas puras da faixa 0x830000-0x85ffff (navegação A) do D3 2.8.0 x64
// (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/nav_a_runner.
// Nomes e semântica são sugestões; assinatura, layout e ordem de leitura/escrita
// vêm do assembly. Structs são ponteiro cru + deslocamento (layout não confirmado).
#ifndef D3PRIV_NAV_A_HPP
#define D3PRIV_NAV_A_HPP

#include <cstdint>

namespace d3priv {

// ---- contêineres / slots ----
// 0x140830990. obj+8 = vetor u32*, obj+0x10 = contagem u64. 1 se v está nele.
std::int32_t vetor_u32_contem(const void* obj, std::uint32_t v) noexcept;
// 0x140831ea0. Zera 0x20 bytes e põe os ids (+4, +0xc..0x1f) em -1.
void slot20_reinicia(void* p) noexcept;
// 0x1408314b0. slot20_reinicia + +0x20..0x57 = -1.
void slot58_reinicia(void* p) noexcept;
// 0x140831580. Mesmo estado final de 8314b0 (função separada no exe).
void slot58_inicia(void* p) noexcept;
// 0x140831db0. 4 slots de 0x20 + qword +0x80 = 0.
void slots20_x4_reinicia(void* p) noexcept;
// 0x140831e00. 4 slots de 0x58 + qword +0x160 = 0.
void slots58_x4_reinicia(void* p) noexcept;
// 0x1408321b0 / 0x140832210. Construtor de lista com alocador embutido em +0x20
// (bloco de 0x48 / 0x28 bytes). Devolve obj.
void* lista_inicia_48(void* obj) noexcept;
void* lista_inicia_28(void* obj) noexcept;
// 0x14083aed0. Cinco cabeçalhos de alocador (+0, +0x30, +0x60, +0x90, +0xc0).
void* cinco_alocadores_inicia(void* obj) noexcept;
// 0x14083ae40. Construtor (vtable 0x1410c4180). Devolve obj.
void* objeto_c4180_inicia(void* obj) noexcept;
// 0x14083d520 / 0x14083d680 (rcx não usado; obj vem em rdx).
void bloco28_inicia(void* obj) noexcept;
void blocoC8_inicia(void* obj) noexcept;
// 0x140834bf0 (rcx não usado). Zera 0x1e0 bytes; +0xc = -1.
void bloco1e0_inicia(void* obj) noexcept;
// 0x140834ec0. +0 = 0, byte +4 = 1, +8 = 0. Devolve p.
void* trio_inicia(void* p) noexcept;
// 0x140838f20. Zera 0x88 bytes e põe os valores padrão.
void bloco88_inicia(void* obj) noexcept;
// 0x14083b5d0. Cópia de 0xdc bytes, em blocos, na ordem da original. Devolve dst.
void* copia_registro_dc(void* dst, const void* src) noexcept;
// 0x140834300. Percorre lista (lista[0]=1º, lista[1]=último, nó+0x40=próximo) e
// grava v em nó+0x28, do primeiro ao último inclusive.
void lista_grava_dono(void* lista, std::uint64_t v) noexcept;
// 0x14083fdd0. Itens de 0x28 bytes começando por {const char*, u64 len}; devolve o
// primeiro igual à chave {const char*, u64 len} ou fim.
const std::uint8_t* acha_por_nome(const std::uint8_t* ini, const std::uint8_t* fim,
                                  const void* chave) noexcept;
// 0x140842080. obj+0x18 = item** , obj+0x20 = contagem i32. Item com qword +0x18 ==
// chave e dword +0x30 == id, ou nulo.
const void* acha_por_chave_e_id(const void* obj, std::uint64_t chave, std::int32_t id) noexcept;
// 0x14083f920. 1 se todo índice de [ini,fim) tem o bit ligado em bits. Índices >= 0.
std::uint8_t todos_bits_ligados(const std::int32_t* ini, const std::int32_t* fim,
                                const std::uint32_t* bits) noexcept;

// ---- grade / geometria 2D ----
// 0x140837ae0. dims = {larg, alt}. Índice linear ou -1.
std::int32_t grade_indice(const std::int32_t* dims, std::int32_t x, std::int32_t y) noexcept;
// 0x1408384c0. *resto = v % *n; *quoc = v / *n (relê *n após gravar o resto).
void divide_por(const std::int32_t* n, std::int32_t v, std::int32_t* resto,
                std::int32_t* quoc) noexcept;
// 0x1408393e0. p = {x,y} -> out = {x, y+2.5, x+2.5, y}.
void celula_ret(const float* p, float* out) noexcept;
// 0x140839360. 1 se ponto está na célula (folga 0.01).
std::int32_t celula_contem(const float* celula, const float* ponto) noexcept;
// 0x140839a80. Prende ponto.xy na célula e copia celula[2] para ponto[2].
void celula_prende(const float* celula, float* ponto) noexcept;
// 0x1408399b0. Raio contra quadrilátero (v0..v3, 12 floats) como 2 triângulos.
int raio_quad(const float* quad, const float* raio, float* t, float* ponto) noexcept;
// 0x140839990. |a-b| > 8.
std::uint8_t difere_mais_de_8(float a, float b) noexcept;
// 0x140834dd0. out = b - a (vec3).
void vec3_sub(const float* a, const float* b, float* out) noexcept;

// ---- predicados / códigos ----
// 0x1408378b0. a/b: byte +4 = tipo; a+0 = máscara, a+8 bit0; b+5 ativo, b+0xc máscara.
std::int32_t pode_interagir(const std::uint8_t* a, const std::uint8_t* b) noexcept;
// 0x1407cf2f0 (helper, fora da faixa). Tabela de relação entre dois tipos.
std::int32_t relacao_tipos(std::int32_t a, std::int32_t b) noexcept;
// 0x140837b80. Código a partir das flags em +0x2d8 e +0x2cc.
std::int32_t codigo_de_flags(const std::uint8_t* obj) noexcept;
// 0x140838760. *p < 0.
std::int32_t i32_negativo(const std::int32_t* p) noexcept;
// 0x1408389d0. a[0] != -1 e par igual.
std::int32_t par_id_igual(const std::int32_t* a, const std::int32_t* b) noexcept;
// 0x140838f10. (v >> 3) & 3.
std::uint32_t bits_3_4(std::uint32_t v) noexcept;
// 0x14083e580. which 0..4 -> dword +0x14 + 4*which; senão 0.
std::uint32_t campo_por_indice(const std::uint8_t* obj, std::int32_t which) noexcept;
// 0x1408417f0. v em [0x1a, 0x1d].
std::int32_t tipo_1a_1d(std::int32_t v) noexcept;
// 0x140841920. v < 0x1e (sem sinal).
std::int32_t menor_que_30(std::uint32_t v) noexcept;
// 0x140840cd0. 2 se tipo_1a_1d; senão menor_que_30.
std::int32_t categoria_tipo(std::int32_t v) noexcept;
// 0x140841f40 / 0x140841f70 / 0x14084cb80. Pertinência a conjuntos fixos.
std::uint8_t id_valido(std::uint64_t v) noexcept;
std::uint8_t em_1_4_5_8_9(std::uint32_t v) noexcept;
std::uint8_t em_0_1_2_3(std::uint32_t v) noexcept;
// 0x140841e80 / 0x140841ea0. Igualdade de chaves de 12 / 16 bytes.
std::uint8_t chave12_igual(const void* a, const void* b) noexcept;
std::uint8_t chave16_igual(const void* a, const void* b) noexcept;
// 0x140841ec0 (rcx não usado). qword +0x20 decrescente, depois +0x28 crescente.
std::uint8_t ordem_prioridade(const void* a, const void* b) noexcept;
// 0x140834e00. dword +0xc igual.
std::int32_t campo_c_igual(const void* a, const void* b) noexcept;

// ---- hash / chave empacotada ----
// 0x140841e40. fnv(d+0xc) ^ fnv(d+8) ^ fnv(d+0).
std::uint32_t hash_chave_16(const void* k) noexcept;
// 0x140841ee0 / ef0 / f00 / f10 / f90. Chave de prioridade de 64 bits.
std::uint32_t chave_alta(std::uint64_t k) noexcept;
std::uint64_t chave_nao(std::uint64_t k) noexcept;
std::uint32_t chave_byte_topo(std::uint64_t k) noexcept;
std::uint64_t chave_idade_us(std::uint64_t k) noexcept;
std::uint64_t chave_monta(std::uint32_t prio, std::int32_t tempo, std::uint32_t seq) noexcept;

// ---- acessores ----
// 0x1408389f0. obj+0x20 (ponteiro) + i*8.
const std::uint8_t* elemento_8(const std::uint8_t* obj, std::int32_t i) noexcept;
// 0x1408396a0. float em elemento_8(obj, i).
float elemento_8_float(const std::uint8_t* obj, std::int32_t i) noexcept;
// 0x14083a880. 1 -> qword +0x20; 2 -> +0x28; senão +0x18.
std::uint64_t ponteiro_por_tipo(const std::uint8_t* obj, std::int32_t t) noexcept;
// 0x14083eef0. (*a - *b) >> 6.
std::int64_t distancia_64(const std::int64_t* a, const std::int64_t* b) noexcept;
// 0x14083f080. Por valor e com os operandos trocados: (b - a) >> 6.
std::int64_t distancia_64v(std::int64_t a, std::int64_t b) noexcept;
// 0x140840bd0. 4 ponteiros de tabela do exe conforme idx (0..6); senão zeros.
std::uint64_t* tabela_ponteiros(std::uint64_t* out, std::int32_t idx) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_NAV_A_HPP

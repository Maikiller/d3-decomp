// nav_a front: pure leaves of range 0x830000-0x85ffff (navigation A) of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/nav_a_runner.
// Names and semantics are suggestions; signature, layout and read/write order
// come from the assembly. Structs are raw pointer + offset (layout not confirmed).
#ifndef D3PRIV_NAV_A_HPP
#define D3PRIV_NAV_A_HPP

#include <cstdint>

namespace d3priv {

// ---- containers / slots ----
// 0x140830990. obj+8 = u32* array, obj+0x10 = u64 count. 1 if v is in it.
std::int32_t vetor_u32_contem(const void* obj, std::uint32_t v) noexcept;
// 0x140831ea0. Zeroes 0x20 bytes and sets the ids (+4, +0xc..0x1f) to -1.
void slot20_reinicia(void* p) noexcept;
// 0x1408314b0. slot20_reinicia + +0x20..0x57 = -1.
void slot58_reinicia(void* p) noexcept;
// 0x140831580. Same final state as 8314b0 (separate function in the exe).
void slot58_inicia(void* p) noexcept;
// 0x140831db0. 4 slots of 0x20 + qword +0x80 = 0.
void slots20_x4_reinicia(void* p) noexcept;
// 0x140831e00. 4 slots of 0x58 + qword +0x160 = 0.
void slots58_x4_reinicia(void* p) noexcept;
// 0x1408321b0 / 0x140832210. List constructor with embedded allocator at +0x20
// (block of 0x48 / 0x28 bytes). Returns obj.
void* lista_inicia_48(void* obj) noexcept;
void* lista_inicia_28(void* obj) noexcept;
// 0x14083aed0. Five allocator headers (+0, +0x30, +0x60, +0x90, +0xc0).
void* cinco_alocadores_inicia(void* obj) noexcept;
// 0x14083ae40. Constructor (vtable 0x1410c4180). Returns obj.
void* objeto_c4180_inicia(void* obj) noexcept;
// 0x14083d520 / 0x14083d680 (rcx not used; obj comes in rdx).
void bloco28_inicia(void* obj) noexcept;
void blocoC8_inicia(void* obj) noexcept;
// 0x140834bf0 (rcx not used). Zeroes 0x1e0 bytes; +0xc = -1.
void bloco1e0_inicia(void* obj) noexcept;
// 0x140834ec0. +0 = 0, byte +4 = 1, +8 = 0. Returns p.
void* trio_inicia(void* p) noexcept;
// 0x140838f20. Zeroes 0x88 bytes and sets the default values.
void bloco88_inicia(void* obj) noexcept;
// 0x14083b5d0. Copy of 0xdc bytes, in blocks, in the original's order. Returns dst.
void* copia_registro_dc(void* dst, const void* src) noexcept;
// 0x140834300. Walks a list (lista[0]=1st, lista[1]=last, node+0x40=next) and
// stores v in node+0x28, from the first to the last inclusive.
void lista_grava_dono(void* lista, std::uint64_t v) noexcept;
// 0x14083fdd0. 0x28-byte items starting with {const char*, u64 len}; returns the
// first one equal to key {const char*, u64 len} or end.
const std::uint8_t* acha_por_nome(const std::uint8_t* ini, const std::uint8_t* fim,
                                  const void* chave) noexcept;
// 0x140842080. obj+0x18 = item** , obj+0x20 = i32 count. Item with qword +0x18 ==
// key and dword +0x30 == id, or null.
const void* acha_por_chave_e_id(const void* obj, std::uint64_t chave, std::int32_t id) noexcept;
// 0x14083f920. 1 if every index of [ini,fim) has its bit set in bits. Indices >= 0.
std::uint8_t todos_bits_ligados(const std::int32_t* ini, const std::int32_t* fim,
                                const std::uint32_t* bits) noexcept;

// ---- grid / 2D geometry ----
// 0x140837ae0. dims = {width, height}. Linear index or -1.
std::int32_t grade_indice(const std::int32_t* dims, std::int32_t x, std::int32_t y) noexcept;
// 0x1408384c0. *resto = v % *n; *quoc = v / *n (rereads *n after storing the remainder).
void divide_por(const std::int32_t* n, std::int32_t v, std::int32_t* resto,
                std::int32_t* quoc) noexcept;
// 0x1408393e0. p = {x,y} -> out = {x, y+2.5, x+2.5, y}.
void celula_ret(const float* p, float* out) noexcept;
// 0x140839360. 1 if the point is in the cell (0.01 slack).
std::int32_t celula_contem(const float* celula, const float* ponto) noexcept;
// 0x140839a80. Clamps point.xy to the cell and copies celula[2] into ponto[2].
void celula_prende(const float* celula, float* ponto) noexcept;
// 0x1408399b0. Ray against quadrilateral (v0..v3, 12 floats) as 2 triangles.
int raio_quad(const float* quad, const float* raio, float* t, float* ponto) noexcept;
// 0x140839990. |a-b| > 8.
std::uint8_t difere_mais_de_8(float a, float b) noexcept;
// 0x140834dd0. out = b - a (vec3).
void vec3_sub(const float* a, const float* b, float* out) noexcept;

// ---- predicates / codes ----
// 0x1408378b0. a/b: byte +4 = type; a+0 = mask, a+8 bit0; b+5 active, b+0xc mask.
std::int32_t pode_interagir(const std::uint8_t* a, const std::uint8_t* b) noexcept;
// 0x1407cf2f0 (helper, outside the range). Relation table between two types.
std::int32_t relacao_tipos(std::int32_t a, std::int32_t b) noexcept;
// 0x140837b80. Code from the flags at +0x2d8 and +0x2cc.
std::int32_t codigo_de_flags(const std::uint8_t* obj) noexcept;
// 0x140838760. *p < 0.
std::int32_t i32_negativo(const std::int32_t* p) noexcept;
// 0x1408389d0. a[0] != -1 and equal pair.
std::int32_t par_id_igual(const std::int32_t* a, const std::int32_t* b) noexcept;
// 0x140838f10. (v >> 3) & 3.
std::uint32_t bits_3_4(std::uint32_t v) noexcept;
// 0x14083e580. which 0..4 -> dword +0x14 + 4*which; otherwise 0.
std::uint32_t campo_por_indice(const std::uint8_t* obj, std::int32_t which) noexcept;
// 0x1408417f0. v in [0x1a, 0x1d].
std::int32_t tipo_1a_1d(std::int32_t v) noexcept;
// 0x140841920. v < 0x1e (unsigned).
std::int32_t menor_que_30(std::uint32_t v) noexcept;
// 0x140840cd0. 2 if tipo_1a_1d; otherwise menor_que_30.
std::int32_t categoria_tipo(std::int32_t v) noexcept;
// 0x140841f40 / 0x140841f70 / 0x14084cb80. Membership in fixed sets.
std::uint8_t id_valido(std::uint64_t v) noexcept;
std::uint8_t em_1_4_5_8_9(std::uint32_t v) noexcept;
std::uint8_t em_0_1_2_3(std::uint32_t v) noexcept;
// 0x140841e80 / 0x140841ea0. Equality of 12 / 16 byte keys.
std::uint8_t chave12_igual(const void* a, const void* b) noexcept;
std::uint8_t chave16_igual(const void* a, const void* b) noexcept;
// 0x140841ec0 (rcx not used). qword +0x20 descending, then +0x28 ascending.
std::uint8_t ordem_prioridade(const void* a, const void* b) noexcept;
// 0x140834e00. dword +0xc equal.
std::int32_t campo_c_igual(const void* a, const void* b) noexcept;

// ---- hash / packed key ----
// 0x140841e40. fnv(d+0xc) ^ fnv(d+8) ^ fnv(d+0).
std::uint32_t hash_chave_16(const void* k) noexcept;
// 0x140841ee0 / ef0 / f00 / f10 / f90. 64-bit priority key.
std::uint32_t chave_alta(std::uint64_t k) noexcept;
std::uint64_t chave_nao(std::uint64_t k) noexcept;
std::uint32_t chave_byte_topo(std::uint64_t k) noexcept;
std::uint64_t chave_idade_us(std::uint64_t k) noexcept;
std::uint64_t chave_monta(std::uint32_t prio, std::int32_t tempo, std::uint32_t seq) noexcept;

// ---- accessors ----
// 0x1408389f0. obj+0x20 (pointer) + i*8.
const std::uint8_t* elemento_8(const std::uint8_t* obj, std::int32_t i) noexcept;
// 0x1408396a0. float at elemento_8(obj, i).
float elemento_8_float(const std::uint8_t* obj, std::int32_t i) noexcept;
// 0x14083a880. 1 -> qword +0x20; 2 -> +0x28; otherwise +0x18.
std::uint64_t ponteiro_por_tipo(const std::uint8_t* obj, std::int32_t t) noexcept;
// 0x14083eef0. (*a - *b) >> 6.
std::int64_t distancia_64(const std::int64_t* a, const std::int64_t* b) noexcept;
// 0x14083f080. By value and with the operands swapped: (b - a) >> 6.
std::int64_t distancia_64v(std::int64_t a, std::int64_t b) noexcept;
// 0x140840bd0. 4 table pointers of the exe according to idx (0..6); otherwise zeros.
std::uint64_t* tabela_ponteiros(std::uint64_t* out, std::int32_t idx) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_NAV_A_HPP

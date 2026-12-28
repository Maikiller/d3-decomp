// PURAS-CORE lote 1: 45 folhas puras de pano/particula (0x1404dxxxx-0x1404fxxxx) e 6
// auxiliares diretas, do D3 2.8.0 x64. Portadas do assembly; validadas por
// tools/pano_a_runner. Nomes e semantica sao [SUPOSICAO]; assinatura, layout e ordem de
// leitura/escrita vem do assembly [PROVA]. Structs: ponteiro cru + offset.
#ifndef D3PRIV_PANO_A_HPP
#define D3PRIV_PANO_A_HPP

#include <cstdint>

namespace d3priv {

// ---- pool de objetos com id ----
// Cabecalho: +0x100 u32 capacidade, +0x108 u16 maior indice em uso (0xffff = vazio),
// +0x10c i32 em uso, +0x112 u16 cabeca da lista livre, +0x114 i32 livres, +0x120 base.
// Elemento: +0 u32 id (-1 = livre; os 16 bits baixos sao o indice), +4 u16 proximo livre.
// "_blocos": passo 0x168, +0x120 = tabela de blocos, +0x168 u8 log2(elementos por bloco).
void* pool_blocos_elemento(const void* p, std::uint16_t i) noexcept;             // 0x1401d14d0
void* pool_blocos_busca(const void* p, std::uint32_t id) noexcept;               // 0x1401d1510
void pool_blocos_zera(void* p) noexcept;                                         // 0x1404d25c0
void pool_blocos_libera(void* p, void* e) noexcept;                              // 0x1404d2660
void pool_blocos_libera_id(void* p, std::uint32_t id) noexcept;                  // 0x1404d2700
void* pool_blocos_proximo(const void* p, std::uint16_t* it, void** cur) noexcept;  // 0x1404d2800
void pool_2b18_zera(void* p) noexcept;                                           // 0x1404d6290
void* pool_2b18_busca(const void* p, std::uint32_t id) noexcept;                 // 0x1404d6500
void* pool_2b18_proximo(const void* p, std::uint16_t* it, void** cur) noexcept;  // 0x1404d6530
void pool_94_zera(void* p) noexcept;                                             // 0x1404dad10
void pool_94_libera(void* p, void* e) noexcept;                                  // 0x1404dada0
void pool_94_libera_id(void* p, std::uint32_t id) noexcept;                      // 0x1404dae10
void* pool_94_busca(const void* p, std::uint32_t id) noexcept;                   // 0x1404daf20
void* pool_94_proximo(const void* p, std::uint16_t* it, void** cur) noexcept;    // 0x1404daf50
void pool_27c_zera(void* p) noexcept;                                            // 0x1404e6840
void pool_27c_libera(void* p, void* e) noexcept;                                 // 0x1404e6a70

// ---- ordenacao de u64 (introsort da STL; o 4o/5o argumento e o comparador vazio) ----
void ordena_u64(std::uint64_t* ini, std::uint64_t* fim, std::int64_t limite) noexcept;  // 0x1404dc520
void ordena_u64_insercao(std::uint64_t* ini, std::uint64_t* fim) noexcept;       // 0x1404dc710
std::uint64_t* mediana3_u64(std::uint64_t* a, std::uint64_t* b, std::uint64_t* c) noexcept;  // 0x1404dc760
std::uint64_t* mediana9_u64(std::uint64_t* ini, std::uint64_t* fim) noexcept;    // 0x1404dc790
void heap_sobe_u64(std::uint64_t* h, std::int64_t topo, std::int64_t buraco,
                   const std::uint64_t* v) noexcept;                             // 0x1404dc860 (rdx=topo, r8=buraco)
void heap_ajusta_u64(std::uint64_t* h, std::int64_t buraco, std::int64_t n,
                     const std::uint64_t* v) noexcept;                           // 0x1404dc8a0
void ordena_u64_heap(std::uint64_t* ini, std::uint64_t* fim) noexcept;           // 0x1404dc920
void heap_cria_u64(std::uint64_t* ini, std::uint64_t* fim) noexcept;             // 0x1404dc960
void heap_ordena_u64(std::uint64_t* ini, std::uint64_t* fim) noexcept;           // 0x1404dca00

// ---- animacao / particula ----
void anim_quadro_inicia(void* q) noexcept;                                       // 0x14057f8b0
void anim_mistura_inicia(void* q) noexcept;                                      // 0x14057d4c0
// c: +0 t, +4 duracao, +8 u32 tem saida, +0xc u32 ativo, +0x10/+0x14/+0x18 saida.
std::int32_t anim_controle_avanca(void* c, void* quadro, float dt) noexcept;     // 0x1404d0970
void curva_min_max(const void* c, float* mn, float* mx) noexcept;                // 0x14057f3e0
float emissor_vida_maxima(const void* p) noexcept;                               // 0x1404d4640
std::int32_t emissor_tem_segunda_curva(const void* p) noexcept;                  // 0x1404d4b80
// Tira de itens[] (passo 0x18) o de maior i32 em +0xc (desempate: menor f32 em +0x10).
// Devolve os 8 primeiros bytes do item; o dword +8 vai para *resto.
std::uint64_t fila_retira_melhor(std::int32_t* n, void* itens, std::uint32_t* resto) noexcept;  // 0x1404d3f50
// Empurra p+4 para fora das capsulas (c+0x10, passo 0x1c, n em +0x390); soma os |d|^2.
float pano_resolve_capsulas(void* p, const void* c) noexcept;                    // 0x1404d5370
std::int32_t ator_valor_se_tipo_0_ou_5(const void* p) noexcept;                  // 0x1404d8810
bool tipo_0_ou_5(std::int32_t t) noexcept;                                       // 0x1403c60a0

// ---- memoria / geometria de tela ----
void* copia_faixa_128(const void* ini, const void* fim, void* dst) noexcept;     // 0x1404e62f0
void* copia_faixa_1c(const void* ini, const void* fim, void* dst) noexcept;      // 0x1404e7750
void* copia_9c(void* dst, const void* src) noexcept;                             // 0x1404fcea0
// b: +0 i32 triangulos (max. 0x100), +8 vertices {x, y, z, cor}.
std::int32_t tri_buffer_adiciona(void* b, const float* xy, float z,
                                 const std::uint8_t* cor) noexcept;              // 0x1404e77e0
std::int32_t tri_buffer_le(const void* b, std::int32_t i, float* xy) noexcept;   // 0x1404e79d0

// ---- instancia de modelo ----
void instancia_testa_frustum(void* o, const void* vis, const float* fr) noexcept;  // 0x1404ec940
// r9 da original nao e usado.
void instancia_prepara_desenho(void* out, const void* a, const void* mat, const void* s,
                               const void* geo, const float* mundo, std::int32_t nossos,
                               const void* ossos, std::uint32_t flags,
                               std::uint64_t extra) noexcept;                    // 0x1404ef190
void instancia_transform_anexo(const void* o, const void* anexo, float* out) noexcept;  // 0x1404f09a0
std::uint32_t tabela_valor(const void* o, std::int32_t i) noexcept;              // 0x1404f17a0
std::int32_t conjunto_u64_contem(const void* o, std::uint64_t chave) noexcept;   // 0x1404f1c50
void instancia_atualiza_esfera(void* o) noexcept;                                // 0x1404f2cc0
float* transform_inverso_de(float* out, const void* o) noexcept;                 // 0x1404f2ee0
std::int32_t instancia_oculta(const void* o, std::uint32_t filtro) noexcept;     // 0x1404f37d0
std::int32_t instancia_tem_material(const void* o) noexcept;                     // 0x1404aea30
// NaN conta como igual (ucomiss sem jp).
std::int32_t camera_estado_igual(const void* a, const void* b) noexcept;         // 0x1404f8720
void camera_estado_interpola(void* out, const void* a, const void* b, float t) noexcept;  // 0x1404f8830
void* arvore_inicia(void* p) noexcept;                                           // 0x1404fe590
// O 1o argumento nao e usado.
std::int32_t evento_ui_aceito(std::int32_t ev) noexcept;                         // 0x1404ff360

}  // namespace d3priv

#endif

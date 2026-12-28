#pragma once
// nav_b front: pure functions of range 0x860000-0x8affff (navigation part B).
// Byte-for-byte against the original (tools/nav_b_runner.cpp). The names are assumptions.
// Addresses with base 0x140000000. Compile with -ffp-contract=off.
#include <cstdint>

namespace d3priv {

// ---- id list / blocks ----
// 0x140860590. Zeroes counters and marks the 512+512 slots and the 32 pairs as free (-1/0).
void lista_ids_reinicia(void* obj) noexcept;
// 0x140860520. Resets obj and copies the items of src (+0x18 ptrs, +0x20 i32 n).
void lista_ids_preenche(void* obj, const void* src) noexcept;
void campos_zera_8(void* obj) noexcept;                          // 0x14086a3d0

// ---- hash / maps / search ----
// 0x14087d340. hash*33+c (signed char) of the string at base+8+i*0x54.
std::uint32_t hash_nome_54(std::int32_t i, const char* base) noexcept;
// 0x14087d3c0. Same at base+0x10+i*0x94; i == -1 returns 0.
std::uint32_t hash_nome_94(std::int32_t i, const char* base) noexcept;
// 0x14087d400. map: +0 u32 mask, +0x10 buckets; node {next, +8 key, +0xc value}.
std::uint32_t mapa_u32_busca(std::uint32_t chave, const void* mapa) noexcept;
std::int32_t indice_por_id_18(const void* obj, std::int32_t id) noexcept;  // 0x14087db80
std::int32_t contem_id_18(const void* obj, std::int32_t id) noexcept;      // 0x14087e6b0
std::int32_t indice_por_id_b0(const void* obj, std::int32_t id) noexcept;  // 0x14087e750
std::int32_t mapeia_6a8(std::int32_t v) noexcept;                          // 0x14087f040
std::uint32_t mapeia_codigo_14(std::uint32_t v) noexcept;                  // 0x14087f170

// ---- initializers (the 1st argument of the original is not used) ----
void inicia_bloco_1060(void* p) noexcept;  // 0x14087d4f0 (100 entries of 0x28 at +0x20)
void inicia_bloco_120(void* p) noexcept;   // 0x14087db50
void inicia_bloco_548(void* p) noexcept;   // 0x14087e9b0
void inicia_bloco_20a(void* p) noexcept;   // 0x1408825e0
void inicia_bloco_74(void* p) noexcept;    // 0x140882e90
void inicia_bloco_20b(void* p) noexcept;   // 0x140888260
void inicia_bloco_38(void* p) noexcept;    // 0x140888c40
void zera_campo_190(void* obj) noexcept;   // 0x140888c70 (obj +0x20 n, +0x28 array of 0x198)
void inicia_registro_90(void* p) noexcept;  // 0x14089a000

// ---- arrays of 0x78 elements ----
void zera_elementos_78(void* ini, void* fim) noexcept;                      // 0x1408867a0
void* copia_elementos_78(const void* ini, const void* fim, void* dst) noexcept;  // 0x1408867f0
// 0x140886970. For each element with +0x48 != 0 stores +0x68 in **pit; *pit always advances.
void* coleta_campo_68(void* out, const void* ini, const void* fim, std::uint64_t** pit) noexcept;

// ---- fixed tables of the exe (the table is injected) ----
// 0x140888120. 19 entries of 0x34 (0x1410cf2d0): pointer to +4 of the found one, else of the 1st.
const std::uint8_t* tabela_busca_34(std::int32_t chave, const std::uint8_t* tab) noexcept;
// 0x140888150. 6 entries of 0x28 (0x1410cf1e0): +4 of the found one or null.
const std::uint8_t* tabela_busca_28(std::int32_t chave, const std::uint8_t* tab) noexcept;
// 0x1408891b0. 19 u32 pairs (0x1410d6e80): 1 if the key is one of the two.
std::int32_t tabela_par_contem(std::uint32_t chave, const std::uint8_t* tab) noexcept;
// 0x1408891e0 / 0x140889280 / 0x1408892b0. 453 entries of 0x40 (0x1410cfd30).
void tabela_40_campo_3c(std::int32_t chave, std::int32_t* out, const std::uint8_t* tab) noexcept;
std::uint64_t tabela_40_campo_18(std::int32_t chave, const std::uint8_t* tab,
                                 std::uint64_t padrao) noexcept;
void tabela_40_par_34(std::int32_t chave, std::int32_t* a, std::int32_t* b,
                      const std::uint8_t* tab) noexcept;

// 0x1408885f0. Weighted draw (+0x20 n, +0x28 items of 0x198, weight at +0x64).
std::int32_t sorteio_ponderado(const void* obj, std::uint32_t* rng) noexcept;

// ---- regions / tree ----
// 0x14089fbc0. 1st region (+0x78 n, +0x80 ptrs; box +0x18..+0x24) that contains p.
const void* regiao_no_ponto(const void* cont, const float* p) noexcept;
// 0x14089fc00. Regions that contain box [mn, mx]; returns the count.
std::uint32_t regioes_que_contem(const void* cont, const float* mx, const float* mn,
                                 const void** out) noexcept;
void no_muda_pai(void* no, void* pai) noexcept;  // 0x1408a0b50 (+0x70 parent, +0x78 n, +0x80)
void no_desmonta(void* no) noexcept;             // 0x14089fa40

// ---- navigation / rays ----
// 0x1408a0c00. Best box (point+radius) among the items flagged in the mask.
std::int32_t caixa_mais_proxima(const void* obj, const std::uint32_t* mascara,
                                std::uint32_t palavras, std::uint32_t total, const float* pt,
                                float* dist, std::uint32_t* quem, float* ponto) noexcept;
// 0x1408a3ae0. Marks in the bitmap the cell triangles accepted by the filter.
void celula_marca_triangulos(const void* grade, const void* celula, std::uint16_t inclui,
                             std::uint16_t exclui, std::uint32_t flags, std::uint32_t* bitmap,
                             std::int32_t* total, std::int32_t* especial) noexcept;
// 0x1408a1100. Sweeps the cells under box [mn, mx] of the grid at obj+0x58.
void grade_coleta_triangulos(const void* obj, const float* mn, const float* mx,
                             std::uint16_t inclui, std::uint16_t exclui, std::uint32_t flags,
                             std::uint32_t* bitmap, std::int32_t* total,
                             std::int32_t* especial) noexcept;
// 0x1408a4160 / 0x1408a43b0. Initialize a search node.
void busca_inicia_no(void* out, const std::uint64_t* id, const std::uint32_t* pt) noexcept;
void busca_inicia_vazio(void* out, const std::uint32_t* pt) noexcept;
// 0x1408a4360. Height (grid: i32 w, i32 h, +0x20 items of 8) with clamped indices.
float altura_celula(const void* grade, std::int32_t x, std::int32_t y) noexcept;
// 0x1408a43f0. Ray a->b over the height map (mapa+0x60 -> hm; 2.5 cells).
std::int32_t raio_terreno(const float* a, const float* b, const void* mapa, std::uint16_t inclui,
                          std::uint16_t exclui, std::uint32_t ignora, float* out) noexcept;

}  // namespace d3priv

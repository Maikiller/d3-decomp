// PURE-CORE batch 4: pure leaves for UI state, keys/hash, collections and POD constructors
// (0x14051xxxx-0x14056xxxx and closure helpers) of D3 2.8.0 x64. Ported from the assembly;
// validated by tools/ui_a_runner. Names and semantics are [ASSUMPTION]; signature, layout and
// read/write order come from the assembly [PROOF].
#ifndef D3PRIV_UI_A_HPP
#define D3PRIV_UI_A_HPP

#include <cstdint>

namespace d3priv {

// ---- per-widget event filter: accepts {type, 2, 0x25, 1} and, in some, 3 and 4 ----
struct FiltroEventoUi {
    std::uint64_t va;  // address of the original function (this, event)
    std::int32_t tipo;
    bool aceita3, aceita4;
};
inline constexpr FiltroEventoUi kFiltrosEventoUi[] = {
    {0x140510900, 0x2a, true, true},   {0x140510c30, 0x2b, true, true},
    {0x140511320, 0x2c, true, true},   {0x140511760, 0x2e, false, false},
    {0x140511c20, 0x38, false, false}, {0x140512ce0, 0x12, false, false},
    {0x1405147a0, 0x24, true, true},   {0x140515000, 0x19, false, false},
    {0x140516370, 0x1a, false, false}, {0x140516650, 0x10, false, false},
    {0x140517640, 0x18, false, true},  {0x140517a40, 0x1d, false, false},
    {0x140517f00, 0x20, false, true},  {0x140518c20, 0x1e, true, true},
    {0x1405194e0, 0x1f, true, true},   {0x140519de0, 0x21, true, true},
    {0x14051add0, 0x27, false, false}, {0x14051bef0, 0x31, false, false},
    {0x14051c770, 0x37, false, false},
};
std::int32_t filtro_evento_aceita(const FiltroEventoUi& f, std::int32_t ev) noexcept;

// ---- widgets ----
void widget_copia_margens(void* d, const void* s) noexcept;                      // 0x140510110
void widget_copia_margens_b(void* d, const void* s) noexcept;                    // 0x14051b2f0
void* widget_base_inicia(void* p) noexcept;                                      // 0x14051b600

// ---- keys: FNV-1a hash and comparison ----
std::uint32_t fnv1a_id96(const void* p) noexcept;                                // 0x1406e7ea0
std::uint32_t chave_hash_id96_u32(const void* p) noexcept;                       // 0x14051d610 (u32 +0xc)
std::uint32_t chave_hash_0_8(const void* p) noexcept;                            // 0x140841e10
std::uint32_t chave_hash_0_8_10_14(const void* p) noexcept;                      // 0x14051d640
std::uint32_t chave_hash_18_20_24_30(const void* p) noexcept;                    // 0x14051d680
std::int32_t chave_compara(const void* a, const void* b) noexcept;               // 0x140527830
std::int32_t chave_tem_marca(const void* p) noexcept;                            // 0x1405277c0 (+0x4c bit 0)
bool texto_vista_difere(const void* vista, const char* s) noexcept;              // 0x140569900 ({ptr,len})

// ---- objectives: steps (0x18 each) at +0x20, u64 count at +0x28 ----
const void* passos_busca(const void* c, const void* id96) noexcept;              // 0x140520cb0
bool passos_concluidos(const void* c) noexcept;                                  // 0x140521e90
bool passos_nenhum_ativo(const void* c) noexcept;                                // 0x140521ee0
bool passos_todos_ativos(const void* c) noexcept;                                // 0x140521f10
std::uint32_t passos_tipo_ou_padrao(const void* c, std::uint32_t tipo) noexcept; // 0x14052b4f0
const void* registro18_busca(const void* ini, const void* fim, const std::uint32_t* chave) noexcept;  // 0x140324ed0
void passo_estado_de_msg(void* o, const void* m) noexcept;                       // 0x140521d80
bool nivel_valido(std::uint32_t nivel, std::uint32_t se_1000) noexcept;          // 0x1406ee0c0
std::int32_t requisito_valido(const void* p) noexcept;                           // 0x1405220c0
void requisito_aplica(void* o, const void* p) noexcept;                          // 0x140521e30
// The 1st argument of the original is not used.
std::int32_t nivel_indice(std::int32_t nivel) noexcept;                          // 0x140560380

// ---- POD records ----
void quarteto_define(void* p, std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t d) noexcept;  // 0x140735520
void quarteto_padrao(void* p) noexcept;                                          // 0x140735540
void quartetos_padrao(void* p) noexcept;                                         // 0x140735390 (0x90 bytes)
bool quartetos_iguais(const void* a, const void* b) noexcept;                    // 0x140734e30
void* item_inicia(void* p) noexcept;                                             // 0x1405224a0 (0xac bytes)
void item_extra_inicia(void* p) noexcept;                                        // 0x140522540
void* itens4_inicia(void* p) noexcept;                                           // 0x1405224e0
void* item_copia(void* d, const void* s) noexcept;                               // 0x140522560
bool item_igual(const void* a, const void* b) noexcept;                          // 0x1405225f0
void item_define(void* p, std::uint32_t c10, std::uint32_t c8, std::uint32_t cc, std::uint32_t ca8,
                 const void* quartetos) noexcept;                                // 0x140522c10
void* registro_760_copia(void* d, const void* s) noexcept;                       // 0x14056b920
void* evento_monta(void* o, const std::uint64_t* a, const std::uint64_t* b, const std::uint32_t* c,
                   const void* v16, const void* v12) noexcept;                   // 0x140534980 (6th arg not used)
void alvo_de_msg(void* o, const void* m) noexcept;                               // 0x14052bee0

// ---- names: {const char* p; char buf[0x200]} ----
void nome_define(void* n, std::uint64_t p, const char* s) noexcept;              // 0x1401ba4e0
std::int32_t nome_selecionado(const void* c, void* out) noexcept;                // 0x140523230
void* nomeado_538f20(void* o, std::uint32_t tipo, const void* nome) noexcept;    // 0x140538f20
void* nomeado_5469e0(void* o, const void* nome, std::uint64_t dono) noexcept;    // 0x1405469e0
void nome_e_valor_define(void* o, const void* nome, std::uint32_t v) noexcept;   // 0x140548d00
void* nomeado_55e070(void* o, const void* n1, const void* n2) noexcept;          // 0x14055e070
void* nomeado_5609e0(void* o, const void* nome, std::uint8_t b) noexcept;        // 0x1405609e0

// ---- state with change mask (+0x50) and dirty (+0x15c / +0x158) ----
void* estado_alvo(const void* c, void* out) noexcept;                            // 0x140523c50
void estado_define_alvo(void* c, const std::uint64_t* id) noexcept;              // 0x1405248d0
void estado_define_valor94(void* c, std::uint32_t v) noexcept;                   // 0x140524b20
std::uint32_t estado_bit_d8(const void* c, std::uint32_t bit) noexcept;          // 0x1405244e0
void estado_define_bit_d8(void* c, std::uint32_t bit, std::uint32_t v) noexcept; // 0x140525a80
void estado_define_bit_f4(void* c, std::uint32_t bit, std::int32_t liga) noexcept;  // 0x140524440
void estado_define_28_80(void* c, std::int32_t liga) noexcept;                   // 0x140524b50
void estado_define_28_40(void* c, std::int32_t liga) noexcept;                   // 0x140525a50
void estado_define_dc_20(void* c, std::int32_t liga) noexcept;                   // 0x140525080
void estado_limpa_dc_40(void* c, std::int32_t on) noexcept;                      // 0x1405259d0
void estado_limpa_dc_08(void* c, std::int32_t on) noexcept;                      // 0x140525a10
void estado_modo_1(void* c) noexcept;                                            // 0x140524b90
void estado_modo_0(void* c) noexcept;                                            // 0x140524bc0
void estado_modo_2(void* c) noexcept;                                            // 0x140524bf0
void estado_define_110(void* c, std::uint32_t v) noexcept;                       // 0x140525210
void estado_define_114(void* c, std::uint32_t v) noexcept;                       // 0x140525250
void estado_define_124(void* c, std::uint32_t v) noexcept;                       // 0x1405252b0
void estado_remove_id(void* c, const std::uint64_t* id) noexcept;                // 0x140524740
std::int32_t estado_contem_id(const void* c, const std::uint64_t* id) noexcept;  // 0x140525bc0
void vetor_u64_troca(void* v, std::int32_t i, std::int32_t j) noexcept;          // 0x1402a7b70
std::int32_t mascara_situacao(const void* o) noexcept;                           // 0x140529a10

// ---- collections ----
// tab {n_buckets, buckets}; node {next, key, value +0x10}; out {node, bucket, end}.
void* hash_u64_busca(const void* tab, void* out, const std::uint64_t* chave) noexcept;  // 0x1403e3d70
void* hash_u32_busca(const void* tab, void* out, const std::uint32_t* chave) noexcept;  // 0x140537de0
void* hash_id96_busca(const void* tab, void* out, const void* chave) noexcept;   // 0x14052b180
void* mapa_30_valor(const void* o, const std::uint64_t* chave) noexcept;         // 0x140529b50
std::int32_t mapa_70_contem_id96(const void* o, const std::uint64_t* chave, const void* id96) noexcept;  // 0x140529e10
std::int32_t mapa_indireto_contem(const void* o, const std::uint64_t* chave) noexcept;  // 0x140529fd0
std::int32_t mapa_contem_o_atual(const void* o) noexcept;                        // 0x140527720
void* mapa_valor_de_508(const void* o) noexcept;                                 // 0x140535cc0
bool conjunto_u32_contem(const void* o, const std::uint32_t* chave) noexcept;    // 0x1405731d0
std::int32_t vetor_posicao_visivel(const void* o, const void* item) noexcept;    // 0x140554c50
std::int32_t vetor_posicao_120(const void* o, const void* item) noexcept;        // 0x140554c90
const std::uint64_t* busca_u64(const std::uint64_t* ini, const std::uint64_t* fim, const std::uint64_t* chave) noexcept;  // 0x14055d770
bool vista_u64_contem(const void* vista, const std::uint64_t* chave) noexcept;   // 0x14055e000
void* troca_ponteiro(void* p, void* const* novo) noexcept;                       // 0x140299040
void* move_ponteiros(void* ini, void* fim, void* out) noexcept;                  // 0x140538d60
void* copia_id96(const void* ini, const void* fim, void* out) noexcept;          // 0x140569e80
void* copia_bytes(const void* ini, const void* fim, void* out) noexcept;         // 0x140569f90
// pool of 0x14 bytes in blocks (same layout as pano_a)
void* pool_14_elemento(const void* p, std::uint16_t i) noexcept;                 // 0x14052c090
void* pool_14_busca(const void* p, std::uint32_t id) noexcept;                   // 0x14052c0d0
void pool_14_libera(void* p, void* e) noexcept;                                  // 0x14052bfc0
void pool_14_libera_id(void* p, std::uint32_t id) noexcept;                      // 0x14052c060
void* pool_14_proximo(const void* p, std::uint16_t* it, void** cur) noexcept;    // 0x14052c110

// ---- predicates ----
bool tipo_52e500(std::int32_t v) noexcept;                                       // 0x14052e500
bool tipo_5300a0(std::int32_t v) noexcept;                                       // 0x1405300a0

// ---- constructors ----
void* servico_52b250_inicia(void* p, const void* dono) noexcept;                 // 0x14052b250
void* servico_55f880_inicia(void* p, const void* dono) noexcept;                 // 0x14055f880
void* servico_527a40_inicia(void* p, const void* dono) noexcept;                 // 0x140527a40
void* registro_53e180_inicia(void* p) noexcept;                                  // 0x14053e180
void* registro_563a30_inicia(void* p) noexcept;                                  // 0x140563a30
void registro_565760_zera(void* p) noexcept;                                     // 0x140565760
void registro_5659a0_inicia(void* p) noexcept;                                   // 0x1405659a0
// The 1st argument of the original is not used.
void parametros_568710_padrao(void* d) noexcept;                                 // 0x140568710

}  // namespace d3priv

#endif

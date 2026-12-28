// PURE-CORE batch 3: pure numeric leaves for color, meter, movement, particle and sound
// (0x14051xxxx and 0x14057xxxx-0x14059xxxx) of D3 2.8.0 x64. Ported from the assembly; validated
// by tools/cor_a_runner. Names and semantics are [ASSUMPTION]; signature, layout and read/write
// order come from the assembly [PROOF].
#ifndef D3PRIV_COR_A_HPP
#define D3PRIV_COR_A_HPP

#include <cstdint>

namespace d3priv {

// ---- color / image / curve ----
void extensao_acumula(void* c, const void* filho) noexcept;                      // 0x14051abe0
std::uint8_t* seletor_cor_rgb(const void* o, std::uint8_t* out) noexcept;        // 0x14051c6c0
void imagem_copia_com_passo(std::uint32_t* dst, std::uint32_t larg, std::uint32_t alt,
                            std::uint32_t passo, const std::uint32_t* src) noexcept;  // 0x14051cca0
void curva_amostra_vec3(const void* c, std::uint32_t* rng, float* out) noexcept;  // 0x14057dd30
float particula_vida_maxima(const void* p) noexcept;                             // 0x14058cd70
float particula_duracao(const void* p) noexcept;                                 // 0x14058cdf0
// The 1st argument of the original is not used.
void particula_ajusta_duracao(void* p) noexcept;                                 // 0x14058cd40

// ---- names / text ----
const char* denuncia_nome(std::int32_t motivo) noexcept;                         // 0x14057ae90
const char* camera_hardpoint(std::int32_t tipo, float dist) noexcept;            // 0x14057b0d0
std::uint32_t texto_para_u32(const char* s) noexcept;                            // 0x140590f10 ("0x.." or decimal)

// ---- animated mesh: def +0x14/+0x20 groups (0x24, key +0x20), +0x28/+0x38 ranges (0x12c) ----
void* camera_evento_inicia(void* o, const void* dono) noexcept;                  // 0x14057baf0
float grupo_fracao(const void* a, const void* def, std::int32_t id) noexcept;    // 0x1405824f0
void grupo_reinicia(void* a, const void* def, std::int32_t id) noexcept;         // 0x140582540
void medidor_reinicia(void* m) noexcept;                                         // 0x140583870
std::uint32_t grupo_valor(const void* a, const void* def, std::int32_t id) noexcept;   // 0x1405825b0
std::uint32_t grupo_quadro(const void* a, const void* def, std::int32_t id) noexcept;  // 0x1405825f0
std::int32_t faixa_ativa(const void* a, const void* def, std::int32_t id) noexcept;    // 0x140582630
std::int32_t grupo_ativo(const void* a, const void* def, std::int32_t id) noexcept;    // 0x140582680
void faixa_dispara(void* a, const void* def, std::int32_t id) noexcept;          // 0x1405829f0
void faixa_inicia(void* m, const void* faixa) noexcept;                          // 0x140586c50
void quadro_avanca(void* q) noexcept;                                            // 0x1405832b0
void canal_padrao(void* c, std::uint32_t id, std::uint32_t modo) noexcept;       // 0x140584da0 (rdx, r8)
// r8 of the original is not used.
void canal_inicia(void* c, std::uint32_t id, float vel, std::uint32_t modo) noexcept;  // 0x140583c10
// inst (0x60 each): transform; +0x20 and +0x40 outputs. def (0x138 each).
void colisao_atualiza(void* inst, float* mats, float* mn, float* mx, const void* def,
                      std::int32_t n) noexcept;                                  // 0x140584df0
std::int32_t canal_em_movimento(const void* c) noexcept;                         // 0x1405854d0

// ---- movement with acceleration and braking ----
void gira_ate_angulo(float vel, float ang, float vmax, float acel, float limiar, float alvo,
                     float* out) noexcept;                                       // 0x140589b10
void move_ate_valor(float vel, float pos, float vmax, float acel, float limiar, float alvo,
                    float* out) noexcept;                                        // 0x140589d20

// ---- memory / sound ----
void* pool_embutido_inicia(void* p) noexcept;                                    // 0x140591030 (0x30a0 bytes)
std::int32_t som_canais_do_tipo(std::int32_t tipo) noexcept;                     // 0x1405918a0
void lista_move_para_fim(void* lista, void* const* no) noexcept;                 // 0x140593b10
// The first 2 arguments of the original are not used.
std::int32_t som_formato_por_bits(std::int32_t bits) noexcept;                   // 0x140598ab0
void reverb_para_interno(void* out, const void* p, const void* extra) noexcept;  // 0x1405982f0
void reverb_de_interno(void* out, const void* in, void* extra) noexcept;         // 0x14059a120
void ondula_malha(const void* c, const float* dir, float amp, float fase, float dt) noexcept;  // 0x14059d490
std::uint32_t som_posicao_total(const void* s, std::uint32_t resta) noexcept;    // 0x14059bb60
std::uint32_t som_quadros_para_tempo(const void* s, std::uint32_t q) noexcept;   // 0x14059bc00
void padrao_music_group(void* d) noexcept;                                       // 0x14059bba0
void padrao_reverb_group(void* d) noexcept;                                      // 0x14059be50

}  // namespace d3priv

#endif

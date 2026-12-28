// Fase 3 MOV-B: 8 folhas puras de transform/matriz/interseção do D3 2.8.0 x64
// (exe SHA 753d5f79...). Portadas do assembly; validadas por tools/movb_runner.
//
// Transform = float[8]: quat xyzw (0..3), posição (4..6), escala uniforme (7).
// Matriz = float[16], linha-vetor (translação na linha 4: índices 12..14).
// A ordem de leitura/escrita segue a original (importa quando há sobreposição).

#ifndef D3PRIV_MOV_B_HPP
#define D3PRIV_MOV_B_HPP

namespace d3priv {

// 0x1404dcd10. out = a composto sobre b. Devolve out.
float* transform_compoe(const float* a, float* out, const float* b) noexcept;

// 0x140eac880. Quaternion por nlerp no caminho curto; posição e escala por lerp.
void transform_interpola(const float* a, const float* b, float t, float* out) noexcept;

// 0x140eaca30. Transform -> matriz 4x4.
void transform_para_mat4(const float* t, float* out) noexcept;

// 0x14018cac0. out = a * b. Devolve out.
float* mat4_mul(const float* a, float* out, const float* b) noexcept;

// 0x140eaf6f0. raio = origem[3] + direção[3]; tri = 3 vértices. Devolve 1 se
// acerta. ATENÇÃO: *t é escrito sempre que as baricêntricas passam, mesmo
// quando o retorno é 0 (t <= -1e-4 ou NaN).
int segmento_triangulo(const float* raio, const float* tri, float* t) noexcept;

// 0x140eaece0. Como acima, mas recusa t >= raio[6]+1e-4; ponto pode ser nulo.
int raio_triangulo_ponto(const float* raio, const float* tri, float* t, float* ponto) noexcept;

// 0x140eaee20. raio = origem[2] + direção[2]; circ = centro[2] + raio.
int raio_circulo_2d(const float* raio, const float* circ, float* t) noexcept;

// 0x140eb3c10. out = esfera que une s1 e s2 (xyz + raio), com o raio somado a
// ctx[24]. Devolve 1 se |out x| e |out raio| ficam abaixo de 100000.
int esfera_uniao(const float* ctx, float* out, const float* s1, const float* s2) noexcept;

// ---- folhas sobre structs do jogo (offsets em bytes) ----
// 0x1403aceb0. u32 em +0x244 |= 0x100000.
void flag_liga_0x100000(void* obj) noexcept;
// 0x1405b1310. 0 só se os i32 +0x3098/+0x308c/+0x309c/+0x30a0 são zero e o f32 +0x3074 é
// diferente de zero (NaN conta como zero); senão 1.
int ragdoll_predicado_5b1310(const void* obj) noexcept;
// 0x1405b1350. i32 em +0x3098.
int ragdoll_get_3098(const void* obj) noexcept;
// 0x1405841a0. +0x20 = clamp01(t) * (+0x24); t negativo ou NaN vira 0.
void campo_set_clamp01(void* obj, float t) noexcept;
// 0x1403aa3f0. Se *dt > 1e-6: (alvo+0x18) -= (p+0xdc) * 1.2 * *dt. Nome é suposição.
void aplica_queda_y(const float* dt, const void* p, void* alvo) noexcept;
// 0x1403c6060. a: +0 id, +0x1c início, +0x20 duração, +0x24 chave, +0x28 bit0 = tem fim.
// b: +0 id, +4 tempo, +8 chave.
int filtro_evento_3c6060(const void* a, const void* b) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_MOV_B_HPP

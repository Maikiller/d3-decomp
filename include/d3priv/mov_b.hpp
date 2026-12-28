// Phase 3 MOV-B: 8 pure transform/matrix/intersection leaves of D3 2.8.0 x64
// (exe SHA 753d5f79...). Ported from the assembly; validated by tools/movb_runner.
//
// Transform = float[8]: quat xyzw (0..3), position (4..6), uniform scale (7).
// Matrix = float[16], row-vector (translation in row 4: indices 12..14).
// Read/write order follows the original (it matters when there is overlap).

#ifndef D3PRIV_MOV_B_HPP
#define D3PRIV_MOV_B_HPP

namespace d3priv {

// 0x1404dcd10. out = a composed over b. Returns out.
float* transform_compoe(const float* a, float* out, const float* b) noexcept;

// 0x140eac880. Quaternion by nlerp along the short path; position and scale by lerp.
void transform_interpola(const float* a, const float* b, float t, float* out) noexcept;

// 0x140eaca30. Transform -> 4x4 matrix.
void transform_para_mat4(const float* t, float* out) noexcept;

// 0x14018cac0. out = a * b. Returns out.
float* mat4_mul(const float* a, float* out, const float* b) noexcept;

// 0x140eaf6f0. ray = origin[3] + direction[3]; tri = 3 vertices. Returns 1 if
// it hits. NOTE: *t is always written whenever the barycentrics pass, even
// when the return is 0 (t <= -1e-4 or NaN).
int segmento_triangulo(const float* raio, const float* tri, float* t) noexcept;

// 0x140eaece0. As above, but rejects t >= raio[6]+1e-4; point may be null.
int raio_triangulo_ponto(const float* raio, const float* tri, float* t, float* ponto) noexcept;

// 0x140eaee20. ray = origin[2] + direction[2]; circ = center[2] + radius.
int raio_circulo_2d(const float* raio, const float* circ, float* t) noexcept;

// 0x140eb3c10. out = sphere that joins s1 and s2 (xyz + radius), with the radius added to
// ctx[24]. Returns 1 if |out x| and |out radius| are below 100000.
int esfera_uniao(const float* ctx, float* out, const float* s1, const float* s2) noexcept;

// ---- leaves over game structs (offsets in bytes) ----
// 0x1403aceb0. u32 at +0x244 |= 0x100000.
void flag_liga_0x100000(void* obj) noexcept;
// 0x1405b1310. 0 only if i32 +0x3098/+0x308c/+0x309c/+0x30a0 are zero and f32 +0x3074 is
// non-zero (NaN counts as zero); otherwise 1.
int ragdoll_predicado_5b1310(const void* obj) noexcept;
// 0x1405b1350. i32 at +0x3098.
int ragdoll_get_3098(const void* obj) noexcept;
// 0x1405841a0. +0x20 = clamp01(t) * (+0x24); negative or NaN t becomes 0.
void campo_set_clamp01(void* obj, float t) noexcept;
// 0x1403aa3f0. If *dt > 1e-6: (alvo+0x18) -= (p+0xdc) * 1.2 * *dt. Name is an assumption.
void aplica_queda_y(const float* dt, const void* p, void* alvo) noexcept;
// 0x1403c6060. a: +0 id, +0x1c start, +0x20 duration, +0x24 key, +0x28 bit0 = has end.
// b: +0 id, +4 time, +8 key.
int filtro_evento_3c6060(const void* a, const void* b) noexcept;

}  // namespace d3priv

#endif  // D3PRIV_MOV_B_HPP

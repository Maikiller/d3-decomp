#pragma once
// Frente mini: puras da faixa 0x360000-0x36ffff  minimapa.
// Byte-a-byte vs original, validado offline (tools/mini_runner.cpp).
// Endereços sem o prefixo 0x140. Nomes e semântica são [SUPOSIÇÃO].
#include <cstdint>

namespace d3priv {

// ---- grade de células do minimapa ----
// g: +0x10 min[2], +0x18 max[2], +0x28 u8* células, +0x30 i32 passo (largura), +0x34 i32 linhas.
// 0x140361110. Fração das células iguais a 0xff.
float grade_fracao_ff(const void* g) noexcept;
// 0x1403617e0. g nulo -> 0; sem células -> 1; fora da grade -> 0; senão célula != 0.
std::int32_t grade_celula_marcada(const float* pos, const void* g) noexcept;

// ---- campos do minimapa ----
void mapa_zera_c90(void* m) noexcept;       // 0x140361ad0. zera +0xc90..+0xc9f
void mapa_reinicia_cac(void* m) noexcept;   // 0x140361af0. +0xcac = 1.0f
// 0x140361b70. obj: +0x1b8 i32 tipo, +0x1d8 u8 flags; def: +0x244 u8 flags.
// 0 se (!(def&4) e !(obj&2)) ou se o tipo está em {2,0xb,0x21,0x42,0x45,0x46,0x4b}; senão 1.
std::int32_t mapa_objeto_aceito(const void* obj, const void* def) noexcept;

// ---- contêineres ----
// 0x140363860. Construtor (0x164 bytes, 3 blocos com auto-ponteiros). Retorna o.
void* mapa_estado_constroi(void* o) noexcept;
// 0x1403646e0. Lista em c+0x10; nó: +0x08 id, +0x48 próximo. Retorna o nó ou nulo.
void* lista_busca_por_id(const void* c, std::uint32_t id) noexcept;
void marcador_modo1(void* o, std::uint32_t a, std::uint32_t b) noexcept;  // 0x140364bf0
void marcador_modo2(void* o, std::uint32_t a) noexcept;                   // 0x140364c00
// 0x140364c10. Listas aninhadas: 1 se algum item tem +0x30 != -1.
std::int32_t lista_tem_item_valido(const void* c) noexcept;

}  // namespace d3priv

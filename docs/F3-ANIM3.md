# ANIM-3 — resultado (trig / conversão / vértice / spline)

Data: 2026-12-24. Exe: `D3_280_x64.exe` (sha256 753d5f79…, conferido).
Rascunho de trabalho, sem commit. Análise por `objdump` (não usei a análise estática).

## Arquivos
- `include/d3priv/anim_c.hpp`, `src/portable/anim_c.cpp`, `tools/animc_runner.cpp` (novos)
- `CMakeLists.txt`: `anim_c.cpp` na lib + alvo `animc_runner`
- este relatório (`work/` está no `.gitignore`: não aparece no diff)

## Teste
```
cmake -S . -B <build> && cmake --build <build> -j8
<build>/animc_runner D3_280_x64.exe --seed {1,0x5eed,987654321}
ctest --test-dir <build>
```
**[PROVA]** 19 funções, 600.000 casos cada por seed (400k comuns + 200k extremos), 3 seeds:
**0 diferenças, 0 nan_only**. ctest: 0 falhas em 10; `crc32/hash/math_vs_original` PULADOS.

Sensibilidade: numa cópia temporária, troquei uma constante do acos (poucos ulp) e simplifiquei o
degrau da `uianim`; o runner acusou difs em `acos_aprox_0_1`, `acos_aprox` e `uianim`.

## Implementadas

| Função | Addr | Assinatura / comportamento [PROVA] (asm) |
|---|---|---|
| acos_aprox_0_1 | 17d990 | `f32(f32)`; prende em [0,1], negativo/NaN = 0 |
| acos_aprox | 17d510 | `f32(f32)`; x<0 ou NaN: pi - f(-x) |
| asin_aprox_0_2pi | 17d550 | `f32(f32)`; resultado em [0, 2pi] |
| angulo_distancia | 18c450 | `f32(a, b)`; \|b-a\| pelo menor arco |
| lerp_i32 | 1e7250 | `i32(i32*, i32*, t)`; a + round_f32_i32((b-a)*t), aritmética com wrap |
| resolve_quadratica | 4d2b60 | `f32(a,b,c,d,e)`; 5º arg na pilha |
| tempo_para_i32_x100 | 39bd50 | `(obj, v)`; grava +0x18 |
| vec4_para_i32_x1000 | 39bd80 | `(obj, v4)`; +0x1c..+0x28 |
| vec2_para_i32_x1000 | 39be20 | `(obj, v2)`; limpa bit 0x2000 em +0x08; grava v0,v0,v1,v1 |
| cor_f32_para_rgba8 | 3a3410 | `(u8[4], f32[4])` |
| decod_normal_u8x3 | 1a9020 | `f32*(dst, src)` |
| decod_uv_u16x2_64 | 1a9090 | `f32*(dst, src)`; u16/512 - 64 |
| decod_uv_u16x2_4 | 1a9100 | `f32*(dst, src)`; u16/8192 - 4 |
| codif_uv_u16x2 | 1a9170 | `u32*(dst, src)` |
| codif_normal_u8x3 | 1a91e0 | `u32*(dst, src)`; byte alto = 0 |
| catmull_rom_vec3 | eb52c0 | `(p0,p1,p2,p3,t,out)` |
| ponto_mais_proximo_segmento | eb5130 | `f32(seg[7], p, out)`; devolve a distância |
| raio_ponto | eb5220 | `f32*(raio[7], out)` |
| uianim_curva_avalia_vec2 | 1e88e0 | `i32(curva, t, out)`; lista dupla de chaves (layout no .hpp) |

## PULADAS
- `ragdoll_math_a` (8e5890): folha sem chamadas, mas com 10 argumentos, estruturas de layout
  desconhecido e leitura de globais (14111c75c, 14111c760, 141048f08). Não pinei. Não é pura
  no sentido estrito se esses globais mudarem em execução ([SUPOSIÇÃO]: não investiguei).
- `ragdoll_math_b` (8e4a80): grande, chama outras funções (ex. 739800).
- `timer_avanca` (4d0970): está como pura no CSV mas fora da lista do briefing; chama 57f8b0.

## Observações
- Corrige o CSV: a `uianim` devolve 0/1; a `lerp_i32` embute o mesmo arredondamento da 1c4820.
- **[SUPOSIÇÃO]** Nomes e significado dos campos (origem/direção/comprimento, ease, etc.);
  o asm prova offsets e operações.

## Limites do teste
- Sobreposição testada: vértice/UV/cor, catmull, closest, raio, vec→i32 e `uianim` (out sobre chaves).
  Em `lerp_i32` só `a == b` (não escreve memória).
- `uianim`: listas de 1 a 8 nós bem formadas; `n == 0` incluído; nó/curva nunca sobrepostos por `out`.
- Fundo do buffer aleatório em [-100, 100]; buffer inteiro e retorno comparados.

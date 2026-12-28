# ANIM-1 — resultado (lote 1: 22 folhas de curva/cor/tempo)

Data: 2026-12-24. Exe: `D3_280_x64.exe` (sha256 753d5f79…). Rascunho de trabalho, sem commit.
Análise feita com `objdump` sobre o assembly.

## Arquivos
- `include/d3priv/anim_a.hpp`, `src/portable/anim_a.cpp` (novos)
- `tools/anima_runner.cpp` (novo)
- `CMakeLists.txt`: `anim_a.cpp` na lib + alvo `anima_runner`

## Teste

```
cmake -S . -B <build> && cmake --build <build> -j8
<build>/anima_runner D3_280_x64.exe --seed {1,0x5eed,987654321}
ctest --test-dir <build>
```

22 funções, 600.000 casos cada por seed (400k comuns + 200k extremos), 3 seeds: **0 diferenças**.
ctest: 0 falhas em 10; `crc32_vs_original`, `hash_vs_original` e `math_vs_original` foram PULADOS.

`nan_only` (os dois lados dão NaN com bits diferentes; contado à parte, como manda o briefing):
aparece em `curva_avalia_par`, `faixa_f32`, `avalia_f32`, `avalia_f32_cache`, `faixa_vec3` e
`vec3_lerp_por_eixo` (até 1.375 casos em 600k). Não investiguei a causa.

## Layout confirmado no assembly
- Curva: `+0x00 i32 n`, `+0x04 f32 inicio_laco`, `+0x08 f32 fim_laco`, `+0x20` ponteiro das chaves.
- Chaves (stride, offset do tempo): 8 (+4), 12 (+8), 28 (+0x18). Índice = última chave com `t >= tempo`.
- Cache: `{i32 idx, f32 t}`, escrito pelas variantes `_cache` antes de ler as chaves.
- Tempo: `+0 modo`, `+4 t`, `+8 periodo`, `+0xc mistura`, `+0x10 fase`.

## Diferenças em relação ao escopo/CSV
- `57f770` lê `t` e `periodo` como **f32**; `57f650` lê os mesmos offsets como **i32**. Criei duas structs
  (`TempoCurva`, `TempoCurvaF`). Qual é o tipo real no jogo depende de quem chama; não verifiquei.
- Constante de `0x141048f08` = `0x3f7fffef` (≈0,999999): o modo "laço da curva inteira" vale quando
  `inicio_laco < 1e-6` e `fim_laco` é maior que ela. Errei essa constante na 1ª rodada; o runner acusou.

## Limites do teste
- `n` de 0 a 16 (`curva_vec3_limites`: 1 a 16); `n` negativo só nas buscas sem cache.
- Cache: `idx` só em `[-1, n-1]`.
- `curva_tempo_ciclo`: o par `INT_MIN % -1` é excluído (derruba a original e o porte).
- Sobreposição de ponteiros testada só em `vec3_lerp_por_eixo`.
- Chave -1: há margem preenchida antes do vetor.

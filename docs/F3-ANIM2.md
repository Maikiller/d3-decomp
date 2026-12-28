# ANIM-2 — resultado (lote 2: pose_lerp + transform_aplica)

Data: 2026-12-24. Exe: `D3_280_x64.exe` (sha256 753d5f79…, conforme ANIM-1; não recalculei).
Rascunho de trabalho, sem commit. Análise por `objdump` (não usei a análise estática).

## Arquivos
- `include/d3priv/anim_b.hpp`, `src/portable/anim_b.cpp`, `tools/animb_runner.cpp` (novos)
- `CMakeLists.txt`: `anim_b.cpp` na lib + alvo `animb_runner`

## Teste
```
cmake -S . -B <build> && cmake --build <build> -j8
<build>/animb_runner D3_280_x64.exe --seed {1,0x5eed,987654321}
ctest --test-dir <build>
```
**[PROVA]** 7 funções, 600.000 casos cada por seed (400k comuns + 200k extremos), 3 seeds: **0 diferenças**.
ctest: 0 falhas em 10; `crc32/hash/math_vs_original` PULADOS.

`nan_only` (os dois lados NaN com bits diferentes, contado à parte): só `transform_aplica_a`
(421–475) e `transform_aplica_b` (1.862–1.949). Causa não investigada.

## Implementadas (nenhuma PULADA)

| Função | Addr | Assinatura / layout [PROVA] (asm) |
|---|---|---|
| pose_lerp_a | 3a1c40 | `(a, b, t, out)`, 17 floats |
| pose_lerp_b | 3a1e30 | 97 floats: [0..7] + 5 blocos de pose A a partir de [8] + [93..96] |
| pose_lerp_c | 4d2140 | 20 floats; **índice 2 não é escrito** |
| transform_interpola_sem_escala | eac920 | como eac880, sem out[7] |
| transform_aplica_a | 4a6e20 | tf float[7] composto sobre in float[7]; out[0..6]; devolve out |
| transform_aplica_b | 4ad7a0 | idem, tf float[8] (escala multiplica in.pos); out[7] intocado |
| transform_aplica_ponto | 4bf380 | out[3] = rot(tf.q, in[3]) + tf.pos, sem escala; devolve out |

## Observações
- A ordem das somas da posição em 4a6e20/4bf380 difere da de 4ad7a0 (e de `transform_compoe`):
  `(cross + pos) + (v*d + t*w)` contra `(cross + v*d) + (t*w + pos)`. Não unificar.
- **[SUPOSIÇÃO]** Nomes e o significado "quat/posição/escala" dos campos; o asm prova offsets e operações.
- O que as poses representam no jogo não foi investigado.

## Limites do teste
- Sobreposição testada: `out` sobre `a`/`b` (exata e deslocada) e, às vezes, `b` sobre `a`.
- Fundo do buffer aleatório em [-100, 100]; o buffer inteiro e o ponteiro de retorno são comparados.
- Na 1ª rodada o `pose_lerp_b` acusou ~5k difs: era o runner (`out` negativo, fora do buffer). Corrigido
  afastando as regiões; o porte não mudou.

# F3: Domino classe C (matemática SIMD)

Faixa `0x140e40000–0x140e80000`. **50 das 58** funções portadas com 0 difs; 8 não foram portadas.

## Arquivos

- `include/d3priv/domino_c.hpp`: assinaturas, com o endereço de cada função no comentário.
- `src/portable/domino_c.cpp`: porte.
- `tools/domino_c_runner.cpp`: diferencial contra o exe mapeado.

## Validação

```
cmake --build bld3b --target domino_c_runner
./bld3b/domino_c_runner D3_280_x64.exe --seed 1   # idem 2 e 0x5eed1234
```

Nas três seeds: 50 linhas, `TOTAL difs=0` (450000 casos por função).

- NaN nos dois lados com bits diferentes conta como `nan_only`, não como dif (modo FLOAT). Nos solvers
  `e75080`/`e73790` isso chega a ~9% dos casos.
- Os testes são sintéticos. Não há dados capturados do jogo.

## Constantes SIMD

O runner mapeia a imagem RWX e chama `140109fd0..14010a100` antes dos testes. Cada um copia 16 bytes de
`.rdata` para `14185e9b0..eae0`. O runner confere quatro valores e aborta se não tiverem sido preenchidos.
O porte usa literais com os mesmos bits.

## Assinaturas que diferem do reconhecimento

- `e63930`: retorna o volume em `xmm0` (o recon dizia `void`).
- `e63730`: 8 argumentos `(acc, d, p0, p1, p2, h0, h1, h2)`, retorna `__m128`.
- `e5a380`, `e5a280`, `e59e90`: retornam `__m128` (distância), não `float`.
- `e59010`: `(tri, out, p1, p2, maxFrac)`.
- `e58050`: `(esfera, outVolume, outCentro, xf, normal, desloc)`.
- `e62370`: monta um polytope de 3 vértices e 4 planos (`+0x80 = 4`); portado como `polytope_monta_tri`.

Os nomes continuam sendo suposição.

## Não portadas (8)

Não foram tentadas, por tamanho. Nenhuma falhou no diferencial.

| addr | nome sugerido | instr |
|---|---|---|
| `e5b810` | `dmSimplex_Solve4` | 1274 |
| `e5ce60` | `dmSimplex_Solve3` | 433 |
| `e69600` | `joint_t1_init_velocidade` | 250 |
| `e69a20` | `joint_t1_resolve_posicao` | 380 |
| `e71fa0` | `joint_t5_resolve_posicao` | 1527 |
| `e746c0` | `joint_t6_resolve_posicao` | 602 |
| `e7f060` | `dmContactSolver_SolvePosition` | 365 |
| `e7f680` | `dmContactSolver_SolveVelocity` | 455 |

## Dedup

Nenhum dos 50 endereços aparece em outro arquivo de `include/`, `src/` ou `tools/`.

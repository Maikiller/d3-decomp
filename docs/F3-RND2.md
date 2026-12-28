# Fase 3 RND-2 — resultado (2026-12-24)

Binário `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`). Endereços sem o prefixo `0x140`.

## Placar
- **36 de 37** portadas em `include/d3priv/rnd_b.hpp` + `src/portable/rnd_b.cpp`.
- **[PROVA]** `rndb_runner` (400000 → 600000 casos por função), seeds 1, 2 e 3: **0 diferenças** nas 36.
- `ctest`: 10/10, com 3 pulados (crc32/hash/math: sem `D3_EXE`/Unicorn).
- `18cac0` (mat4*mat4) e `18d160`/`18d1f0` foram reusadas (`mov_b`, `rnd_a`).

## Portadas
| Família | Funções |
|---|---|
| 2D | `8f4340` `8f4260` `8e5b80` `8f4530` `8f5100` `8f43b0` |
| Distância/escalar | `834d20` `834d60` `834e90` `3cad80` `59cc20` `586b40` `586bf0` `376b40` `3b64b0` `7ddf70` `d0d8e0` `d1f830` `f43ec0` |
| Grade/retângulo/UI | `362a30` `362ac0` `1e2c70` `1f06b0` `37d050` |
| Vértice/matriz/câmera | `584560` `18ca00` `4f93f0` `4f9570` |
| Serialização/RNG/hash/texto | `188d20` `189c10` `188b00` `175420` `ac0140` `af8980` `bfd5f0` `c1b830` |

## Pulada
- `4f8d40` camera_monta_view. **[PROVA]** lê dois vetores em `.data` (`1413f5a48`, `1413f5a68`), passados a
  `18c7b0`: lê global, fora pelo briefing. **[SUPOSIÇÃO]** são vetores-base constantes; portável depois se
  forem injetados por ponteiro. Depende ainda de `ead970` e `18ab00` (não portadas).

## Correções ao escopo (`rnd-puras.csv`) — [PROVA] pelo assembly
- `584560`: origem e destino têm passo **12** bytes (não 16); índice com passo `0x18`.
- `8f43b0`: os 4 primeiros argumentos são vec2 **por valor** (registrador de 8 bytes); 6 args.
- `8f5100`: 8 args (`o,d,mn,mx,tmin*,tmax*,face*,base`).
- `188b00`: estado do RNG vem por ponteiro (r8): pura. Com o bit `0x10`, a saída é
  `r*2^-32*lo*(hi-lo)` (sem somar `lo`); sem o bit, `r*2^-16`.
- `189c10`: idem, estado por ponteiro.
- `37d050`: 11 args (o 5º não é usado); escolhe a ordem dos cantos por `inverte_x == inverte_y` (i32 cru).
- `af8980`: devolve o ponteiro do fim.

## NaN
- Saídas float: NaN dos dois lados com bits diferentes conta em `nan_only` (o compilador pode trocar a
  ordem de operandos). Saídas inteiras/bytes/ponteiro: bit a bit.
- Exceção em `37d050`: com a saída **sobreposta** às entradas, um float NaN já escrito é relido como UV
  inteira, e o runner tolera NaN×NaN no buffer todo. **[PROVA]** (diagnóstico, seed 1, antes da máscara):
  1280 casos divergentes, 1280 sobrepostos, 0 disjuntos, 0 fora de NaN×NaN.

## Limites
- **[SUPOSIÇÃO]** nomes e semântica das funções e dos campos de struct (acesso por deslocamento).
- `584560`: aliasing testado só entre origem e destino (não destino sobre índices/paleta).
- `f43ec0`: o porte usa `__m128` em xmm0 no host SysV; no MSVC precisaria de `__vectorcall` num detour.
- `4f93f0`/`4f9570` recebem a câmera como `float*`; o `tanf` é injetado (valida a montagem, não a UCRT).
- Build MSVC não testado.

# Fase 3: Domino (física), lotes 1 e 2

Binário `D3_280_x64.exe` (cópia local). Endereços sem o prefixo `0x140`. Reconhecimento:
`work/domino/reconhecimento.md` (no checkout principal).

## Resultado
**57 de 57 portadas, difs=0** com os seeds 1, 2 e 0x5eed1234 (N=300000 + 150000 extremos, 450000 casos
por função e por seed). Nenhuma pulada. O lote tem 59 linhas no recon; `e43340` e `e708d0` já estavam
portadas, sobram 57 novas (35 do lote 1 + 22 do lote 2).

## Arquivos
`include/d3priv/domino.hpp`, `src/portable/domino.cpp` (namespace `d3priv::domino`),
`tools/domino_runner.cpp` (substituiu o stub).

## Funções
- Lote 1: `e40bf0 e44c30 e44c40 e44c50 e45410 e45440 e45460 e46ca0 e46ec0 e4a790 e4afd0 e4c560 e50360 e50f00
  e51d20 e51ef0 e52fc0 e52fd0 e53010 e53020 e54400 e582c0 e582e0 e582f0 e58390 e583e0 e58540 e594e0 e5e470
  e62350 e62360 e66260 e69480 e785d0 e78c60`
- Lote 2: `e41070 e46d70 e47d90 e4d8f0 e4da20 e4e990 e54230 e55300 e60a80 e60dd0 e61640 e617b0 e62ba0 e62ca0
  e66200 e66300 e68310 e6a170 e6a7d0 e6d740 e73cd0 e75520`

## Achados [PROVA] (assembly + diferencial), correções ao recon
- `e46d70`: um corpo só é contado se `u32 body[0] == índice do laço` (o resto é slot livre).
  O primeiro porte comparava com 0 e divergia.
- `e62ca0`: o índice do eixo vencedor volta em `eax`, não no `w` da saída.
- `e44c30`: `rax` sai com o endereço da vtable, não com o objeto; portada como `void`. O mesmo vale para `rax`
  em `e66260` e `e78c60` (só a memória é comparada).
- `e4d8f0`/`e4da20`: retornam `__m128` (distância nas 4 raias). Na âncora A o tipo 2 devolve zero.
- `e60dd0`: limiar `0x3f7f064f` (cos 5°), em `.rdata` `12073c0`.

## Harness e limites
- Compara o buffer inteiro e o retorno (bool só em AL). NaN com bits diferentes é tolerado só nas saídas float.
- Ponteiros de `vtable` são gravados como endereço de imagem (`0x14120...`).
- As estruturas são sintéticas (índices e listas válidos por construção): entrada fora do domínio (índice de
  pool fora da faixa, lista cíclica) não é testada.
- Teste de sensibilidade com mutantes: não foi feito neste lote.
- Nomes e semântica são [SUPOSIÇÃO].

## Falta
Lotes 3 e 4, classe C (o runner precisa chamar antes os inicializadores `140109fd0..14010a100`) e classe D.

## Reproduzir
```
cmake -S . -B bld3b >/dev/null && cmake --build bld3b --target domino_runner
./bld3b/domino_runner D3_280_x64.exe --seed 1
```
Cada seed leva cerca de 2,5 min.

# Fase 3: Domino (física), lotes 3 e 4

Binário `D3_280_x64.exe` (cópia local). Endereços sem o prefixo `0x140`. Reconhecimento:
`work/domino/reconhecimento.md` (no checkout principal).

## Resultado
**36 de 37 portadas, difs=0** com os seeds 1, 2 e 0x5eed1234 (N=300000 + 150000 extremos; pools com N/4,
`e415d0 e50af0 e549e0` com N/2). Pulada: **`e7d0d0`** (`manifold_reduz_pontos`, ~600 instruções; não foi
portada nem testada).

## Arquivos
`include/d3priv/domino_b.hpp`, `src/portable/domino_b.cpp` (namespace `d3priv::domino_b`),
`tools/domino_b_runner.cpp`.

## Funções
- Lote 3 (17/18): `e415d0 e4e9e0 e50320 e508f0 e50af0 e50bd0 e53cb0 e54170 e541d0 e549e0 e54a70 e54bb0
  e551d0 e78c90 e7c0f0 e7cc40 e7cde0`
- Lote 4 (19/19): pools `e48ca0 e48e10 e48f60 e490b0 e49220 e49390 e49520 e49670 e497e0 e49950 e49ac0 e49c30
  e49da0 e49f10`; solvers `e69ff0 e6d010 e70370 e776a0`; `e7fe20`

## Achados [PROVA] (assembly + diferencial)
- As 14 "pool_compacta" são a mesma rotina (refaz a lista livre; slot usado = campo id igual ao índice).
  Mudam o stride e o offset do id: `e49220` 0x80/0x68, `e49390` 0xd0/0x9c, `e497e0` 0x50/0x20; as outras têm
  id no offset 0.
- Reusadas dos lotes 1-2: `dmJoint_distancia_ancora_A/B`, `suporte_eixos_62ca0`, `dmBroadPhase_UnBufferMove`.

## Runner
- Ponteiros gravados pela função são normalizados (u64 que cai no buffer vira deslocamento).
- Domínio dos geradores: árvores e listas válidas, índices dentro do buffer, `cap >= 0` nos pools
  (com cap negativo a rotina escreve em `itens[-1]`).

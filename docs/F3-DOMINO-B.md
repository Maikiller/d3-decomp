# Phase 3: Domino (physics), batches 3 and 4

Binary `D3_280_x64.exe` (local copy). Addresses without the `0x140` prefix. Reconnaissance:
`work/domino/reconhecimento.md` (in the main checkout).

## Result
**36 of 37 ported, difs=0** with seeds 1, 2 and 0x5eed1234 (N=300000 + 150000 extremes; pools with N/4,
`e415d0 e50af0 e549e0` with N/2). Skipped: **`e7d0d0`** (`manifold_reduz_pontos`, ~600 instructions; it was not
ported or tested).

## Files
`include/d3priv/domino_b.hpp`, `src/portable/domino_b.cpp` (namespace `d3priv::domino_b`),
`tools/domino_b_runner.cpp`.

## Functions
- Batch 3 (17/18): `e415d0 e4e9e0 e50320 e508f0 e50af0 e50bd0 e53cb0 e54170 e541d0 e549e0 e54a70 e54bb0
  e551d0 e78c90 e7c0f0 e7cc40 e7cde0`
- Batch 4 (19/19): pools `e48ca0 e48e10 e48f60 e490b0 e49220 e49390 e49520 e49670 e497e0 e49950 e49ac0 e49c30
  e49da0 e49f10`; solvers `e69ff0 e6d010 e70370 e776a0`; `e7fe20`

## Findings [PROOF] (assembly + differential)
- The 14 "pool_compacta" are the same routine (rebuilds the free list; slot in use = id field equal to the index).
  The stride and the id offset change: `e49220` 0x80/0x68, `e49390` 0xd0/0x9c, `e497e0` 0x50/0x20; the others have
  the id at offset 0.
- Reused from batches 1-2: `dmJoint_distancia_ancora_A/B`, `suporte_eixos_62ca0`, `dmBroadPhase_UnBufferMove`.

## Runner
- Pointers written by the function are normalized (a u64 that falls inside the buffer becomes an offset).
- Generator domain: valid trees and lists, indices inside the buffer, `cap >= 0` in the pools
  (with negative cap the routine writes to `itens[-1]`).

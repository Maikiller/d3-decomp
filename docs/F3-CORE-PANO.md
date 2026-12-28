# Phase 3 PURAS-CORE batch 1: cloth/particle (`4dxxxx–4fxxxx`)

Binary `D3_280_x64.exe`. Addresses without the `0x140` prefix. Everything ported from the assembly.

## Result
**[PROOF]** 53 of 53 functions with 0 differences on seeds 1, 2 and 0x5eed1234 (450.000 cases per function and seed).
These are the 45 candidates of the region and 8 helpers called by them (`1d14d0 1d1510 57d4c0 57f8b0 57f3e0 4d4b80
3c60a0 4aea30`). None skipped. 53 mutants (one per function), 53 flagged.

Names and semantics are an **[ASSUMPTION]**; signature, layout and read/write order come from the assembly.

## Files
- `include/d3priv/pano_a.hpp`, `src/portable/pano_a.cpp`, `tools/pano_a_runner.cpp`
- `src/portable/core_apoio.hpp`: read/write by offset and SSE min/max, for the PURAS-CORE batches
- `src/portable/core_pool.hpp` and `tools/core_pool_gen.hpp`: pool template and its generators (also used in `ui_a`)
- `tools/core_harness.hpp`: common harness, derived from `utila_runner`, with the same comparison criterion.
  Differences: one process per function (parallel, and a crash becomes a failure of that function), IAT resolved by name
  (an import outside the math/mem list aborts) and `--so` with exact name. `TOTAL` counts functions with differences.

## Findings
- Four pools of the same format (strides `0x168` in blocks, `0x2b18`, `0x94`, `0x27c`): one template covers all.
- `4dc520` and helpers: STL introsort for u64. Pure library function, instantiated in the game.
- `4d3f50` returns the first 8 bytes of the item in `rax` and only the dword +8 through the pointer.
- `4e79d0` compares the index with the number of vertices, but indexes triangles: accepts an index past the end. Kept.
- `4f8720` uses `ucomiss` without testing parity: NaN counts as equal.
- `4d5370` always pushes the same point (`p+4`) against all capsules.

## Limits (domain not tested)
- Pools: capacity >= 1 (with 0 the original writes outside) and ids consistent with the index.
- `4dc710`: non-empty range. `4d3f50`: `n >= 1`. `4ef190`: up to 16 bones.
- `tabela_valor` (`4f17a0`) reads before the table with a negative index; tested down to -5, like the original.
- NaN with different bits on both sides is only tolerated in float output (column `nan_only`; maximum 1% of cases,
  in `instancia_atualiza_esfera`).

## Reproduce
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target pano_a_runner
build/pano_a_runner D3_280_x64.exe --seed 1 --jobs 14
```

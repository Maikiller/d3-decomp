# Phase 3: Domino (physics), batches 1 and 2

Binary `D3_280_x64.exe` (local copy). Addresses without the `0x140` prefix. Reconnaissance:
`work/domino/reconhecimento.md` (in the main checkout).

## Result
**57 of 57 ported, difs=0** with seeds 1, 2 and 0x5eed1234 (N=300000 + 150000 extremes, 450000 cases
per function and per seed). None skipped. The batch has 59 rows in the recon; `e43340` and `e708d0` were already
ported, leaving 57 new ones (35 from batch 1 + 22 from batch 2).

## Files
`include/d3priv/domino.hpp`, `src/portable/domino.cpp` (namespace `d3priv::domino`),
`tools/domino_runner.cpp` (replaced the stub).

## Functions
- Batch 1: `e40bf0 e44c30 e44c40 e44c50 e45410 e45440 e45460 e46ca0 e46ec0 e4a790 e4afd0 e4c560 e50360 e50f00
  e51d20 e51ef0 e52fc0 e52fd0 e53010 e53020 e54400 e582c0 e582e0 e582f0 e58390 e583e0 e58540 e594e0 e5e470
  e62350 e62360 e66260 e69480 e785d0 e78c60`
- Batch 2: `e41070 e46d70 e47d90 e4d8f0 e4da20 e4e990 e54230 e55300 e60a80 e60dd0 e61640 e617b0 e62ba0 e62ca0
  e66200 e66300 e68310 e6a170 e6a7d0 e6d740 e73cd0 e75520`

## Findings [PROOF] (assembly + differential), corrections to the recon
- `e46d70`: a body is only counted if `u32 body[0] == índice do laço` (the rest is a free slot).
  The first port compared with 0 and diverged.
- `e62ca0`: the index of the winning axis returns in `eax`, not in the `w` of the output.
- `e44c30`: `rax` comes out with the vtable address, not with the object; ported as `void`. The same applies to `rax`
  in `e66260` and `e78c60` (only memory is compared).
- `e4d8f0`/`e4da20`: return `__m128` (distance in the 4 lanes). At anchor A type 2 returns zero.
- `e60dd0`: threshold `0x3f7f064f` (cos 5°), in `.rdata` `12073c0`.

## Harness and limits
- Compares the whole buffer and the return (bool only in AL). NaN with different bits is tolerated only in float outputs.
- `vtable` pointers are written as image addresses (`0x14120...`).
- The structures are synthetic (indices and lists valid by construction): input outside the domain (pool index
  out of range, cyclic list) is not tested.
- Sensitivity test with mutants: not done in this batch.
- Names and semantics are [ASSUMPTION].

## Missing
Batches 3 and 4, class C (the runner needs to call the initializers `140109fd0..14010a100` first) and class D.

## Reproduce
```
cmake -S . -B bld3b >/dev/null && cmake --build bld3b --target domino_runner
./bld3b/domino_runner D3_280_x64.exe --seed 1
```
Each seed takes about 2,5 min.

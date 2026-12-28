# F3: Domino class C (SIMD math)

Range `0x140e40000–0x140e80000`. **50 of the 58** functions ported with 0 diffs; 8 were not ported.

## Files

- `include/d3priv/domino_c.hpp`: signatures, with the address of each function in the comment.
- `src/portable/domino_c.cpp`: port.
- `tools/domino_c_runner.cpp`: differential against the mapped exe.

## Validation

```
cmake --build bld3b --target domino_c_runner
./bld3b/domino_c_runner D3_280_x64.exe --seed 1   # idem 2 e 0x5eed1234
```

On all three seeds: 50 lines, `TOTAL difs=0` (450000 cases per function).

- NaN on both sides with different bits counts as `nan_only`, not as a diff (FLOAT mode). In the solvers
  `e75080`/`e73790` this reaches ~9% of the cases.
- The tests are synthetic. There is no data captured from the game.

## SIMD constants

The runner maps the image RWX and calls `140109fd0..14010a100` before the tests. Each one copies 16 bytes from
`.rdata` to `14185e9b0..eae0`. The runner checks four values and aborts if they have not been filled in.
The port uses literals with the same bits.

## Signatures that differ from the reconnaissance

- `e63930`: returns the volume in `xmm0` (the recon said `void`).
- `e63730`: 8 arguments `(acc, d, p0, p1, p2, h0, h1, h2)`, returns `__m128`.
- `e5a380`, `e5a280`, `e59e90`: return `__m128` (distance), not `float`.
- `e59010`: `(tri, out, p1, p2, maxFrac)`.
- `e58050`: `(esfera, outVolume, outCentro, xf, normal, desloc)`.
- `e62370`: builds a polytope of 3 vertices and 4 planes (`+0x80 = 4`); ported as `polytope_monta_tri`.

The names remain assumptions.

## Not ported (8)

They were not attempted, due to size. None failed the differential.

| addr | suggested name | instr |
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

None of the 50 addresses appears in another file of `include/`, `src/` or `tools/`.

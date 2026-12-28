# Phase 3 MOV-B: result (8 pure functions of transform, matrix and intersection)

Date: 2026-12-24. Exe `D3_280_x64.exe`, sha256 `753d5f79…3cc4`. Nothing committed.

## Scoreboard

The 8 functions gave **0 differences** on seeds 1, 2 and 3. The final round, with the delivered code, repeated
seeds 1 and 2. Each function had, per seed, 1.000.000 common and directed cases plus 500.000 extremes.

| Function | Address | diffs | NaN only (seed 1) | return 1, common | return 1, extremes |
|---|---|---|---|---|---|
| transform_compoe | 0x1404dcd10 | 0 | 100034 | - | - |
| transform_interpola | 0x140eac880 | 0 | 68041 | - | - |
| transform_para_mat4 | 0x140eaca30 | 0 | 17047 | - | - |
| mat4_mul | 0x14018cac0 | 0 | 202251 | - | - |
| segmento_triangulo | 0x140eaf6f0 | 0 | 0 | 41,4% | 2,1% |
| raio_triangulo_ponto | 0x140eaece0 | 0 | 0 | 27,8% | 1,3% |
| raio_circulo_2d | 0x140eaee20 | 0 | 0 | 58,0% | 66,0% |
| esfera_uniao | 0x140eb3c10 | 0 | 37314 | 74,6% | 42,7% |

- "NaN only": both sides gave NaN in the same place, with different bits. It does not count as a difference.
- `esfera_uniao`, branches in the common cases (seed 1): s1 contains 217 thousand, s2 contains 217 thousand, merges 565 thousand.

## How the runner compares

Each case uses a buffer of 256 floats (inputs and outputs), copied to both sides and compared whole,
plus the return. Part of the cases overlaps the output with the inputs (or with the margin, in the sphere). In
`mat4_mul` there is also the exact in-place case. The point of `raio_triangulo_ponto` is null in about 1/4 of the cases.

## Proof that the runner flags errors

Mutations applied to a copy in `/tmp`, with N=200000. All of the ones below were detected:

| Mutation | diffs |
|---|---|
| compoe: order of a sum | 30817 |
| compoe: read a[3]/b[3] before writing the position | 2098 |
| interpola: write the scale before the position | 1474 |
| para_mat4: do not reread the scale | 20972 |
| mat4_mul: read b[0..1] after the write | 610 |
| mat4_mul: anticipate the read of b[8] | 4505 |
| segmento: write t only when it hits | 32748 |
| raio_triangulo: `>` instead of `>=` | 3 |
| circle: NaN handled differently in max | 54740 |
| sphere: read the margin before writing out[3] | 1000 |

## Static confirmation

I ported from the assembly (`.pdata` + capstone) and then checked the pseudocode of the 8 functions and of
`18b8f0` by static analysis. The first call went over 5 min; the following ones answered within the limit.

- The transform layout (quat xyzw at 0..3, position at 4..6, scale at 7) matches the use in the code.
- **Correction to the scope:** in `eaf6f0`, `t` is not written only on a hit. It is written whenever the barycentrics
  pass, even with return 0 (t <= -1e-4 or NaN). It matters for the hook in compare mode.
- With NaN, the pseudocode of `eaee20` and `eb3c10` suggests a different result from that of the assembly. I followed the
  assembly, and the differential confirms it.
- `eaf6f0` ignores `raio[6]`. The t limit (`t < raio[6] + 1e-4`) only exists in `eaece0`.

## Files

- `include/d3priv/mov_b.hpp` (new)
- `src/portable/mov_b.cpp` (new)
- `tools/movb_runner.cpp` (new)
- `CMakeLists.txt` (`mov_b.cpp` in the lib and `movb_runner` target)

## Test

```
cmake -S . -B /tmp/movb/build -DCMAKE_BUILD_TYPE=Release
cmake --build /tmp/movb/build --target movb_runner
/tmp/movb/build/movb_runner D3_280_x64.exe 1000000 --seed 1   # e --seed 2
```

`TOTAL difs=0`, exit code 0.

## Risks and pending items

- Validated only with g++ on Linux. I did not compile with MSVC; the final proof is the in-game compare mode.
- I did not touch `funcoes.lista` nor DLL hooks.
- `transform_interpola` reuses `quat_dot_sinal` and `quat_nlerp` from `math_anim`.
- The function names are still suggestions.
- `work/` is in `.gitignore`: this report only exists in the worktree.

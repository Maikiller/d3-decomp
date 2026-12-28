# Phase 3 RND-1 — result

**20/20 LOTE1 functions implemented, 0 differences. None skipped.** No commit.

## Files
- `include/d3priv/rnd_a.hpp`, `src/portable/rnd_a.cpp` (new)
- `tools/rnda_runner.cpp` (new)
- `CMakeLists.txt` (`rnd_a.cpp` in the lib + `rnda_runner` target)

## Validation [PROOF]
```
cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release && cmake --build <build>
<build>/rnda_runner D3_280_x64.exe 400000 --seed <7|12345|99991>
```
- 600.000 cases per function per seed (400k directed+raw + 200k extremes), 3 seeds: **0 differences** (rc=0).
- `ctest`: 10/10 without failure; 3 skipped (`*_vs_original`, without `D3_EXE`/Unicorn).
- The harness flags errors: the 1st round found 18.451 diffs in `396900` (output overlapping the rectangle;
  `float*`/`i32*` strict aliasing in the port). Fixed with `memcpy`.
- `nan_only` (matrices, projections, `18c940`): both sides give NaN with a different payload. It does not count as a
  difference. [ASSUMPTION] cause: the compiler swaps the operand order in sums/products.

## Functions (RVA without 0x140)
`34aed0 83a550 276320 e708d0 1d1950 5a1ad0 4fd8b0 396900 5a0130 59fd00 4d0a50 18acb0 18a990 18a420
18ad60 e43340 18d160 18d1f0 18d2b0 18c940`

## Signatures and layout [PROOF] (capstone on the exe; the bridge only for `/estado`)
- row-major mat4, row-vector (translation in 12..14). `18ad60` writes to the 2nd argument.
- `18d160(out, h, aspecto, zn, zf, lh)` and `18d1f0(out, fovy, aspecto, zn, zf, lh)`: `lh==0` flips the sign
  of `out[10]` (and of `out[11]` in the perspective).
- `83a550`: `t` is the 4th argument (`r9`). `59fd00(obj, f, p, centro)`: i32 type at `obj+4`.
- `e43340`: the w of rows 0..2 comes out as `m[11]` (it comes from the `shufps`); the port reproduces it.
- Function and parameter names are [ASSUMPTION].

## Injected dependencies (NOT ported, NOT validated)
- `mat4_perspectiva(..., TanfFn)`: the original calls the UCRT `tanf` through the IAT (`0x140fc2360`). The runner puts the
  host's `tanf` on both sides: it validates the matrix assembly, not `tanf`.
- `vec3_gira_eixo_angulo(..., SinCosFn)`: the sincos is the exe's static one (`0x140c71c40`, uses the vector
  `sinf` `c722a0`). The runner calls the original on both sides. In the DLL, the hook needs to pass this pointer.
  In the runner the SSE path applies (`.data` 1415068 = 1); the newer-CPU path was not tested.

## Reuse
`quat_rotaciona_vec3` (mov_a, `18c7b0`) and `round_f32_i32` (anim_a, `1c4820`). `mat4_mul` (mov_b) was not
included: none of the 20 calls it.

## Risks
- `e43340`: the original requires `out` aligned to 16; the port does not (more permissive).
- `396900`, `18d160`, `18d1f0` divide without a guard, like the original.
- MSVC/DLL build not tested (only GCC on Linux). Functions have not yet entered `funcoes.lista`/hooks.
- `work/` is in `.gitignore`: this report only exists in this worktree.

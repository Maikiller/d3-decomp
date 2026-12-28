# Phase 3 RND-2 — result (2026-12-24)

Binary `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`). Addresses without the `0x140` prefix.

## Scoreboard
- **36 of 37** ported in `include/d3priv/rnd_b.hpp` + `src/portable/rnd_b.cpp`.
- **[PROOF]** `rndb_runner` (400000 → 600000 cases per function), seeds 1, 2 and 3: **0 differences** in the 36.
- `ctest`: 10/10, with 3 skipped (crc32/hash/math: without `D3_EXE`/Unicorn).
- `18cac0` (mat4*mat4) and `18d160`/`18d1f0` were reused (`mov_b`, `rnd_a`).

## Ported
| Family | Functions |
|---|---|
| 2D | `8f4340` `8f4260` `8e5b80` `8f4530` `8f5100` `8f43b0` |
| Distance/scalar | `834d20` `834d60` `834e90` `3cad80` `59cc20` `586b40` `586bf0` `376b40` `3b64b0` `7ddf70` `d0d8e0` `d1f830` `f43ec0` |
| Grid/rectangle/UI | `362a30` `362ac0` `1e2c70` `1f06b0` `37d050` |
| Vertex/matrix/camera | `584560` `18ca00` `4f93f0` `4f9570` |
| Serialization/RNG/hash/text | `188d20` `189c10` `188b00` `175420` `ac0140` `af8980` `bfd5f0` `c1b830` |

## Skipped
- `4f8d40` camera_monta_view. **[PROOF]** reads two vectors in `.data` (`1413f5a48`, `1413f5a68`), passed to
  `18c7b0`: reads a global, out by the briefing. **[ASSUMPTION]** they are constant basis vectors; portable later if
  injected by pointer. It also depends on `ead970` and `18ab00` (not ported).

## Corrections to the scope (`rnd-puras.csv`) — [PROOF] by the assembly
- `584560`: source and destination have a stride of **12** bytes (not 16); index with stride `0x18`.
- `8f43b0`: the first 4 arguments are vec2 **by value** (8-byte register); 6 args.
- `8f5100`: 8 args (`o,d,mn,mx,tmin*,tmax*,face*,base`).
- `188b00`: RNG state comes by pointer (r8): pure. With bit `0x10`, the output is
  `r*2^-32*lo*(hi-lo)` (without adding `lo`); without the bit, `r*2^-16`.
- `189c10`: same, state by pointer.
- `37d050`: 11 args (the 5th is not used); chooses the corner order by `inverte_x == inverte_y` (raw i32).
- `af8980`: returns the end pointer.

## NaN
- Float outputs: NaN on both sides with different bits counts in `nan_only` (the compiler may swap the
  operand order). Integer/byte/pointer outputs: bit by bit.
- Exception in `37d050`: with the output **overlapping** the inputs, an already written NaN float is reread as an integer
  UV, and the runner tolerates NaN×NaN in the whole buffer. **[PROOF]** (diagnosis, seed 1, before the mask):
  1280 divergent cases, 1280 overlapping, 0 disjoint, 0 outside NaN×NaN.

## Limits
- **[ASSUMPTION]** names and semantics of the functions and struct fields (access by offset).
- `584560`: aliasing tested only between source and destination (not destination over indices/palette).
- `f43ec0`: the port uses `__m128` in xmm0 on the SysV host; on MSVC it would need `__vectorcall` in a detour.
- `4f93f0`/`4f9570` receive the camera as `float*`; `tanf` is injected (validates the assembly, not the UCRT).
- MSVC build not tested.

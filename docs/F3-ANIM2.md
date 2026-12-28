# ANIM-2 — result (batch 2: pose_lerp + transform_aplica)

Date: 2026-12-24. Exe: `D3_280_x64.exe` (sha256 753d5f79…, per ANIM-1; I did not recompute it).
Working draft, no commit. Analysis by `objdump` (I did not use the static analysis).

## Files
- `include/d3priv/anim_b.hpp`, `src/portable/anim_b.cpp`, `tools/animb_runner.cpp` (new)
- `CMakeLists.txt`: `anim_b.cpp` in the lib + `animb_runner` target

## Test
```
cmake -S . -B <build> && cmake --build <build> -j8
<build>/animb_runner D3_280_x64.exe --seed {1,0x5eed,987654321}
ctest --test-dir <build>
```
**[PROOF]** 7 functions, 600.000 cases each per seed (400k common + 200k extreme), 3 seeds: **0 differences**.
ctest: 0 failures in 10; `crc32/hash/math_vs_original` SKIPPED.

`nan_only` (both sides NaN with different bits, counted separately): only `transform_aplica_a`
(421–475) and `transform_aplica_b` (1.862–1.949). Cause not investigated.

## Implemented (none SKIPPED)

| Function | Addr | Signature / layout [PROOF] (asm) |
|---|---|---|
| pose_lerp_a | 3a1c40 | `(a, b, t, out)`, 17 floats |
| pose_lerp_b | 3a1e30 | 97 floats: [0..7] + 5 pose A blocks from [8] + [93..96] |
| pose_lerp_c | 4d2140 | 20 floats; **index 2 is not written** |
| transform_interpola_sem_escala | eac920 | like eac880, without out[7] |
| transform_aplica_a | 4a6e20 | tf float[7] composed over in float[7]; out[0..6]; returns out |
| transform_aplica_b | 4ad7a0 | same, tf float[8] (scale multiplies in.pos); out[7] untouched |
| transform_aplica_ponto | 4bf380 | out[3] = rot(tf.q, in[3]) + tf.pos, no scale; returns out |

## Notes
- The order of the position sums in 4a6e20/4bf380 differs from that of 4ad7a0 (and of `transform_compoe`):
  `(cross + pos) + (v*d + t*w)` versus `(cross + v*d) + (t*w + pos)`. Do not unify.
- **[ASSUMPTION]** Names and the meaning "quat/position/scale" of the fields; the asm proves offsets and operations.
- What the poses represent in the game was not investigated.

## Test limits
- Overlap tested: `out` over `a`/`b` (exact and shifted) and, sometimes, `b` over `a`.
- Buffer background random in [-100, 100]; the whole buffer and the return pointer are compared.
- In the 1st round `pose_lerp_b` reported ~5k diffs: it was the runner (negative `out`, outside the buffer). Fixed
  by moving the regions apart; the port did not change.

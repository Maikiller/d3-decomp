# ANIM-3 — result (trig / conversion / vertex / spline)

Date: 2026-12-24. Exe: `D3_280_x64.exe` (sha256 753d5f79…, checked).
Working draft, no commit. Analysis by `objdump` (I did not use the static analysis).

## Files
- `include/d3priv/anim_c.hpp`, `src/portable/anim_c.cpp`, `tools/animc_runner.cpp` (new)
- `CMakeLists.txt`: `anim_c.cpp` in the lib + `animc_runner` target
- this report (`work/` is in `.gitignore`: it does not show up in the diff)

## Test
```
cmake -S . -B <build> && cmake --build <build> -j8
<build>/animc_runner D3_280_x64.exe --seed {1,0x5eed,987654321}
ctest --test-dir <build>
```
**[PROOF]** 19 functions, 600.000 cases each per seed (400k common + 200k extreme), 3 seeds:
**0 differences, 0 nan_only**. ctest: 0 failures in 10; `crc32/hash/math_vs_original` SKIPPED.

Sensitivity: in a temporary copy, I changed one acos constant (a few ulp) and simplified the
step of `uianim`; the runner reported diffs in `acos_aprox_0_1`, `acos_aprox` and `uianim`.

## Implemented

| Function | Addr | Signature / behavior [PROOF] (asm) |
|---|---|---|
| acos_aprox_0_1 | 17d990 | `f32(f32)`; clamps to [0,1], negative/NaN = 0 |
| acos_aprox | 17d510 | `f32(f32)`; x<0 or NaN: pi - f(-x) |
| asin_aprox_0_2pi | 17d550 | `f32(f32)`; result in [0, 2pi] |
| angulo_distancia | 18c450 | `f32(a, b)`; \|b-a\| along the shortest arc |
| lerp_i32 | 1e7250 | `i32(i32*, i32*, t)`; a + round_f32_i32((b-a)*t), wrapping arithmetic |
| resolve_quadratica | 4d2b60 | `f32(a,b,c,d,e)`; 5th arg on the stack |
| tempo_para_i32_x100 | 39bd50 | `(obj, v)`; writes +0x18 |
| vec4_para_i32_x1000 | 39bd80 | `(obj, v4)`; +0x1c..+0x28 |
| vec2_para_i32_x1000 | 39be20 | `(obj, v2)`; clears bit 0x2000 at +0x08; writes v0,v0,v1,v1 |
| cor_f32_para_rgba8 | 3a3410 | `(u8[4], f32[4])` |
| decod_normal_u8x3 | 1a9020 | `f32*(dst, src)` |
| decod_uv_u16x2_64 | 1a9090 | `f32*(dst, src)`; u16/512 - 64 |
| decod_uv_u16x2_4 | 1a9100 | `f32*(dst, src)`; u16/8192 - 4 |
| codif_uv_u16x2 | 1a9170 | `u32*(dst, src)` |
| codif_normal_u8x3 | 1a91e0 | `u32*(dst, src)`; high byte = 0 |
| catmull_rom_vec3 | eb52c0 | `(p0,p1,p2,p3,t,out)` |
| ponto_mais_proximo_segmento | eb5130 | `f32(seg[7], p, out)`; returns the distance |
| raio_ponto | eb5220 | `f32*(raio[7], out)` |
| uianim_curva_avalia_vec2 | 1e88e0 | `i32(curva, t, out)`; double key list (layout in the .hpp) |

## SKIPPED
- `ragdoll_math_a` (8e5890): leaf without calls, but with 10 arguments, structures of unknown
  layout and global reads (14111c75c, 14111c760, 141048f08). I did not pin it. It is not pure
  in the strict sense if these globals change at runtime ([ASSUMPTION]: I did not investigate).
- `ragdoll_math_b` (8e4a80): large, calls other functions (e.g. 739800).
- `timer_avanca` (4d0970): listed as pure in the CSV but outside the briefing list; calls 57f8b0.

## Notes
- Corrects the CSV: `uianim` returns 0/1; `lerp_i32` embeds the same rounding as 1c4820.
- **[ASSUMPTION]** Names and meaning of the fields (origin/direction/length, ease, etc.);
  the asm proves offsets and operations.

## Test limits
- Overlap tested: vertex/UV/color, catmull, closest, ray, vec→i32 and `uianim` (out over keys).
  In `lerp_i32` only `a == b` (does not write memory).
- `uianim`: well-formed lists of 1 to 8 nodes; `n == 0` included; node/curve never overlapped by `out`.
- Buffer background random in [-100, 100]; whole buffer and return compared.

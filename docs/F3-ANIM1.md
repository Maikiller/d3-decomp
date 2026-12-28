# ANIM-1 — result (batch 1: 22 curve/color/time leaves)

Date: 2026-12-24. Exe: `D3_280_x64.exe` (sha256 753d5f79…). Working draft, no commit.
Analysis done with `objdump` on the assembly.

## Files
- `include/d3priv/anim_a.hpp`, `src/portable/anim_a.cpp` (new)
- `tools/anima_runner.cpp` (new)
- `CMakeLists.txt`: `anim_a.cpp` in the lib + `anima_runner` target

## Test

```
cmake -S . -B <build> && cmake --build <build> -j8
<build>/anima_runner D3_280_x64.exe --seed {1,0x5eed,987654321}
ctest --test-dir <build>
```

22 functions, 600.000 cases each per seed (400k common + 200k extreme), 3 seeds: **0 differences**.
ctest: 0 failures in 10; `crc32_vs_original`, `hash_vs_original` and `math_vs_original` were SKIPPED.

`nan_only` (both sides give NaN with different bits; counted separately, as the briefing requires):
appears in `curva_avalia_par`, `faixa_f32`, `avalia_f32`, `avalia_f32_cache`, `faixa_vec3` and
`vec3_lerp_por_eixo` (up to 1.375 cases in 600k). I did not investigate the cause.

## Layout confirmed in the assembly
- Curve: `+0x00 i32 n`, `+0x04 f32 inicio_laco`, `+0x08 f32 fim_laco`, `+0x20` key pointer.
- Keys (stride, time offset): 8 (+4), 12 (+8), 28 (+0x18). Index = last key with `t >= tempo`.
- Cache: `{i32 idx, f32 t}`, written by the `_cache` variants before reading the keys.
- Time: `+0 modo`, `+4 t`, `+8 periodo`, `+0xc mistura`, `+0x10 fase`.

## Differences from the scope/CSV
- `57f770` reads `t` and `periodo` as **f32**; `57f650` reads the same offsets as **i32**. I created two structs
  (`TempoCurva`, `TempoCurvaF`). Which is the real type in the game depends on the caller; I did not verify.
- Constant at `0x141048f08` = `0x3f7fffef` (≈0,999999): the "loop of the whole curve" mode applies when
  `inicio_laco < 1e-6` and `fim_laco` is greater than it. I got this constant wrong in the 1st round; the runner flagged it.

## Test limits
- `n` from 0 to 16 (`curva_vec3_limites`: 1 to 16); negative `n` only in the searches without cache.
- Cache: `idx` only in `[-1, n-1]`.
- `curva_tempo_ciclo`: the pair `INT_MIN % -1` is excluded (it crashes the original and the port).
- Pointer overlap tested only in `vec3_lerp_por_eixo`.
- Key -1: there is a filled margin before the vector.

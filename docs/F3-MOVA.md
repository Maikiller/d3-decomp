# Phase 3 MOV-A: result (24/12/2026)

14 functions ported, **0 differences** against the originals on seeds 7, 12345 and 99991.

Exe: `D3_280_x64.exe` (sha256 `753d5f79…`, the same as the static analysis).

## Deviation from the briefing
The static analysis did not return `procedure_pseudo_code`: the call for `17d5e0` + `18c760` exceeded 100 s
(the same symptom recorded in `docs/F3-MOV-escopo.md`). I confirmed the 14 by **assembly**
(`objdump` on the exe, read-only, boundaries by `.pdata`, constants read from `.rdata`).

## Files
- `include/d3priv/mov_a.hpp`, `src/portable/mov_a.cpp`
- `tools/mova_runner.cpp`
- `CMakeLists.txt` (`mov_a.cpp` in the lib; `mova_runner` target)

## Test
    cmake -S . -B <build> && cmake --build <build> -j8
    <build>/mova_runner D3_280_x64.exe 2000000 --seed <7|12345|99991>

Per function and per seed: 2.000.000 common cases + 1.000.000 extremes.
Total per seed: 42.000.000 cases, 0 differences, 0 only in the NaN content, rc=0.

| VA | Function | Differences (3 seeds) |
|---|---|---|
| 17d5e0 | atan2_0_2pi | 0 |
| 18c760 | angulo_normaliza_0_2pi | 0 |
| 4e3f60 | angulo_diferenca | 0 |
| 5ac9e0 | aproxima_valor | 0 |
| 7e5ad0 | raiz_quadratica_tempo | 0 |
| 5aefd0 | quat_normaliza | 0 |
| 7e7c90 | vec2_normaliza | 0 |
| 7ebb60 | vec3_limita_50 | 0 |
| 7e8530 | vec3_reflete | 0 |
| 3aa220 | quat_mul | 0 |
| 18c7b0 | quat_rotaciona_vec3 | 0 |
| 5ad180 | quat_velocidade_angular | 0 |
| 18b8f0 | quat_interpola_curto | 0 |
| 834da0 | vec3_id_igual | 0 (≈1,23 M cases with return 1 per seed) |

Negative control (temporary copy with `50.000004f` in `vec3_limita_50` and the sum reassociated in
`quat_rotaciona_vec3`): the runner reported 140.589 and 41.820 differences.

`ctest`: 10/10 without failure; 3 skipped (`crc32/hash/math_vs_original`, without `D3_EXE`/Unicorn).

## Fidelity notes
- `angulo_normaliza_0_2pi` (and the same section in `atan2` and `angulo_diferenca`): NaN or `a < -16pi`
  enters as `-16pi`, so the output is a number, not NaN.
- `atan2_0_2pi`: `|x| <= 1e-6` or NaN `x` returns `pi/2` if `y > 0`, otherwise `3pi/2`, without normalizing.
- `aproxima_valor` and `vec3_reflete`: I kept the ignored 1st argument, so the signature matches the original.
- `vec3_id_igual`: NaN counts as equal.

## Risks
- The proof holds for g++ on Linux. On MSVC (DLL) the NaN operand order may change; the in-game compare
  mode is missing.
- There is no detour/glue on the Windows side (out of scope).
- `work/` is in `.gitignore`: this report does not go into the commit and disappears if the worktree is cleaned.

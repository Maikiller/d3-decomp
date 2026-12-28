# Phase 3 TXT-1 — result

Working draft, no commit. Exe `D3_280_x64.exe` (sha256 753d5f79…, per the scope; I did not recompute it).

## Scoreboard
- **[PROOF]** 20/20 of LOTE1 + `b1c7c0` (helper of `b1c970`) implemented. **None skipped**: none calls
  malloc/lock nor uses a writable global; `10ef30`/`10f070` only use the import `strncmp` (IAT `0x140fc2630`, stub in the runner).
- **[PROOF]** `txta_runner`: 400.000 cases per function, seeds 1, 0x5eed and 987654321: 8.400.000 cases per seed,
  **0 differences** (return + whole 4 KiB arena).
- **[PROOF]** Sensitivity: 3 defects injected into a copy (decodifica, hex_codifica, str_str_n) were flagged.
- **[PROOF]** Full build (clang, Linux) without error/warning in the filter; `ctest` 7 passed, 3 skipped (`*_vs_original`,
  Unicorn/D3_EXE missing in the default python). MSVC not compiled.

## Files
`include/d3priv/txt_a.hpp`, `src/portable/txt_a.cpp`, `tools/txta_runner.cpp`, `CMakeLists.txt`.

```
cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release && cmake --build <build> --target txta_runner
<build>/txta_runner D3_280_x64.exe 400000 --seed 1   # 0x5eed, 987654321
```

## Behaviors that differ from what was expected / from the CSV ([PROOF], assembly; ported faithfully)
- `utf8_codifica` (10f100) with cp > 0x7FFFFFFF writes **2 bytes `FF BD`**, not the U+FFFD in 3 bytes.
- `utf8_para_utf16` (10f910) **does not validate continuation bytes**: sums `(acc<<6)+byte` and subtracts the offset.
  Return of a truncated sequence is `-comprimento_do_lider`. `C0 80` becomes 0 and ends as a terminator.
- `utf8_para_utf16`: on NUL, `usados_src` does not count the NUL and `usados_dst` does. Same for `utf16_para_utf8`.
  `utf16_tam_em_utf8` **counts** the NUL in `consumidas`.
- `utf16_para_utf8` returns the length of the character that did not fit (1..4), not the total that was missing.
- `str_copy_n`/`str_cat_n`/`hex_codifica`: `dst + cap - 1` wraps around with a huge cap (copy writes only the NUL; cat returns 0).
- `str_str_n`: `n - len + 1` with wrap (n = INT64_MIN becomes positive).
- `hex_parse_u32`: n < 0 returns true with 0; an invalid character adds 0xFFFFFFFF.

## Test limits
- `i32/i64/u32/u64_para_texto`, `log2`: sampled domain (specials + random), not exhaustive.
- Not tested (the original would crash): NULL pointer where it does not check; huge `n` with huge `cap` in `hex_codifica`.
- `utf8_para_utf16`/`utf16_para_utf8` with cap up to 450 units / 900 bytes.
- Aliasing generated only in `str_copy_n`, `str_cat_n` and `hex_codifica`.
- **[ASSUMPTION]** Names and semantics of the functions.

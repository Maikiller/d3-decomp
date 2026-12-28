# TXT-3 — formatter / writer / text conversion

Files: `include/d3priv/txt_c.hpp`, `src/portable/txt_c.cpp`, `tools/txtc_runner.cpp`, `CMakeLists.txt`.
Working draft, no commit. `work/` is in `.gitignore`: this file only exists in the worktree.

## Result [PROOF]
- 24 functions, 400.000 cases per function, seeds 1, 7 and 12345 (9,6M per seed): **0 differences** (return + 4 KiB arena).
- Sensitivity: 8 defects injected into a copy were all flagged.
- Full build (Linux) without error; `ctest` 7 passed, 3 skipped (`*_vs_original`). MSVC not compiled.

    cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release && cmake --build <build> --target txtc_runner -j8
    <build>/txtc_runner D3_280_x64.exe 400000 --seed 1     # idem 7 e 12345

The runner fills in the IAT of `strchr`, `strstr`, `memmove` and `memcpy`.

## Implemented
| address (0x140…) | function |
|---|---|
| b75280 / b75380 | fmt_copia_literal / escritor_anexa |
| b753d0 / b754e0 | fmt_arg_int / fmt_arg_str |
| b75f30 / b75f60 / b75ff0 | bytes_inverte / u64_para_dec / u64_para_hex |
| c1b980 | escritor_int_zeros |
| c1bfc0 / c1ba60 | tempo_epoch_para_calendario / fmt_data_hora (c1b940 goes inside) |
| 110720 | utf8_abrevia_meio |
| 110b10 / 1101b0 / 110980 | fmt_troca_cifrao / fmt_ll_para_i64 / fmt_le_especificador |
| 1892b0 | float_texto_apara_zeros |
| c1d950 | str_copia_ou_null |
| b19dd0 / b1afb0 | surrogate_junta / json_escape_unicode |
| c6e160 / c6e060 | u32_para_dec_limitado / oid_para_texto |
| ca6d90 / ca6c30 / ca6bd0 / ca7050 | latin1_para_utf8 / utf8_copia_chars_inteiros / utf8_anexa / str_maiuscula_ascii |

## Dedup
- Reused from txt_a: `str_len`, `str_copy_n`, `utf8_valida_conta`, `utf8_tam_char`, `hex_parse_u32`.
- Already in txt_a/b and not redone: LOTE1 (includes `u32/u64/i32/i64_para_texto`, `hex_codifica`),
  paths, str/chr variants, `str_cat_cap(_n)`, `str_token`, integer parse, `digito_base36`, `str_igual(_n)`.

## Skipped
- Float parse (`b1c4f0` strtod, `c1c2e0` strtof, `189150` atof): CRT/locale.
- `1102a0`, `110d60` (vsprintf / indirect call); locale/Win32/malloc family of the CSV.
- Outside the batch due to size (future candidates): `ca6b80..ca6fa0` (remaining), `view_*`, comparators,
  `ipv4_parse`, `der_le_tlv`.

## Corrections to the CSV / reproduced quirks
- `str_copia_ou_null`: tests `cap == 0`, **not** null `dst` (null dst with cap>0 crashes). `b7b5f0` is
  mempcpy (returns the end), so the NUL comes out in the right place.
- `fmt_copia_literal`: exhausted format appends `"; "`; accepted specifiers `sdxf`.
- `fmt_arg_int`: `%s` with null `s` falls to decimal; decides by the byte before `fmt`.
- `fmt_data_hora`: `%q` is microseconds with 6 digits; unknown specifier disappears; returns the
  total length; with truncation the NUL goes at `cap-1`.
- `tempo_epoch_para_calendario`: `dia_semana` may come out negative (dates before 1969-12-28).
- `fmt_le_especificador`: `D O U` and `P` are also accepted; `a/A` are not; the accumulated number does not reset at `$`.
- `escritor_int_zeros`: negative comes out with bytes below `'0'`.
- `utf8_abrevia_meio`: in the long branch `cap` is ignored.
- `oid_para_texto`: returns 0 if an arc exceeds 32 bits (without NUL).

## Known divergence (outside the differential)
- `fmt_data_hora` `%a %A %b %B` with **negative** `dia_semana`/`mes`: the original reads a pointer before the
  table (garbage/crash); the ported one writes `XXX`. The generators only use values >= 0 in these two fields.

## Test limits
- `fmt_data_hora`: format up to ~14 pieces, cap < 900.
- Strings up to ~300 bytes; not tested: null pointer where the original does not check, `str_copia_ou_null` with
  overlap, `latin1_para_utf8` with aliasing.
- [ASSUMPTION] Names and semantics of the functions.

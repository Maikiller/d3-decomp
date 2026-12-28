# Phase 3 TXT-4: result

26 new pure functions in `include/d3priv/txt_d.hpp` + `src/portable/txt_d.cpp`, differential in `tools/txtd_runner.cpp`.
Binary: `D3_280_x64.exe`. Assembly read by objdump (the static analysis was not used).

## [PROOF] Result
- `txtd_runner <exe> 300000 --seed {1,2,3,0xdeadbeef}`: 7.800.000 cases per seed, 0 differences.
  Compares return + 4096 B arena.
- Mutants: 1 per function, 26/26 flagged (mutation in a separate copy, seed 1).
- Full build without error; `ctest` 10/10 pass, 3 skipped (`*_vs_original`, unrelated to text).

## Implemented (addresses without the 0x140 prefix)
| Group | Functions |
|---|---|
| view (3) | `175c80` view_compara, `175c50` view_menor, `175cd0` view_acha |
| tables (2) | `189990` array_min_max, `177b90` faixa_busca |
| cache names (2) | `bfd650` nome_e_lru_hex16, `c01ff0` nome_e_idx_hex10 |
| ca6xxx (8) | `ca6b80` `ca6e70` `ca6c00` `ca6e90` `ca6e10` `ca6ed0` `ca6f50` `ca6fa0` |
| object (1) | `3e0300` obj_str_compara |
| comparators (10) | `41d970` `830fa0` `1d8340` `d5e3e0` `dcdc70` `de05f0` `db5d20` `d88920` `da2990` `191b40` |

## [PROOF] Where `txt-puras.csv` is wrong or incomplete
- `view_acha`: the order is `(s, n, agulha, de, m)`, not `(s, n, de, agulha, m)`.
- `view_compara` is `(a, na, de, n, b, nb)`, like `string_view::compare(de, n, b)`.
- `cmp_f32` and `cmp_ptr_f32` sort **descending**; NaN gives 0.
- `nome_e_idx_hex10`: accepts `.idx` and `._idx` (the latter writes `*temp=1`). There is no "tempfile" branch.

## Skipped
| Function | Reason |
|---|---|
| `c67520` ipv4_parse | [ASSUMPTION] third-party library (curl type); the scope asks to confirm first |
| `c6e1e0` der_le_tlv | [ASSUMPTION] X.509 library, recursive, with an unpinned `Elem` struct |

The "estado" classes of the csv (locale, global, malloc, IO) remain out. All the rest marked `pura` was already
in `txt_a/b/c.hpp` or cited by address in `src/include/tools/tests/config` (verified by grep).

## Limits of the tested domain
- `view_compara`: `de` goes only up to `na+3` (the original does not validate `de <= na`).
- `view_acha`: huge `m` only with `de=0` (otherwise `de+m` wraps around and the original reads without limit).
- The IAT `memcmp` is a stub that returns -1/0/1. [ASSUMPTION] The exe's CRT does the same. If another returns
  another magnitude, `view_compara` diverges in the value (not in the sign).
- `str_len_b`, `str_str_b`, `str_rchr_b`: lengths up to ~300 (the original truncates to 32 bits).
- The names and layouts (`View`, `ItemValor`, 0x230 B table) are [ASSUMPTION].

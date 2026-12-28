# Phase 3, mini front (0x360000-0x36ffff, "minimap")

Binary `D3_280_x64.exe`. Addresses without the `0x140` prefix. Names and semantics are an **[ASSUMPTION]**.

## Result
**10 new pure functions, all with 0 differences** on seeds 1, 2 and 0x5eed1234, 450000 cases per function and per seed.
None skipped. 10 mutants (one per function), 10 flagged (`mini_runner <exe> --mutantes`).

| addr | name | signature | diffs (3 seeds) |
|---|---|---|---|
| `361110` | `grade_fracao_ff` | `float(const void* g)` | 0 |
| `3617e0` | `grade_celula_marcada` | `i32(const float* pos, const void* g)` | 0 |
| `361ad0` | `mapa_zera_c90` | `void(void* m)` | 0 |
| `361af0` | `mapa_reinicia_cac` | `void(void* m)` | 0 |
| `361b70` | `mapa_objeto_aceito` | `i32(const void* obj, const void* def)` | 0 |
| `363860` | `mapa_estado_constroi` | `void*(void* o)` | 0 |
| `3646e0` | `lista_busca_por_id` | `void*(const void* c, u32 id)` | 0 |
| `364bf0` | `marcador_modo1` | `void(void* o, u32 a, u32 b)` | 0 |
| `364c00` | `marcador_modo2` | `void(void* o, u32 a)` | 0 |
| `364c10` | `lista_tem_item_valido` | `i32(const void* c)` | 0 |

- `3617e0` reuses `mundo_para_celula` (`362a30`, rnd_b).
- `361b70` incorporates the callees `73a830`, `737a20`, `73d040`, `73c620`, `73cdf0` (outside the range) as internal
  code, without exporting.

## Survey of the range
- 265 functions with an entry in Ghidra; 15 pure by the direct call closure; 250 impure (most because of
  `.data` in callees).
- 5 of the 15 were already ported: `361070`, `3616f0`, `3628f0` (util_a), `362a30`, `362ac0` (rnd_b).
- The cookie is `0x141415000`, checked at `c70de0`; references to it do not count as impurity.
- Own closure (capstone); jumps through a register were not validated.

## Limits
- The struct layouts come from the assembly; in the tests only the fields read have directed values.
- The `grade_*` generators use grids of up to 30x30; indices with 32-bit wrap are not exercised.
- `364c10`: lists of up to 3 nodes, 5 groups and 2 items; `3646e0`: up to 8 nodes.

## Reproduce
```
cmake -S . -B bld3b && cmake --build bld3b --target mini_runner
./bld3b/mini_runner D3_280_x64.exe --seed 1
```

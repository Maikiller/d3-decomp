# Phase 3 PURAS-CORE batches 3 and 4: color/curve and UI state (`51xxxx–59xxxx`)

Binary `D3_280_x64.exe`. Addresses without the `0x140` prefix. Everything ported from the assembly.

## Result
**[PROOF]** 152 of 152 functions with 0 differences on seeds 1, 2 and 0x5eed1234:
- `cor_a` (38): color, particle, meter, movement with braking, per-instance collision, sound/reverb.
- `ui_a` (114): event filters, state with change mask, keys/hash, collections, `0x14` pool, constructors.

These are 135 of the 154 candidates of the region and 17 helpers called by them. 152 mutants (one per function), 152 flagged.
Each function runs 450.000 cases per seed; those that touch large blocks (512-byte names, constructors,
event filters) run 112.500.

Names and semantics are an **[ASSUMPTION]**; signature, layout and read/write order come from the assembly.

## Skipped (19)
- Callback by indirect `jmp`: `51caf0 552360 552390 552400 56a5c0 56a630 56a680 56a6f0 56a740 56a8a0 574750 580cd0`.
- Library: protobuf (`520d70 526110 569c90 56e940`), STL iostream (`538260 5383a0`), `FMOD_ErrorString` (`5923c0`).

## Findings
- 19 UI event filters are the same function with another type: they became a table (`kFiltrosEventoUi`).
- `523c50` (`estado_alvo`): when there is a target, the original writes 4 uninitialized stack bytes into `out+0xc`. Ours
  does not write; the runner removes that word from the comparison.
- `52c090`–`52c110`: fifth pool of the same format as the four of batch 1; the template went to `core_pool.hpp`.
- `59d490` compares with `ucomiss` without testing parity: NaN counts as equal to zero.
- `582680` reads the first `u32` of the `0x28`-byte element; the other functions of the group read the `0x80` table.

## Limits (domain not tested)
- Constructors write exe vtable addresses as constants; they serve for comparing, not for calling.
- Hash tables: number of buckets a power of 2 (up to 8). Pool: capacity >= 1 and ids consistent with the index.
- `powf`, `cosf` and `log10f` are from the Linux libm on both sides; the Windows CRT may give a different last bit.
- NaN with different bits is only tolerated in float output (`nan_only`; maximum 1,6%, in `colisao_atualiza`).

## Reproduce
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target cor_a_runner ui_a_runner
build/cor_a_runner D3_280_x64.exe --seed 1 --jobs 14
build/ui_a_runner  D3_280_x64.exe --seed 1 --jobs 14
```

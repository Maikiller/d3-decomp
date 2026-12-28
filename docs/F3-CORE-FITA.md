# Phase 3 PURAS-CORE batch 2: ribbon, tables and hash (`5dxxxx`)

Binary `D3_280_x64.exe`. Addresses without the `0x140` prefix. Everything ported from the assembly.

## Result
**[PROOF]** 27 of 27 functions with 0 differences on seeds 1, 2 and 0x5eed1234 (450.000 cases per function and seed).
These are 22 of the 33 candidates of the region and 5 helpers called by them. 27 mutants (one per function), 27 flagged.

Names and semantics are an **[ASSUMPTION]**; signature, layout and read/write order come from the assembly.

## Skipped (11)
`5dc4f0 5df8c0 5df9c0 5dfac0 5dfb00 5dfb50 5dfba0 5dfcb0 5dfd20 5dfe90 5dff00`: they end in a `jmp` to a
pointer read from memory or argument (callback). The direct call closure did not mark them as impure,
because the indirect `jmp` looked like a jump table.

## Limits (domain not tested)
- `evento_indice` (`5dad10`): the original does not terminate if the code does not exist; ours returns -1 in that case. The runner
  only tests existing codes and compares the row position, not the pointer.
- NaN with different bits is only tolerated in float output (`nan_only`; maximum 3,1%, in `fita_segue_anexos`).

## Reproduce
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target fita_a_runner
build/fita_a_runner D3_280_x64.exe --seed 1 --jobs 14
```

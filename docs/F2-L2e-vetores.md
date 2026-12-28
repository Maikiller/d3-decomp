# Phase 2 L2e: 5 vector clones of slot +0x108

Exe `D3_280_x64.exe` (sha256 `753d5f79…`), static analysis. **[PROOF]** = pseudocode, assembly or execution. **[ASSUMPTION]** = inference.

## Result: 0 DIFFERENCES

| seed | total (includes the revalidation of the aggregates) |
|---|---|
| 7 | 3150000 cases, 0 differences |
| 12345 | 3150000 cases, 0 differences |

Compared per case: return, stream, whole `out`, arena region and log count. `outro` = return 1 (end of buffer).

| function | round | seed | cases | diffs | ret0 | ret2 | other |
|---|---|---|---|---|---|---|---|
| `dt_ivector2d` | real | 7 | 200000 | 0 | 146530 | 0 | 53470 |
| `dt_ivector2d` | real | 12345 | 200000 | 0 | 146404 | 0 | 53596 |
| `dt_ivector2d` | mutated components | 7 | 100000 | 0 | 44928 | 37705 | 17367 |
| `dt_ivector2d` | mutated components | 12345 | 100000 | 0 | 45094 | 37893 | 17013 |
| `dt_ivector2d` | inverted branch | 7 | 100000 | 0 | 61317 | 20560 | 18123 |
| `dt_ivector2d` | inverted branch | 12345 | 100000 | 0 | 61270 | 20179 | 18551 |
| `dt_vector2d` | real | 7 | 200000 | 0 | 146318 | 0 | 53682 |
| `dt_vector2d` | real | 12345 | 200000 | 0 | 146080 | 0 | 53920 |
| `dt_vector2d` | mutated components | 7 | 100000 | 0 | 61194 | 20325 | 18481 |
| `dt_vector2d` | mutated components | 12345 | 100000 | 0 | 61161 | 20434 | 18405 |
| `dt_vector2d` | inverted branch | 7 | 100000 | 0 | 44964 | 37875 | 17161 |
| `dt_vector2d` | inverted branch | 12345 | 100000 | 0 | 44862 | 37670 | 17468 |
| `dt_vector3d` | real | 7 | 200000 | 0 | 137759 | 0 | 62241 |
| `dt_vector3d` | real | 12345 | 200000 | 0 | 138061 | 0 | 61939 |
| `dt_vector3d` | mutated components | 7 | 100000 | 0 | 48973 | 27396 | 23631 |
| `dt_vector3d` | mutated components | 12345 | 100000 | 0 | 48773 | 27248 | 23979 |
| `dt_vector3d` | inverted branch | 7 | 100000 | 0 | 31609 | 47073 | 21318 |
| `dt_vector3d` | inverted branch | 12345 | 100000 | 0 | 31529 | 47393 | 21078 |
| `dt_vector4d` | real | 7 | 200000 | 0 | 134706 | 0 | 65294 |
| `dt_vector4d` | real | 12345 | 200000 | 0 | 134783 | 0 | 65217 |
| `dt_vector4d` | mutated components | 7 | 100000 | 0 | 40757 | 33280 | 25963 |
| `dt_vector4d` | mutated components | 12345 | 100000 | 0 | 40549 | 33248 | 26203 |
| `dt_vector4d` | inverted branch | 7 | 100000 | 0 | 23378 | 53759 | 22863 |
| `dt_vector4d` | inverted branch | 12345 | 100000 | 0 | 23207 | 53622 | 23171 |
| `dt_rgbacolor` | real | 7 | 200000 | 0 | 134685 | 0 | 65315 |
| `dt_rgbacolor` | real | 12345 | 200000 | 0 | 134226 | 0 | 65774 |
| `dt_rgbacolor` | mutated components | 7 | 100000 | 0 | 40720 | 33443 | 25837 |
| `dt_rgbacolor` | mutated components | 12345 | 100000 | 0 | 40401 | 33194 | 26405 |

## What the binary does [PROOF]

| function | real instance | comp. | real branch | write to `out` |
|---|---|---|---|---|
| `185c80` IVECTOR2D | `0x1413e0860` | 2 | int (`14146e280`) | +0, +4 |
| `186020` VECTOR2D | `0x1413e0898` | 2 | float (`14146e290`) | +0, +4 |
| `186480` VECTOR3D | `0x1413e08d0` | 3 | float (`14146e2a0`) | +0, +4, +8 |
| `1869c0` VECTOR4D | `0x1413e0908` | 4 | float (`14146e2b0`) | +0, +4, +8, +C |
| `188070` RGBACOLORVALUE | `0x14146f190` | 4 | always float, no global | +C, +0, +4, +8 |

- Component i = `self->campos + i*0xC0`. Reads all of them, even after an error; returns the 1st error in read order. The `d` argument is ignored.
- Int x float: `global == [0x1413e03b8]` (float descriptor) selects `1889a0`; otherwise `188b80`. Compared on each call.
- Real component descriptors: `bits=32`, `flags=0x1` (no MinMax, no half).

## Divergence from the briefing

The briefing says "calls the `+0x108` of the component type". **The binary does not do that**: there is a direct `CALL` to `0x1401889a0` / `0x140188b80` (assembly of `185c80` and `188070` [PROOF]; pseudocode in the other three). I implemented it as the binary does: direct calls to `bits_ler_float` / `bits_ler_int_minmax`.

## Implementation

- `d3priv::GlobaisVetor g_vetor`: pointers to the 5 globals of the exe. **The host needs to fill them in before calling** (nulls = crash). The runner points to the image; a future hook in the DLL will have to do the same (base + RVA).
- `tools/desc_runner.cpp`: 5 thunks in `nossas()` (slot `+0x108` of the classes points to ours in the "ours" round and is restored) and `roda_vetores`.

## Coverage of the rounds

- **real:** instance and descriptors built by the exe's initializers. Since there is no MinMax, only ok or end of buffer happen.
- **mutated components:** copy of the descriptor with `bits` 0..32, random MinMax/half and NaN/inf limits; covers return 2 and the order of errors.
- **inverted branch:** swaps the global (for both sides) and restores, exercising the other branch.
- **Runner sensitivity** (N=2000, copy in `/tmp`): swapped RGBA order = 1835 diffs; "returns the last error" = 304 diffs, **only** in the mutated/inverted rounds.

## Limits

- Each vector one has a single real target (its own instance): the cases vary stream, position and initial content of `out`.
- That no other code rewrites the globals `14146e280..e2b0` in game is an [ASSUMPTION]; the xrefs of `e280` and `e2b0` show only the initializer and apparent reads (I did not audit each one). Our version reads the global on every call, like the original.
- DLL build on MSVC not tested (Linux only).

## Reproduce

```
g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno -Iinclude tools/desc_runner.cpp src/portable/bits.cpp -o /tmp/desc_runner
/tmp/desc_runner D3_280_x64.exe work/ref/func-nomeadas-tab.csv 200000 --seed 7
/tmp/desc_runner <mesmos args> --seed 12345
```

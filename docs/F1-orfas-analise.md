# Reference orphans — what they are (4.163)

23/12/2026. Orphans = `work/ref/sem-chamador.txt` (21.747) minus `docs/data/f1-ref-ancoradas.csv` (17.584) = **4.163**.

## Result

- Almost nothing is junk or "computed jump". Most have a reference that the REF track did not see.
- **55% are C++ unwind funclets** (FH4). They are not a separate decomp target.
- **~1.300 (31%) are real code with a reference** (destructors, callbacks, tail calls). These are the candidates to decompile.
- **412 (10%) are stubs of the NVAPI static library** without a reference. It is a third-party library: do not decompile.

## Method

- Classification done over **all 4.163** (direct reading of the exe + capstone), not just the sample.
- References searched: `call`/`jmp`/`jcc`/`lea` in the code (including blocks outside the catalog), DWORD RVA and QWORD VA without requiring alignment, `.pdata` and FH4 EH tables.
- Random sample of 150 (seed 20261223): `orfas-amostra.csv`. REA `xrefs` (static analysis) queried on the 150 (3 timed out on the 1st attempt and answered on the 2nd).

## Categories

Letters from the briefing. (e) = has a reference that the REF track did not count.

| Cat. | Subtype | Total | % | Sample (150) | Degree |
|---|---|---:|---:|---:|---|
| a | valid prologue, no reference | 446 | 10,7 | 21 | proof of absence only for the types searched |
| b | junk / data as code | 0 | 0 | 0 | all decode entirely and end in ret/jmp/call |
| c | unwind funclet (FH4) | 2.291 | 55,0 | 80 | proof: RVA in the UnwindMap |
| c | continuation (`jcc` target of another function) | 41 | 1,0 | 2 | strong |
| d | minimal stub (<=32 B) without reference | 2 | 0,0 | 0 | proof |
| e | thunk target outside the catalog, thunk referenced | 678 | 16,3 | 25 | proof of the reference, not of execution |
| e | `jmp`/`call` target of a funclet (destructor) | 433 | 10,4 | 13 | 408 via FH4 funclet (proof); 25 by funclet shape (assumption) |
| e | tail call from a function with a caller/anchor | 182 | 4,4 | 6 | proof |
| e | `jmp`/`call` only from a loose block without reference | 55 | 1,3 | 3 | undetermined |
| e | pointer in .rdata/.data or uncounted `lea` | 35 | 0,8 | 0 | weak, may be a byte coincidence |

Of the 4.163, 4.098 have their own `.pdata` entry and 4.159 are 16-aligned. None is in the middle of another `.pdata` entry.

## Pattern by range

| Range | Functions in catalog | Orphans | % of range | What predominates |
|---|---:|---:|---:|---|
| 0x140001000–0x1400fffff | 2.057 | 446 | 21,7 | NVAPI stubs (412 without ref) |
| 0x140100000–0x1402fffff | 8.314 | 359 | 4,3 | (e) 227, funclets 132 |
| 0x140300000–0x1406fffff | 13.820 | 732 | 5,3 | (e) 590 |
| 0x140700000–0x1409fffff | 14.398 | 159 | 1,1 | (e) 89, funclets 70 |
| 0x140a00000–0x140cfffff | 10.135 | 269 | 2,7 | (e) 208 |
| 0x140d00000–0x140f2ffff | 6.990 | 331 | 4,7 | (e) 214 |
| 0x140f30000–end of .text | 3.966 | 1.867 | 47,1 | funclets 1.846 |

There are two concentrations: the end edge of `.text` (funclet region) and the start (NVAPI). The middle has 1–5%.

## The NVAPI stubs

- **Proof:** pseudocode of `0x140013ee0` and `0x140014bd0`: pointer resolved on demand by a 32-bit ID (`(*DAT_14185e458)(id)`), cached in a global, returns -3 if absent. There are 412 orphans with 412 distinct IDs. The exe contains the strings `nvapi64.dll` and `nvapi_QueryInterface`.
- **Strong assumption:** they are the statically linked `nvapi64.lib` (-3 = `NVAPI_NO_IMPLEMENTATION`). I did not check the IDs against the SDK.
- At the start of `.text` there are 469 wrappers of this shape; only 23 are not orphans.

## How much is live code

| Group | Count | Decompile? |
|---|---:|---|
| Tail call, destructors via funclet, referenced thunk target | ~1.293 (31%) | yes |
| Funclets + continuations | 2.332 (56%) | not separately: they come out together with the parent function (destructor/`try` in C++) |
| NVAPI without reference | 412 (10%) | no (use the SDK) |
| Undetermined (34 without ref outside the start, 55, 35, 2 stubs) | ~126 (3%) | decide later |

- **Estimate: ~1.300 to decompile** (range 1.270–1.420, depending on the undetermined ones).
- "Live" here means that a static reference exists. It does not prove it runs. Many destructors only run on an exception path.
- Thunks: 609 of the 677 distinct ones (678 orphans) are loaded by `lea` in a catalog function that is not an orphan. The `lea` search is by byte pattern.
- 62 funclets have a parent function that is also an orphan.
- "Computed jump" did not appear as a necessary explanation, but it cannot be ruled out for the undetermined ones (an encrypted pointer or one computed at runtime is not statically visible).

## Why the REF track did not see them (suggested actions, not done)

1. **Incomplete catalog:** funclets and thunks outside `ghidra.txt` generate no xref. Create these functions and re-export.
2. **FH4 funclets:** the RVAs are unaligned in `.rdata`. Reading the UnwindMap (parser described above) marks the 2.291 as children of the parent function.
3. **`tools/f1_ref_integra.py`:** `util()` accepts only `lea`/`data`; `call`/`jmp` edges do not anchor, although `F1-REF-arestas.md` cites 708 tail calls among the anchored ones. Check.
4. Treat the NVAPI block as a third-party library in the map.

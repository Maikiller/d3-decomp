# Phase 1 — Reference edges (track closeout)

23/12/2026. Lever suggested by M1: functions without a direct caller may have their address stored in a TABLE
(.rdata/.data) or loaded by `LEA` in code (callback). Run in parallel, ~45 min.

## Main result
Of the **21.747** functions without a caller (direct+indirect), **17.584 (80%) become ANCHORED** by a reference edge:
- pointer table (data): 13.817
- `lea`/callback in code: 4.228
- _(separately: 708 functions have only a `jmp` tail call — a real edge the direct graph did not have, but NOT counted in "anchored", which requires lea/data/table)_

**4.163 true orphans** remain (no reference known to Ghidra). Integrator: `tools/f1_ref_integra.py`.
Per-function detail in `docs/data/f1-ref-ancoradas.csv`; summary in `docs/F1-REF-resumo.md`.

## How it was obtained (workers)
- **xrefs (refa–refd):** Ghidra `xrefs` for each function without a caller, classifying call/lea/data. `.pdata` discarded (unwind noise).
- **absolute datascan (refscan):** QWORDs in .rdata/.data that hit a function start → 14.069 functions in tables (32.735 entries); vtables by RTTI (GFXD3D11, GFX, BnetParty…).
- **RVA datascan (refscan2):** RVA DWORDs (base+RVA in .text) → +7.459 functions; union = 19.953.
- **nomeia-tab:** named 3.523 functions from the tables. Finding: the large tables without RTTI at the start of .rdata are
  **C++ static initializers** (protobuf fields 686, `atexit_*` 735, CPUID kernels 72, libcurl 22),
  not game dispatch. Detail in `docs/F1-REF-tabelas-nomeadas.md` and `docs/data/f1-ref-func-nomeadas-tab.csv`.

## Critical finding for the next track
**The Ghidra catalog is INCOMPLETE.** refscan2 saw ~9.925 funclet targets (9.922 16-aligned) and nomeia-tab 472
table addresses that are NOT a function start in `ghidra.txt`. Reanalyzing/expanding the catalog (creating these functions)
should unlock a good part of the 4.163 orphans and of the "unknown". It is the pending task with the highest return in Phase 1.

## Proof vs hypothesis
- **Proof:** Ghidra xref; QWORD/RVA that falls exactly on a function start; name read from a static string in the descriptor.
- **Hypothesis:** being in a table proves that the address is stored, not that the function runs; the semantics of `kern_*`/FMOD is an assumption.
- **Outside the scan:** tables in .text and _RDATA, unaligned pointers — may anchor more.

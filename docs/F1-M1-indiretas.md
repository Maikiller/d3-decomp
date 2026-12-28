# Phase 1 / M1 — Indirect calls (23/12) — NEGATIVE RESULT

Tool: `tools/f1_indiretas.py`. Output: `docs/data/f1-m1-chamadas-indiretas.tsv`.

## Measured
- 27.229 indirect calls in the code; 2.047 edges resolved (1.502 source functions).
- **801 NEW edges** (absent from chamadas.tsv), 506 sources, 328 targets — 786 by vtable, 15 by pointer.
- Reach (hide half of FMOD+protobuf and propagate): direct 14,2% → with vtable 15,1%. **+0,9 points.**

## Why it is NOT worth it for the real map
322 of the 328 new targets already have direct evidence. A virtual method is already classified by RTTI; the vtable edge only
helps the test (which hides that classification). Hypotheses in the map remain 6.007, same bytes. Conclusion: the indirect
graph does not reduce the "unknown".

## Technical notes
- `resolve_native_call_targets` only passes on what Ghidra already has; `inspect_native_dispatch_metadata` is for ObjC/Swift (unreadable here).
  The M1 track added a static resolver with capstone over the bytes (1.805 sites, ~6,6%).
- Vtable edges are CANDIDATES (a subclass may override at runtime); 3 checked by sample, precision not measured.

## Suggested next lever (not tested)
12.475 functions with no direct evidence and no direct caller. Measure which have their address stored in a table or loaded
by `lea` (callbacks/registration tables) and use it as a REFERENCE EDGE — this is what M3a/M3b explored in specific tables.

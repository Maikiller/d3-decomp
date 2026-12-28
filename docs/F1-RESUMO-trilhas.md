# Phase 1 — Summary of the enrichment tracks (23/12/2026)

Run in parallel, in several static analysis tracks.
Map starting point (docs/F1-mapa.md): 59.680 functions, **41.378 "unknown"**.

## What each track yielded

| Track | Who | Delivery | Reduces "unknown" (strong) | Hypothesis |
|---|---|---|---:|---:|
| M3a | — | 1.324 UI actions (0x140035190) + id globals | 0 functions* | — |
| M3b | — | messages: opcode→type (242 types, 557/560 opcodes), recv/send dispatcher | **217** | +36 |
| M2 | — | runtime/library signatures (CASC/curl/CRT/zlib/bzip2/FMOD/PCRE) | **288** | +5.267 |
| M1 | — | indirect graph (vtable/pointer) | **0 (negative)** | — |
| M4 | — | 12 subsystem groups + Phase 3 order | groups | — |

*M3a names 1.324 data GLOBALS (not functions); reference value (UI vocabulary), does not cut the functions "unknown".

## Honest reading
- **Solid (strong) reduction of the functions "unknown": ~505** (217 M3b + 288 M2). With the medium hypotheses (M2 graph/neighborhood + M3b) it would be up to ~5.800, but MEDIUM is a chained hypothesis — do not integrate as confirmed without rechecking.
- **M1 was negative and that is information:** indirect edges do not reduce the map (targets already known; virtual already comes from RTTI). It closes the "the pointer calls are missing" question.
- **M4** gives the Phase 3 attack order: data-serialization → memory → movement → maps → patch → items → render → animation → network → UI (the first 3 are checkable in the native runner).

## Next lever (suggested, not tested)
12.475 functions with no direct evidence AND no direct caller. Measure which have their address stored in a table or loaded by
`lea` (callbacks/registration tables) and use it as a REFERENCE EDGE — this is what M3a/M3b proved to work in specific tables.
This is the track with the highest expected return to close Phase 1.

## Pending items before closing Phase 1 (Option 1 bar, complete map)
- Recheck the 5.267 MEDIUM hypotheses of M2 (sample) before counting them as library.
- M3b: 325 receive cases outside the Ghidra catalog (the jump table was not followed) and 16 duplicate names to disambiguate.
- Run the reference-edge lever on the 12.475 without a caller.

---
## Update 23/12 (evening) — reference-edge track + verification
- **Reference edges:** 17.584/21.747 (80%) of those without a caller ANCHORED (table 13.817 + lea 4.228 + tail-call 708); 4.163 orphans. See docs/F1-REF-arestas.md.
- **nomeia-tab:** 3.523 functions named; large tables without RTTI = C++ static initializers (not dispatch).
- **M2-verify:** M2 MEDIUM hypotheses have 81% precision. Reprocess "D3 protos" (29%) and CRT(MS) (70%). See docs/F1-M2-verify.md.
- **Map fix:** OnlineService:: stopped being false protobuf → +628 game functions recovered (generated confirmed 8313→7687, game hypothesis 1767→2395).
- **M3b-fixups:** 325 recv "handlers" are dispatcher case blocks (not functions); 16 duplicate names resolved. See docs/F1-M3b-fixups.md.
- **CRITICAL to close F1:** Ghidra catalog incomplete (~9.925 funclets + 472 table targets without a defined function) → next track = reanalyze/expand the catalog.

# Phase 1 / M2 — Runtime/library signatures (23/12)

Takes out of "unknown" the functions that are C runtime/library (without RTTI). Tool: `tools/f1_assinaturas.py` (needs capstone).
Data: `docs/data/f1-m2-assinaturas-runtime.csv` (5.555 addresses, all "unknown" in the map).

## Result
5.555 classified — **288 HIGH confidence**, 5.267 MEDIUM (hypothesis). Sources of high: 134 import thunks, 104 internal strings, 50 Ghidra names. Of medium: 3.284 by call graph, 1.919 by address neighborhood.

| Library | High | Total |
|---|---:|---:|
| CASC/TACT | 60 | 553 | 
| curl | 32 | 441 |
| CRT (MS) | 108 | 178 |
| zlib | 12 | 52 |
| bzip2 | 10 | 42 |
| Windows API thunks | 54 | 54 |
| FMOD | 0 | 901 |
| D3 protos / bgs-sdk (generated) | 0 | ~3.000 |

Measured error (half hidden): neighborhood 99,2%, graph 97,1% — OPTIMISTIC (only already proven functions).

## Caveats — treat MEDIUM as hypothesis
- The graph chains hypothesis upon hypothesis and does not see indirect calls; it is most of the medium ones.
- Already fixed: CRT inflated to 1.385 (a lot of game stuff) → 178; CRT/STL no longer propagate by graph.
- CASC at 0x14071xxxx: NGDP strings in the game range — may be D3 code that uses the lib; check before excluding.
- "generated"/bgs-sdk (≈3.000) is not C runtime — it is already covered by the map's protobuf detection; filter by name if you want only the real scope of M2.
- Bridge 7814: `list_names` without a filter hung for ~20 min; avoid.

Confidence: HIGH = can be integrated as library; MEDIUM = hypothesis, do not overwrite the map without rechecking.

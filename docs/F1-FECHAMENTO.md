# Phase 1 — Closeout (map v1)

23/12/2026. Consolidates the enrichment tracks + verification + reference edges + catalog expansion.
Map v1 in `mapa/funcoes-v1.csv` (reproducible script: `tools/f1_consolida_v1.py`).

## Final numbers
Catalog: **60.152 functions** (59.680 + 472 new leaves from cat-leaf). Map v1 (overlay of the corrected M2):

| Group | Confirmed | Hypothesis |
|---|---:|---:|
| generated (protobuf/sdk) | 7.687 | 3.336 |
| library | 1.763 | 6.610 |
| game | 4 | 2.395 |
| shared | 61 | 259 |
| **unknown** | | **37.565** |

- **"unknown" dropped from 42.326 → 37.565** (−4.761 from the corrected M2, high+medium as hypothesis).
- Of the 37.565 "unknown", **7.603 have a reference anchor** (located by table/lea — natural decomp target, even without a group).
- Structural fix: `OnlineService::` stopped being false protobuf → +628 game functions recovered (already on main).

## What each track delivered (summary)
- **M3a** 1.324 UI actions; **M3b** messages (256 fn, 218 strong) + dispatcher (325 recv = case, not functions).
- **M2** 5.555 signatures; verified (M2-verify): average 81% precision; false protos demoted (range 0x140700000–0x14093FFFF), CRT separated by proof.
- **M1** indirect calls: negative (does not reduce the map).
- **M4** 12 groups + Phase 3 order.
- **Reference edges:** 80% of the 21.747 without a caller anchored; 4.163 orphans → of which only **~1.300 are real decomp** (the rest are unwind funclets/lib stubs; orphans-analise).
- **bignum** 0x140a4xxxx = libtommath + snowcrypt (RSA/SHA-256) + probably sljit (PCRE JIT) — not D3.
- **Catalog:** .pdata does not expand it (Ghidra already uses it); +472 leaf functions added by disassembly validation (cat-leaf).

## Declared coverage
~37,6k functions remain "unknown", but the REAL universe of game code to decompile is much smaller than that: most of the "unknown"
is C runtime/lib without RTTI (measurable by signature) and funclets. The probable game code (hypothesis) is ~2.400 functions + part of the
anchored ones. The Option 1 bar (complete map) requires closing the "unknown" with a reason; the way there is the next track.

## Pending items (next track, highest return)
1. **Reduce the "unknown" by mass signatures** (CRT/STL/ICU without RTTI) — M2 covered part; extend with measured precision.
2. **Classify the 7.603 anchored-without-group** by the function that references them (propagate the group along the reference edge).
3. **Characterize the ~1.300 real orphans** (game candidates) and group them.
4. Freeze the coverage and open the **Phase 2 pilot** (the "file reading" part) — needs the maintainer's OK.

## Reproduce
`python3 -I tools/f1_consolida_v1.py` (no bridge). Base map: `python3 -I tools/f1_mapa.py` (cache in work/).
Expanded catalog: `work/cat/ghidra-v2.txt` = catalog + `work/cat/leaf-novas.txt` (472).

---
## Update v2 (23/12, evening) — fronts P1/P2/P3
Additional overlay on v1 (`mapa/funcoes-v2.csv`, script `tools/f1_consolida_v2.py`):
- **P2 (mass signatures):** +1.685 out of "unknown" (551 high, 1.134 medium).
- **P3 (grouped orphans):** +830 (of the 1.385 real orphans; ~796 probably game).
- **reg_type/fields (reflection):** 1.416 → generated (descriptor machinery).
- **P1 (propagation by reference):** +206.

| Group | Confirmed | Hypothesis |
|---|---:|---:|
| generated | 7.687 | 4.752 |
| library | 1.763 | 8.695 |
| game | 4 | **3.031** |
| shared | 61 | 259 |
| **unknown** | | **33.428** |

- **"unknown": 42.326 (start of session) → 37.565 (v1) → 33.428 (v2) — a 21% drop.**
- Of the 33.428, **5.697 have a reference anchor**. Game (hypothesis) rose from 1.767 → 3.031 (game functions recovered).
- Phase 1 ESSENTIALLY CLOSED. The remaining "unknown" is dominated by C runtime/lib without RTTI and code with no signal — low-ceiling residue.

# Phase 3 — exact progress (A2, 24/12/2026)

Executor: team. **Measured** number, not estimated. Base: exe `D3_280_x64.exe` (SHA 753d5f79…), `mapa/funcoes.csv` (59.680 functions), `work/cat/orfaos-agrupados.csv` (1.385 classified orphans).

## Numerator — functions validated 0-diff
**1.073 distinct functions** of the original were reimplemented in `d3priv::` and **compared byte by byte** against the original in the harnesses (`tools/*_runner.cpp`).

Counting method: VAs `0x14…` that appear as a comparison target in the **code** of the 37 runners (outside comments, excluding the base `0x140000000`). Each one is called through an `ms_abi` pointer over the mapped exe and checked against ours (3 seeds, N≥300k, `difs=0`). Consistent with the previous estimate of ~1.050 (of these ~487 are directly tested roots; the rest, reused leaves/helpers, also checked).

## Denominator — where the 1.073 fall in the F1 classification (`grupo`)

| F1 group | validated | population | % |
|---|--:|--:|--:|
| jogo | 72 | 2.399 | **3,0%** |
| nao sei | 756 | 42.326 | 1,8% |
| biblioteca | 170 | 4.891 | 3,5% |
| gerado | 23 | 9.744 | 0,2% |
| compartilhada | 2 | 320 | 0,6% |
| (outside the map) | 50 | — | — |
| **total** | **1.073** | 59.680 | 1,8% |

## Game code — consolidated view

- **`grupo=jogo`: 72 / 2.399 = 3,00%.**
- **"Real decomp" orphans (non-lib): 0 / 914 = 0,00%.** (of 1.385 classified orphans, 914 are not `lib:*`; the validated ones touch only 5 orphans, all library — CASC/bgs-sdk.)
- Union `jogo ∪ órfãs-decomp-real` (without overlap): **72 / 3.313 = 2,17%.**

## Honest reading (what the number says)
1. **Phase 3 mined the layer of pure math LEAVES deeply** (physics/anim/geometry/codec/collision). Most (756 of the 1.073) is classified as **`nao sei`** in F1 — they are leaves without a class, not "jogo". So the 3,0% of `grupo=jogo` **underestimates** the real coverage of game logic: part of the 756 "nao sei" IS game code (e.g. `OnlineService` handlers now labeled "nao sei" — see below).
2. **The STATE/game logic layer has barely started.** 0 real-decomp orphans validated; only 72 in `grupo=jogo` (almost all getters/leaves, not handlers). That is exactly what the **B1 (stateful network capture)** leap unlocks.
3. **F1 classification caveat:** the current `funcoes.csv` already took the `OnlineService` handlers out of "gerado" and put them in **"nao sei"** (checked: 0x14055ff70, 0x140560020, 0x140574410, 0x140675cd0, 0x14069a090 → all "nao sei"), while the scalar getters are in "jogo" (0x1402551a0, 0x140693640, 0x14051e660). "gerado" (9.744) concentrates in the high ranges 0x14078–0x140f0 (actual protobuf/bgs-sdk). That is: much **game code is inside "nao sei"**, and no single `grupo` denominator gives a clean "game" coverage.

## About the roadmap's "~30–40%"
That number does **not** match any game denominator measured here (whole-game `grupo=jogo` = 3,0%). It is relative to the **curated pilot subsystems** (mov/anim/col/domino/codec/txt/geom…), where the pure ones were exhausted — not to the whole exe. For the maintainer: Phase 3 is ~exhausted in the OFFLINE/leaf layer; end-to-end game coverage is a few % and only advances with in-game capture (B1/B2).

## A3 — sweep of residual pure functions (unswept ranges): NO RELEVANT RESIDUE
Time-box 24/12. Verified:
- **The 63 strict pure ones of the sweep (`work/piloto/sweep-puras.csv`, LOTE1+lote2) are ALL already ported.** The rich regions are exhausted.
- Sweep of the game ranges **not covered** by the sweep (rva≫16 prefixes outside 11,1c,36,4d–4f,51–59,5d,83–8a,8e–8f,a0,c0–c5): manual inspection (objdump) of the largest unported candidates shows that they are **state traversal, not flat leaves** — reading a global singleton (`mov rdi,[0x14166ef58]; test rdi,rdi`), pointer chasing through call returns (`call …; mov rcx,[rax+0x20]; mov rcx,[rcx+0x10]`), table-based setup/registration. Exactly what the sweep's author predicted: *"o que sobra é travessia de struct/contêiner e código gerado: pouco valor"* ("what is left is struct/container traversal and generated code: little value", `F3-SWEEP-escopo.md`).
- **Verdict: no volume of offline-validatable flat leaves worth the cost.** Porting these would require the nested struct / object graph generator (future low-value item, already noted). None ported. (Note: a quick automatic purity closure gave a high but unreliable number — it over-accepted state; the dismissal comes from the manual inspection + previous strict sweep, not from the automatic number.)

## A4 — Domino residue: NOTHING PAYS OFF QUICKLY
The 13 unported functions (8 class C + 5 class D, `F3-DOMINO-C.md`/`F3-DOMINO-D.md`) are all **large SIMD solvers or dispatchers**, skipped due to size — not due to divergence:
- Class C (8): `dmSimplex_Solve4` (1274), `dmSimplex_Solve3` (433), `joint_t1_init_velocidade` (250), `joint_t1_resolve_posicao` (380), `joint_t5_resolve_posicao` (1527), `joint_t6_resolve_posicao` (602), `dmContactSolver_SolvePosition` (365), `dmContactSolver_SolveVelocity` (455).
- Class D (5): `e4dec0` (only dispatches to joint solvers — not pure without them), `e55470` (~620), `e55dc0` (~1030), `e56d60` (~620), `e66a50` (~440).
- **Smallest candidate = 250 SIMD instr.** None "pays off quickly" under the time-box criterion. None ported. They remain as a physics reserve for when there is dedicated effort (not offline-trivial).

**Track A closed (A1+A2 delivered; A3+A4 with no gain within the time-box). Next real value = B1 (stateful network capture), which needs the maintainer.**

## Reproduction
```sh
# numerador: VAs comparadas nos runners
grep -rhoE '0x1[0-9a-f]{8}' tools/*_runner.cpp   # (fora de comentarios / sem 0x140000000)
# cruzamento com mapa/funcoes.csv (grupo) e work/cat/orfaos-agrupados.csv (orfas)
```
The sets and the cross-reference were computed in Python in the session (deterministic; no external dependency).

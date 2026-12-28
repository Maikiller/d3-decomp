# Phase 3 — final sweep of pure leaves (analysis only)

Date: 2026-12-24. Binary `D3_280_x64.exe`. List: `sweep-puras.csv`. Addresses without the `0x140` prefix.

## Verdict

**The vein is running out, but it has not dried up.** There is a cohesive LOTE1 of 30 leaves and a batch 2 of 33. After that,
what is left of pure code in the game is, as far as I saw, struct/container traversal and generated code: little
value for the cost of the generator. **[ASSUMPTION]**, because I read only a sample (see Limits).

## Method

- **[PROOF]** Exe read directly (read-only) with capstone, using Ghidra's function boundaries
  (`work/cat/ghidra-v2.txt`, 60.152 functions). The static analysis answered the listing; I did not use it for pseudocode.
- **[PROOF]** Purity by direct call closure. Impurity mark: indirect call, TLS, `lock`/`xchg`,
  `.data` other than the cookie, import other than mem*/str*/math, call to a target without a function.
- New = outside the previous CSVs, `src/`, `include/`, `tests/` and the library labels of `work/cat/`.
- `f1-m4-grupos-jogo.csv` barely helped: 4.323 of the 4.508 new pure ones have no group. I grouped by region.

## Count

| Universe | Functions |
|---|---|
| Pure by closure | 8.221 |
| Already seen | 312 |
| With library label | 1.194 |
| New, unlabeled, ≥ 12 instructions | 4.508 |
| Of these, game code (< `c70000`) | 3.402 |
| Minus protobuf (heuristic: calls a protobuf helper or is labeled) | 2.880 |
| Of these, ≥ 40 instructions | 732 |
| With ≥ 3 float ops / ≥ 10 bit ops | 98 / 141 (may overlap) |

### Swept groups

| Group (region) | Functions | Impure (state) | New pure ≥ 12 |
|---|---|---|---|
| hash/util `11xxxx` | 448 | 342 | 41 |
| RNG `1cxxxx` | 267 | 244 | 13 |
| minimap `36xxxx` | 46 | 36 | 6 |
| cloth/particle `4dxxxx–4fxxxx` | 584 | 500 | 48 |
| color/curve `51xxxx–59xxxx` | 2369 | 1987 | 155 |
| ribbon/spline `5dxxxx` | 250 | 196 | 34 |
| navigation `83xxxx–8axxxx` | 2088 | 1734 | 260 |
| geometry `8exxxx–8fxxxx` | 587 | 483 | 66 |
| regex/codec `a0xxxx` | 108 | 54 | 44 |
| hash/formatting `c0xxxx–c5xxxx` | 1644 | 1128 | 233 |

The region names are an **[ASSUMPTION]**.

In the CSV: **63 pure** (30 LOTE1 + 33 batch 2) and **14 of state** (impure callers of the candidates).

## Out: third-party libraries (pure, but not the game)

- **FMOD** `c80000–d6c000`: mix kernels, FFT/DCT, PCM conversion (1/32767), biquads. It is the largest numeric
  pocket of the exe. **[PROOF]** `Contrib\fmodstu` strings and FMOD callers in the ranges `c80000–d4a000`;
  **[ASSUMPTION]** that `d4a000–d54000` (FFT, without its own string) is too: only 4 external callers,
  2 of them labeled FMOD. That is, the "audio/DSP" of the briefing exists, but it is almost all middleware.
- **FreeType / zlib** `d68000–de1000`.
- **Domino** (Blizzard's physics) `e40000–e80000`: 455 functions, 56 new pure ones, several with a lot of float math.
  **[PROOF]** `2_8_0\Contrib` strings. It is the only large reserve of "extra physics"; decide whether it goes into scope
  before spending a batch on it. I did not sample it.
- **CRT** `c70000–c74000`.
- **Crypto/bignum** (boundary already fixed): `1167d0` and `117150` (block hash transforms, with
  `117ab0`, `117bc0`, `1159b0`, `115ae0`), `c23f70` (MD5 constants), `8fcf70`/`8fd0c0`/`8fb3a0` (cipher with
  data-dependent rotations), `bf5fd0`/`bf6220` (key check). **[ASSUMPTION]** on the identification of the
  algorithm, except for the constants cited.

## LOTE1 (30)

| Family | Functions |
|---|---|
| Hash / RNG / codec (8) | `590fc0` `115180` `1189e0` `c06e10` `1c0120` `6bb140` `c0ead0` `a044b0` |
| Color / curve / number (10) | `5d3c60` `51ce40` `57dad0` `394e30` `7321e0` `888ce0` `3d0d70` `251e50` `59b8b0` `5d6eb0` |
| Geometry (8) | `59d320` `839af0` `8f4d50` `1d24a0` `361070` `3616f0` `3628f0` `4d58d0` |
| Statistics (4) | `165a80` `a8ddf0` `abff70` `c076c0` |

Order: hash/codec (trivial signature) → RNG and curves (depend on `189c10`, already ported) → geometry →
statistics.

## Generators and pitfalls

- **G-bytes:** n 0–100 and each remainder of 0–12; in lookup3, misalignment 0–3 (the path changes). Buffer with slack.
- **G-mt:** idx in {0, 1, 623, 624, 625}; compare the whole state afterwards.
- **G-rng:** random 64-bit state; compare the output state too.
- **G-float:** ±0, ±inf, NaN, denormals, thresholds of the constants (1e-6, 0.999, 0.5).
- `cvttss2si` in `3d0d70` and `251e50`: out of range returns the indefinite integer; a direct cast in C++ is UB,
  use the intrinsic.
- `165a80`: `idiv` by the capacity; generate cap ≥ 1 and counter ≥ 0.
- `361070`: divides by width/height without a guard.
- `3616f0`, `3628f0`, `4d1660`: offsets above 0x12000; allocate the whole struct.
- `839af0`, `8f4d50`, `1d24a0`: 5 arguments (5th on the stack); check support in `gen.py`.
- `51ce40`: calls the CRT `fmod` inside the exe (`51c1d0`); the reimplementation needs to give the same bit.

## Limits

- I read the assembly of about 130 candidates, chosen by float/bit density. Several only the beginning:
  the batch 2 signatures **are not pinned** (`?` in the CSV).
- LOTE1 signatures and layouts come from reading the assembly, without execution: check when porting.
- Functions without an entry in Ghidra are left out. Jumps through a register (jump tables) were accepted as
  pure without validating the destinations.
- The closure is by direct call; a write through a pointer that comes from the input struct itself counts as pure.

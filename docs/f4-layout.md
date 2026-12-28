# F4 — mass offline verification (layout of the parallel fronts)

Byte-by-byte decompilation of **PURE/scalar LEAF** functions of the exe, verified
offline by the differential harness (calls the mmapped ORIGINAL × portable reimpl,
same input bits, compares bit by bit on 3 seeds). `difs=0` = proof.

## Triage (how the pool was found)
`tools/` (scratchpad `triage.py`) sweeps `objdump -d` of the whole `.text`, groups
instructions per function via `.pdata` WITH STITCHING, and classifies.

**Chunk stitching** (critical): optimized functions are split into several `.pdata`
chunks; the continuation ones have `UNW_FLAG_CHAININFO` with a `RUNTIME_FUNCTION`
pointing to the parent. The triage follows this chain and CONCATENATES all chunks of
a root → COMPLETE body + bounds (otherwise a primary with an early exit on
`ret` looks like a "complete leaf" while being a fragment; 5.710 functions are multi-chunk).

Filters: deref of an arg pointer (`[rcx|rdx|r8|r9]`) → TIER B; deref of a
NON-arg/stack/rip base (loaded pointer) → **chained** TIER B (defer); excludes
indirect, no-`ret` (noreturn), hardware (`cpuid/gs:/…`), writes-global, large.

Honest result (`docs/data/f4-offline-candidatos.csv`, ≥4 insn):
- **TIER A** (scalar/float, auto-random-safe): **44** — float 14, int 30
- **FLAT TIER B** (arg pointer at fixed offset, direct arena, SPLITTABLE): **162** — float 49, int 113
- **CHAINED TIER B** (deref of loaded pointer — defer per function): 567 — float 183, int 384
- `leaf_le_global`: 76 (reads a global table — only after confirming const)
- `chama_text`: 31.048 (transitive pass, future phase)
- additional defer **PADDING** (a wide store writes an uninitialized stack byte →
  non-deterministic output): subset of FLAT, detected IN THE TEST (garbage diffs), not in the triage.

## Files (one front per source — NEVER shared)
| Role | Source (reimpl + registrar) | CSV (pool, marks `feito`) |
|---|---|---|
| registration infra | `src/portable/f4.cpp`, `include/d3priv/f4.hpp` | — |
| runner (generic) | `tools/f4_runner.cpp` | — |
| **float** | `src/portable/f4_float.cpp` → `registrar_f4_float()` | `docs/data/f4-float.csv` |
| int-medium  | `src/portable/f4_int_med.cpp` → `registrar_f4_int_med()` | `docs/data/f4-int-med.csv` |
| int-small  | `src/portable/f4_int_small.cpp` → `registrar_f4_int_small()` | `docs/data/f4-int-small.csv` |

Each front edits **only its own** `.cpp` and `.csv`. The central runner only changes when
**a new front is born** (one `registrar_f4_<frente>()` line in `main`) — never per batch.

## How to add a function (batch work)
1. `objdump` of the function (via `.pdata` begin/end), decode the semantics.
2. Reimplement in **portable** C++ in `f4_<frente>.cpp` (see rule below).
3. `f4_add(va, "nome", SIG_x, (void*)&nome);` in `registrar_f4_<frente>()`.
4. New signature? New `SIG_*` in `f4.hpp` + one `case` in the runner's `switch`.
5. Build and run; only mark `feito` in the CSV when `difs=0`.

## Signatures (enum `F4Sig`)
`SIG_I_F` int(float) · `SIG_F_FF` float(float,float) · `SIG_F_5F` float(4 reg+1 stack)
· `SIG_F_9F` float(4 reg+5 stack). win64 ABI resolved by the pointer type
(`__attribute__((ms_abi))` on the original); float args 5+ go through the stack automatically.

## Reimplementation rule (anti-cheat)
- **Truly portable**: pure C++. For float, **SSE intrinsics** (`<immintrin.h>`)
  are allowed and recommended — they map 1:1 to the instruction (`divss`/`sqrtss`/`maxss`/
  `cvttss2si`), guaranteeing bit-exact IEEE without the compiler reordering. It is **not** asm.
- **Forbidden**: calling the original, inline asm, or any trick that passes `difs=0`
  without reimplementing the logic.
- FP operation order = disassembly order (critical for rounding).
- Build with `-ffp-contract=off -fno-math-errno` (lib flags).

## Verification
```
cmake --build build --target f4_runner
build/f4_runner D3_280_x64.exe 400000
```
`difs=0` on 3 seeds × N. **Convention**: on float return, `NaN==NaN` is tolerated
(NaN payload is not meaningful behavior; it depends on flags). On int return,
strict comparison. The executor validates `difs=0`; the team reviews portability and commits.

## TIER A calibration (phase 1, closed)
Float front, 4/4 `difs=0` (1,2M cases each): `floor_to_int` (0x1401c47f0),
`fmod_pos` (0x1403d0d70), `quad_max_root` (0x1404d2b60, quadratic root with a
stack arg + sqrt + branches), `det3` (0x14018acb0, triple product, 9 floats).

## TIER B engine (arena) — `tools/f4b_runner.cpp` + `src/portable/f4b.cpp`
For functions with a POINTER ARG (FLAT): self-contained arena harness (own Arena/Rng,
independent of core_harness/f4_runner). Single byte buffer; each
arg points to a disjoint region (R0=0, R1=0x100, R2=0x180); fills randomly
(special floats + ints), copies to 2 sides, calls original (ms_abi) × reimpl,
compares the WHOLE BUFFER + return (returned pointer normalized to offset);
NaN==NaN tolerated in float fields. The reimpl operates on `char*` with fixed offsets,
mirroring loads/stores; FP with SSE intrinsics 1:1.
Flat TIER B fan-out: each front = `src/portable/f4b_<frente>.cpp` + own CSV
(`docs/data/f4b-flat-{float,int}.csv`); own runner OR registration in f4b_runner.
Calibration closed, 4/4 `difs=0` (1,8M cases): `grid_map` (0x140362a30),
`norm4` (0x1405aefd0), `quad_setup` (0x1404c1f70), `str_ctor` (0x14012d3d0).

## CSVs per front (stitched pool)
`f4-float.csv` (A float) · `f4-int-med.csv` (A int) · `f4-int-small.csv`
(A int, worker) · `f4b-flat-float.csv` (Bflat float) · `f4b-flat-int.csv`
(Bflat int). Each front pulls from its own, marks `feito` at `difs=0`.

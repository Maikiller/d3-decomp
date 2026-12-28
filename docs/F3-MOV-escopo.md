# Phase 3 — scope of the pure leaves of movimento-fisica (analysis only)

Date: 2026-12-24. Binary: `D3_280_x64.exe`, sha256 `753d5f79…3cc4` (the same as the static analysis).
Full list: `mov-puras.csv` (132 from the group + 21 outside helpers).

## Method (deviation from the briefing)

- **[PROOF]** The static analysis answered `/estado = pronto`, but the tool calls timed out
  (>600 s on the first; then 100 s and 60 s).
- **[ASSUMPTION]** The cause is the queue stuck on a Ghidra `decompile` (user `d3rea`, ~2 h alive, ~20 GB).
  I did not touch the process.
- So **I did not use pseudocode**: I read the exe (read-only, as root, the file is 0400 of `d3rea`) with
  `.pdata` + capstone and reviewed the assembly by hand.
- Automatic sweep: follows the direct call closure and marks as impure whatever has an indirect call or jump,
  import, `gs:`, `lock`/`rdtsc`/`cpuid`/`int`, read or write in `.data`. Reading `.rdata` is accepted.
- The filter **does not see pointers inside structs**. So each candidate was read by hand.

## Count

| Set | Pure | State |
|---|---|---|
| 132 of movimento-fisica | 16 | 116 |
| Outside helpers, listed | 18 | 3 |

- Of the 116 of state, 87 have their own mark and 29 fall only because of an impure callee.
  Those 29 are a conservative **[ASSUMPTION]**: they were not read by hand.
- Marks among the 132 (a function may have several): `.data` 68, indirect call 48, import/indirect through
  memory 24, indirect jump 12, `lea` of `.data` 3.
- **[PROOF]** The methods of `CActorMovement`/`ActorMovement` are all of state: vtable and globals in BSS
  (e.g. `0x1416f5250`, without a value in the file).
- The 16 pure ones of the group: 11 in batch 1, 3 in batch 2 and 2 out (trivial flag and 7-byte getter).
- The outside helpers are **not all the pure ones of the exe**: only the relevant ones that appeared in the call closure.

## Proposed batch 1 (22 functions: 11 from the group, 11 helpers)

| Family | Functions | Generator |
|---|---|---|
| Scalar/angle (5) | `17d5e0` atan2, `18c760` normalize, `4e3f60` difference, `5ac9e0` approach, `7e5ad0` root | generic + range of ±60 |
| Vector (4) | `5aefd0` normalize4, `7e7c90` normalize2, `7ebb60` limit to 50, `7e8530` reflect | generic |
| Quaternion (4) | `3aa220` mul, `18c7b0` rotate vec3, `5ad180` ang. velocity, `18b8f0` interpolate | `quat` (already exists) |
| Transform/matrix (4) | `4dcd10` compose, `eac880` interpolate, `eaca30` to mat4, `18cac0` mat4 mul | transform (new), generic |
| Geometry (5) | `eaf6f0` segment×triangle, `eaece0` ray×triangle, `eaee20` ray×circle, `eb3c10` sphere union, `834da0` equality | directed (new) |

(Addresses with the `0x140` prefix omitted; `17d5e0` = `0x14017d5e0`, `eac880` = `0x140eac880`.)

### Why it is validatable

- Inputs and outputs are scalars or flat `float[N]`, without nested pointers.
- All have at most 4 arguments, the limit of `tools/gen.py` and of the thunk.
- There is no mutable global, heap, IO or vtable in the closure; only `.rdata` constants.
- The `±2π` loops are limited by the clamp to ±16π, so NaN/inf do not hang the runner.
- Dependencies: `5ad180`→`3aa220`; `eac880`→`18b8f0`→`quat_dot_sinal`+`quat_nlerp` (already ported);
  `eaece0`→`eaf6f0`. Porting order: leaves first.

## Cautions for whoever ports

1. Aliasing: `4dcd10` and `18cac0` read inputs after starting to write `out`. Keep the order.
2. `834da0`: `ucomiss`+`jne` treats NaN as equal. `a == b` in C++ would diverge.
3. Ignored arguments in the 1st slot (`5ac9e0`, `7e8530`): declare as `i64` so as not to shift the others.
4. Output written only when there is a hit (`eaf6f0`, `eaece0`, `eaee20`): the runner must compare the whole buffer
   pre-filled equally on both sides.
5. Short functions (`5ac9e0`, 29 bytes) may not accept a hook in the DLL. **[ASSUMPTION]** I did not check the engine.
6. With random-bit floats, ray×triangle almost never hits. Without a directed generator, "0 diffs" would only
   cover the error path.
7. The `funcoes.lista` table also asks for the 32-hex prologue of each function; I did not collect it.

## Batch 2 (pure, but they need adjustment)

- 5 arguments or more: `589d20`, `589b10`, `eb60b0`, `8e5890`. Requires extending the generator and the thunk.
- Opaque struct or grid: `5b1310`, `5841a0`, `3aa3f0`, `3c6060`, `837a60`, `8cd940` (`idiv`: divisor 0
  crashes the runner).

## Pending items

- Names are suggestions (**[ASSUMPTION]**); the semantics of the transform fields `[quat, pos, escala]` too.
- Signatures come from reading registers in the assembly. Confirm in the pseudocode when the bridge comes back.

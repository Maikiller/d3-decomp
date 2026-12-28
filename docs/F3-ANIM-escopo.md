# Phase 3 — scope of the pure animation leaves (analysis only)

Date: 2026-12-24. Binary: `D3_280_x64.exe`, sha256 `753d5f79…3cc4` (confirmed in the static analysis `/estado`).
Full list: `anim-puras.csv` (82 rows). Addresses below without the `0x140` prefix.

## Method

- **[PROOF]** The `animacao-efeitos` group of `f1-m4-grupos-jogo.csv` has only 11 functions, all destructors or
  vtable writes. There is nothing to port from there.
- So I swept the whole exe (`.pdata` + capstone): 58.209 functions reached, 6.087 without an impurity mark,
  416 of them with 3 or more floating-point instructions and not yet ported.
- Impure = closure of direct calls with an indirect call or jump, `gs:`, `lock`, `rdtsc`, `int` or access
  to `.data` (except the security cookie).
- The candidates were read in pseudocode (static analysis, answered without hanging) and the core ones also in
  assembly.
- **Filter limit:** it does not see pointers inside structs, and "pure" here does not mean that the function
  accepts any input (see cautions). Not all of the 416 were read.

## Count (set listed in the CSV)

| Class | Count |
|---|---|
| pure, batch 1 (curves/keyframes) | 22 |
| pure, batch 2 (pose, transform, matrix) | 14 |
| pure, others (time, color, decode, angle, geometry, ragdoll) | 22 |
| state | 24 (13 from the curve evaluator + 11 from the group) |

## Main finding

**[PROOF]** In `57d4c0–57f8d0` there is a keyframe curve evaluator (f32, i32, RGBA color, vec3; with and without
index cache; looping time). The leaves are pure.
**[ASSUMPTION]** They are the particle/effect curves (per-instance effect with blend and phase).

```
Curva  (rcx): +0x00 i32 n | +0x04 f32 inicio_laco | +0x08 f32 fim_laco | +0x10 i32 tipo_modificador | +0x20 Chave*
Tempo       : +0x00 i32 modo | +0x04 i32 t | +0x08 i32 periodo | +0x0c f32 mistura | +0x10 f32 fase
Cache       : +0x00 i32 idx | +0x04 f32 t
Chaves (stride): f32 = {v, t} (8); cor = {rgba, t} (8); faixa = {min, max, t} (12); vec3 = {min[3], max[3], t} (28)
```

## Proposed batch 1 (22)

| Family | Functions | Generator |
|---|---|---|
| Base (3) | `1c4820` round, `57d6c0` scale i32, `57d700` scale color | f32 with boundaries |
| Key search (4) | `57d9e0`, `57da10`, `57da40`, `57da70` (with cache) | curve + t |
| Simple evaluation (5) | `57e260`, `57e2f0`, `57e380`, `57e470`, `57dda0` | curve + t (+ cache) |
| Range evaluation (6) | `57df60`, `57de60`, `57e020`, `57e570`, `57f8d0`, `57f450` | curve + frac + t |
| Time/phase (4) | `57f650`, `57f770`, `57f750`, `1e2a10` | curve + time |

Porting order: base → search → `57f8d0` → evaluations → time. Dependencies only within the batch.
All have at most 4 arguments.

### What the runner needs that is new

A `curva` domain: build the struct with `n` from 1 to ~16 and the pointer at +0x20 to a key vector in the
same buffer. Both sides must receive the same address (run the original, save, restore, run the
port) or the pointer is left out of the comparison.

## Cautions

1. **Index -1:** if `t` < time of the 1st key (or `n` = 0), the search returns -1 and the evaluator reads before the vector.
   Leave a filled margin before the keys.
2. **`idiv` in `57f650`:** 32 bits. `INT_MIN / -1` crashes the runner. Limit `t` and `periodo`.
3. **Return in `xmm0`:** `57f650` returns float, although Ghidra shows `ulonglong`. The pseudocode also
   omits arguments in `xmm` (`57e2f0`, `57da70`); the assembly is what counts.
4. **Fixed-point color:** `(int)(x*256)`, product and `>>8` per channel, truncating to 8 bits. Do not "improve".
5. **Equal times** between keys give division by zero (NaN/inf). Generate the case on purpose.
6. **Cache:** in `57da70`, `h->idx` below -1 reads outside the vector. Generate only in `[-1, n-1]`.
7. **Short functions** (`57f750`, 24 bytes) may not accept a hook in the DLL. **[ASSUMPTION]**

## Batch 2 (pure)

- Pose: `3a1c40`, `3a1e30`, `4d2140`, `eac920` (sister of `eac880`, already ported).
- Transform/quat: `4a6e20`, `4ad7a0`, `4bf380`, `5ab8a0`, `eade80`.
- Matrix: `18ad60`, `18bc40`, `18acb0` (9 arguments), `18a990`, `18a420`.

## Other pure ones (in the CSV, no batch)

UI curve (`1e88e0`, linked list), lerp i32, timer, color, vertex format decode, angle, spline
Catmull-Rom (`eb52c0`), geometry and two large ragdoll functions. There is much more geometry in `eab–eb6`
that is not animation and that I did not list.

## State (left for the in-game harness)

- `57d020`: **[PROOF]** per-instance modifier that queries actor, attributes and RNG; `57d450/600/640/680`
  depend on it.
- The 8 complete evaluators (`57e670`, `57e780`, `57e930`, `57ea00`, `57ed20`, `57eea0`, `57f010`, `57f1c0`)
  reach the modifier. **[ASSUMPTION]** With `Curva[+0x10] = 0` they do not touch the game and could go into the
  differential after batch 1; the `case 0` still needs checking in assembly.
- `animacao-efeitos` group: destructors of `ManagedAnimation`, `AnimationController`, `BonePulse`.

## Pending items

- Names are suggestions (**[ASSUMPTION]**), as is the meaning of the struct fields.
- Signatures of batch 2 and of the other pure ones come almost entirely from the pseudocode only. Confirm in assembly.
- I did not collect the prologues for `funcoes.lista`.
- `work/` is in `.gitignore`: the outputs only exist in this worktree.

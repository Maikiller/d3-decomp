# Phase 3 — scope of the pure collision/geometry leaves (analysis only)

Date: 2026-12-24. Binary: `D3_280_x64.exe`, sha256 `753d5f79…dd23cc4` (the one in the static analysis `/estado`).
Full list: `col-puras.csv`. Addresses below without the `0x140` prefix.

## Method

- **[PROOF]** The static analysis answered `pronto`, but two `procedure_pseudo_code` calls did not return
  (90 s and 150 s). There is no pseudocode in this scope.
- I read the exe (read-only) with `.pdata` + capstone: purity sweep by call closure (joining the
  chained sections of `.pdata`) and manual reading of the assembly.
- **[PROOF]** In `f1-m4-grupos-jogo.csv` I found no group of collision primitives, filtering by RTTI names
  (what appears is ragdoll, markers and GroupDefs). The primitives are unnamed functions in `eab0f0–eb60b0`.
- Already ported ones excluded by the addresses cited in `src/portable`, `include/d3priv`, runners and `funcoes.lista`
  (no CSV row is in that list).
- **Limits:** I did not thoroughly sweep the pure ones of other ranges (there are float candidates in `14018…`, `1405d…`,
  `140d4…` not read). Callers are only direct calls. Names and semantics of the structs are an **[ASSUMPTION]**
  deduced from the math; the math is **[PROOF]** (assembly).

## Count (59 rows)

| Class | Count |
|---|---|
| pure | 47 (20 in batch 1, 24 in batch 2, 3 out) |
| state | 11 (several only by the automatic mark, not read) |
| unclassified | 1 (`eac9b0`) |

## Layouts

```
AABB     f32[6]  = centro[3], semi[3]          (NÃO é min/max)
esfera   f32[4]  = centro[3], raio
raio     f32[6]  = orig[3], dir[3]   |  f32[7] = + tmax (+0x18)
tri      f32[9]  = v0, v1, v2
plano    f32[4]  = n[3], d           (n.p + d > 0 = fora)
frustum  f32[24] = 6 planos, normais para fora
cápsula  f32[7]  = p0[3], p1[3], raio
cilindro f32[5]  = base[3], altura, raio        (vertical, eixo Z)
OBB      f32[10] = quat xyzw, centro[3], semi[3]
ret2d    f32[4]  = minx, miny, maxx, maxy
```

## BATCH 1 (20)

| Family | Functions | Generator |
|---|---|---|
| Point/sphere/box (5) | `eae470`, `eae020`, `eacc90`, `eab4f0`, `eab5a0` | box |
| Frustum (3) | `ead850`, `eae620`, `eae4f0` | frustum |
| Plane and 2D (3) | `eada30`, `eaf300`, `eabfb0` | tri, ray-plane, ret2d |
| Ray/sphere (2) | `eaf3a0` → `eaebe0` | ray-sphere |
| Ray/triangle (3) | `eaf980` → `eaed80`, `eaf460` | ray-tri |
| Ray/box (2) | `eaefc0` → `eae9e0` | ray-box |
| Capsule/cylinder (2) | `eb4a90`, `eae100` | capsule, cylinder |

`eaefc0` needs the helper `eafeb0` (5 args, batch 2): port it as an internal function.
All 20 have at most 4 arguments and use neither a struct with a pointer nor a mutable global.

## Directed generators (target: ~50% hit)

Random-bit floats almost never hit; "0 diffs" would only cover rejection. Mix ~80% directed and ~20% raw.

- **G-caixa:** center in ±100, half in [0, 20]; some negative or zero halves.
- **G-ponto-caixa / G-esfera-caixa:** point = `c + k*h`, `k` in [-2, 2] per axis; include exact `k = ±1`.
  Radius around the real distance (×0,9 / 1,0 / 1,1).
- **G-esferas-aninhadas:** center of the smaller at `d` around `r1 - r2`.
- **G-frustum:** 6 unit normals of a rotated box, facing outward; object inside, cutting and outside.
  Random planes almost always reject.
- **G-tri:** vertices in ±50; 5% collinear or repeated.
- **G-raio-tri:** draw barycentrics (including 0, 1 and u+v=1), take the point and aim from the origin at it;
  half of the cases with offset; invert the winding in half.
- **G-raio-esfera / G-raio-caixa / G-raio-plano:** aim at a point near the primitive; unit dir; 1/4 with
  origin inside; dir components equal to 0 or ±1e-7; `tmax` around the expected t.
- **G-capsula / G-cilindro-esfera:** point `p0 + s*(p1-p0) + r'`, `s` in [-0,5; 1,5], `|r'|` around the radius;
  `p0 = p1` in 5%.
- **G-obb (batch 2):** unit quat; point in local space with `k*h`, then rotated.

## Pitfalls

1. **NaN:** reproduce the sense of `comiss`+jump and the order of `minss`/`maxss` (they return the 2nd operand if
   unordered). `std::min`, `fmin` and inverting `<` change the result.
2. **Division by zero:** `eaf300` divides by `n.dir` without a guard; `eaf0a0` divides by `dir.z` (guarded at 1e-6)
   and `eb60b0` by area. There is no `idiv` in batch 1; the one in batch 2 is `8cd940` (divisor 0 crashes the runner).
3. **Conditional output:** many only write on a hit, `eae9e0` returns 1 without writing `t`, `eaf980` writes
   `t` and may return 0. Pre-fill the buffers equally on both sides and compare everything.
4. **Aliasing:** `eab5a0` and `eada30` reread the input after writing; also `eab670` and `eafc80` (batch 2).
   Generate overlapping cases and keep the order.
5. **Float argument in 4th position** (`eaefc0`, `eaeec0`): it comes in `xmm3`.
6. **Pointer return** (`eb4a90`): `gen.py` only has `void/i32/f32`. Use our own runner, as in the
   previous batches, and compare relative to the buffer.
7. **Null pointer** is valid in `eabfb0`, `eaebe0`, `eaed80` (and `eae6a0`, `eae770`, `eafbe0`): generate the case.
8. **Exact tolerances:** 1e-6, 1e-4 and 1,0001 (`eaf980`); copy the bits of the `.rdata` constants.
9. **DLL hook:** functions of ~10 bytes (`eac2e0`, `eabfa0`) should be left out. **[ASSUMPTION]** I did not check
   the engine. I also did not collect the prologues for `funcoes.lista`.

## Batch 2 (suggested order)

1. Rest of ray: `eafeb0`, `eaeec0`, `eae6a0` (could move up to batch 1), `eaf0a0`, `eaeba0`, `eae370`, `eae200`.
2. OBB: depends on porting `5ab8a0` and `18bc40` (already listed in the animation scope) → `eabe70`, `eab670`,
   `eafc80`, `eafbe0`, `eae770`.
3. Others: `eb4f30`, `eb60b0`, `eb5ff0`, `eabf50`, grid (`837a60`, `8cd940`).
4. 2D rectangle (probably UI): `eabba0`, `eabc50`, `eabce0`, `eabdc0`, `eac110`, `eac200`.

## State (left for the in-game harness)

- **[PROOF]** `eb4210` walks a sphere tree by pointers; `eb44f0`/`eb4650` reach an indirect call.
- `eab320`, `eacd30`, `ead3a0`, `eb2850`, `eb31d0`, `eb3620`: indirect call/jump in the closure (automatic mark).
- `eaa560`, `eaaf50`: global `14146dcd0`, written at `eaac89`/`eaad21`.

## Pending items

- Confirm signatures in the pseudocode when the bridge answers, mainly the return of `eae200` and the
  axis of `eb4f30`.
- `work/` is in `.gitignore`: the two outputs only exist in this worktree.

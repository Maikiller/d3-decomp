# Phase 3 — scope of the pure render-math / color / util leaves (analysis only)

Date: 2026-12-24. Binary `D3_280_x64.exe`, sha256 `753d5f79…dd23cc4` (the one in the static analysis `/estado`).
Full list: `rnd-puras.csv` (67 rows). Addresses below without the `0x140` prefix.

## Method

- **[PROOF]** Analysis directly on the exe (read-only) with `.pdata` + capstone, the same method as the collision scope.
  From the static analysis I used only `/estado` (`pronto`); I did not request pseudocode, so there is none here.
- Purity sweep by direct call closure: 58.963 functions reached, 6.328 without an impurity mark,
  5.797 of them with more than 8 bytes and outside what the code already cites.
- Candidates filtered by constants (color, quantization), float instructions and shifts, then reading
  of the assembly.
- **[PROOF]** The `render-d3d` and `utilitarios-comuns` groups of `f1-m4-grupos-jogo.csv` yielded only 25 pure ones from the
  sweep, almost all accessors or hashes, without float. The render math is in functions without a group.
- Excluded the already ported ones by the `0x140…` addresses cited in `src/`, `include/`, `tools/`, `tests/`, `config/`.
- **Limits:** I did not read the 5.797 one by one. Names and semantics are an **[ASSUMPTION]** deduced from the math. Rows
  marked "não lida" or "a pinar" do not have a confirmed signature.

## Count

| Class | Count |
|---|---|
| pure, LOTE1 | 20 |
| pure, batch 2 / others | 37 |
| state (sample) | 10 |

## What I did not find

**[PROOF, only for functions with these constants]** No isolated function appeared for RGB↔HSV, sRGB/gamma,
565, 101010, morton/z-order, nor frustum plane extraction from VP. The search for 2,2 / 0,4545 / 2,4 /
12,92 found nothing in functions of up to 700 bytes. **[ASSUMPTION]** This work is in the shaders, inline in
large functions or in a library. A search by constant does not prove it does not exist.

## LOTE1 (20)

| Family | Functions | Generator |
|---|---|---|
| Projection and view (3) | `18d160` ortho, `18d1f0` perspective, `18d2b0` look-at | G-proj, G-lookat |
| Matrix (6) | `18acb0` → `18a990`, `18a420`; `18ad60`; `e43340`; `18c940` | G-mat, G-mat-rigida, G-eixo-angulo |
| Pack / color / UV (3) | `5a1ad0`, `4fd8b0`, `396900` | G-pack, G-u8x4, G-ret-textura |
| Attenuation and intensity (3) | `5a0130` → `59fd00`; `4d0a50` | G-ponto-raio, G-fator |
| Numeric util (5) | `34aed0`, `83a550`, `276320`, `e708d0`, `1d1950` | G-unit, G-intervalo, G-div, angle, G-ray |

Order: util → pack → `18acb0` and matrices → `18d160`/`18d2b0` → attenuation → `18d1f0` and `18c940` (need
preparation in the runner).

`18ad60`, `18acb0`, `18a990` and `18a420` were already listed as pure in `f3-anim-puras.csv` (batch 2) and were not
ported.

## Generators

Mix ~80% directed and ~20% raw bits, as in collision.

- **G-proj:** plausible h and fovy (fovy in (0,1; 3,0)), aspect 0,5–2,5, zn 0,1–10, zf = zn + 1–1e4;
  `lh` 0 and 1; 5% with zn = zf or h = 0.
- **G-lookat:** eye in ±1000; dir and up unit or not; 10% parallel or null (1e-6 branches).
- **G-mat:** elements in ±10; identity; singular (repeated row); `out` overlapping `a`/`b` in `18ad60`.
- **G-mat-rigida:** unit quat → 3x3 + translation, last column 0,0,0,1; buffers aligned to 16.
- **G-eixo-angulo:** unit axis, angle in ±4π, and |ang/2| around 0,000122 (sincos shortcut).
- **G-pack:** components in [-1,5; 1,5], plus ±1, ±0, NaN and inf.
- **G-u8x4:** four u8 with frequent 0 and 255 and ties.
- **G-ret-textura:** width/height 1–8192 (5% zero), rectangle with x1 < x0 too.
- **G-ponto-raio:** distance around 155 and 160.
- **G-fator:** type in {0, 6, 7, 8, 9}; f in [-0,1; 1,1] and around 1e-6, 0,999999 and k/255.
- **G-unit / G-intervalo / G-div:** exact boundaries 0,5 and 0,9; a≈b; b around 1e-6, negative, zero.
- **angle / G-ray:** the four quadrants, |y/x| ≈ 1, x = 0; coincident points.

## Pitfalls

1. **IAT (`18d1f0`):** **[PROOF]** calls `tanf` from `api-ms-win-crt-math-l1-1-0.dll`. In the Linux runner the mapped
   exe does not have the IAT resolved. Fill the entry with a host `tanf` in Win64 ABI and use the same
   pointer in the port. This validates the matrix assembly, not the UCRT `tanf`.
2. **CPU dispatch (`18c940`):** **[PROOF]** the sincos (`c71c40` → `c71c20`) reads an integer in `.data`
   (RVA `1415068`) and, with a value ≥ 2, uses another path. In the runner the initial value of the file applies (SSE
   path); in the game the CRT may have raised the value. **[ASSUMPTION]** For the port, the safest is to call the original
   `c71c40` by pointer instead of using `std::sin`/`cos`.
3. **Unguarded division:** `18d160`, `18d1f0`, `396900`, `362a30`, `362ac0`. Float only; there is no `idiv` in LOTE1.
4. **NaN:** reproduce the sense of `comiss` + jump. In `5a1ad0` NaN becomes 0; `std::clamp` does not do that.
5. **Alignment:** `e43340` uses `mulps` directly on the output; a misaligned buffer crashes both sides.
6. **Aliasing:** `18ad60` rereads the input after writing. Keep the order.
7. **Conditional output:** `83a550` does not write `t` when b≈a; `18d2b0` and `1d1950` have branches without normalizing.
   Pre-fill the buffers equally on both sides.
8. **Returns:** `18ad60`, `5a1ad0`, `e43340` return the output pointer (compare relative to the buffer);
   `59fd00` and `83a550` return only `al` (ignore the high bits); `f43ec0` (batch 2) returns a vector in `xmm0`.
9. **`e708d0`:** its own rational approximation; do not replace with `atan2f`.
10. **Functions with 5 or 6 arguments** (`18d160`, `18d1f0`, `18d2b0`) and with 9 (`18acb0`): check what
    `gen.py` supports; otherwise, own runner, as in the previous batches.

## Batch 2 (suggested order)

1. Util and simple 2D: `3cad80`, `834d20`, `834d60`, `834e90`, `8f4260`, `8f4340`, `8e5b80`, `8f4530`
   (check duplicate of `eaee20`), `59cc20`, `3b64b0`, `376b40`.
2. Grid, rectangle and UI: `362a30`, `362ac0`, `1e2c70`, `1f06b0`, `586b40`, `586bf0`, `37d050`.
3. Signature to pin: `584560` (looks like point skinning), `8f5100` → `8f43b0`, `4f93f0`, `4f9570`, `4f8d40`.
4. Little value for render: hash, RNG, varint, byte swap and UTF (`175420`, `189c10`, `af8980`, `c1b830`…).

## State (Phase 4)

- **[PROOF]** The renderer's color helpers (`18e530`, `1b0af0`) write to a global block (`141470d80`)
  indexed by thread. The u8→/255 conversion is embedded in them.
- **[PROOF]** Most of `18d4e0–18eb00` touches `141470d80`, `1414720c8` or has an indirect call.
- `cefcc0`, `d31de0`: only object fields; they need a built struct or the in-game harness.
- Out of scope: int16 mixing/gain and FFT (`ca9be0`, `d4xxxx`), which look like audio. **[ASSUMPTION]**

## Pending items

- Confirm signatures in the pseudocode (static analysis or 7813), especially `18d160`, `18d2b0` and `584560`.
- Collect the prologues for `funcoes.lista` (not done).
- `work/` is in `.gitignore`: the two outputs only exist in this worktree.

# Phase 3 COL-2: result (2026-12-24)

**26 of 26 implemented, 0 skipped, 0 DIFFERENCES** on seeds 1, 2 and 20261224
(400k directed/raw ~80/20 + 200k extremes = 600k cases per function and per seed).
Exe `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`).

## Files
- `include/d3priv/col_b.hpp`, `src/portable/col_b.cpp` (new)
- `tools/colb_runner.cpp` (new; `--so <trecho>` runs a single function)
- `CMakeLists.txt` (col_b.cpp in the lib + `colb_runner` target)
- Reuse: `raio_esfera_limitado` and `cilindro_toca_esfera` (col_a); `quat_rotaciona_vec3` (mov_a, same
  math as `5ab8a0` and `18c7b0`). No other `.cpp` changed.

## Method
- [PROOF] Signatures and layouts read from the assembly (`.pdata` + capstone, constants from the exe). No pseudocode.
- [PROOF] Differential of the whole buffer (inputs + outputs) and of the return, with outputs overlapping the
  inputs and null pointers where the original accepts them. In integer outputs, `nan_only` is turned off.
- [PROOF] Sensitivity: 5 mutations in a copy in /tmp, all flagged (100k): `eafbe0` `>=`→`>` (7420 diffs),
  `eafeb0` `>`→`>=`/NaN (3471), `837a60` `>=`→`>` (5989), `eab0f0` max operands swapped (6137),
  `eaf0a0` without updating the rejected t (13925).
- [PROOF] `ctest`: 10 passed, 3 of them `*_vs_original` marked Skipped (without D3_EXE/Unicorn).
- [ASSUMPTION] Names and semantics of the structs come from the math.

## SKIPPED
None. `eab0f0` (marked OUT in the CSV because it walks pointers) was ported: the layout closes in the assembly
and the harness builds the list in the buffer, relocating the pointers on each side.

## Corrections to the scope (the assembly prevails) [PROOF]
- `eafbe0`: hit is `r² >= d²` (non-strict); `r` is optional and written even without a hit.
- `eafeb0`: 5 args (`e, d, h, *tmin, *tmax`), reread from memory (tmin and tmax may be the same).
- `eaf0a0`: `*t = 1.0` is written before reading the direction; the rejected side t stays in the `min` with the
  caps; a side hit still tests the caps.
- `eae370`: with segment <= 1e-6 the direction is left unnormalized and tmax = 0 (it is not undefined).
- `eae200`: the return is a well-defined `int` on both paths.
- `eab0f0`: `s+0x98` points to a head whose 1st field is the first node; node = `{obj, ?, prox(+0x10)}`.
- `837a60`: has no `idiv`; only `8cd940` has one (dividend always >= 0).

## Cautions for the DLL hook
- `8cd940` does not guard divisor 0 (same as the original: crashes the process). The runner never generates divisor 0 nor
  writes `ox` over `g[1]`.
- `eac2e0`/`eabfa0` are 10/11 bytes: ported, but without room for a hook [ASSUMPTION].
- [ASSUMPTION] Constants in `.data` treated as fixed: capsule axis `(1,0,0)` at `1413e0c40`
  (the local axis is **X**, not Z as the scope assumed) and √3 at `1413e02b0`.
- Nothing added to `funcoes.lista`/DLL (out of scope).

## nan_only
Only in `eabe70` and `eab670`: NaN on both sides with a different payload (operand order in
`quat_rotaciona_vec3` differs from that of `5ab8a0`; [ASSUMPTION] that is the cause). It does not count as a difference.

## Hits and counts (seed 1)
"Hit": return 1; `eafc80` = point inside; `eb60b0` = did not fall into the 1/3; `eabba0` = rectangle moved;
`837a60` = index != -1; `8cd940` = block x >= 0. No fraction = void/float function. In the extremes a low
fraction is expected. `eafc80`, `837a60`, `slab_eixo` stay at ~33%; `eabba0` at 82%.
`eae770` was at 24% and the generator was adjusted (yaw in the majority) to 43%.

```
seed=1 N=400000 (+200000 extremos)
eafeb0 slab_eixo                 casos=600000 difs=0 nan_only=0 acertos_comuns=33.3% acertos_extremos=24.8%
eaeec0 raio_ret2d                casos=600000 difs=0 nan_only=0 acertos_comuns=40.4% acertos_extremos=10.4%
eaf0a0 raio_cilindro             casos=600000 difs=0 nan_only=0 acertos_comuns=45.7% acertos_extremos=17.8%
eaeba0 raio_cilindro_limitado    casos=600000 difs=0 nan_only=0 acertos_comuns=37.9% acertos_extremos=14.2%
eae370 capsula_toca_esfera       casos=600000 difs=0 nan_only=0 acertos_comuns=42.5% acertos_extremos=60.8%
eae200 capsula_toca_cilindro     casos=600000 difs=0 nan_only=0 acertos_comuns=52.1% acertos_extremos=19.4%
eabe70 obb_eixos                 casos=600000 difs=0 nan_only=1598
eab670 obb_cantos                casos=600000 difs=0 nan_only=1567
eafc80 ponto_mais_proximo_obb    casos=600000 difs=0 nan_only=0 acertos_comuns=34.3% acertos_extremos=0.3%
eafbe0 esfera_toca_obb           casos=600000 difs=0 nan_only=0 acertos_comuns=66.0% acertos_extremos=7.8%
eae770 raio_obb_2d               casos=600000 difs=0 nan_only=0 acertos_comuns=42.8% acertos_extremos=3.8%
eb4f30 capsula_de_transform      casos=600000 difs=0 nan_only=0
eb60b0 baricentricas_triangulo   casos=600000 difs=0 nan_only=0 acertos_comuns=67.5% acertos_extremos=80.9%
eb5ff0 area_triangulo            casos=600000 difs=0 nan_only=0
eabf50 aabb_para_esfera          casos=600000 difs=0 nan_only=0
eabba0 ret2d_empurra             casos=600000 difs=0 nan_only=0 acertos_comuns=82.1% acertos_extremos=90.7%
eabc50 ret2d_de_fracao           casos=600000 difs=0 nan_only=0
eabce0 ret2d_de_fracao_int       casos=600000 difs=0 nan_only=0
eabdc0 reti_de_fracao            casos=600000 difs=0 nan_only=0
eac110 reti_para_fracao          casos=600000 difs=0 nan_only=0
eac200 ret2d_para_fracao         casos=600000 difs=0 nan_only=0
eac2e0 ret2d_largura             casos=600000 difs=0 nan_only=0
eabfa0 ret2d_altura              casos=600000 difs=0 nan_only=0
837a60 grade_indice_celula       casos=600000 difs=0 nan_only=0 acertos_comuns=33.3% acertos_extremos=21.5%
8cd940 grade_celula_bloco        casos=600000 difs=0 nan_only=0 acertos_comuns=52.0% acertos_extremos=30.6%
eab0f0 acumula_layout            casos=600000 difs=0 nan_only=0
TOTAL difs=0
```
Seeds 2 and 20261224: `TOTAL difs=0`; common fractions vary by less than 0,5 point.

## Reproduce
```
cmake -S . -B build && cmake --build build --target colb_runner
./build/colb_runner D3_280_x64.exe 400000 --seed 1
```

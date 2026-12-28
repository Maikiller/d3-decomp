# Phase 3 COL-1: result (2026-12-24)

**21 of 21 implemented, 0 skipped, 0 DIFFERENCES** on seeds 1, 2 and 20261224.
Exe `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`, the one of the static analysis).

## Files
- `include/d3priv/col_a.hpp`, `src/portable/col_a.cpp` (new)
- `tools/cola_runner.cpp` (new)
- `CMakeLists.txt` (col_a.cpp in the lib + `cola_runner` target)
- Reuse: `raio_circulo_2d` (`eaee20`) from `mov_b`. `segmento_triangulo`/`raio_triangulo_ponto` from `mov_b`
  are **other addresses** (`eaf6f0`/`eaece0`, other math), so they do not serve for `eaf980`/`eaed80`/`eaf460`.

## Method
- [PROOF] Signatures and layouts confirmed by assembly (`.pdata` + capstone, constants read from the exe).
  I did not use the bridge pseudocode (only `/estado`).
- [PROOF] Differential of the whole buffer (inputs + outputs) and of the return (pointer: offset); outputs overlapping
  the inputs and null pointers where the original accepts them. 400k directed/raw (~80/20) + 200k extremes per function.
- [PROOF] Sensitivity: in a copy in /tmp I changed `>` to `>=` in `eacc90` (3617 diffs) and `>=` to `>`
  in `eaed80` (2 diffs, only at the exact limit). The runner flagged both.
- [ASSUMPTION] Names and semantics (frustum, capsule etc.) come from the math.

## Corrections to the scope (the assembly prevails) [PROOF]
- `eb4a90`: returns p itself when it is **OUTSIDE** (d² >= r²); inside, projects onto the surface.
- `eaefc0`: t = tmin if tmin > 1e-6; otherwise max(exit t limited by tmax, 0). It is not max(tmin, 0).
- `eaf980`: the 1,0001 multiplies det (limit of u and u+v); t receives the numerator and is only divided afterwards.
- `eaf460`: rereads the direction and `*u` after writing `*u`/`*v` (aliasing preserved).
- `eb4a90`, in the "outside" branch of the non-degenerate capsule: writes r[1] before reading p[2] (preserved).

## nan_only
Only in `eab5a0`, `eada30`, `eaf300` and `eb4a90`: the same slot is NaN on both sides, with a different payload
([ASSUMPTION] the compiler commuted add/mul operands). It does not count as a difference, as the briefing asks.

## Hits and counts (seed 1)
"Hit" = return 1; in `eb4a90` = disjoint output different from p (point inside, projected).
Those with void output have no fraction. In the extremes a low fraction is expected (broken fields).
On seeds 2 and 20261224 the fractions of the common cases vary by less than 0,5 point.

```
seed=1 N=400000 (+200000 extremos)
eae470 ponto_em_aabb             casos=600000 difs=0 nan_only=0 acertos_comuns=43.8% acertos_extremos=0.9%
eae020 esfera_toca_aabb          casos=600000 difs=0 nan_only=0 acertos_comuns=65.2% acertos_extremos=56.1%
eacc90 esfera_contem_esfera      casos=600000 difs=0 nan_only=0 acertos_comuns=46.6% acertos_extremos=5.0%
ead850 ponto_em_frustum          casos=600000 difs=0 nan_only=0 acertos_comuns=46.6% acertos_extremos=26.4%
eae620 esfera_em_frustum         casos=600000 difs=0 nan_only=0 acertos_comuns=60.9% acertos_extremos=35.7%
eae4f0 aabb_em_frustum           casos=600000 difs=0 nan_only=0 acertos_comuns=62.2% acertos_extremos=44.4%
eab4f0 aabb_para_min_max         casos=600000 difs=0 nan_only=0
eab5a0 aabb_cantos               casos=600000 difs=0 nan_only=754
eabfb0 ret2d_intersecta          casos=600000 difs=0 nan_only=0 acertos_comuns=45.2% acertos_extremos=15.0%
eada30 plano_de_3_pontos         casos=600000 difs=0 nan_only=5042
eaf300 raio_plano                casos=600000 difs=0 nan_only=1644 acertos_comuns=49.8% acertos_extremos=25.4%
eaf3a0 raio_esfera               casos=600000 difs=0 nan_only=0 acertos_comuns=72.2% acertos_extremos=60.8%
eaebe0 raio_esfera_limitado      casos=600000 difs=0 nan_only=0 acertos_comuns=55.8% acertos_extremos=56.8%
eaf980 raio_tri_uma_face         casos=600000 difs=0 nan_only=0 acertos_comuns=50.1% acertos_extremos=2.0%
eaed80 raio_tri_uma_face_ponto   casos=600000 difs=0 nan_only=0 acertos_comuns=36.8% acertos_extremos=1.6%
eaf460 segmento_tri_uv           casos=600000 difs=0 nan_only=0 acertos_comuns=58.8% acertos_extremos=3.7%
eaefc0 raio_aabb                 casos=600000 difs=0 nan_only=0 acertos_comuns=41.3% acertos_extremos=2.3%
eae9e0 segmento_aabb             casos=600000 difs=0 nan_only=0 acertos_comuns=40.3% acertos_extremos=1.6%
eb4a90 ponto_mais_proximo_capsula casos=600000 difs=0 nan_only=2432 acertos_comuns=38.6% acertos_extremos=36.8%
eae100 cilindro_toca_esfera      casos=600000 difs=0 nan_only=0 acertos_comuns=61.9% acertos_extremos=15.5%
eae6a0 raio_circulo_2d_limitado  casos=600000 difs=0 nan_only=0 acertos_comuns=56.0% acertos_extremos=55.4%
TOTAL difs=0
```

## Reproduce
```
cmake -S . -B build && cmake --build build --target cola_runner
./build/cola_runner D3_280_x64.exe 400000 --seed 1
```

## Pending items
- Nothing added to `funcoes.lista`/DLL hook (out of scope).

# Phase 3 SWEEP-1: result

Binary: `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`), read from a local copy. Addresses without the `0x140` prefix.

## Verdict
**30 of 30 implemented (the whole LOTE1), 0 differences** with 3 seeds (1, 2 and 0x5eed1234), N=300000 + 150000 extremes
(450000 cases per function and per seed). **None skipped**: there is no FMOD, lib, global or protobuf in the batch.

## Files
- `include/d3priv/util_a.hpp`, `src/portable/util_a.cpp` (new)
- `tools/utila_runner.cpp` (new), `CMakeLists.txt` (util_a.cpp in the lib + `utila_runner` target)

## Functions
`590fc0 115180 1189e0 c06e10 1c0120 6bb140 c0ead0 a044b0 5d3c60 51ce40 57dad0 394e30 7321e0 888ce0 3d0d70
251e50 59b8b0 5d6eb0 59d320 839af0 8f4d50 1d24a0 361070 3616f0 3628f0 4d58d0 165a80 a8ddf0 abff70 c076c0`

- Helpers: `189c10` (`rng_mwc`, rnd_b) and `eac2e0`/`eabfa0` (`ret2d_largura/altura`, col_b) reused by include;
  `59b870` ported as an internal helper of `59b8b0`.
- DEDUP **[PROOF]**: none of the 30 addresses appears in `include/`, `src/` or `tools/*.cpp` before this batch.

## Findings [PROOF] (assembly + differential)
- `115180` **is not the standard lookup2**: it adds to `c` the remainder (`len % 12`), not the total length. The initial
  "textbook" port diverged in about 89% of the cases.
- `1c0120`: double-buffer MT19937, `{u32 idx; u32 mt[1248]; u32 mascara}` (0x1388 bytes); the mask of the
  1st tempering step comes from the state (+0x1384). The `mt[624]` layout of the briefing and the CSV is wrong.
- `51ce40`: h is multiplied by `0x3fee8ec8966a768f` (0,95492963…, 3/π with π in float), so h is in
  radians; uses the CRT's `fmod`.
- `59b8b0`: type 3 calls `59b870`, which uses `powf`.
- `3616f0`: in circle mode, NaN counts as "inside" (`setbe`).
- `394e30`: zero **or NaN** range returns `base` without consuming the RNG.
- `8f4d50`: it is a segment ab × cd intersection (the CSV name "triangle" does not describe what it does).

## Harness
- ms_abi + mmap; compares the whole buffer and the return; internal pointers are swapped only during the call.
- NaN with different bits on both sides is tolerated only in float/double output (column `nan_only`); integers are bit by bit.
- The host's `fmod` and `powf` are written into the IAT (the same on both sides). **Limit**: the parity of `51ce40` and
  `59b8b0` type 3 with the game's CRT is not tested; `fmod` is exact, `powf` may differ in ULP in ucrtbase
  **[ASSUMPTION]**.
- `3616f0`/`3628f0`: large struct with only the fields read filled in.

## Sensitivity
30 mutants (one per function), **30 flagged**. In the 1st round 3 got through: two for lack of a boundary case in the
generator (`51ce40` h6=6 and `59d320` nx=±0.999; generators fixed) and one equivalent mutant in `3d0d70`
(it only changed the path with NaN; replaced).

## Output (seed 1; seeds 2 and 0x5eed1234 also TOTAL difs=0)
```
hash_fnv1a_8                     casos=450000 difs=0 nan_only=0 ret!=0=100%
hash_jenkins_lookup2             casos=450000 difs=0 nan_only=0 ret!=0=100%
hash_lookup3_2                   casos=450000 difs=0 nan_only=0 ret!=0=0%
hash_lookup3_le                  casos=450000 difs=0 nan_only=0 ret!=0=100%
mt19937_next                     casos=450000 difs=0 nan_only=0 ret!=0=100%
hash_combina_chave               casos=450000 difs=0 nan_only=0 ret!=0=100%
hash_par_u64_u8                  casos=450000 difs=0 nan_only=0 ret!=0=100%
base64_codifica                  casos=450000 difs=0 nan_only=0 ret!=0=73%
cor_premultiplica_rgba           casos=450000 difs=0 nan_only=0 ret!=0=86%
cor_hsv_para_rgb                 casos=450000 difs=0 nan_only=0 ret!=0=100%
curva_amostra_aleatoria          casos=450000 difs=0 nan_only=0 ret!=0=73%
rng_base_mais_faixa              casos=450000 difs=0 nan_only=0 ret!=0=99%
rng_raio_anel                    casos=450000 difs=0 nan_only=0 ret!=0=81%
rng_faixa_por_flag               casos=450000 difs=0 nan_only=0 ret!=0=0%
fmod_positivo_float              casos=450000 difs=0 nan_only=49 ret!=0=86%
tempo_hmsc_para_unidades         casos=450000 difs=0 nan_only=0 ret!=0=96%
curva_atenuacao                  casos=450000 difs=0 nan_only=0 ret!=0=91%
spline_catmull_rom               casos=450000 difs=0 nan_only=996 ret!=0=0%
quat_de_vetor                    casos=450000 difs=0 nan_only=504 ret!=0=0%
limita_alcance_2d                casos=450000 difs=0 nan_only=0 ret!=0=46%
segmento_cruza_triangulo_2d      casos=450000 difs=0 nan_only=49 ret!=0=50%
dist2_ponto_projetado            casos=450000 difs=0 nan_only=1567 ret!=0=99%
rect_normaliza                   casos=450000 difs=0 nan_only=0 ret!=0=0%
rect_ou_circulo_contem           casos=450000 difs=0 nan_only=0 ret!=0=42%
mapa_transforma_ponto            casos=450000 difs=0 nan_only=1539 ret!=0=0%
aabb_centro_de_lista             casos=450000 difs=0 nan_only=0 ret!=0=0%
media_movel_insere               casos=450000 difs=0 nan_only=1031 ret!=0=0%
media_incremental                casos=450000 difs=0 nan_only=0 ret!=0=0%
estatistica_acumula              casos=450000 difs=0 nan_only=0 ret!=0=0%
media_ponderada_taxa             casos=450000 difs=0 nan_only=178 ret!=0=68%
TOTAL difs=0 seed=1 N=300000
```

## Reproduce
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target utila_runner
build/utila_runner D3_280_x64.exe --seed 1
```

Names and semantics of the functions are [ASSUMPTION]. ctest: 10/10 without failure (3 `*_vs_original` skipped). Nothing committed.

# Phase 3 SWEEP-2: result

Binary: `D3_280_x64.exe`, read from a local copy. Addresses without the `0x140` prefix. Assembly read with `objdump`.

## Verdict
**33 of 33 implemented (the whole lote2), 0 differences** on seeds 1, 2 and 0x5eed1234, with N=300000 + 150000
extremes (450000 cases per function and per seed). **None skipped**: there is no FMOD, lib, protobuf or indirect call.
DEDUP **[PROOF]**: none of the 33 addresses appeared in `include/`, `src/` or `tools/*.cpp`.

## Files
- `include/d3priv/util_b.hpp`, `src/portable/util_b.cpp` (new)
- `tools/utilb_runner.cpp` (new), `CMakeLists.txt` (util_b.cpp in the lib + `utilb_runner` target)

## Functions
`c1daa0 15ec80 4d1660 4d19e0 4d5600 837390 3aacb0 3d66c0 3d6730 8e6f00 7cfd30 7e5600 7d03c0 166060 abfea0
27cd60 4c1f70 89fa80 923720 9237a0 744930 588d80 5d5290 5d6540 8a3bb0 5d0e50 5d1690 5d2f50 5d1de0 5d2490
6c71d0 586c70 587500` (+ helper `587220`, internal to `586c70`).
Reuse by include: `18c7b0` (mov_a), `17d510` (anim_c), `189c10` (rnd_b).

## Findings [PROOF] (assembly + differential)
- `4d19e0` ignores the return of `4d1660`; with `i==0` and `n<=1` it uses 3 uninitialized stack floats.
- `4d5600`: in a coincident pair, `repouso*0.5` goes into the returned sum even when nothing is moved.
- `5d2490`: the 1st pass computes `d*(s*t)` and the 3rd `(d*s)*t`; the rounding differs, the two cannot be factored.
- `5d1de0`: fast inverse root (`0x5f3759df`); stack buffer for at most 16 segments.
- `5d2f50`: the CSV note "uses expf" is wrong (there is no call).
- `5d6540`: lookup in a `std::map` with keys 1..147 and, at the 148th, 0x9a, with its own offset.
- `6c71d0`: the input and output pointers advance per band, not only per sample.
- `586c70`: type 4 (and outside 1..7) returns without writing anything.
- `587500`: the cache validity tests the bits of `1/dt` as an integer.

## Limits (domain not tested)
- `15ec80`: `bitpos+nbits` that overflows u32 is not generated (the original would write outside the buffer).
- `4d19e0`: only `n>=2`. `4d1660`: `i` in `[0, n]`.
- `4d5600`, `586c70`, `587500`: indices and lists always valid; `587500` with 2+ keys and hint `>=0`.
- `5d1de0`: `nseg<=16`. The port stops at 16; the original would corrupt the stack.
- `586c70`: tree always finite (children with index greater than the parent).
- `27cd60`: the host's `cosf` on both sides. Parity with the `cosf` of the game's CRT **not** tested **[ASSUMPTION]**.
- `5d1de0` reads the security cookie from the stack (`.data`, 0x141415000). It is not game state; ported without it.
- NaN with different bits on both sides is tolerated only in float/double output (column `nan_only`). In
  `fita_gera_malha` it reaches 12% of the cases, coming from the extremes; the other cases are compared bit by bit.

## Coverage and sensitivity
- gcov of `util_b.cpp` (N=100000): 100% of the lines and branches executed; 99,46% taken both ways.
  The two branches that are missing are the `k<16` guard of `5d1de0` (outside the domain).
- 33 mutants (one per function), **33 flagged**.

Names and semantics of the functions are [ASSUMPTION].

## Output (seed 1; seeds 2 and 0x5eed1234 also TOTAL difs=0)
```
i32_para_texto                   casos=450000 difs=0 nan_only=0 ret!=0=100%
bits_copia_para_buffer           casos=450000 difs=0 nan_only=0 ret!=0=79%
pano_normal_de_vertice           casos=450000 difs=0 nan_only=35 ret!=0=79%
pano_area_normal                 casos=450000 difs=0 nan_only=398 ret!=0=0%
pano_resolve_restricoes          casos=450000 difs=0 nan_only=24 ret!=0=71%
transform_inverte                casos=450000 difs=0 nan_only=9115 ret!=0=87%
transform_inverte_escala         casos=450000 difs=0 nan_only=1399 ret!=0=87%
transform_desloca                casos=450000 difs=0 nan_only=59 ret!=0=0%
transform_aplica                 casos=450000 difs=0 nan_only=1138 ret!=0=0%
segmento_prepara                 casos=450000 difs=0 nan_only=0 ret!=0=0%
raio_cruza_plano_eixo            casos=450000 difs=0 nan_only=0 ret!=0=63%
alcance_predicado                casos=450000 difs=0 nan_only=0 ret!=0=90%
no_vizinho_no_raio               casos=450000 difs=0 nan_only=0 ret!=0=36%
triangulo_interseccao            casos=450000 difs=0 nan_only=259 ret!=0=63%
fracao_de_pontuacao              casos=450000 difs=0 nan_only=594 ret!=0=99%
media_incremental_u64            casos=450000 difs=0 nan_only=0 ret!=0=0%
oscilacao_cos                    casos=450000 difs=0 nan_only=0 ret!=0=0%
rect_reduz_40pct                 casos=450000 difs=0 nan_only=0 ret!=0=0%
rect_desloca_por_direcao         casos=450000 difs=0 nan_only=0 ret!=0=0%
temporizador_avanca              casos=450000 difs=0 nan_only=0 ret!=0=0%
temporizador_avanca_razao        casos=450000 difs=0 nan_only=0 ret!=0=0%
rng_faixa_flags                  casos=450000 difs=0 nan_only=2 ret!=0=99%
rng_par_normalizado              casos=450000 difs=0 nan_only=350 ret!=0=0%
imagem_soma_saturada_a           casos=450000 difs=0 nan_only=0 ret!=0=0%
imagem_soma_saturada_b           casos=450000 difs=0 nan_only=0 ret!=0=0%
fita_emite_vertices              casos=450000 difs=0 nan_only=1828 ret!=0=0%
fita_caixa_envolvente            casos=450000 difs=0 nan_only=0 ret!=0=0%
fita_integra                     casos=450000 difs=0 nan_only=229 ret!=0=0%
fita_tangentes                   casos=450000 difs=0 nan_only=691 ret!=0=0%
fita_gera_malha                  casos=450000 difs=0 nan_only=54190 ret!=0=0%
envelope_por_amplitude           casos=450000 difs=0 nan_only=798 ret!=0=8%
curva_anim_avalia                casos=450000 difs=0 nan_only=2 ret!=0=0%
curva_anim_interpola             casos=450000 difs=0 nan_only=357 ret!=0=0%
TOTAL difs=0 seed=1 N=300000
```

## Reproduce
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target utilb_runner
build/utilb_runner D3_280_x64.exe --seed 1
```
ctest: 10/10 without failure (3 `*_vs_original` skipped). Nothing committed.

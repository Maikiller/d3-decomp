# Fase 3 SWEEP-1: resultado

Binário: `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`), lido de cópia local. Endereços sem o prefixo `0x140`.

## Veredito
**30 de 30 implementadas (LOTE1 inteiro), 0 diferenças** com 3 seeds (1, 2 e 0x5eed1234), N=300000 + 150000 extremos
(450000 casos por função e por seed). **Nenhuma pulada**: não há FMOD, lib, global nem protobuf no lote.

## Arquivos
- `include/d3priv/util_a.hpp`, `src/portable/util_a.cpp` (novos)
- `tools/utila_runner.cpp` (novo), `CMakeLists.txt` (util_a.cpp na lib + alvo `utila_runner`)

## Funções
`590fc0 115180 1189e0 c06e10 1c0120 6bb140 c0ead0 a044b0 5d3c60 51ce40 57dad0 394e30 7321e0 888ce0 3d0d70
251e50 59b8b0 5d6eb0 59d320 839af0 8f4d50 1d24a0 361070 3616f0 3628f0 4d58d0 165a80 a8ddf0 abff70 c076c0`

- Helpers: `189c10` (`rng_mwc`, rnd_b) e `eac2e0`/`eabfa0` (`ret2d_largura/altura`, col_b) reusados por include;
  `59b870` portado como helper interno de `59b8b0`.
- DEDUP **[PROVA]**: nenhum dos 30 endereços aparece em `include/`, `src/` ou `tools/*.cpp` antes deste lote.

## Achados [PROVA] (assembly + diferencial)
- `115180` **não é o lookup2 padrão**: soma em `c` o resto (`len % 12`), não o comprimento total. O porte
  inicial, "de livro", divergiu em cerca de 89% dos casos.
- `1c0120`: MT19937 em buffer duplo, `{u32 idx; u32 mt[1248]; u32 mascara}` (0x1388 bytes); a máscara do
  1º passo do tempering vem do estado (+0x1384). O layout `mt[624]` do briefing e do CSV está errado.
- `51ce40`: h é multiplicado por `0x3fee8ec8966a768f` (0,95492963…, 3/π com π em float), então h está em
  radianos; usa `fmod` da CRT.
- `59b8b0`: o tipo 3 chama `59b870`, que usa `powf`.
- `3616f0`: no modo círculo, NaN conta como "dentro" (`setbe`).
- `394e30`: faixa zero **ou NaN** devolve `base` sem consumir o RNG.
- `8f4d50`: é cruzamento de segmento ab × cd (o nome "triângulo" do CSV não descreve o que ela faz).

## Harness
- ms_abi + mmap; compara o buffer inteiro e o retorno; ponteiros internos são trocados só durante a chamada.
- NaN com bits diferentes nos dois lados é tolerado só em saída float/double (coluna `nan_only`); inteiro é bit a bit.
- `fmod` e `powf` do host são escritos na IAT (os mesmos dos dois lados). **Limite**: a paridade de `51ce40` e
  `59b8b0` tipo 3 com a CRT do jogo não é testada; `fmod` é exato, `powf` pode diferir em ULP na ucrtbase
  **[SUPOSIÇÃO]**.
- `3616f0`/`3628f0`: struct grande com só os campos lidos preenchidos.

## Sensibilidade
30 mutantes (um por função), **30 acusados**. Na 1ª rodada passaram 3: dois por falta de caso de fronteira no
gerador (`51ce40` h6=6 e `59d320` nx=±0.999; geradores corrigidos) e um mutante equivalente em `3d0d70`
(só mudava o caminho com NaN; trocado).

## Saída (seed 1; seeds 2 e 0x5eed1234 também TOTAL difs=0)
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

## Reproduzir
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target utila_runner
build/utila_runner D3_280_x64.exe --seed 1
```

Nomes e semântica das funções são [SUPOSIÇÃO]. ctest: 10/10 sem falha (3 `*_vs_original` pulados). Nada commitado.

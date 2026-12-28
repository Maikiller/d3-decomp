# Fase 3 SWEEP-2: resultado

Binário: `D3_280_x64.exe`, lido de cópia local. Endereços sem o prefixo `0x140`. Assembly lido por `objdump`.

## Veredito
**33 de 33 implementadas (lote2 inteiro), 0 diferenças** nas seeds 1, 2 e 0x5eed1234, com N=300000 + 150000
extremos (450000 casos por função e por seed). **Nenhuma pulada**: não há FMOD, lib, protobuf nem chamada indireta.
DEDUP **[PROVA]**: nenhum dos 33 endereços aparecia em `include/`, `src/` ou `tools/*.cpp`.

## Arquivos
- `include/d3priv/util_b.hpp`, `src/portable/util_b.cpp` (novos)
- `tools/utilb_runner.cpp` (novo), `CMakeLists.txt` (util_b.cpp na lib + alvo `utilb_runner`)

## Funções
`c1daa0 15ec80 4d1660 4d19e0 4d5600 837390 3aacb0 3d66c0 3d6730 8e6f00 7cfd30 7e5600 7d03c0 166060 abfea0
27cd60 4c1f70 89fa80 923720 9237a0 744930 588d80 5d5290 5d6540 8a3bb0 5d0e50 5d1690 5d2f50 5d1de0 5d2490
6c71d0 586c70 587500` (+ helper `587220`, interno de `586c70`).
Reuso por include: `18c7b0` (mov_a), `17d510` (anim_c), `189c10` (rnd_b).

## Achados [PROVA] (assembly + diferencial)
- `4d19e0` ignora o retorno de `4d1660`; com `i==0` e `n<=1` usa 3 floats de pilha não inicializados.
- `4d5600`: em par coincidente, `repouso*0.5` entra na soma retornada mesmo quando nada é movido.
- `5d2490`: o 1º passe calcula `d*(s*t)` e o 3º `(d*s)*t`; o arredondamento difere, não dá para fatorar os dois.
- `5d1de0`: raiz inversa rápida (`0x5f3759df`); buffer de pilha para no máximo 16 segmentos.
- `5d2f50`: a observação "usa expf" do CSV está errada (não há chamada).
- `5d6540`: busca em `std::map` com chaves 1..147 e, no 148º, 0x9a, com deslocamento próprio.
- `6c71d0`: os ponteiros de entrada e saída avançam por banda, não só por amostra.
- `586c70`: tipo 4 (e fora de 1..7) retorna sem escrever nada.
- `587500`: a validade do cache testa os bits do `1/dt` como inteiro.

## Limites (domínio não testado)
- `15ec80`: `bitpos+nbits` que estoura u32 não é gerado (a original escreveria fora do buffer).
- `4d19e0`: só `n>=2`. `4d1660`: `i` em `[0, n]`.
- `4d5600`, `586c70`, `587500`: índices e listas sempre válidos; `587500` com 2+ chaves e dica `>=0`.
- `5d1de0`: `nseg<=16`. O porte para em 16; a original corromperia a pilha.
- `586c70`: árvore sempre finita (filhos com índice maior que o pai).
- `27cd60`: `cosf` do host nos dois lados. Paridade com a `cosf` da CRT do jogo **não** testada **[SUPOSIÇÃO]**.
- `5d1de0` lê o cookie de segurança da pilha (`.data`, 0x141415000). Não é estado do jogo; portada sem ele.
- NaN com bits diferentes nos dois lados é tolerado só em saída float/double (coluna `nan_only`). Em
  `fita_gera_malha` chega a 12% dos casos, vindos dos extremos; os outros casos são comparados bit a bit.

## Cobertura e sensibilidade
- gcov de `util_b.cpp` (N=100000): 100% das linhas e dos ramos executados; 99,46% tomados nos dois sentidos.
  Os dois ramos que faltam são a guarda `k<16` de `5d1de0` (fora do domínio).
- 33 mutantes (um por função), **33 acusados**.

Nomes e semântica das funções são [SUPOSIÇÃO].

## Saída (seed 1; seeds 2 e 0x5eed1234 também TOTAL difs=0)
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

## Reproduzir
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target utilb_runner
build/utilb_runner D3_280_x64.exe --seed 1
```
ctest: 10/10 sem falha (3 `*_vs_original` pulados). Nada commitado.

# Fase 3 COL-1: resultado (2026-12-24)

**21 de 21 implementadas, 0 puladas, 0 DIFERENÇAS** nas seeds 1, 2 e 20261224.
Exe `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`, o da análise estática).

## Arquivos
- `include/d3priv/col_a.hpp`, `src/portable/col_a.cpp` (novos)
- `tools/cola_runner.cpp` (novo)
- `CMakeLists.txt` (col_a.cpp na lib + alvo `cola_runner`)
- Reuso: `raio_circulo_2d` (`eaee20`) de `mov_b`. `segmento_triangulo`/`raio_triangulo_ponto` de `mov_b`
  são **outros endereços** (`eaf6f0`/`eaece0`, outras contas), por isso não servem para `eaf980`/`eaed80`/`eaf460`.

## Método
- [PROVA] Assinaturas e layouts confirmados por assembly (`.pdata` + capstone, constantes lidas do exe).
  Não usei o pseudo-código da ponte (só `/estado`).
- [PROVA] Diferencial do buffer inteiro (entradas + saídas) e do retorno (ponteiro: offset); saídas sobrepostas
  às entradas e ponteiros nulos onde a original aceita. 400k dirigidos/brutos (~80/20) + 200k extremos por função.
- [PROVA] Sensibilidade: numa cópia em /tmp troquei `>` por `>=` em `eacc90` (3617 difs) e `>=` por `>`
  em `eaed80` (2 difs, só no limite exato). O runner acusou os dois.
- [SUPOSIÇÃO] Nomes e semântica (frustum, cápsula etc.) vêm das contas.

## Correções ao escopo (vale o assembly) [PROVA]
- `eb4a90`: devolve o próprio p quando ele está **FORA** (d² >= r²); dentro, projeta na superfície.
- `eaefc0`: t = tmin se tmin > 1e-6; senão max(t de saída limitado por tmax, 0). Não é max(tmin, 0).
- `eaf980`: o 1,0001 multiplica o det (limite de u e u+v); t recebe o numerador e só depois é dividido.
- `eaf460`: relê a direção e `*u` depois de escrever `*u`/`*v` (aliasing preservado).
- `eb4a90`, no ramo "fora" da cápsula não degenerada: escreve r[1] antes de ler p[2] (preservado).

## nan_only
Só em `eab5a0`, `eada30`, `eaf300` e `eb4a90`: o mesmo slot é NaN nos dois lados, com payload diferente
([SUPOSIÇÃO] o compilador comutou operandos de add/mul). Não conta como diferença, como pede o briefing.

## Acertos e contagens (seed 1)
"Acerto" = retorno 1; em `eb4a90` = saída disjunta diferente de p (ponto dentro, projetado).
As de saída void não têm fração. Nos extremos a fração baixa é esperada (campos estragados).
Nas seeds 2 e 20261224 as frações dos comuns variam menos de 0,5 ponto.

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

## Reproduzir
```
cmake -S . -B build && cmake --build build --target cola_runner
./build/cola_runner D3_280_x64.exe 400000 --seed 1
```

## Pendências
- Nada adicionado a `funcoes.lista`/gancho na DLL (fora do escopo).

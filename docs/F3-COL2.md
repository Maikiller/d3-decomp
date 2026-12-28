# Fase 3 COL-2: resultado (2026-12-24)

**26 de 26 implementadas, 0 puladas, 0 DIFERENÇAS** nas seeds 1, 2 e 20261224
(400k dirigidos/brutos ~80/20 + 200k extremos = 600k casos por função e por seed).
Exe `D3_280_x64.exe` (sha256 `753d5f79…dd23cc4`).

## Arquivos
- `include/d3priv/col_b.hpp`, `src/portable/col_b.cpp` (novos)
- `tools/colb_runner.cpp` (novo; `--so <trecho>` roda uma função só)
- `CMakeLists.txt` (col_b.cpp na lib + alvo `colb_runner`)
- Reuso: `raio_esfera_limitado` e `cilindro_toca_esfera` (col_a); `quat_rotaciona_vec3` (mov_a, mesmas
  contas de `5ab8a0` e `18c7b0`). Nenhum outro `.cpp` alterado.

## Método
- [PROVA] Assinaturas e layouts lidos do assembly (`.pdata` + capstone, constantes do exe). Sem pseudo-código.
- [PROVA] Diferencial do buffer inteiro (entradas + saídas) e do retorno, com saídas sobrepostas às
  entradas e ponteiros nulos onde a original aceita. Nas saídas inteiras, `nan_only` fica desligado.
- [PROVA] Sensibilidade: 5 mutações numa cópia em /tmp, todas acusadas (100k): `eafbe0` `>=`→`>` (7420 difs),
  `eafeb0` `>`→`>=`/NaN (3471), `837a60` `>=`→`>` (5989), `eab0f0` operandos do max trocados (6137),
  `eaf0a0` sem atualizar o t rejeitado (13925).
- [PROVA] `ctest`: 10 passaram, sendo 3 `*_vs_original` marcados Skipped (sem D3_EXE/Unicorn).
- [SUPOSIÇÃO] Nomes e semântica das structs vêm das contas.

## PULADAS
Nenhuma. `eab0f0` (marcada FORA no CSV por percorrer ponteiros) foi portada: o layout fecha no assembly
e o harness monta a lista no buffer, relocando os ponteiros em cada lado.

## Correções ao escopo (vale o assembly) [PROVA]
- `eafbe0`: acerto é `r² >= d²` (não estrito); `r` é opcional e escrito mesmo sem acerto.
- `eafeb0`: 5 args (`e, d, h, *tmin, *tmax`), relidos da memória (tmin e tmax podem ser o mesmo).
- `eaf0a0`: `*t = 1.0` é escrito antes de ler a direção; o t lateral rejeitado continua no `min` com as
  tampas; acerto lateral ainda testa as tampas.
- `eae370`: com segmento <= 1e-6 a direção fica sem normalizar e tmax = 0 (não é indefinida).
- `eae200`: retorno é `int` bem definido nos dois caminhos.
- `eab0f0`: `s+0x98` aponta para uma cabeça cujo 1º campo é o primeiro nó; nó = `{obj, ?, prox(+0x10)}`.
- `837a60`: não tem `idiv`; só `8cd940` tem (dividendo sempre >= 0).

## Cuidados para o gancho na DLL
- `8cd940` não guarda divisor 0 (igual à original: derruba o processo). O runner nunca gera divisor 0 nem
  escreve `ox` sobre `g[1]`.
- `eac2e0`/`eabfa0` têm 10/11 bytes: portadas, mas sem espaço para gancho [SUPOSIÇÃO].
- [SUPOSIÇÃO] Constantes em `.data` tratadas como fixas: eixo da cápsula `(1,0,0)` em `1413e0c40`
  (o eixo local é **X**, não Z como o escopo supunha) e √3 em `1413e02b0`.
- Nada adicionado a `funcoes.lista`/DLL (fora do escopo).

## nan_only
Só em `eabe70` e `eab670`: NaN nos dois lados com payload diferente (ordem de operandos em
`quat_rotaciona_vec3` difere da de `5ab8a0`; [SUPOSIÇÃO] é a causa). Não conta como diferença.

## Acertos e contagens (seed 1)
"Acerto": retorno 1; `eafc80` = ponto dentro; `eb60b0` = não caiu no 1/3; `eabba0` = retângulo movido;
`837a60` = índice != -1; `8cd940` = bloco x >= 0. Sem fração = função void/float. Nos extremos a fração
baixa é esperada. `eafc80`, `837a60`, `slab_eixo` ficam em ~33%; `eabba0` em 82%.
`eae770` estava em 24% e o gerador foi ajustado (yaw na maioria) para 43%.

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
Seeds 2 e 20261224: `TOTAL difs=0`; frações comuns variam menos de 0,5 ponto.

## Reproduzir
```
cmake -S . -B build && cmake --build build --target colb_runner
./build/colb_runner D3_280_x64.exe 400000 --seed 1
```

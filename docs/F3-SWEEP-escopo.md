# Fase 3 — varredura final de folhas puras (só análise)

Data: 2026-12-24. Binário `D3_280_x64.exe`. Lista: `sweep-puras.csv`. Endereços sem o prefixo `0x140`.

## Veredito

**O filão está no fim, mas não secou.** Há um LOTE1 coeso de 30 folhas e um lote 2 de 33. Depois disso,
o que sobra de puro no código do jogo é, até onde vi, travessia de struct/contêiner e código gerado: pouco
valor para o custo do gerador. **[SUPOSIÇÃO]**, porque li só uma amostra (ver Limites).

## Método

- **[PROVA]** Exe lido direto (só leitura) com capstone, usando os limites de função do Ghidra
  (`work/cat/ghidra-v2.txt`, 60.152 funções). A análise estática respondeu à listagem; não a usei para pseudo-código.
- **[PROVA]** Pureza por fecho de chamadas diretas. Marca impura: chamada indireta, TLS, `lock`/`xchg`,
  `.data` fora o cookie, import fora de mem*/str*/math, chamada a alvo sem função.
- Novas = fora dos CSVs anteriores, de `src/`, `include/`, `tests/` e dos rótulos de biblioteca de `work/cat/`.
- `f1-m4-grupos-jogo.csv` quase não ajudou: 4.323 das 4.508 puras novas não têm grupo. Agrupei por região.

## Contagem

| Universo | Funções |
|---|---|
| Puras pelo fecho | 8.221 |
| Já vistas | 312 |
| Com rótulo de biblioteca | 1.194 |
| Novas, sem rótulo, ≥ 12 instruções | 4.508 |
| Dessas, código do jogo (< `c70000`) | 3.402 |
| Menos protobuf (heurística: chama helper de protobuf ou é rotulada) | 2.880 |
| Dessas, ≥ 40 instruções | 732 |
| Com ≥ 3 operações float / ≥ 10 operações de bit | 98 / 141 (podem se sobrepor) |

### Grupos varridos

| Grupo (região) | Funções | Impuras (estado) | Puras novas ≥ 12 |
|---|---|---|---|
| hash/util `11xxxx` | 448 | 342 | 41 |
| RNG `1cxxxx` | 267 | 244 | 13 |
| minimapa `36xxxx` | 46 | 36 | 6 |
| pano/partícula `4dxxxx–4fxxxx` | 584 | 500 | 48 |
| cor/curva `51xxxx–59xxxx` | 2369 | 1987 | 155 |
| fita/spline `5dxxxx` | 250 | 196 | 34 |
| navegação `83xxxx–8axxxx` | 2088 | 1734 | 260 |
| geometria `8exxxx–8fxxxx` | 587 | 483 | 66 |
| regex/codec `a0xxxx` | 108 | 54 | 44 |
| hash/formatação `c0xxxx–c5xxxx` | 1644 | 1128 | 233 |

Os nomes de região são **[SUPOSIÇÃO]**.

No CSV: **63 puras** (30 LOTE1 + 33 lote 2) e **14 de estado** (chamadores impuros das candidatas).

## Fora: biblioteca de terceiros (puro, mas não é o jogo)

- **FMOD** `c80000–d6c000`: kernels de mix, FFT/DCT, conversão PCM (1/32767), biquads. É o maior bolsão
  numérico do exe. **[PROVA]** strings `Contrib\fmodstu` e chamadores FMOD nas faixas `c80000–d4a000`;
  **[SUPOSIÇÃO]** que `d4a000–d54000` (FFT, sem string própria) também seja: só 4 chamadores externos,
  2 deles rotulados FMOD. Ou seja, o "áudio/DSP" do briefing existe, mas é quase todo middleware.
- **FreeType / zlib** `d68000–de1000`.
- **Domino** (física da Blizzard) `e40000–e80000`: 455 funções, 56 puras novas, várias com muita conta float.
  **[PROVA]** strings `2_8_0\Contrib`. É a única reserva grande de "física extra"; decidir se entra no escopo
  antes de gastar lote nela. Não a amostrei.
- **CRT** `c70000–c74000`.
- **Cripto/bignum** (fronteira já fixada): `1167d0` e `117150` (transformadas de hash por blocos, com
  `117ab0`, `117bc0`, `1159b0`, `115ae0`), `c23f70` (constantes do MD5), `8fcf70`/`8fd0c0`/`8fb3a0` (cifra com
  rotações dependentes de dado), `bf5fd0`/`bf6220` (checagem de chave). **[SUPOSIÇÃO]** na identificação do
  algoritmo, exceto as constantes citadas.

## LOTE1 (30)

| Família | Funções |
|---|---|
| Hash / RNG / codec (8) | `590fc0` `115180` `1189e0` `c06e10` `1c0120` `6bb140` `c0ead0` `a044b0` |
| Cor / curva / número (10) | `5d3c60` `51ce40` `57dad0` `394e30` `7321e0` `888ce0` `3d0d70` `251e50` `59b8b0` `5d6eb0` |
| Geometria (8) | `59d320` `839af0` `8f4d50` `1d24a0` `361070` `3616f0` `3628f0` `4d58d0` |
| Estatística (4) | `165a80` `a8ddf0` `abff70` `c076c0` |

Ordem: hash/codec (assinatura trivial) → RNG e curvas (dependem de `189c10`, já portada) → geometria →
estatística.

## Geradores e armadilhas

- **G-bytes:** n 0–100 e cada resto de 0–12; em lookup3, desalinhamento 0–3 (o caminho muda). Buffer com folga.
- **G-mt:** idx em {0, 1, 623, 624, 625}; comparar o estado inteiro depois.
- **G-rng:** estado de 64 bits aleatório; comparar também o estado de saída.
- **G-float:** ±0, ±inf, NaN, denormais, limiares das constantes (1e-6, 0.999, 0.5).
- `cvttss2si` em `3d0d70` e `251e50`: fora de faixa devolve o inteiro indefinido; cast direto em C++ é UB,
  usar o intrínseco.
- `165a80`: `idiv` pela capacidade; gerar cap ≥ 1 e contador ≥ 0.
- `361070`: divide pela largura/altura sem guarda.
- `3616f0`, `3628f0`, `4d1660`: offsets acima de 0x12000; alocar a struct inteira.
- `839af0`, `8f4d50`, `1d24a0`: 5 argumentos (5º na pilha); conferir suporte no `gen.py`.
- `51ce40`: chama o `fmod` da CRT dentro do exe (`51c1d0`); a reimplementação precisa dar o mesmo bit.

## Limites

- Li o assembly de cerca de 130 candidatas, escolhidas por densidade de float/bit. Várias só pelo começo:
  as assinaturas do lote 2 **não estão pinadas** (`?` no CSV).
- Assinaturas e layouts do LOTE1 saem da leitura do assembly, sem execução: conferir ao portar.
- Funções sem entrada no Ghidra ficam fora. Saltos por registrador (tabelas de salto) foram aceitos como
  puros sem validar os destinos.
- O fecho é por chamada direta; escrita por ponteiro que venha da própria struct de entrada conta como pura.

# Recontagem das "nao sei": o alvo real de decode manual

Gerado por `python3 -I tools/f1_recount.py` (nao editar a mao). Lista: `docs/data/recount-naosei.csv`.
Tudo e **hipotese de triagem**: `mapa/funcoes-v2.csv` nao foi alterado.

## As 33.428 "nao sei"

| Categoria | Funcoes | Bytes |
|---|---:|---:|
| provavel-lib | 6666 | 1921868 |
| provavel-gerado | 7029 | 588512 |
| provavel-jogo | 8230 | 2749092 |
| sem-sinal | 11503 | 3218144 |
| **total** | **33428** | **8477616** |

## Estimativa do alvo de decode manual

| Parcela | Funcoes | Bytes |
|---|---:|---:|
| jogo ja no mapa (4 confirmadas + resto hipotese), sem funclet/thunk | 2922 | 784291 |
| provavel-jogo | 8230 | 2749092 |
| sem-sinal | 11503 | 3218144 |
| **ALVO (teto)** | **22655** | **6751527** |
| piso: so o que tem sinal de jogo | 11152 | 3533383 |
| meio: piso + sem-sinal abaixo de 0x140722400 | 19616 | 5972980 |

- Sem-sinal abaixo de 0x140722400: 8464 (2439597 bytes). Acima: 3039 (778547 bytes).
- Do grupo "jogo" do mapa sairam 113 funclets/thunks (991 bytes).
- Fora da conta: 320 "compartilhada" (26582 bytes).

## Por sinal (a primeira regra que casa vence)

| Categoria | Sinal | Funcoes | Bytes |
|---|---|---:|---:|
| provavel-lib | faixa-lib | 4198 | 1292680 |
| provavel-lib | vizinhanca-lib | 1321 | 336888 |
| provavel-lib | chamadores | 635 | 183456 |
| provavel-lib | nvapi | 469 | 93319 |
| provavel-lib | m2-bignum | 40 | 13108 |
| provavel-lib | string-lib | 3 | 2417 |
| provavel-gerado | funclet-eh | 4192 | 220170 |
| provavel-gerado | init-estatico | 1486 | 281891 |
| provavel-gerado | vizinhanca-gerado | 684 | 80179 |
| provavel-gerado | thunk | 667 | 6272 |
| provavel-jogo | vizinhanca-jogo | 4972 | 1336085 |
| provavel-jogo | chamadores | 1633 | 434398 |
| provavel-jogo | m4-grupo | 877 | 284014 |
| provavel-jogo | onlineservice | 517 | 151615 |
| provavel-jogo | string-jogo | 191 | 497015 |
| provavel-jogo | chama-jogo | 40 | 45965 |
| sem-sinal | sem-sinal | 11503 | 3218144 |

## Erro medido (so vizinhanca e grafo)

Esconde 20% dos blocos de 16 KiB entre as ja rotuladas (5 sorteios) e compara. Rotulo "hipotese" tambem veio
em parte de vizinhanca, entao a coluna "todos" e otimista.

| Previsto | Precisao (todos) | Casos | Precisao (so confirmados) | Casos |
|---|---:|---:|---:|---:|
| lib | 97% | 6378 | 95% | 1045 |
| gerado | 99% | 4805 | 100% | 3462 |
| jogo | 91% | 1196 | 6% | 16 |

Sem previsao: 52% das escondidas.
Nao medidos: funclet, NVAPI, strings, M2, M4, init, thunk e faixas fixas.

## Ressalvas

- Ha so 4 funcoes de jogo confirmadas: a precisao de "jogo" nao tem gabarito forte. A linha "jogo / so confirmados"
  nao e precisao utilizavel: quase nao ha jogo confirmado para acertar, entao so aparecem os erros.
- Bytes concentrados: as 10 maiores do alvo somam 377262 bytes; varias sao registro repetitivo de nomes de UI
  (ex.: 0x140702030, 96 KB). Contagem de funcoes mede melhor o trabalho que bytes.
- Faixa fixa assume biblioteca estatica contigua; codigo de cola do jogo dentro dela seria perdido.
- Funclet nao e decodado a parte, mas o `try`/destrutor sai junto da funcao-mae.
- "sem-sinal" inclui templates/STL instanciados e runtime sem texto; o teto esta inflado por eles.
- Funcoes-folha fora do catalogo (472 do cat-leaf) nao estao no mapa v2 e nao entram aqui.

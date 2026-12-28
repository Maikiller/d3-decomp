# M2: reprocesso dos grupos ruins (D3 2.8.0 x64)

Entrada: `docs/data/f1-m2-assinaturas-runtime.csv`. Saída: `work/cat/m2-corrigido.csv` (mesmas colunas, mesmas 5.555 linhas, mesma ordem).

## O que mudou
| regra | linhas | grupo | confiança |
|---|--:|---|---|
| protos do D3 abaixo de 0x140700000 (OnlineService) | 685 | igual | média → baixa |
| protos do D3 a partir de 0x140940000, fora do bignum | 69 | igual | média → baixa |
| protos do D3 em 0x140a4xxxx | 40 | → libtommath/libtomcrypt (hipótese) | média → baixa |
| CRT (MS) | 0 | igual | já estava separada |
| **Total** | **794** | 40 mudaram de grupo | 794 mudaram de confiança |

Nenhuma linha foi removida. As rebaixadas levam a nota "reprocesso: ..." na coluna `evidencia`.

## CRT (MS): separação por prova
| confiança | prova | linhas |
|---|---|--:|
| alta | thunk de import | 73 |
| alta | nome do Ghidra (não é string nem import) | 35 |
| média | wrapper que chama a CRT pela IAT | 46 |
| média | vizinhança | 22 |
| média | nome FID_conflict | 2 |

- Os 70% da M2-verify valem só para as 70 médias. Nenhuma delas tem prova por string ou thunk, então **nenhuma foi promovida**.
- O wrapper usa import, mas isso prova só quem é chamado, não que a função seja da CRT. Os 3 erros da amostra são wrappers.
- As 35 altas por nome do Ghidra foram mantidas. Elas não entraram na amostra, que só mediu médias.
- Três linhas verificadas como **erradas** continuam como CRT média, pois o briefing não pediu correção por linha: `0x140b8bc70` (CASC), `0x140e3de00` (alocador Domino) e `0x140eaa530` (código do jogo).

## Totais antes e depois
| biblioteca | alta antes | média antes | alta depois | média depois | baixa depois |
|---|--:|--:|--:|--:|--:|
| protos do D3 (gerado) | 0 | 1375 | 0 | 581 | 754 |
| bgs-sdk | 0 | 950 | 0 | 950 | 0 |
| FMOD | 0 | 901 | 0 | 901 | 0 |
| bgs-sdk (gerado) | 0 | 679 | 0 | 679 | 0 |
| CASC | 60 | 493 | 60 | 493 | 0 |
| curl | 32 | 409 | 32 | 409 | 0 |
| CRT (MS) | 108 | 70 | 108 | 70 | 0 |
| Blizzard | 0 | 78 | 0 | 78 | 0 |
| cross-ssl (bgs) | 0 | 78 | 0 | 78 | 0 |
| PCRE | 1 | 63 | 1 | 63 | 0 |
| zlib | 12 | 40 | 12 | 40 | 0 |
| bzip2 | 10 | 32 | 10 | 32 | 0 |
| libtommath/libtomcrypt (hipótese) | 0 | 0 | 0 | 0 | 40 |
| protobuf | 0 | 34 | 0 | 34 | 0 |
| 7-zip | 0 | 24 | 0 | 24 | 0 |
| thunk KERNEL32 | 23 | 0 | 23 | 0 | 0 |
| telemetria (gerado) | 0 | 19 | 0 | 19 | 0 |
| runtime C++ (MS) | 3 | 16 | 3 | 16 | 0 |
| thunk IMM32 | 12 | 0 | 12 | 0 | 0 |
| ICU | 5 | 0 | 5 | 0 | 0 |
| Domino | 0 | 4 | 0 | 4 | 0 |
| ATL/COM (MS) | 4 | 0 | 4 | 0 | 0 |
| thunk D3D9 | 3 | 0 | 3 | 0 | 0 |
| thunk MSACM32 | 3 | 0 | 3 | 0 | 0 |
| thunk VERSION | 3 | 0 | 3 | 0 | 0 |
| MPQ (Blizzard) | 0 | 2 | 0 | 2 | 0 |
| thunk WS2_32 | 2 | 0 | 2 | 0 | 0 |
| thunk ADVAPI32 | 2 | 0 | 2 | 0 | 0 |
| thunk CRYPT32 | 1 | 0 | 1 | 0 | 0 |
| thunk D3DCOMPILER_47 | 1 | 0 | 1 | 0 | 0 |
| thunk D3D11 | 1 | 0 | 1 | 0 | 0 |
| thunk DBGHELP | 1 | 0 | 1 | 0 | 0 |
| thunk USER32 | 1 | 0 | 1 | 0 | 0 |
| **TOTAL** | 288 | 5267 | 288 | 4473 | 794 |

## Prova e suposição
- **Medido (amostra da M2-verify):** dentro de 0x140700000–0x14093FFFF, 15 de 16 certas. Abaixo de 0x140700000, 0 de 32. Fora dessas duas faixas, 0 de 4 (3 no bignum, 1 no resto).
- **Suposição:** o bloco 0x140a4xxxx ser libtommath/libtomcrypt. A base é só o formato do código (`0x140a4bb60` parece `mp_mul`). Não ser protobuf é o que a amostra indica, com 3 casos.
- **Estimativa otimista:** as médias que sobraram (4.473) ficariam perto de 99% de precisão. A conta usa a mesma amostra que definiu a regra, então não é medição independente.
- O bloco 0x140a4xxxx também tem 21 linhas PCRE e 1 de telemetria, que não foram alteradas.

## Teste e limite
- A regra foi aplicada ao CSV existente, importando `reprocessa()` de `tools/f1_assinaturas.py`. Asserções das bordas das faixas e das colunas/endereços passaram.
- O `main()` rodou até o fim com `.rdata` real e `.text`/`.data` zerados. Isso só testa o caminho de código, não os números.
- **A reexecução completa não foi feita:** o `read_bytes` da análise estática expirou três vezes. O CSV de entrada é anterior à correção do OnlineService, então uma reexecução pode dar contagens diferentes destas.

# M2: precisão das classificações "média" (D3 2.8.0 x64)

## Resultado

- Amostra: **289** de 5.267 funções (aleatória, estratificada, proporcional com mínimo de 10; semente 20261223).
- Vereditos: 181 sim, 68 provável, 40 não.
- **Precisão geral ponderada pela população: 81%** (cerca de 4.268 de 5.267). A média simples da amostra (86%) superestima, porque as bibliotecas pequenas foram sobreamostradas.
- **Sem "protos do D3 (gerado)": 99,5%** (3.892 funções). Os únicos erros restantes são 3 wrappers rotulados "CRT (MS)".
- **"protos do D3 (gerado)": 29%** (15/52). Precisa reprocessar.

## Precisão por biblioteca

"Precisão" = (sim + provável) / amostra. IC95% de Wilson.

| biblioteca | pop. média | amostra | sim | provável | não | precisão | IC95% |
|---|--:|--:|--:|--:|--:|--:|---|
| protos do D3 (gerado) | 1375 | 52 | 14 | 1 | 37 | 29% | 18%–42% |
| bgs-sdk | 950 | 36 | 8 | 28 | 0 | 100% | 90%–100% |
| FMOD | 901 | 34 | 28 | 6 | 0 | 100% | 90%–100% |
| bgs-sdk (gerado) | 679 | 26 | 25 | 1 | 0 | 100% | 87%–100% |
| CASC | 493 | 19 | 14 | 5 | 0 | 100% | 83%–100% |
| curl | 409 | 16 | 11 | 5 | 0 | 100% | 81%–100% |
| Blizzard | 78 | 10 | 4 | 6 | 0 | 100% | 72%–100% |
| cross-ssl (bgs) | 78 | 10 | 3 | 7 | 0 | 100% | 72%–100% |
| CRT (MS) | 70 | 10 | 2 | 5 | 3 | 70% | 40%–89% |
| PCRE | 63 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| zlib | 40 | 10 | 9 | 1 | 0 | 100% | 72%–100% |
| protobuf | 34 | 10 | 7 | 3 | 0 | 100% | 72%–100% |
| bzip2 | 32 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| 7-zip | 24 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| telemetria (gerado) | 19 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| runtime C++ (MS) | 16 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| Domino | 4 | 4 | 4 | 0 | 0 | 100% | 100%–100% |
| MPQ (Blizzard) | 2 | 2 | 2 | 0 | 0 | 100% | 100%–100% |

## Causa do erro principal (protos do D3)

- **Lido do exe:** `OnlineService::` (BnetParty, BnetGuild, Chat, BnetGames etc.) é código com log próprio (`' BnetParty::...'`, `' BnetGames::...'`), não protobuf gerado.
- **Lido no código do projeto:** `tools/f1_mapa.py` tem `GEN_NS = {"OnlineService": "protos do D3 (gerado)"}`. A M2 herdou esse rótulo como âncora e o propagou pelo grafo de chamadas.
- **O erro também está na base (F1):** `mapa/funcoes.csv` tem 626 funções "protos do D3" por vtable de `OnlineService::`. Elas não foram amostradas aqui (não são M2-média). O padrão indica que são código do jogo, marcado como "gerado/confirmado".
- **Distribuição das 1.375 protos-média por endereço**

| faixa | população | amostra: ok / não |
|---|--:|---|
| < 0x140700000 (OnlineService) | 685 | 0 / 32 |
| 0x140700000–0x14093FFFF (protobuf de fato) | 581 | 15 / 1 |
| 0x140a4xxxx (bignum) | 40 | 0 / 3 |
| resto | 69 | 0 / 1 |

- **Bignum:** `140a4bb60` tem o formato de `mp_mul` do libtommath (limite 512, operandos `mp_int`), ao lado de `calloc` e CryptoAPI. Ser libtommath/libtomcrypt é **suposição pelo formato do código**. Não ser protobuf é claro. A ligação com OnlineService vem de 6 a 7 níveis de chamada acima.

## Classificações erradas

| função | M2 disse | o que parece ser |
|---|---|---|
| 0x14055ff70 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140560020 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140574410 | protos do D3 (gerado) | OnlineService: monta estado de Season/Leaderboard; codigo do jogo |
| 0x1405df320 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1405edb80 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1405f2480 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1405f5af0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1405f7790 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1405f7a40 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1405fadb0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406131e0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140614050 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x14061dba0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140625a50 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140658380 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140660390 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140662000 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140666040 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140675cd0 | protos do D3 (gerado) | OnlineService: handler com log Bnet*; codigo do jogo |
| 0x14067d5e0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x14068e620 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x140690f70 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x14069a090 | protos do D3 (gerado) | OnlineService: handler com log Bnet*; codigo do jogo |
| 0x14069b630 | protos do D3 (gerado) | OnlineService: handler com log Bnet*; codigo do jogo |
| 0x14069d9f0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406a8650 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406abfa0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406b8c70 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406bf9e0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406bfae0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406d8fd0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1406e84f0 | protos do D3 (gerado) | codigo escrito a mao de OnlineService:: (party/chat/guild/matchmaking), nao protobuf gerado |
| 0x1408fdcc0 | protos do D3 (gerado) | codigo que preenche mensagem bgs (ctor bgs gerado); nao e proto D3 |
| 0x140a469e0 | protos do D3 (gerado) | biblioteca de bignum (mp_mul com limite 512, calloc, CryptoAPI): libtommath/libtomcrypt |
| 0x140a4b9f0 | protos do D3 (gerado) | biblioteca de bignum (mp_mul com limite 512, calloc, CryptoAPI): libtommath/libtomcrypt |
| 0x140a4bb60 | protos do D3 (gerado) | biblioteca de bignum (mp_mul com limite 512, calloc, CryptoAPI): libtommath/libtomcrypt |
| 0x140b8bc70 | CRT (MS) | memcpy de n*0x24 no meio do patch manifest: codigo CASC |
| 0x140e2b730 | protos do D3 (gerado) | thunk blz func_poly para codigo bgs-sdk (140e2b140) |
| 0x140e3de00 | CRT (MS) | _aligned_malloc com hook; 59 chamadores Domino: alocador do Domino |
| 0x140eaa530 | CRT (MS) | fclose de GameTesting::StartFPSCollection: codigo do jogo |

## Recomendação

**Integrar** (manter como "hipótese", não "confirmado"):
- FMOD, bgs-sdk (gerado), bgs-sdk, CASC, curl: amostras de 16 a 36, sem erro; limite inferior do IC entre 81% e 90%.
- PCRE, zlib, bzip2, 7-zip, telemetria, protobuf, runtime C++, cross-ssl, Blizzard: sem erro, mas amostra de 10 (limite inferior de 72%). O código é reconhecível na maioria.
- Domino e MPQ: censo completo (4 e 2).

**Reprocessar:**
- **protos do D3 (gerado):** não integrar como está.
  1. Tirar `OnlineService` de `GEN_NS` (classificar como jogo/online) e rodar F1 e M2 de novo.
  2. Como filtro provisório, aceitar só a faixa 0x140700000–0x14093FFFF (581 funções; 15 de 16 na amostra).
  3. Tirar o cluster 0x140a4xxxx para uma biblioteca de bignum/crypto.
- **CRT (MS):** revisar os wrappers (regra "wrapper de N B só chama X"). Vários são do Domino, CASC ou jogo. São só 70 funções. Rotular como "wrapper de CRT, dono desconhecido" é mais honesto. `runtime C++` pode ser integrada.

## Prova x suposição

- **Lido do exe (REA/Ghidra, read-only):** pseudo-código das 289 funções, strings referenciadas, chamadas e referências diretas, vtables/RTTI, caminhos-fonte.
- **"sim" (181):** evidência na própria função ou ligação curta com âncora forte, ou formato de código inconfundível. A identificação de algoritmos (LzFind, zlib, bzip2, PCRE/sljit, codecs) vem do meu conhecimento dessas bibliotecas; não houve comparação byte a byte com o binário de referência.
- **"provável" (68):** coerente por vizinhança ou chamadores, sem prova própria. Pesa em bgs-sdk (28 de 36), onde a precisão é a menos independente da regra da própria M2.
- **Limites:**
  - Um único avaliador, julgando com dossiês em que o pseudo-código foi truncado em cerca de 420 caracteres.
  - Chamadas indiretas não aparecem no grafo.
  - "bgs-sdk" inclui `bnl::checkout` e utilitários cuja sublib exata não foi provada. Contam como biblioteca, mas o nome pode estar errado.

# P3: órfãos reais agrupados por subsistema

Tudo aqui é **hipótese** de agrupamento. Lista por função: `work/cat/orfaos-agrupados.csv`.

## Quantos são

4.163 órfãs menos as exclusões = **1385 órfãos reais** (415966 bytes).

| Excluído | Qtde | Grau |
|---|---:|---|
| funclets de unwind (lista `work/ref/func-eh4.txt`) | 2291 | prova (tabela FH4) |
| stubs NVAPI (ID em `ecx` + cache por `0x14185e458`) | 446 | padrão conferido nos 446, IDs distintos; que seja o `nvapi64.lib` é suposição |
| continuações (só alvo de `jcc` de outra função) | 40 | forte |
| stub <=32 B sem referência | 1 | prova |

Ligação que mantém cada um na lista:

| Ligação | Qtde |
|---|---:|
| alvo de thunk | 663 |
| alvo de funclet (destrutor) | 407 |
| tail-call/call | 192 |
| so bloco solto/orfa (indeterminada) | 94 |
| sem referencia (indeterminada) | 28 |
| lea | 1 |

As duas linhas "indeterminada" (122) podem ser código morto; sem elas o núcleo é 1263.
A análise anterior estimou ~1.293 + ~126 indeterminadas e contou 412 stubs NVAPI sem referência; aqui os stubs com referência só de bloco solto também saíram.

## Jogo ou biblioteca

| Tipo | Qtde | Leitura |
|---|---:|---|
| jogo (grupo nomeado) | 473 | entra na Fase 3 no grupo |
| indefinido abaixo de 0x140722400 | 323 | provável jogo, só pela faixa (hipótese do F1-mapa) |
| indefinido / utilitário acima disso | 72 | não dá para dizer |
| biblioteca (`lib:*`) | 471 | não decompilar; usar a biblioteca |
| gerado (`gerado:*`) | 46 | regenerar do .proto, não decompilar |

Candidatas a jogo: **796**. Biblioteca + gerado: **517**.

## Distribuição por grupo

| Grupo | Funções | Bytes | alta | média | baixa |
|---|---:|---:|---:|---:|---:|
| indefinido | 389 | 108591 | 0 | 0 | 0 |
| lib:bgs-sdk | 287 | 57366 | 2 | 211 | 74 |
| rede-online | 279 | 87846 | 17 | 233 | 29 |
| interface-ui | 130 | 51848 | 2 | 46 | 82 |
| lib:CASC | 55 | 9133 | 2 | 35 | 18 |
| lib:FMOD | 48 | 42791 | 0 | 43 | 5 |
| gerado:bgs-sdk | 38 | 18028 | 0 | 10 | 28 |
| lib:Blizzard | 34 | 3661 | 2 | 19 | 13 |
| dados-serializacao | 18 | 2260 | 0 | 1 | 17 |
| lib:protobuf | 14 | 2942 | 1 | 6 | 7 |
| arquivos-patch | 13 | 3721 | 0 | 5 | 8 |
| render-d3d | 13 | 2282 | 0 | 6 | 7 |
| gerado:protos do D3 | 8 | 15076 | 0 | 1 | 7 |
| itens-inventario | 6 | 2778 | 0 | 2 | 4 |
| lib:7-zip | 6 | 221 | 0 | 4 | 2 |
| lib:CRT (MS) | 6 | 3236 | 0 | 2 | 4 |
| mundo-mapas | 6 | 785 | 2 | 0 | 4 |
| utilitarios-comuns | 6 | 351 | 0 | 0 | 6 |
| lib:cross-ssl (bgs) | 5 | 261 | 0 | 5 | 0 |
| lib:curl | 5 | 736 | 0 | 3 | 2 |
| movimento-fisica | 5 | 879 | 0 | 0 | 5 |
| lib:ATL (MS) | 3 | 192 | 0 | 1 | 2 |
| lib:MPQ (Blizzard) | 3 | 189 | 0 | 0 | 3 |
| sistema-memoria | 3 | 52 | 1 | 0 | 2 |
| lib:ICU | 1 | 82 | 0 | 0 | 1 |
| lib:PCRE | 1 | 350 | 0 | 1 | 0 |
| lib:blz | 1 | 69 | 0 | 0 | 1 |
| lib:runtime C++ (MS) | 1 | 5 | 0 | 0 | 1 |
| lib:thunk KERNEL32 | 1 | 235 | 0 | 0 | 1 |

## Por faixa de endereço

| Faixa | Órfãos | Maiores grupos |
|---|---:|---|
| 0x140100000-0x1401fffff | 83 | indefinido 27, lib:Blizzard 16, dados-serializacao 7, interface-ui 7 |
| 0x140200000-0x1402fffff | 144 | indefinido 58, interface-ui 44, rede-online 37, dados-serializacao 2 |
| 0x140300000-0x1403fffff | 86 | indefinido 50, interface-ui 18, rede-online 10, mundo-mapas 3 |
| 0x140400000-0x1404fffff | 120 | indefinido 48, interface-ui 36, rede-online 26, render-d3d 4 |
| 0x140500000-0x1405fffff | 155 | rede-online 68, indefinido 40, interface-ui 23, render-d3d 4 |
| 0x140600000-0x1406fffff | 245 | rede-online 132, indefinido 95, gerado:bgs-sdk 7, arquivos-patch 3 |
| 0x140700000-0x1407fffff | 22 | indefinido 15, dados-serializacao 3, rede-online 2, mundo-mapas 1 |
| 0x140800000-0x1408fffff | 31 | indefinido 12, gerado:bgs-sdk 10, lib:bgs-sdk 3, mundo-mapas 2 |
| 0x140900000-0x1409fffff | 36 | lib:bgs-sdk 30, lib:cross-ssl (bgs) 5, rede-online 1 |
| 0x140a00000-0x140afffff | 41 | lib:Blizzard 16, gerado:bgs-sdk 9, indefinido 8, lib:protobuf 7 |
| 0x140b00000-0x140bfffff | 115 | lib:bgs-sdk 69, lib:CASC 39, lib:protobuf 5, indefinido 1 |
| 0x140c00000-0x140cfffff | 53 | lib:FMOD 30, lib:CASC 14, lib:curl 4, lib:CRT (MS) 2 |
| 0x140d00000-0x140dfffff | 111 | lib:bgs-sdk 57, indefinido 30, lib:FMOD 16, gerado:bgs-sdk 4 |
| 0x140e00000-0x140efffff | 121 | lib:bgs-sdk 103, gerado:bgs-sdk 7, arquivos-patch 4, indefinido 4 |
| 0x140f00000-0x140fc0fff | 22 | lib:bgs-sdk 21, indefinido 1 |

## Maiores blocos

Sequência de órfãos vizinhos do mesmo grupo (vão até 0x1000, sem órfão de outro grupo no meio).

| Início | Fim | Órfãos | Grupo |
|---|---|---:|---|
| 0x140b30890 | 0x140b31d20 | 30 | lib:bgs-sdk |
| 0x140e00390 | 0x140e00fa0 | 20 | lib:bgs-sdk |
| 0x140e1b660 | 0x140e1c5a0 | 18 | lib:bgs-sdk |
| 0x140b59410 | 0x140b5b580 | 17 | lib:bgs-sdk |
| 0x140f3d8d0 | 0x140f416a0 | 15 | lib:bgs-sdk |
| 0x1405e1de0 | 0x1405e25f0 | 12 | rede-online |
| 0x14090f280 | 0x140910ad0 | 11 | lib:bgs-sdk |
| 0x140df85a0 | 0x140dfa4c0 | 11 | lib:bgs-sdk |
| 0x140de3d50 | 0x140de48b0 | 9 | lib:bgs-sdk |
| 0x140e27dc0 | 0x140e29410 | 9 | lib:bgs-sdk |
| 0x14011a850 | 0x14011c270 | 8 | indefinido |
| 0x1402282c0 | 0x140228710 | 8 | interface-ui |
| 0x1406a3a40 | 0x1406a6db0 | 8 | rede-online |
| 0x140e166e0 | 0x140e17bf0 | 8 | lib:bgs-sdk |
| 0x14012e660 | 0x14012e810 | 7 | lib:Blizzard |
| 0x1402a1c50 | 0x1402a2a80 | 7 | interface-ui |
| 0x14051da50 | 0x14051dca0 | 7 | rede-online |
| 0x1405e27d0 | 0x1405e2890 | 7 | rede-online |
| 0x1406436e0 | 0x140644150 | 7 | rede-online |
| 0x140ce5260 | 0x140ce7ed0 | 7 | lib:FMOD |
| 0x140dc4cd0 | 0x140dc5750 | 7 | indefinido |
| 0x140e02520 | 0x140e02660 | 7 | lib:bgs-sdk |
| 0x14011e770 | 0x14011fae0 | 6 | indefinido |
| 0x1403414e0 | 0x1403429c0 | 6 | indefinido |
| 0x140602d80 | 0x140603ac0 | 6 | indefinido |

## Método e peso da evidência

Voto por função (maior soma vence; empate = indefinido):

- **rtti** (5): a órfã carrega vtable de classe. A referência é prova; o grupo vem das regras de `tools/f1_grupos.py`.
- **str** (3): string própria com termo específico. Lista curta de termos, escolhida à mão.
- **ref** (3): grupo de quem referencia (tail-call, função-mãe do funclet via FH4, quem carrega o thunk); exige 60% de acordo. A referência é prova estática; herdar o grupo é suposição.
- **call** (2) / **glob** (1,5): grupo dos chamados e das globais `.data` usadas por um só grupo. CRT/ATL/kernel32 não votam; abaixo de 0x140722400 nenhuma biblioteca vota por chamada (jogo chama lib).
- **vizinhos** (1): funções rotuladas dos dois lados até 0x4000. O sinal mais fraco.
- Rótulos de partida: `docs/data/f1-m4-grupos-jogo.csv` e biblioteca/gerado de `mapa/funcoes-v1.csv`; órfã com confiança alta/média vira origem para outras (2 passagens extras).

Confiança: alta = tem rtti do grupo; média = soma >= 3; baixa = o resto. **Não há taxa de acerto medida.**

## Calibração (31 pseudocódigos, análise estática)

Leitura de uma versão anterior das regras, que levou a duas correções:

- vtable de stream `blz` (log inline) marcava código de rede/UI como `lib:blz`: deixou de contar;
- chamada a uma função de biblioteca puxava código do jogo para a lib (ex. `0x1402eb550` como CASC): restrita.

Também entraram termos vistos na amostra (`Error_Party_*`, `>>> Bnet...`, `sUI...`). A amostra foi usada para ajustar, então não serve de medida de acerto; as regras finais não foram reamostradas.

Cerca de 120 funções de `rede-online` vêm de strings `Error_Party/Group/Clan_*` e `>>> Bnet...`: são callbacks de serviço online que mostram erro na tela e podem ser lidos junto com `interface-ui`.

## Ressalvas

- Referência estática não prova que a função roda; muitos destrutores só rodam em caminho de exceção.
- Grupo de template instanciado (contêiner, smart pointer) reflete quem usa, não o dono do código.
- Rótulos `lib:*` de origem em `funcoes-v1.csv` já eram hipótese; erro neles se propaga.
- A busca de referência é por padrão de bytes (`call`/`jmp`/`lea` rel32), pode ter falso positivo.

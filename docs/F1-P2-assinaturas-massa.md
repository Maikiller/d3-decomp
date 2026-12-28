# P2: assinaturas em massa sobre as "nao sei" (D3 2.8.0 x64)

## Resultado
- Antes: **37.565** "nao sei" (mapa/funcoes-v1.csv). Saíram **1685** (551 alta, 1134 média). Restam **35880**.
- Saída: `work/cat/assinaturas-massa.csv`. Só contém funções que hoje são "nao sei" (conferido por script).

| biblioteca | alta | média | total |
|---|--:|--:|--:|
| CASC | 183 | 377 | 560 |
| bgs-sdk | 47 | 164 | 211 |
| FreeType | 51 | 153 | 204 |
| curl | 52 | 138 | 190 |
| protobuf | 26 | 139 | 165 |
| Domino | 21 | 141 | 162 |
| FMOD | 69 | 3 | 72 |
| bnl::checkout (Blizzard) | 59 | 7 | 66 |
| telemetria (SDK) | 22 | 3 | 25 |
| Blizzard | 13 | 0 | 13 |
| XML (expat?) | 0 | 9 | 9 |
| bc (Blizzard) | 4 | 0 | 4 |
| PCRE | 2 | 0 | 2 |
| libvorbis | 1 | 0 | 1 |
| thunk CRYPT32 | 1 | 0 | 1 |
| **total** | **551** | **1134** | **1685** |

Por regra: string na própria função 559 (550 alta; 9 média, todas do parser XML); vizinhança 1125 (média); thunk de import 1 (alta).

## CRT, STL, ICU e ATL: quase nada saiu
- **CRT:** `__chkstk`, `__security_check_cookie` e `__GSHandlerCheck` foram achados por bytes, mas o v1 já os classifica.
- **STL:** não achei nas "nao sei" mensagem de erro de container (`vector<T> too long` e afins) nem thunk de MSVCP.
- **ICU:** é DLL (icuuc57/icuin57). Chamar o ICU não faz da função código do ICU, então não marquei.
- **ATL:** nenhuma prova direta nova.
- O ganho veio das libs estáticas com texto próprio (CASC/TACT, bgs-sdk, FreeType, curl, protobuf, Domino, FMOD, bnl::checkout).

## Método
- **Alta:** a função referencia uma string da biblioteca, dentro da faixa de endereços dela. A regex por faixa está em `work/cat/p2_massa.py`.
- **Média, vizinhança:** um passo só, sem propagação por grafo. A função está entre duas âncoras da mesma lib (string ou v1 "confirmado"), com vão de até 16 e nenhum outro rótulo no meio.
- Os bytes vieram da análise estática; a desmontagem foi feita com capstone sobre o catálogo `ghidra-v2.txt` do repositório principal.

## Precisão esperada
| medida (vão 16) | acerto | o que vale |
|---|---|---|
| holdout (metade das âncoras escondida) | 541/545 (99%) | otimista: mede só a contiguidade entre âncoras |
| vizinhança contra rótulos do v1 não usados como âncora | 1810/1901 (95%) | os rótulos do v1 também são hipóteses |

- Dos 91 desacordos, pelo menos 31 são nome (v1 "bgs-sdk" × aqui "bnl::checkout"). Outros vêm de faixas do v1 sem nome ou "Blizzard" dentro do bloco de protobuf/telemetria.
- **Suposição, não medida:** alta ≥ 97%; média 90% a 95%.
- Conferi 30 médias olhando chamadores, chamadas e strings, sem ler pseudo-código. Não vi contradição clara, mas várias não têm ligação direta com a lib.

## Riscos e suposições
- **Nomes de lib** vêm do meu conhecimento das strings; não comparei byte a byte com binários de referência.
- **"XML (expat?)"** (9, média): o parser XML é provado pela string; ser expat é suposição.
- **"telemetria (SDK)" e "bnl::checkout"** são rótulos descritivos; falta decidir o nome canônico.
- **0x140ed88e0** (bgs-sdk, média, 1.705 B) só tem um header do `blz` como texto: tratar como fraca.

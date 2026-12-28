# Fase 1: o mapa de bibliotecas (2ª passada)

22/12/2026. Fontes: REA (análise estática), o RTTI do `Diablo III64.exe` 2.8.0 x64 e o catálogo do Ghidra.
Refazer: `python3 -I tools/f1_mapa.py` (segundos com o cache em `work/`; `--refresh` consulta o REA de novo).

## Resultado

| Grupo | Confirmado (funções / bytes) | Hipótese (funções / bytes) |
|---|---:|---:|
| gerado (mensagens protobuf) | 8.313 / 2.251.971 | 3.042 / 400.339 |
| biblioteca | 1.763 / 612.199 | 3.128 / 862.567 |
| compartilhada | 63 / 2.970 | 222 / 24.113 |
| jogo | 4 / 1.556 | 1.767 / 262.888 |
| não sei | | 41.378 / 10.965.652 |

Total: 59.680 funções, 15.384.255 bytes.

- **27% dos bytes (4,15 MB, 16.531 funções) não são código a decompilar à mão**: 2,87 MB confirmados e 1,29 MB por hipótese.
- **71% continua "não sei".** Não é tudo jogo: inclui runtime da Microsoft e bibliotecas em C, que não deixam RTTI nem caminho.
- **O jogo quase não tem prova direta.** 1.767 funções estão em classes sem namespace (`GFXD3D11`, `CActorMovement`,
  `UIDialogBox`): o nome sugere o jogo, mas não prova.

## Como cada grupo é provado

1. Caminho de arquivo `.c/.cpp/.cc` citado pela função. Cabeçalho não conta.
2. Texto exclusivo da biblioteca (curl, zlib, CASC).
3. RTTI: 1.796 vtables. O namespace da classe diz a biblioteca.
4. **Herança no RTTI:** quem herda de `google::protobuf::Message` ou `MessageLite` foi gerado de um `.proto`,
   qualquer que seja o namespace.
5. Hipótese: função chamada só por um grupo já conhecido (grafo de chamadas diretas), ou prefixo do nome (`tact`, `cas`, `dm`).

**Erro corrigido na revisão:** a primeira versão desta passada tratava o namespace `D3` como prova de jogo e contava 2.704
funções confirmadas. Pela herança, 2.700 delas são só de mensagens protobuf, isto é, código gerado.

## Erro medido

Escondendo metade das funções confirmadas e propagando a partir do resto:

| Biblioteca | Escondidas | Acertou | Errou | Não alcançou |
|---|---:|---:|---:|---:|
| FMOD | 116 | 19 | 0 | 97 |
| protobuf | 221 | 29 | 0 | 192 |

Não errou, mas alcança só uns 15%, porque o grafo não tem chamadas por ponteiro nem por vtable. A medida vale para essas duas
bibliotecas; as hipóteses por prefixo de nome não foram medidas.

## A hipótese "até 0x140722400 é só jogo" caiu

Há 886 funções confirmadas de biblioteca ou geradas nessa faixa (637 são protos do D3), além de 751 por hipótese. Mesmo assim, é
onde o jogo se concentra: das 24.413 funções dali, 22.733 são "jogo" ou "não sei". O endereço serve para priorizar, não para classificar.

## O que falta

- Chamadas indiretas (vtable e ponteiro) no grafo.
- Assinaturas do runtime da Microsoft, zlib e curl.
- Agrupar o código do jogo por parte (câmera, gráficos, interface, arquivos), para a ordem da Fase 3.

## Arquivos

- `mapa/funcoes.csv`: endereco, tamanho, grupo, nome, evidencia, confianca.
- `mapa/classes.csv`: classe, vtable, n_virtuais, grupo, rotulo, confianca.

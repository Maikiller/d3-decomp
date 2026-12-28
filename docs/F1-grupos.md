# Fase 1: o código do jogo por parte

Gerado por `python3 -I tools/f1_grupos.py` (não editar à mão). Lista por função: `work/grupos-jogo.csv` (fora do git).

Grafo: chamadas diretas **e indiretas** (`work/chamadas-indiretas.tsv`).

Universo: 2904 funções, 635,998 bytes = 1771 do jogo + 1133 "não sei" a um passo delas. Sementes: 1656 funções. Grupos com nome: 10; comunidades sem nome: 0.

## Grupos (por tamanho)

| Grupo | Funções | Bytes | Do jogo | Com classe | RTTI/caminho | Grafo | Só endereço | Isolamento |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| interface-ui | 906 | 192,321 | 474 | 474 | 460 | 439 | 7 | 97% |
| render-d3d | 355 | 129,644 | 251 | 251 | 251 | 104 | 0 | 92% |
| dados-serializacao | 867 | 115,223 | 693 | 693 | 679 | 186 | 2 | 96% |
| utilitarios-comuns | 141 | 50,182 | 0 | 0 | 0 | 0 | 0 | 0% |
| movimento-fisica | 132 | 47,315 | 64 | 64 | 57 | 68 | 7 | 95% |
| mundo-mapas | 95 | 26,045 | 57 | 57 | 56 | 39 | 0 | 86% |
| arquivos-patch | 118 | 23,643 | 61 | 61 | 56 | 59 | 3 | 93% |
| nao-classificado | 120 | 22,485 | 69 | 69 | 0 | 0 | 0 | 100% |
| rede-online | 103 | 18,997 | 63 | 63 | 60 | 40 | 3 | 85% |
| itens-inventario | 22 | 4,808 | 10 | 10 | 9 | 12 | 1 | 81% |
| sistema-memoria | 34 | 4,462 | 23 | 23 | 23 | 11 | 0 | 90% |
| animacao-efeitos | 11 | 873 | 6 | 6 | 5 | 4 | 2 | 50% |

Isolamento = chamadas que ficam dentro do grupo / todas as que o tocam (sem os utilitários). "Só endereço" é o palpite mais fraco: veio da vizinhança no executável, sem chamada.

## Ordem sugerida para a Fase 3

Nota = (isolamento + 0,1) × fração com classe RTTI × conferibilidade (1 a 3, julgamento fixo no script).

| # | Grupo | Nota | Por quê | Classes de exemplo |
|---:|---|---:|---|---|
| 1 | dados-serializacao | 2.54 | funções pequenas e repetitivas por tipo: mesma entrada, mesma saída; um molde cobre várias | `ComplexTypeDescriptor`, `VariantTypeDescriptor`, `TypeDescriptorClass_DT_FIXEDARRAY` |
| 2 | sistema-memoria | 2.02 | alocador e tarefas têm contrato claro e testável sem o jogo | `XLocalHeap`, `XOSMemoryAllocator`, `XBaseHeap` |
| 3 | movimento-fisica | 1.53 | lógica quase pura (vetores, estado do ator): compara entrada e saída no runner nativo | `CActorMovement`, `ActorMovement`, `BreakableRagdoll` |
| 4 | mundo-mapas | 1.15 | marcadores e volumes leem dados de cena; precisa de dados reais | `ActorMarker`, `AmbientSoundMarker`, `AudioVolumeMarker` |
| 5 | arquivos-patch | 1.06 | dá para conferir com arquivos de teste, mas depende de E/S | `?A0xbfdb73df::V2Patch`, `LocalityHelper::HSFileSource`, `?A0xbfdb73df::LegacyPatch` |
| 6 | itens-inventario | 0.83 | lógica de dados, precisa montar o estado do jogo | `SavedInventoryItem`, `LiveInventoryItem`, `InventoryItem` |
| 7 | render-d3d | 0.72 | depende do dispositivo D3D11; conferência por captura de quadro | `GFXD3D`, `GFXD3D11`, `GFXNullRender` |
| 8 | animacao-efeitos | 0.65 | matemática conferível, estado grande | `AnimationController`, `H$0A::?$ManagedAnimation`, `ListboxScrollingAnimationWrapper` |
| 9 | rede-online | 0.58 | depende de servidor e de tempo | `?A0x3a8778ea::DefaultNetworkInterface`, `SimpleCheckoutNotification`, `HttpCallbackPOST` |
| 10 | interface-ui | 0.56 | muito acoplado; conferência é visual | `UIButton`, `UIChatEdit`, `UIConsoleEdit` |

Depois: comunidades `sem-nome-NN` (dar nome ao ler), `utilitarios-comuns` (decompilar quando um grupo precisar) e `nao-classificado`.

## Erro medido

Escondendo 20% das sementes (5 sorteios fixos): acertou 1566, errou 10, não alcançou 79. Entre as alcançadas, 99% de acerto.

Ressalvas: a medida usa virtuais de classe, que ficam juntas no executável, então é otimista para funções comuns. Os grupos são hipótese: "jogo" aqui é classe sem namespace, e "não sei" vizinha pode ser runtime ou biblioteca.

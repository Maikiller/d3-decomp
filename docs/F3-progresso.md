# Fase 3 — progresso exato (A2, 24/12/2026)

Executor: equipe. Número **medido**, não estimado. Base: exe `D3_280_x64.exe` (SHA 753d5f79…), `mapa/funcoes.csv` (59.680 funções), `work/cat/orfaos-agrupados.csv` (1.385 órfãs classificadas).

## Numerador — funções validadas 0-dif
**1.073 funções** distintas da original foram reimplementadas em `d3priv::` e **comparadas byte-a-byte** contra a original nos harnesses (`tools/*_runner.cpp`).

Método da contagem: VAs `0x14…` que aparecem como alvo de comparação no **código** dos 37 runners (fora de comentários, excluída a base `0x140000000`). Cada uma é chamada via ponteiro `ms_abi` sobre o exe mapeado e confrontada com a nossa (3 seeds, N≥300k, `difs=0`). Consistente com a estimativa anterior de ~1.050 (dessas ~487 são raízes testadas direto; o resto, folhas/auxiliares reusadas, também confrontadas).

## Denominador — onde as 1.073 caem na classificação F1 (`grupo`)

| grupo F1 | validadas | população | % |
|---|--:|--:|--:|
| jogo | 72 | 2.399 | **3,0%** |
| nao sei | 756 | 42.326 | 1,8% |
| biblioteca | 170 | 4.891 | 3,5% |
| gerado | 23 | 9.744 | 0,2% |
| compartilhada | 2 | 320 | 0,6% |
| (fora do mapa) | 50 | — | — |
| **total** | **1.073** | 59.680 | 1,8% |

## Código de jogo — visão consolidada

- **`grupo=jogo`: 72 / 2.399 = 3,00%.**
- **Órfãs "decomp real" (não-lib): 0 / 914 = 0,00%.** (de 1.385 órfãs classificadas, 914 não são `lib:*`; as validadas tocam só 5 órfãs, todas de biblioteca — CASC/bgs-sdk.)
- União `jogo ∪ órfãs-decomp-real` (sem overlap): **72 / 3.313 = 2,17%.**

## Leitura honesta (o que o número diz)
1. **A Fase 3 minerou a fundo a camada de FOLHAS matemáticas puras** (física/anim/geometria/codec/colisão). A maioria (756 das 1.073) está classificada como **`nao sei`** no F1 — são folhas sem classe, não "jogo". Logo o 3,0% de `grupo=jogo` **subestima** a cobertura real de lógica de jogo: parte das 756 "nao sei" É código de jogo (ex.: handlers `OnlineService` hoje rotulados "nao sei" — ver abaixo).
2. **A camada de ESTADO/lógica de jogo mal começou.** 0 órfãs decomp-real validadas; só 72 em `grupo=jogo` (quase todas getters/folhas, não handlers). É exatamente o que o salto **B1 (captura de rede com estado)** destrava.
3. **Caveat de classificação F1:** o `funcoes.csv` atual já tirou os handlers `OnlineService` de "gerado" e os pôs em **"nao sei"** (conferido: 0x14055ff70, 0x140560020, 0x140574410, 0x140675cd0, 0x14069a090 → todos "nao sei"), enquanto os getters escalares estão em "jogo" (0x1402551a0, 0x140693640, 0x14051e660). "gerado" (9.744) concentra-se nas faixas altas 0x14078–0x140f0 (protobuf/bgs-sdk de fato). Ou seja: muito **código de jogo está dentro de "nao sei"**, e nenhum denominador único de `grupo` dá a cobertura "de jogo" limpa.

## Sobre o "~30–40%" do roadmap
Esse número **não** bate com nenhum denominador de jogo medido aqui (whole-game `grupo=jogo` = 3,0%). Ele é relativo aos **subsistemas-piloto curados** (mov/anim/col/domino/codec/txt/geom…), onde as puras foram esgotadas — não ao exe inteiro. Para o mantenedor: a Fase 3 está ~esgotada na camada OFFLINE/folhas; a cobertura de jogo end-to-end é de poucos % e só avança com captura no jogo (B1/B2).

## A3 — varredura de puras residuais (faixas não varridas): SEM RESÍDUO RELEVANTE
Time-box 24/12. Verificado:
- **As 63 puras rigorosas do sweep (`work/piloto/sweep-puras.csv`, LOTE1+lote2) já estão TODAS portadas.** As regiões ricas estão esgotadas.
- Varredura das faixas de jogo **não cobertas** pelo sweep (prefixos rva≫16 fora de 11,1c,36,4d–4f,51–59,5d,83–8a,8e–8f,a0,c0–c5): inspeção manual (objdump) dos maiores candidatos não portados mostra que são **travessia de estado, não folhas planas** — leitura de singleton global (`mov rdi,[0x14166ef58]; test rdi,rdi`), pointer-chasing via retorno de call (`call …; mov rcx,[rax+0x20]; mov rcx,[rcx+0x10]`), setup/registro por tabela. Exatamente o que o autor do sweep previu: *"o que sobra é travessia de struct/contêiner e código gerado: pouco valor"* (`F3-SWEEP-escopo.md`).
- **Veredito: sem volume de folhas planas offline-validáveis que valha o custo.** Porte dessas exigiria o gerador de struct aninhada / grafo de objetos (item futuro de baixo valor, já anotado). Nenhuma portada. (Nota: um fecho de pureza automático rápido deu número alto mas não-confiável — super-aceitava estado; o descarte vem da inspeção manual + sweep rigoroso anterior, não do número automático.)

## A4 — resíduo do Domino: NADA RENDE RÁPIDO
As 13 funções não portadas (8 classe C + 5 classe D, `F3-DOMINO-C.md`/`F3-DOMINO-D.md`) são todas **solvers SIMD grandes ou dispatchers**, puladas por tamanho — não por divergência:
- Classe C (8): `dmSimplex_Solve4` (1274), `dmSimplex_Solve3` (433), `joint_t1_init_velocidade` (250), `joint_t1_resolve_posicao` (380), `joint_t5_resolve_posicao` (1527), `joint_t6_resolve_posicao` (602), `dmContactSolver_SolvePosition` (365), `dmContactSolver_SolveVelocity` (455).
- Classe D (5): `e4dec0` (só despacha p/ solvers de joint — não é pura sem eles), `e55470` (~620), `e55dc0` (~1030), `e56d60` (~620), `e66a50` (~440).
- **Menor candidata = 250 instr de SIMD.** Nenhuma "rende rápido" no critério do time-box. Nenhuma portada. Ficam como reserva de física para quando houver esforço dedicado (não é offline-trivial).

**Trilha A encerrada (A1+A2 entregues; A3+A4 sem ganho dentro do time-box). Próximo valor real = B1 (captura de rede com estado), que precisa do mantenedor.**

## Reprodução
```sh
# numerador: VAs comparadas nos runners
grep -rhoE '0x1[0-9a-f]{8}' tools/*_runner.cpp   # (fora de comentarios / sem 0x140000000)
# cruzamento com mapa/funcoes.csv (grupo) e work/cat/orfaos-agrupados.csv (orfas)
```
Os conjuntos e o cruzamento foram calculados em Python na sessão (determinístico; sem dependência externa).

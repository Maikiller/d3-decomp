# Fase 1 — Resumo das trilhas de enriquecimento (23/12/2026)

Rodada em paralelo, em várias trilhas de análise estática.
Ponto de partida do mapa (docs/F1-mapa.md): 59.680 funções, **41.378 em "não sei"**.

## O que cada trilha rendeu

| Trilha | Quem | Entrega | Reduz "não sei" (forte) | Hipótese |
|---|---|---|---:|---:|
| M3a | — | 1.324 ações de UI (0x140035190) + globais de id | 0 funções* | — |
| M3b | — | mensagens: opcode→tipo (242 tipos, 557/560 opcodes), dispatcher recv/send | **217** | +36 |
| M2 | — | assinaturas runtime/biblioteca (CASC/curl/CRT/zlib/bzip2/FMOD/PCRE) | **288** | +5.267 |
| M1 | — | grafo indireto (vtable/ponteiro) | **0 (negativo)** | — |
| M4 | — | 12 grupos de subsistema + ordem da Fase 3 | agrupa | — |

*M3a nomeia 1.324 GLOBAIS de dado (não funções); valor de referência (vocabulário de UI), não corta o "não sei" de funções.

## Leitura honesta
- **Redução sólida (forte) do "não sei" de funções: ~505** (217 M3b + 288 M2). Com as hipóteses médias (grafo/vizinhança da M2 + M3b) seriam até ~5.800, mas MÉDIA é hipótese encadeada — não integrar como confirmado sem reconferir.
- **M1 foi negativo e isso é informação:** arestas indiretas não reduzem o mapa (alvos já conhecidos; virtual já vem do RTTI). Fecha a questão de "faltam as chamadas por ponteiro".
- **M4** dá a ordem de ataque da Fase 3: dados-serialização → memória → movimento → mapas → patch → itens → render → animação → rede → UI (os 3 primeiros são conferíveis no runner nativo).

## Próxima alavanca (sugerida, não testada)
12.475 funções sem evidência direta E sem chamador direto. Medir quais têm o endereço guardado em tabela ou carregado por
`lea` (callbacks/tabelas de registro) e usar como ARESTA DE REFERÊNCIA — é o que M3a/M3b provaram funcionar em tabelas específicas.
Essa é a trilha com maior retorno esperado para fechar a Fase 1.

## Pendências antes de fechar a Fase 1 (régua Opção 1, mapa completo)
- Reconferir as 5.267 hipóteses MÉDIA da M2 (amostra) antes de contar como biblioteca.
- M3b: 325 casos de recepção fora do catálogo do Ghidra (a tabela de salto não foi seguida) e 16 nomes duplicados a desambiguar.
- Rodar a alavanca de arestas de referência nas 12.475 sem chamador.

---
## Atualização 23/12 (noite) — trilha de arestas de referência + verificação
- **Arestas de referência:** 17.584/21.747 (80%) das sem-chamador ANCORADAS (tabela 13.817 + lea 4.228 + tail-call 708); 4.163 órfãs. Ver docs/F1-REF-arestas.md.
- **nomeia-tab:** 3.523 funções nomeadas; tabelas grandes sem RTTI = inicializadores estáticos C++ (não dispatch).
- **M2-verify:** hipóteses MÉDIA da M2 têm 81% de precisão. Reprocessar "protos do D3" (29%) e CRT(MS) (70%). Ver docs/F1-M2-verify.md.
- **Correção do mapa:** OnlineService:: deixou de ser falso-protobuf → +628 funções do jogo recuperadas (gerado confirmado 8313→7687, jogo hipótese 1767→2395).
- **M3b-fixups:** 325 "handlers" recv são blocos case do dispatcher (não funções); 16 nomes duplicados resolvidos. Ver docs/F1-M3b-fixups.md.
- **CRÍTICO p/ fechar F1:** catálogo do Ghidra incompleto (~9.925 funclets + 472 alvos de tabela sem função definida) → próxima trilha = reanalisar/expandir o catálogo.

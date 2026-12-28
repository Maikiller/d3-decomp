# Fase 1 — Arestas de referência (fechamento da trilha)

23/12/2026. Alavanca sugerida pela M1: funções sem chamador direto podem ter o endereço guardado em TABELA
(.rdata/.data) ou carregado por `LEA` em código (callback). Rodado em paralelo, ~45 min.

## Resultado principal
Das **21.747** funções sem chamador (direto+indireto), **17.584 (80%) ficam ANCORADAS** por aresta de referência:
- tabela de ponteiros (data): 13.817
- `lea`/callback em código: 4.228
- _(à parte: 708 funções têm só tail-call `jmp` — aresta real que o grafo direto não tinha, mas NÃO contadas em "ancoradas", que exige lea/data/tabela)_

Restam **4.163 órfãs de verdade** (nenhuma referência conhecida pelo Ghidra). Integrador: `tools/f1_ref_integra.py`.
Detalhe por função em `docs/data/f1-ref-ancoradas.csv`; resumo em `docs/F1-REF-resumo.md`.

## Como foi obtido (workers)
- **xrefs (refa–refd):** `xrefs` do Ghidra para cada função sem chamador, classificando call/lea/data. `.pdata` descartado (ruído de unwind).
- **datascan absoluto (refscan):** QWORDs em .rdata/.data que batem em início de função → 14.069 funções em tabela (32.735 entradas); vtables por RTTI (GFXD3D11, GFX, BnetParty…).
- **datascan RVA (refscan2):** DWORDs RVA (base+RVA em .text) → +7.459 funções; união = 19.953.
- **nomeia-tab:** nomeou 3.523 funções das tabelas. Achado: as tabelas grandes sem RTTI no início de .rdata são
  **inicializadores estáticos do C++** (fields de protobuf 686, `atexit_*` 735, kernels por CPUID 72, libcurl 22),
  não dispatch de jogo. Detalhe em `docs/F1-REF-tabelas-nomeadas.md` e `docs/data/f1-ref-func-nomeadas-tab.csv`.

## Achado crítico para a próxima trilha
**O catálogo do Ghidra está INCOMPLETO.** refscan2 viu ~9.925 alvos de funclet (9.922 alinhados em 16) e nomeia-tab 472
endereços de tabela que NÃO são início de função em `ghidra.txt`. Reanalisar/expandir o catálogo (criar essas funções)
deve destravar boa parte das 4.163 órfãs e do "não sei". É a tarefa de maior retorno pendente na Fase 1.

## Prova vs hipótese
- **Prova:** xref do Ghidra; QWORD/RVA que cai exatamente em início de função; nome lido de string estática no descritor.
- **Hipótese:** estar numa tabela prova que o endereço está guardado, não que a função roda; semântica de `kern_*`/FMOD é suposição.
- **Fora da varredura:** tabelas em .text e _RDATA, ponteiros desalinhados — podem ancorar mais.

# Fase 1 / M1 — Chamadas indiretas (23/12) — RESULTADO NEGATIVO

Ferramenta: `tools/f1_indiretas.py`. Saída: `docs/data/f1-m1-chamadas-indiretas.tsv`.

## Medido
- 27.229 chamadas indiretas no código; 2.047 arestas resolvidas (1.502 funções-origem).
- **801 arestas NOVAS** (ausentes em chamadas.tsv), 506 origens, 328 alvos — 786 por vtable, 15 por ponteiro.
- Alcance (esconder metade de FMOD+protobuf e propagar): diretas 14,2% → com vtable 15,1%. **+0,9 ponto.**

## Por que NÃO vale para o mapa real
322 dos 328 alvos novos já têm evidência direta. Método virtual já é classificado pelo RTTI; a aresta de vtable só
ajuda o teste (que esconde essa classificação). Hipóteses no mapa seguem 6.007, mesmos bytes. Conclusão: o grafo
indireto não reduz o "não sei".

## Notas técnicas
- `resolve_native_call_targets` só repassa o que o Ghidra já tem; `inspect_native_dispatch_metadata` é p/ ObjC/Swift (unreadable aqui).
  A trilha M1 somou um resolvedor estático com capstone sobre os bytes (1.805 pontos, ~6,6%).
- Arestas de vtable são CANDIDATAS (subclasse pode sobrescrever em runtime); 3 conferidas por amostra, precisão não medida.

## Próxima alavanca sugerida (não testada)
12.475 funções sem evidência direta e sem chamador direto. Medir quais têm o endereço guardado em tabela ou carregado
por `lea` (callbacks/tabelas de registro) e usar como ARESTA DE REFERÊNCIA — é o que M3a/M3b exploraram em tabelas específicas.

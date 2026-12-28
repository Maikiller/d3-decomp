# Fase 1 / M2 — Assinaturas de runtime/biblioteca (23/12)

Tira do "não sei" funções que são runtime/biblioteca em C (sem RTTI). Ferramenta: `tools/f1_assinaturas.py` (precisa de capstone).
Dados: `docs/data/f1-m2-assinaturas-runtime.csv` (5.555 endereços, todos "não sei" no mapa).

## Resultado
5.555 classificadas — **288 confiança ALTA**, 5.267 MÉDIA (hipótese). Fontes da alta: 134 thunks de import, 104 strings internas, 50 nomes do Ghidra. Da média: 3.284 por grafo de chamadas, 1.919 por vizinhança de endereço.

| Biblioteca | Alta | Total |
|---|---:|---:|
| CASC/TACT | 60 | 553 | 
| curl | 32 | 441 |
| CRT (MS) | 108 | 178 |
| zlib | 12 | 52 |
| bzip2 | 10 | 42 |
| thunks de API Windows | 54 | 54 |
| FMOD | 0 | 901 |
| protos D3 / bgs-sdk (gerado) | 0 | ~3.000 |

Erro medido (metade escondida): vizinhança 99,2%, grafo 97,1% — OTIMISTA (só funções já provadas).

## Ressalvas — tratar MÉDIA como hipótese
- Grafo encadeia hipótese sobre hipótese e não vê chamada indireta; é a maior parte das médias.
- Já corrigido: CRT inflava 1.385 (muita coisa do jogo) → 178; CRT/STL não propagam mais por grafo.
- CASC em 0x14071xxxx: strings NGDP na faixa do jogo — pode ser código do D3 que usa a lib; conferir antes de excluir.
- "gerado"/bgs-sdk (≈3.000) não é runtime em C — já é coberto pela detecção de protobuf do mapa; filtrar por nome se quiser só o escopo real da M2.
- Ponte 7814: `list_names` sem filtro travou ~20 min; evitar.

Confiança: ALTA = integrável como biblioteca; MÉDIA = hipótese, não sobrescrever o mapa sem reconferir.

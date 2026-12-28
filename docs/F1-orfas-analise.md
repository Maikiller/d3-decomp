# Órfãs de referência — o que são (4.163)

23/12/2026. Órfãs = `work/ref/sem-chamador.txt` (21.747) menos `docs/data/f1-ref-ancoradas.csv` (17.584) = **4.163**.

## Resultado

- Quase nada é lixo ou "salto calculado". A maior parte tem referência que a trilha REF não viu.
- **55% são funclets de unwind C++** (FH4). Não são alvo de decomp separado.
- **~1.300 (31%) são código real com referência** (destrutores, callbacks, tail-calls). Essas são as candidatas a decompilar.
- **412 (10%) são stubs da biblioteca estática NVAPI** sem referência. É biblioteca de terceiro: não decompilar.

## Método

- Classificação feita sobre **todas as 4.163** (leitura direta do exe + capstone), não só a amostra.
- Referências procuradas: `call`/`jmp`/`jcc`/`lea` no código (inclusive blocos fora do catálogo), DWORD RVA e QWORD VA sem exigir alinhamento, `.pdata` e tabelas de EH FH4.
- Amostra aleatória de 150 (semente 20261223): `orfas-amostra.csv`. `xrefs` do REA (análise estática) consultado nas 150 (3 deram timeout na 1ª tentativa e responderam na 2ª).

## Categorias

Letras do briefing. (e) = tem referência que a trilha REF não contou.

| Cat. | Subtipo | Total | % | Amostra (150) | Grau |
|---|---|---:|---:|---:|---|
| a | prólogo válido, sem referência | 446 | 10,7 | 21 | prova de ausência só para os tipos procurados |
| b | lixo / dado como código | 0 | 0 | 0 | todas decodificam inteiras e terminam em ret/jmp/call |
| c | funclet de unwind (FH4) | 2.291 | 55,0 | 80 | prova: RVA na UnwindMap |
| c | continuação (alvo de `jcc` de outra função) | 41 | 1,0 | 2 | forte |
| d | stub mínimo (<=32 B) sem referência | 2 | 0,0 | 0 | prova |
| e | alvo de thunk fora do catálogo, thunk referenciado | 678 | 16,3 | 25 | prova da referência, não da execução |
| e | alvo de `jmp`/`call` de funclet (destrutor) | 433 | 10,4 | 13 | 408 via funclet FH4 (prova); 25 por formato de funclet (suposição) |
| e | tail-call de função com chamador/âncora | 182 | 4,4 | 6 | prova |
| e | `jmp`/`call` só de bloco solto sem referência | 55 | 1,3 | 3 | indeterminado |
| e | ponteiro em .rdata/.data ou `lea` não contado | 35 | 0,8 | 0 | fraco, pode ser coincidência de bytes |

Das 4.163, 4.098 têm entrada própria no `.pdata` e 4.159 são alinhadas em 16. Nenhuma está no meio de outra entrada do `.pdata`.

## Padrão por faixa

| Faixa | Funções no catálogo | Órfãs | % da faixa | O que predomina |
|---|---:|---:|---:|---|
| 0x140001000–0x1400fffff | 2.057 | 446 | 21,7 | stubs NVAPI (412 sem ref) |
| 0x140100000–0x1402fffff | 8.314 | 359 | 4,3 | (e) 227, funclets 132 |
| 0x140300000–0x1406fffff | 13.820 | 732 | 5,3 | (e) 590 |
| 0x140700000–0x1409fffff | 14.398 | 159 | 1,1 | (e) 89, funclets 70 |
| 0x140a00000–0x140cfffff | 10.135 | 269 | 2,7 | (e) 208 |
| 0x140d00000–0x140f2ffff | 6.990 | 331 | 4,7 | (e) 214 |
| 0x140f30000–fim do .text | 3.966 | 1.867 | 47,1 | funclets 1.846 |

Há duas concentrações: a borda final do `.text` (região de funclets) e o início (NVAPI). O miolo tem 1–5%.

## Os stubs NVAPI

- **Prova:** pseudocódigo de `0x140013ee0` e `0x140014bd0`: ponteiro resolvido sob demanda por um ID de 32 bits (`(*DAT_14185e458)(id)`), cache em global, retorno -3 se ausente. São 412 órfãs com 412 IDs distintos. O exe contém as strings `nvapi64.dll` e `nvapi_QueryInterface`.
- **Suposição forte:** são o `nvapi64.lib` ligado estaticamente (-3 = `NVAPI_NO_IMPLEMENTATION`). Não conferi os IDs contra o SDK.
- No início do `.text` há 469 wrappers desse formato; só 23 não são órfãos.

## Quanto é código vivo

| Grupo | Qtde | Decompilar? |
|---|---:|---|
| Tail-call, destrutores via funclet, alvo de thunk referenciado | ~1.293 (31%) | sim |
| Funclets + continuações | 2.332 (56%) | não à parte: saem junto da função-mãe (destrutor/`try` no C++) |
| NVAPI sem referência | 412 (10%) | não (usar o SDK) |
| Indeterminadas (34 sem ref fora do início, 55, 35, 2 stubs) | ~126 (3%) | decidir depois |

- **Estimativa: ~1.300 para decompilar** (faixa 1.270–1.420, conforme as indeterminadas).
- "Vivo" aqui significa que existe referência estática. Não prova que roda. Muitos destrutores só rodam em caminho de exceção.
- Thunks: 609 dos 677 distintos (678 órfãs) são carregados por `lea` em função do catálogo que não é órfã. A busca do `lea` é por padrão de bytes.
- 62 funclets têm função-mãe também órfã.
- "Salto calculado" não apareceu como explicação necessária, mas não dá para descartar nas indeterminadas (ponteiro cifrado ou calculado em runtime não é visível estaticamente).

## Por que a trilha REF não viu (ações sugeridas, não feitas)

1. **Catálogo incompleto:** funclets e thunks fora do `ghidra.txt` não geram xref. Criar essas funções e reexportar.
2. **Funclets FH4:** os RVAs ficam desalinhados em `.rdata`. Ler a UnwindMap (parser descrito acima) marca as 2.291 como filhas da função-mãe.
3. **`tools/f1_ref_integra.py`:** `util()` aceita só `lea`/`data`; arestas `call`/`jmp` não ancoram, embora `F1-REF-arestas.md` cite 708 tail-calls entre as ancoradas. Conferir.
4. Tratar o bloco NVAPI como biblioteca de terceiro no mapa.

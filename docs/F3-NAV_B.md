# Fase 3, frente nav_b (0x860000-0x8affff)

Binário `D3_280_x64.exe`. Endereços sem o prefixo `0x140`. Nada commitado.

## Resultado
**41 funções portadas, 41 com 0 diferenças** nos 3 seeds (1, 2, 0x5eed1234). Nenhuma das portadas precisou ser pulada.
Nomes e semântica são [SUPOSIÇÃO]; o que está provado é a equivalência byte a byte nos casos gerados.

## Funções
| addr | nome | assinatura | casos/seed | difs (seeds 1 / 2 / 0x5eed1234) |
|---|---|---|---|---|
| `860590` | lista_ids_reinicia | `void(void* obj)` | 450000 | 0 / 0 / 0 |
| `860520` | lista_ids_preenche | `void(void* obj, const void* src)` | 112500 | 0 / 0 / 0 |
| `86a3d0` | campos_zera_8 | `void(void* obj)` | 450000 | 0 / 0 / 0 |
| `87d340` | hash_nome_54 | `u32(i32 i, const char* base)` | 225000 | 0 / 0 / 0 |
| `87d3c0` | hash_nome_94 | `u32(i32 i, const char* base)` | 225000 | 0 / 0 / 0 |
| `87d400` | mapa_u32_busca | `u32(u32 chave, const void* mapa)` | 450000 | 0 / 0 / 0 |
| `87db80` | indice_por_id_18 | `i32(const void* obj, i32 id)` | 450000 | 0 / 0 / 0 |
| `87e6b0` | contem_id_18 | `i32(const void* obj, i32 id)` | 450000 | 0 / 0 / 0 |
| `87e750` | indice_por_id_b0 | `i32(const void* obj, i32 id)` | 450000 | 0 / 0 / 0 |
| `87f040` | mapeia_6a8 | `i32(i32 v)` | 450000 | 0 / 0 / 0 |
| `87f170` | mapeia_codigo_14 | `u32(u32 v)` | 450000 | 0 / 0 / 0 |
| `87d4f0` | inicia_bloco_1060 | `void(void* p)` | 112500 | 0 / 0 / 0 |
| `87db50` | inicia_bloco_120 | `void(void* p)` | 450000 | 0 / 0 / 0 |
| `87e9b0` | inicia_bloco_548 | `void(void* p)` | 112500 | 0 / 0 / 0 |
| `8825e0` | inicia_bloco_20a | `void(void* p)` | 450000 | 0 / 0 / 0 |
| `882e90` | inicia_bloco_74 | `void(void* p)` | 450000 | 0 / 0 / 0 |
| `888260` | inicia_bloco_20b | `void(void* p)` | 450000 | 0 / 0 / 0 |
| `888c40` | inicia_bloco_38 | `void(void* p)` | 450000 | 0 / 0 / 0 |
| `888c70` | zera_campo_190 | `void(void* obj)` | 225000 | 0 / 0 / 0 |
| `89a000` | inicia_registro_90 | `void(void* p)` | 450000 | 0 / 0 / 0 |
| `8867a0` | zera_elementos_78 | `void(void* ini, void* fim)` | 225000 | 0 / 0 / 0 |
| `8867f0` | copia_elementos_78 | `void*(const void* ini, const void* fim, void* dst)` | 225000 | 0 / 0 / 0 |
| `886970` | coleta_campo_68 | `void*(void* out, const void* ini, const void* fim, u64** pit)` | 225000 | 0 / 0 / 0 |
| `888120` | tabela_busca_34 | `const u8*(i32 chave, const u8* tab)` | 450000 | 0 / 0 / 0 |
| `888150` | tabela_busca_28 | `const u8*(i32 chave, const u8* tab)` | 450000 | 0 / 0 / 0 |
| `8891b0` | tabela_par_contem | `i32(u32 chave, const u8* tab)` | 450000 | 0 / 0 / 0 |
| `8891e0` | tabela_40_campo_3c | `void(i32 chave, i32* out, const u8* tab)` | 450000 | 0 / 0 / 0 |
| `889280` | tabela_40_campo_18 | `u64(i32 chave, const u8* tab, u64 padrao)` | 450000 | 0 / 0 / 0 |
| `8892b0` | tabela_40_par_34 | `void(i32 chave, i32* a, i32* b, const u8* tab)` | 450000 | 0 / 0 / 0 |
| `8885f0` | sorteio_ponderado | `i32(const void* obj, u32* rng)` | 225000 | 0 / 0 / 0 |
| `89fbc0` | regiao_no_ponto | `const void*(const void* cont, const float* p)` | 450000 | 0 / 0 / 0 |
| `89fc00` | regioes_que_contem | `u32(const void* cont, const float* mx, const float* mn, const void** out)` | 450000 | 0 / 0 / 0 |
| `8a0b50` | no_muda_pai | `void(void* no, void* pai)` | 450000 | 0 / 0 / 0 |
| `89fa40` | no_desmonta | `void(void* no)` | 450000 | 0 / 0 / 0 |
| `8a0c00` | caixa_mais_proxima | `i32(obj, mascara, palavras, total, pt, dist, quem, ponto)` | 450000 | 0 / 0 / 0 |
| `8a3ae0` | celula_marca_triangulos | `void(grade, celula, u16 inclui, u16 exclui, u32 flags, bitmap, total, especial)` | 450000 | 0 / 0 / 0 |
| `8a1100` | grade_coleta_triangulos | `void(obj, mn, mx, u16 inclui, u16 exclui, u32 flags, bitmap, total, especial)` | 112500 | 0 / 0 / 0 |
| `8a4160` | busca_inicia_no | `void(void* out, const u64* id, const u32* pt)` | 450000 | 0 / 0 / 0 |
| `8a43b0` | busca_inicia_vazio | `void(void* out, const u32* pt)` | 450000 | 0 / 0 / 0 |
| `8a4360` | altura_celula | `float(const void* grade, i32 x, i32 y)` | 450000 | 0 / 0 / 0 |
| `8a43f0` | raio_terreno | `i32(a, b, mapa, u16 inclui, u16 exclui, u32 ignora, float* out)` | 450000 | 0 / 0 / 0 |

## Desvios de assinatura
- Tabelas fixas (`888120`, `888150`, `8891b0`, `8891e0`, `889280`, `8892b0`): a original lê a própria tabela do exe;
  a nossa recebe o ponteiro da tabela (RVAs no header), para não embutir dado do jogo.
- Inicializadores e `888c70`: o 1º argumento da original não é usado e foi omitido.
- `8a43f0` reusa `triangulo_interseccao` (util_b, `8a3bb0`); `8885f0` reusa `rng_mwc` (rnd_b).
- `8f4260` e `8f4340` (fora da faixa), usados por `8a0c00`, entraram como helpers internos (namespace anônimo).
  Se a frente `geom` os portar, haverá cópia duplicada, sem conflito de link.

## Sensibilidade (mutante no fonte, um por função)
41 funções, todas acusadas. A 1ª rodada teve 38 de 41: os 3 mutantes restantes eram equivalentes ao original
(escrita redundante após memset, `break`/`continue`, clamp já coberto) e foram trocados.
- O mutante novo de `no_muda_pai` foi detectado por segfault (rc=-11), não por contagem de difs.
- `raio_terreno`: trocar `>` por `>=` na escolha do eixo deu só 37 difs em 90000, e trocar a ordem dos vértices
  de um triângulo deu 3. Empates e diagonais são pouco exercitados.
- O script de mutação é descartável e não está no repo.

## Puladas (não portadas)
- **Gerado (protobuf)**: fechos que passam por `af83c0`/`af8400`/`af86f0`/`af8720`/`b01e10`/`b046f0`
  (tamanho, escrita e leitura de mensagens), por exemplo `861930`-`86d670`, `8738c0`-`874280`, `88bcb0`-`88ca90`,
  `898730`-`899510`, `8a9100`, `8ab560`-`8abab0`.
- **Construtores com vtable** (chamam `3ed140`): `8610e0`, `861190` e a família de `86xxxx`, `87xxxx`, `88xxxx`, `89c0xx`, `8aaxxx`.
  A saída são endereços de vtable do exe.
- **Sem efeito observável**: `8a5a70` (laço que chama função vazia).
- **Já portadas antes (dedup)**: `888ce0`, `89fa80`, `8a3bb0`.
- **Não avaliadas**: funções com menos de 12 instruções e impuras pelo fecho de chamadas diretas.

## Harness e limites
- IAT de `memset` e `memmove` aponta para as do host.
- `raio_terreno` só recebe x/y finitos: com NaN/inf em x/y o laço da original pode não terminar em tempo útil.
  NaN e inf entram em z e nas alturas.
- `caixa_mais_proxima`, árvore, mapa e grade usam estruturas sintéticas com só os campos lidos.

## Reproduzir
```
cmake -S . -B bld3b >/dev/null && cmake --build bld3b --target nav_b_runner
./bld3b/nav_b_runner D3_280_x64.exe --seed 1   # e 2, 0x5eed1234
```

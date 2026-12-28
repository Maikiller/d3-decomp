# Phase 3, nav_b front (0x860000-0x8affff)

Binary `D3_280_x64.exe`. Addresses without the `0x140` prefix. Nothing committed.

## Result
**41 functions ported, 41 with 0 differences** on the 3 seeds (1, 2, 0x5eed1234). None of the ported ones had to be skipped.
Names and semantics are [ASSUMPTION]; what is proven is byte-by-byte equivalence in the generated cases.

## Functions
| addr | name | signature | cases/seed | diffs (seeds 1 / 2 / 0x5eed1234) |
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

## Signature deviations
- Fixed tables (`888120`, `888150`, `8891b0`, `8891e0`, `889280`, `8892b0`): the original reads its own table from the exe;
  ours receives the table pointer (RVAs in the header), so as not to embed game data.
- Initializers and `888c70`: the original's 1st argument is not used and was omitted.
- `8a43f0` reuses `triangulo_interseccao` (util_b, `8a3bb0`); `8885f0` reuses `rng_mwc` (rnd_b).
- `8f4260` and `8f4340` (outside the range), used by `8a0c00`, came in as internal helpers (anonymous namespace).
  If the `geom` front ports them, there will be a duplicate copy, without link conflict.

## Sensitivity (mutant in the source, one per function)
41 functions, all flagged. The 1st round had 38 of 41: the 3 remaining mutants were equivalent to the original
(redundant write after memset, `break`/`continue`, already covered clamp) and were replaced.
- The new mutant of `no_muda_pai` was detected by segfault (rc=-11), not by diff count.
- `raio_terreno`: changing `>` to `>=` in the axis choice gave only 37 diffs in 90000, and swapping the vertex order
  of a triangle gave 3. Ties and diagonals are little exercised.
- The mutation script is throwaway and is not in the repo.

## Skipped (not ported)
- **Generated (protobuf)**: closures that go through `af83c0`/`af8400`/`af86f0`/`af8720`/`b01e10`/`b046f0`
  (message size, write and read), for example `861930`-`86d670`, `8738c0`-`874280`, `88bcb0`-`88ca90`,
  `898730`-`899510`, `8a9100`, `8ab560`-`8abab0`.
- **Constructors with vtable** (call `3ed140`): `8610e0`, `861190` and the family of `86xxxx`, `87xxxx`, `88xxxx`, `89c0xx`, `8aaxxx`.
  The output is exe vtable addresses.
- **No observable effect**: `8a5a70` (loop that calls an empty function).
- **Already ported before (dedup)**: `888ce0`, `89fa80`, `8a3bb0`.
- **Not evaluated**: functions with fewer than 12 instructions and impure by the direct call closure.

## Harness and limits
- The IAT of `memset` and `memmove` points to the host's.
- `raio_terreno` only receives finite x/y: with NaN/inf in x/y the original's loop may not finish in useful time.
  NaN and inf go into z and the heights.
- `caixa_mais_proxima`, tree, map and grid use synthetic structures with only the fields read.

## Reproduce
```
cmake -S . -B bld3b >/dev/null && cmake --build bld3b --target nav_b_runner
./bld3b/nav_b_runner D3_280_x64.exe --seed 1   # e 2, 0x5eed1234
```

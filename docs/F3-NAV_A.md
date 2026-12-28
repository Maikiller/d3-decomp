# nav_a front: 0x830000-0x860000 (navigation A)

Binary `D3_280_x64.exe`, read from a local copy. Addresses without the `0x140` prefix.

## Result
**58 functions, all with 0 differences** on seeds 1, 2 and 0x5eed1234 (N=300000 + 150000 extremes = 450000 cases per
function and per seed). None of the ported ones had to be skipped. Mutants: 58 of 58 flagged (one textual mutation
per function, N=20000; script in `work/nav_a/mut.py`, outside git). In the 1st round, 2 mutants were equivalent
(`839360`, `841f90`) and were replaced.

`7cf2f0` is outside the range; it came in as a helper of `8378b0`. Reused without new porting: `175c80` (`view_compara`),
`175420` (`fnv1a_u32`), `eaece0` (`raio_triangulo_ponto`).

## Method
Direct call closure over `ghidra-v2.txt`: 143 pure functions in the range. After discounting the already ported ones and the
exclusions below, those in the table remained. Functions of 1 or 2 instructions were not examined.

## Out of scope (pure by closure, not ported)
- **Generated protobuf** (ByteSize, Serialize, WriteMessage, SharedCtor): `843b00 844560 8445c0 844660 84d9d0 84e490
  84e500 84e5b0 84f100 8512b0 852b20 853400 853500 853570 853830 853920 853a70 853af0 85d7c0 85e1a0 85e280 85e310
  85e600 85e700 85e830 85e8b0` (`84f100` and `8512b0` are from the protobuf runtime).
- **Constructors and initializers of generated classes** (protobuf base vtables): the family `842ae0`-`843160`,
  `8513d0`-`851b10`, `85e980 85eab0 84ec20 84ec50 84ecf0 84ed60 84ed80 84edb0 84edd0 85eb40 85eb60 85eb80`.
  The classification as generated is an [ASSUMPTION] from the assembly pattern.
- **Already ported before:** `834d20 834d60 834da0 834e90 837390 837a60 839af0 83a550`.

## Functions (diffs on seeds 1 / 2 / 0x5eed1234)
| addr | name | signature | diffs |
|---|---|---|---|
| `830990` | vetor_u32_contem | `std::int32_t (const void* obj, std::uint32_t v)` | 0/0/0 |
| `831ea0` | slot20_reinicia | `void (void* p)` | 0/0/0 |
| `8314b0` | slot58_reinicia | `void (void* p)` | 0/0/0 |
| `831580` | slot58_inicia | `void (void* p)` | 0/0/0 |
| `831db0` | slots20_x4_reinicia | `void (void* p)` | 0/0/0 |
| `831e00` | slots58_x4_reinicia | `void (void* p)` | 0/0/0 |
| `8321b0` | lista_inicia_48 | `void* (void* obj)` | 0/0/0 |
| `832210` | lista_inicia_28 | `void* (void* obj)` | 0/0/0 |
| `83aed0` | cinco_alocadores_inicia | `void* (void* obj)` | 0/0/0 |
| `83ae40` | objeto_c4180_inicia | `void* (void* obj)` | 0/0/0 |
| `834ec0` | trio_inicia | `void* (void* p)` | 0/0/0 |
| `83d520` | bloco28_inicia | `void (void* obj)` | 0/0/0 |
| `83d680` | blocoC8_inicia | `void (void* obj)` | 0/0/0 |
| `834bf0` | bloco1e0_inicia | `void (void* obj)` | 0/0/0 |
| `838f20` | bloco88_inicia | `void (void* obj)` | 0/0/0 |
| `83b5d0` | copia_registro_dc | `void* (void* dst, const void* src)` | 0/0/0 |
| `834300` | lista_grava_dono | `void (void* lista, std::uint64_t v)` | 0/0/0 |
| `83fdd0` | acha_por_nome | `const std::uint8_t* (const std::uint8_t* ini, const std::uint8_t* fim, const void* chave)` | 0/0/0 |
| `842080` | acha_por_chave_e_id | `const void* (const void* obj, std::uint64_t chave, std::int32_t id)` | 0/0/0 |
| `83f920` | todos_bits_ligados | `std::uint8_t (const std::int32_t* ini, const std::int32_t* fim, const std::uint32_t* bits)` | 0/0/0 |
| `837ae0` | grade_indice | `std::int32_t (const std::int32_t* dims, std::int32_t x, std::int32_t y)` | 0/0/0 |
| `8384c0` | divide_por | `void (const std::int32_t* n, std::int32_t v, std::int32_t* resto, std::int32_t* quoc)` | 0/0/0 |
| `8393e0` | celula_ret | `void (const float* p, float* out)` | 0/0/0 |
| `839360` | celula_contem | `std::int32_t (const float* celula, const float* ponto)` | 0/0/0 |
| `839a80` | celula_prende | `void (const float* celula, float* ponto)` | 0/0/0 |
| `8399b0` | raio_quad | `int (const float* quad, const float* raio, float* t, float* ponto)` | 0/0/0 |
| `839990` | difere_mais_de_8 | `std::uint8_t (float a, float b)` | 0/0/0 |
| `834dd0` | vec3_sub | `void (const float* a, const float* b, float* out)` | 0/0/0 |
| `8378b0` | pode_interagir | `std::int32_t (const std::uint8_t* a, const std::uint8_t* b)` | 0/0/0 |
| `7cf2f0` | relacao_tipos | `std::int32_t (std::int32_t a, std::int32_t b)` | 0/0/0 |
| `837b80` | codigo_de_flags | `std::int32_t (const std::uint8_t* obj)` | 0/0/0 |
| `838760` | i32_negativo | `std::int32_t (const std::int32_t* p)` | 0/0/0 |
| `8389d0` | par_id_igual | `std::int32_t (const std::int32_t* a, const std::int32_t* b)` | 0/0/0 |
| `838f10` | bits_3_4 | `std::uint32_t (std::uint32_t v)` | 0/0/0 |
| `83e580` | campo_por_indice | `std::uint32_t (const std::uint8_t* obj, std::int32_t which)` | 0/0/0 |
| `8417f0` | tipo_1a_1d | `std::int32_t (std::int32_t v)` | 0/0/0 |
| `841920` | menor_que_30 | `std::int32_t (std::uint32_t v)` | 0/0/0 |
| `840cd0` | categoria_tipo | `std::int32_t (std::int32_t v)` | 0/0/0 |
| `841f70` | em_1_4_5_8_9 | `std::uint8_t (std::uint32_t v)` | 0/0/0 |
| `84cb80` | em_0_1_2_3 | `std::uint8_t (std::uint32_t v)` | 0/0/0 |
| `841f40` | id_valido | `std::uint8_t (std::uint64_t v)` | 0/0/0 |
| `841e80` | chave12_igual | `std::uint8_t (const void* a, const void* b)` | 0/0/0 |
| `841ea0` | chave16_igual | `std::uint8_t (const void* a, const void* b)` | 0/0/0 |
| `841ec0` | ordem_prioridade | `std::uint8_t (const void* a, const void* b)` | 0/0/0 |
| `834e00` | campo_c_igual | `std::int32_t (const void* a, const void* b)` | 0/0/0 |
| `841e10` | hash_chave_12 | `std::uint32_t (const void* k)` | 0/0/0 |
| `841e40` | hash_chave_16 | `std::uint32_t (const void* k)` | 0/0/0 |
| `841ee0` | chave_alta | `std::uint32_t (std::uint64_t k)` | 0/0/0 |
| `841ef0` | chave_nao | `std::uint64_t (std::uint64_t k)` | 0/0/0 |
| `841f00` | chave_byte_topo | `std::uint32_t (std::uint64_t k)` | 0/0/0 |
| `841f10` | chave_idade_us | `std::uint64_t (std::uint64_t k)` | 0/0/0 |
| `841f90` | chave_monta | `std::uint64_t (std::uint32_t prio, std::int32_t tempo, std::uint32_t seq)` | 0/0/0 |
| `8389f0` | elemento_8 | `const std::uint8_t* (const std::uint8_t* obj, std::int32_t i)` | 0/0/0 |
| `8396a0` | elemento_8_float | `float (const std::uint8_t* obj, std::int32_t i)` | 0/0/0 |
| `83a880` | ponteiro_por_tipo | `std::uint64_t (const std::uint8_t* obj, std::int32_t t)` | 0/0/0 |
| `83eef0` | distancia_64 | `std::int64_t (const std::int64_t* a, const std::int64_t* b)` | 0/0/0 |
| `83f080` | distancia_64v | `std::int64_t (std::int64_t a, std::int64_t b)` | 0/0/0 |
| `840bd0` | tabela_ponteiros | `std::uint64_t* (std::uint64_t* out, std::int32_t idx)` | 0/0/0 |

## Findings (assembly + differential)
- `83f080` passes the operands swapped to `83eef0`: the result is `(b - a) >> 6`. The initial port got this wrong.
- `839a80`: NaN `ponto.x` or `.y` becomes the lower limit.
- `841ec0`: sorts by the qword +0x20 descending and then by +0x28 ascending.
- `841f10` and `841f90` are the read/build pair of a 64-bit key `{prio:8, 0xffffff - tempo:24, ~seq:32}`.

## Limits
- The host's `memset` and `memcmp` are written into the IAT (`fc1e28`, `fc1e30`).
- Domains restricted so as not to crash the original: `8384c0` without divisor 0/-1; `83f920` with indices 0..255;
  pointers always valid.
- Names and semantics are [ASSUMPTION].

## Reproduce
```
cmake -S . -B bld3b && cmake --build bld3b --target nav_a_runner
./bld3b/nav_a_runner D3_280_x64.exe --seed 1   # também 2 e 0x5eed1234
```

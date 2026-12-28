# Phase 3, fmt_a front: pure functions from 0xc00000 to 0xc30000 (hash/formatting A)

Binary `D3_280_x64.exe`, read from a local copy. Addresses without the `0x140` prefix.

## Verdict
**57 functions ported, 57 with 0 differences** on seeds 1, 2 and 0x5eed1234 (N=300000 + 150000 extremes =
450000 cases per function and per seed). None of the ported ones had to be skipped for not reaching zero.

Sensitivity: 1 mutant per function, **57 of 57 flagged**. In the first round 2 got through: `utf8_passo`
(state 0xfdef was missing in the generator; fixed) and `query_busca_param` (equivalent mutant on an unreachable line;
line removed and mutant replaced).

## Functions (diffs per seed: 1 / 2 / 0x5eed1234)

| RVA | name | signature | diffs |
|---|---|---|---|
| `c0f070` | `codigo_para_grupo` | `u8 (u32 c)` | 0/0/0 |
| `c15a20` | `murmur3_128_final` | `void (u64* out, u64 h1, u64 h2, u64 len)` | 0/0/0 |
| `c162f0` | `erro_win32_para_codigo` | `int (u32 e)` | 0/0/0 |
| `c16c30` | `nome_e_ponto` | `bool (const char* s)` | 0/0/0 |
| `c176d0` | `caminho_ultimo_componente` | `const char* (const char* s)` | 0/0/0 |
| `c17720` | `caminho_ponto_extensao` | `const char* (const char* s)` | 0/0/0 |
| `c17770` | `caminho_absoluto` | `bool (const char* s)` | 0/0/0 |
| `c177d0` | `caminho_normaliza` | `void (char* dst, u64 cap, const char* src)` | 0/0/0 |
| `c1a820` | `fmt_args_insere` | `bool (void* lista, void* no)` | 0/0/0 |
| `c1a980` | `escritor_enche` | `void (void* w, u8 c, u64 n)` | 0/0/0 |
| `c1a9d0` | `escritor_copia` | `void (void* w, const u8* s, u64 n)` | 0/0/0 |
| `c1aa20` | `escritor_enche_sem_total` | `void (void* w, u8 c, u64 n)` | 0/0/0 |
| `c1aa60` | `escritor_copia_sem_total` | `void (void* w, const u8* s, u64 n)` | 0/0/0 |
| `c1aaa0` | `escritor_copia_w` | `void (void* w, const u16* s, u64 n)` | 0/0/0 |
| `c1aae0` | `escritor_enche_w` | `void (void* w, u16 c, u64 n)` | 0/0/0 |
| `c1ab20` | `escritor_termina_total` | `u32 (void* w)` | 0/0/0 |
| `c1ab50` | `escritor_termina` | `u64 (void* w)` | 0/0/0 |
| `c1ab80` | `escritor_termina_w` | `u64 (void* w)` | 0/0/0 |
| `c1ac00` | `fmt_args_numera` | `bool (void* lista)` | 0/0/0 |
| `c1ac80` | `fmt_arg_estende` | `void (i32 tipo, u64 v, u64* out)` | 0/0/0 |
| `c1b400` | `codigo_para_erro_win32` | `int (i32 c)` | 0/0/0 |
| `c1b550` | `utf8_byte_inicial` | `bool (u8 c, u32* est)` | 0/0/0 |
| `c1b600` | `utf8_byte_continua` | `bool (u8 c, u32* est)` | 0/0/0 |
| `c1b640` | `utf8_valida_segundo` | `bool (u8 c, u32* est)` | 0/0/0 |
| `c1b6b0` | `utf8_para_utf16` | `int (u8 c, u16* out, u32* est)` | 0/0/0 |
| `c1b710` | `utf8_passo` | `int (u8 c, u32* cp, u32* est)` | 0/0/0 |
| `c1d790` | `hex_decodifica` | `u64 (u8* dst, u64 cap, const u8* src, u64 n)` | 0/0/0 |
| `c1e290` | `u32_para_texto` | `u32 (char* buf, u64 cap, u32 v)` | 0/0/0 |
| `c1e790` | `murmur3_32_corpo` | `void (u32* h, const u32* blocos, u64 n)` | 0/0/0 |
| `c1e7d0` | `murmur3_fmix32` | `u32 (u32 h, u32 len)` | 0/0/0 |
| `c1e800` | `murmur3_32_cauda` | `void (u32* h, const u8* cauda, u64 len)` | 0/0/0 |
| `c1e850` | `murmur3_32` | `u32 (const void* k, u64 len, u32 semente)` | 0/0/0 |
| `c1f710` | `texto_para_u8` | `u64 (const u8* s, u64 n, u8* out, u8* estouro)` | 0/0/0 |
| `c1f7f0` | `texto_para_u32` | `u64 (const u8* s, u64 n, u32* out, u8* estouro)` | 0/0/0 |
| `c1f8f0` | `texto_para_u64` | `u64 (const u8* s, u64 n, u64* out, u8* estouro)` | 0/0/0 |
| `c1fa00` | `texto_para_u8_digitos` | `u64 (const u8* s, u64 n, u8* out, u8* estouro)` | 0/0/0 |
| `c1fa70` | `texto_para_u32_digitos` | `u64 (const u8* s, u64 n, u32* out, u8* estouro)` | 0/0/0 |
| `c1fad0` | `texto_para_u64_digitos` | `u64 (const u8* s, u64 n, u64* out, u8* estouro)` | 0/0/0 |
| `c1fb70` | `url_valida_caminho` | `bool (const u8* s, u64 n)` | 0/0/0 |
| `c1fc10` | `url_valida_userinfo` | `bool (const u8* s, u64 n)` | 0/0/0 |
| `c1fcb0` | `url_valida_reg_name` | `bool (const u8* s, u64 n)` | 0/0/0 |
| `c1fd40` | `url_valida_pchar_esp` | `bool (const u8* s, u64 n)` | 0/0/0 |
| `c206c0` | `query_busca_param` | `bool (const void* obj, const char* nome, FatiaTexto* out)` | 0/0/0 |
| `c207f0` | `url_char_pchar` | `bool (u8 c)` | 0/0/0 |
| `c20820` | `url_char_base64` | `bool (u8 c)` | 0/0/0 |
| `c20850` | `url_char_subdelim` | `bool (u8 c)` | 0/0/0 |
| `c20870` | `url_char_nao_reservado` | `bool (u8 c)` | 0/0/0 |
| `c20990` | `percent_decodifica` | `u64 (u8* dst, u64 cap, const u8* src, u64 n)` | 0/0/0 |
| `c20c20` | `erro_socket_para_codigo` | `bool (i32 e, i32* out)` | 0/0/0 |
| `c20d20` | `familia_para_enum` | `int (i32 f)` | 0/0/0 |
| `c20e40` | `proto_para_enum` | `int (i32 p)` | 0/0/0 |
| `c20e80` | `tipo_socket_para_enum` | `int (i32 t)` | 0/0/0 |
| `c21030` | `flags_remapeia` | `u32 (u32 f)` | 0/0/0 |
| `c21ca0` | `texto_copia_um_char` | `int (char* dst, u64 cap, const char* src)` | 0/0/0 |
| `c235e0` | `double_classifica` | `int (double d)` | 0/0/0 |
| `c23d40` | `multiplo_de_pow5` | `bool (u64 v, u32 p)` | 0/0/0 |
| `c246f0` | `utf8_inicio_do_char` | `u32 (const u8* p, i32 i)` | 0/0/0 |

Names and semantics are assumptions; what is proven is equality with the original in the generated cases.

## Findings
- `c1f710/c1f7f0/c1f8f0` read an **unsigned** number with optional `+`/`-`: a negative different from zero gives 0 + overflow;
  above the limit it saturates to all-ones + overflow.
- The overflow mark of `c1fa00/a70/ad0` is only "the accumulator decreased" (it does not catch every overflow).
- `c206c0` compares the name by key prefix and returns true (zeroed output) for a key without `=` or an empty segment.
- `c23d40` does not terminate with v=0 (the generator avoids it). `c177d0` was tested with cap >= 1.
- `c1b6b0` calls `c1b830`, which was already in `rnd_b` (`utf32_para_utf16`): reused, not duplicated.

## Skipped / left out
The purity closure found 271 pure ones in the range, 257 without a previous citation in the code. Those of hash, text,
encoding and maps were chosen. The rest **was not ported or tested**:
- Already ported on another front: `c1daa0` (`util_b`), `c1b830` (`rnd_b`).
- Third-party, by reading the assembly and strings (assumption): zlib (`c24xxx`-`c2bxxx`, deflate/inflate), libcurl
  (`c2c210`, `c2cb00`, `c2d460`, `c2d8d0`, `c2d9b0`).
- Crypto and neighbors: `c23f70` (MD5), `c23670`, `c23c20`, `c23da0`. `c23d40` (multiple of a power of 5) got in because it
  has nothing of a cipher.
- Not hash/formatting: STL-style sort/heap (`c0axxx`, `c0d3xx`-`c0dxxx`, `c12cxx`), queue with `mfence`
  (`c06ad0`-`c06c80`, `c06510`, `c066b0`, `c06990`), struct constructors and accessors.
- Still candidates for another batch: `c044f0`, `c09930`, `c05760`, `c11d00`, `c135b0`, `c142a0`, `c14300`, `c20b50`,
  `c20eb0`, `c20f80`.

## Harness
`tools/fmt_a_runner.cpp` is an adapted copy of `utila_runner.cpp` (without IAT: nothing here uses imports). Compares the whole
buffer and the return; internal pointers become offsets before the comparison. There is no float output.

## Reproduce
```
cmake -S . -B bld3b && cmake --build bld3b --target fmt_a_runner
./bld3b/fmt_a_runner D3_280_x64.exe --seed 1
```
`ctest` in `bld3b`: 10/10 without failure (3 `*_vs_original` skipped). Nothing committed.

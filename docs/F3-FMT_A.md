# Fase 3, frente fmt_a: puras de 0xc00000 a 0xc30000 (hash/formatação A)

Binário `D3_280_x64.exe`, lido de cópia local. Endereços sem o prefixo `0x140`.

## Veredito
**57 funções portadas, 57 com 0 diferenças** nas seeds 1, 2 e 0x5eed1234 (N=300000 + 150000 extremos =
450000 casos por função e por seed). Nenhuma das portadas precisou ser pulada por não zerar.

Sensibilidade: 1 mutante por função, **57 de 57 acusados**. Na primeira rodada passaram 2: `utf8_passo`
(faltava o estado 0xfdef no gerador; corrigido) e `query_busca_param` (mutante equivalente numa linha inalcançável;
linha removida e mutante trocado).

## Funções (difs por seed: 1 / 2 / 0x5eed1234)

| RVA | nome | assinatura | difs |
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

Nomes e semântica são suposição; o que está provado é a igualdade com a original nos casos gerados.

## Achados
- `c1f710/c1f7f0/c1f8f0` leem número **sem sinal** com `+`/`-` opcional: negativo diferente de zero dá 0 + estouro;
  acima do limite satura em tudo-um + estouro.
- A marca de estouro de `c1fa00/a70/ad0` é só "o acumulado diminuiu" (não pega todo estouro).
- `c206c0` compara o nome por prefixo da chave e devolve verdadeiro (saída zerada) para chave sem `=` ou segmento vazio.
- `c23d40` não termina com v=0 (o gerador evita). `c177d0` foi testada com cap >= 1.
- `c1b6b0` chama `c1b830`, que já estava em `rnd_b` (`utf32_para_utf16`): reusada, não duplicada.

## Puladas / fora
O fecho de pureza achou 271 puras na faixa, 257 sem citação prévia no código. Foram escolhidas as de hash, texto,
codificação e mapas. O resto **não foi portado nem testado**:
- Já portadas em outra frente: `c1daa0` (`util_b`), `c1b830` (`rnd_b`).
- Terceiros, pela leitura do assembly e strings (suposição): zlib (`c24xxx`-`c2bxxx`, deflate/inflate), libcurl
  (`c2c210`, `c2cb00`, `c2d460`, `c2d8d0`, `c2d9b0`).
- Cripto e vizinhas: `c23f70` (MD5), `c23670`, `c23c20`, `c23da0`. `c23d40` (múltiplo de potência de 5) entrou por não
  ter nada de cifra.
- Não são hash/formatação: ordenação/heap estilo STL (`c0axxx`, `c0d3xx`-`c0dxxx`, `c12cxx`), fila com `mfence`
  (`c06ad0`-`c06c80`, `c06510`, `c066b0`, `c06990`), construtores e acessores de struct.
- Ainda candidatas para outro lote: `c044f0`, `c09930`, `c05760`, `c11d00`, `c135b0`, `c142a0`, `c14300`, `c20b50`,
  `c20eb0`, `c20f80`.

## Harness
`tools/fmt_a_runner.cpp` é cópia adaptada de `utila_runner.cpp` (sem IAT: nada daqui usa import). Compara o buffer
inteiro e o retorno; ponteiros internos viram deslocamento antes da comparação. Não há saída float.

## Reproduzir
```
cmake -S . -B bld3b && cmake --build bld3b --target fmt_a_runner
./bld3b/fmt_a_runner D3_280_x64.exe --seed 1
```
`ctest` em `bld3b`: 10/10 sem falha (3 `*_vs_original` pulados). Nada commitado.

# Fase 3, frente codec (`0xa00000-0xa10000`)

Binario `D3_280_x64.exe`. Enderecos sem o prefixo `0x140`.

## Veredito
**28 funcoes portadas, 28 com 0 diferencas** nas seeds 1, 2 e 0x5eed1234 (N=300000 + 150000 extremos = 450000 casos
por funcao e por seed).

**Atencao (decisao do orquestrador):** 26 das 28 sao o **PCRE 8.x** embutido no exe (8 bits, UTF-8, UCP), ou seja,
**middleware de terceiros**, que o briefing manda excluir em geral. Portei porque a frente pedida e "regex/codec" e a
faixa quase so tem isso. Se nao contar para o projeto, descartar as `pcre_*`; sobram `a04300` e `a04390`.

## Arquivos
`include/d3priv/codec.hpp`, `src/portable/codec.cpp`, `tools/codec_runner.cpp` (CMakeLists nao mudou).

## Funcoes (difs nas seeds 1/2/0x5eed1234)
| RVA | nome | assinatura | difs |
|---|---|---|---|
| `a04300` | `campo_f8_recebe_5` | `void(void*)` | 0/0/0 |
| `a04390` | `base64_decodifica` | `u8(u8* out,u64* outlen,const u8* in,u64 n)` | 0/0/0 |
| `a05170` | `pcre_find_bracket` | `const u8*(code,int utf,int num)` | 0/0/0 |
| `a05360` | `pcre_add_list_to_class` | `u32(bits,u8** extra,opts,cd,const u32* lista,u32 exceto)` | 0/0/0 |
| `a05410` | `pcre_add_name` | `void(cd,nome,int len,u32 grupo)` | 0/0/0 |
| `a054e0` | `pcre_add_not_list_to_class` | `u32(bits,extra,opts,cd,lista)` | 0/0/0 |
| `a055b0` | `pcre_add_to_class` | `u32(bits,extra,opts,cd,ini,fim)` | 0/0/0 |
| `a05800` | `pcre_adjust_recurse` | `void(grupo,int ajuste,int utf,cd,u64 hwm_off)` | 0/0/0 |
| `a05910` | `pcre_auto_callout` | `u8*(code,ptr,cd)` | 0/0/0 |
| `a05d10` | `pcre_check_char_prop` | `int(c,ptype,pdata,negado)` | 0/0/0 |
| `a06030` | `pcre_check_escape` | `int(ptrptr,chptr,errptr,bracount,opts,isclass)` | 0/0/0 |
| `a06990` | `pcre_check_posix_syntax` | `int(ptr,const u8** fim)` | 0/0/0 |
| `a0c610` | `pcre_complete_callout` | `void(anterior,ptr,cd)` | 0/0/0 |
| `a0c640` | `pcre_could_be_empty` | `int(code,fim,bc,utf,cd)` | 0/0/0 |
| `a0c6c0` | `pcre_could_be_empty_branch` | `int(code,fim,utf,cd,recursoes)` | 0/0/0 |
| `a0cc60` | `pcre_find_error_text` | `const char*(int n)` | 0/0/0 |
| `a0cc90` | `pcre_find_firstassertedchar` | `u32(code,int* flags,int em_assert)` | 0/0/0 |
| `a0ce50` | `pcre_find_minlength` | `int(code,utf,permite_recurse,cd,recursoes)` | 0/0/0 |
| `a0d2b0` | `pcre_find_recurse` | `const u8*(code,int utf)` | 0/0/0 |
| `a0d440` | `pcre_first_significant_code` | `const u8*(code,int pula_assert)` | 0/0/0 |
| `a0d560` | `pcre_get_chr_property_list` | `const u8*(code,utf,fcc,u32* lista)` | 0/0/0 |
| `a0db50` | `pcre_get_othercase_range` | `int(u32* c,d,u32* ocp,u32* odp)` | 0/0/0 |
| `a0dc90` | `pcre_get_repeat_base` | `u8(u8)` | 0/0/0 |
| `a0dcd0` | `pcre_get_ucp` | `int(ptrptr,int* neg,u32* ptype,u32* pdata,int* err)` | 0/0/0 |
| `a0de50` | `pcre_is_anchored` | `int(code,u32 mapa,cd,int atomicos)` | 0/0/0 |
| `a0dfa0` | `pcre_is_counted_repeat` | `int(p)` | 0/0/0 |
| `a0e010` | `pcre_is_startline` | `int(code,mapa,cd,atomicos,em_assert)` | 0/0/0 |
| `a0eed0` | `pcre_read_repeat_counts` | `const u8*(p,int* min,int* max,int* err)` | 0/0/0 |

Nomes e semantica sao [SUPOSICAO] (correspondencia com o PCRE pelo assembly); o comportamento e [PROVA] no diferencial.
As tabelas `.rdata` (tamanhos de opcode, UCD, escapes, UTT, base64) entram por `PcreTab`, apontando para o exe mapeado:
usar a lib fora do harness exige fornecer essas tabelas.

## Sensibilidade
Um mutante por funcao (aplicado no fonte e revertido): **28 de 28 acusados**. Na 1a rodada passaram 2:
`could_be_empty_branch` (o gerador nunca produzia grupo com link 0; corrigido) e `is_startline` (mutante quase
equivalente; trocado).

## Limites
- O bytecode vem de um gerador proprio (estruturalmente valido), nao do `pcre_compile` real.
- `add_not_list_to_class` com UTF + caseless percorre ate 0x10ffff: amostrado em ~1/1500 dos casos desse tipo.
  Lista vazia nao e testada (sairia da tabela UCD; o PCRE nao a passa).
- `add_to_class`: faixas de ate 600 codigos.
- `get_chr_property_list`: o ramo de lista de caixa com mais de 6 entradas e inalcancavel com a tabela real (nao testado).
- memcpy/memmove/memcmp da IAT sao os do host, iguais nos dois lados.

## Puladas / excluidas
- `a044b0` (base64 encode): ja portada em `util_a` (dedup).
- `a047f0`, `a05080`, `a04660`, `a04770`: SHA-1 (hash criptografico), excluidas.
- `a06a00` (compare_opcodes, 981 instr.) e `a05940` (auto_possessify, depende dela): puras pelo fecho, **nao portadas**
  (porte grande, gerador proprio); candidatas a um lote futuro.
- Demais da faixa (`a01a70`, `a023c0`, `a02940`, `a029e0`, `a03a80`, `a04220`, `a04310`, `a06900`, `a077a0`, `a0c0e0`,
  `a0cbb0`, `a0e250`, `a0e280`, `a0ef80`): impuras (chamada indireta, TLS, import ou `.data`).

## Reproduzir
```
cmake -S . -B bld3b -DCMAKE_BUILD_TYPE=Release && cmake --build bld3b --target codec_runner
for s in 1 2 0x5eed1234; do ./bld3b/codec_runner D3_280_x64.exe --seed $s; done
```

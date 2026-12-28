# Fase 3 TXT-4: resultado

26 puras novas em `include/d3priv/txt_d.hpp` + `src/portable/txt_d.cpp`, diferencial em `tools/txtd_runner.cpp`.
Binário: `D3_280_x64.exe`. Assembly lido por objdump (a análise estática não foi usada).

## [PROVA] Resultado
- `txtd_runner <exe> 300000 --seed {1,2,3,0xdeadbeef}`: 7.800.000 casos por seed, 0 diferenças.
  Compara retorno + arena de 4096 B.
- Mutantes: 1 por função, 26/26 acusados (mutação em cópia separada, seed 1).
- Build completo sem erro; `ctest` 10/10 passam, 3 pulados (`*_vs_original`, sem relação com texto).

## Implementadas (endereços sem o prefixo 0x140)
| Grupo | Funções |
|---|---|
| view (3) | `175c80` view_compara, `175c50` view_menor, `175cd0` view_acha |
| tabelas (2) | `189990` array_min_max, `177b90` faixa_busca |
| nomes de cache (2) | `bfd650` nome_e_lru_hex16, `c01ff0` nome_e_idx_hex10 |
| ca6xxx (8) | `ca6b80` `ca6e70` `ca6c00` `ca6e90` `ca6e10` `ca6ed0` `ca6f50` `ca6fa0` |
| objeto (1) | `3e0300` obj_str_compara |
| comparadores (10) | `41d970` `830fa0` `1d8340` `d5e3e0` `dcdc70` `de05f0` `db5d20` `d88920` `da2990` `191b40` |

## [PROVA] Onde o `txt-puras.csv` está errado ou incompleto
- `view_acha`: a ordem é `(s, n, agulha, de, m)`, não `(s, n, de, agulha, m)`.
- `view_compara` é `(a, na, de, n, b, nb)`, como `string_view::compare(de, n, b)`.
- `cmp_f32` e `cmp_ptr_f32` ordenam **decrescente**; NaN dá 0.
- `nome_e_idx_hex10`: aceita `.idx` e `._idx` (este grava `*temp=1`). Não há ramo "tempfile".

## Puladas
| Função | Motivo |
|---|---|
| `c67520` ipv4_parse | [SUPOSIÇÃO] biblioteca de terceiros (tipo curl); o escopo manda confirmar antes |
| `c6e1e0` der_le_tlv | [SUPOSIÇÃO] biblioteca X.509, recursiva, com struct `Elem` não pinada |

As classes "estado" do csv (locale, global, malloc, IO) seguem fora. Todo o resto marcado `pura` já estava
em `txt_a/b/c.hpp` ou citado por endereço em `src/include/tools/tests/config` (verificado por grep).

## Limites do domínio testado
- `view_compara`: `de` vai só até `na+3` (a original não valida `de <= na`).
- `view_acha`: `m` gigante só com `de=0` (senão `de+m` dá a volta e a original lê sem limite).
- `memcmp` da IAT é um stub que devolve -1/0/1. [SUPOSIÇÃO] A CRT do exe faz o mesmo. Se outra devolver
  outra magnitude, `view_compara` diverge no valor (não no sinal).
- `str_len_b`, `str_str_b`, `str_rchr_b`: comprimentos até ~300 (a original trunca em 32 bits).
- Os nomes e layouts (`View`, `ItemValor`, tabela de 0x230 B) são [SUPOSIÇÃO].

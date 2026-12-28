# TXT-3 — formatador / escritor / conversão de texto

Arquivos: `include/d3priv/txt_c.hpp`, `src/portable/txt_c.cpp`, `tools/txtc_runner.cpp`, `CMakeLists.txt`.
Rascunho de trabalho, sem commit. `work/` está no `.gitignore`: este arquivo só existe no worktree.

## Resultado [PROVA]
- 24 funções, 400.000 casos por função, seeds 1, 7 e 12345 (9,6M por seed): **0 diferenças** (retorno + arena de 4 KiB).
- Sensibilidade: 8 defeitos injetados numa cópia foram todos acusados.
- Build completo (Linux) sem erro; `ctest` 7 passaram, 3 pulados (`*_vs_original`). MSVC não compilado.

    cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release && cmake --build <build> --target txtc_runner -j8
    <build>/txtc_runner D3_280_x64.exe 400000 --seed 1     # idem 7 e 12345

O runner preenche a IAT de `strchr`, `strstr`, `memmove` e `memcpy`.

## Implementadas
| endereço (0x140…) | função |
|---|---|
| b75280 / b75380 | fmt_copia_literal / escritor_anexa |
| b753d0 / b754e0 | fmt_arg_int / fmt_arg_str |
| b75f30 / b75f60 / b75ff0 | bytes_inverte / u64_para_dec / u64_para_hex |
| c1b980 | escritor_int_zeros |
| c1bfc0 / c1ba60 | tempo_epoch_para_calendario / fmt_data_hora (c1b940 vai dentro) |
| 110720 | utf8_abrevia_meio |
| 110b10 / 1101b0 / 110980 | fmt_troca_cifrao / fmt_ll_para_i64 / fmt_le_especificador |
| 1892b0 | float_texto_apara_zeros |
| c1d950 | str_copia_ou_null |
| b19dd0 / b1afb0 | surrogate_junta / json_escape_unicode |
| c6e160 / c6e060 | u32_para_dec_limitado / oid_para_texto |
| ca6d90 / ca6c30 / ca6bd0 / ca7050 | latin1_para_utf8 / utf8_copia_chars_inteiros / utf8_anexa / str_maiuscula_ascii |

## Dedup
- Reusadas de txt_a: `str_len`, `str_copy_n`, `utf8_valida_conta`, `utf8_tam_char`, `hex_parse_u32`.
- Já estavam em txt_a/b e não foram refeitas: LOTE1 (inclui `u32/u64/i32/i64_para_texto`, `hex_codifica`),
  caminhos, variantes str/chr, `str_cat_cap(_n)`, `str_token`, parse de inteiro, `digito_base36`, `str_igual(_n)`.

## Puladas
- Parse de float (`b1c4f0` strtod, `c1c2e0` strtof, `189150` atof): CRT/locale.
- `1102a0`, `110d60` (vsprintf / chamada indireta); família locale/Win32/malloc do CSV.
- Fora do lote por tamanho (candidatas futuras): `ca6b80..ca6fa0` (restante), `view_*`, comparadores,
  `ipv4_parse`, `der_le_tlv`.

## Correções ao CSV / peculiaridades reproduzidas
- `str_copia_ou_null`: testa `cap == 0`, **não** `dst` nulo (dst nulo com cap>0 derruba). `b7b5f0` é
  mempcpy (devolve o fim), por isso o NUL sai no lugar certo.
- `fmt_copia_literal`: formato esgotado anexa `"; "`; especificadores aceitos `sdxf`.
- `fmt_arg_int`: `%s` com `s` nulo cai no decimal; decide pelo byte antes de `fmt`.
- `fmt_data_hora`: `%q` é microssegundos com 6 dígitos; especificador desconhecido some; devolve o
  comprimento total; com truncamento o NUL vai em `cap-1`.
- `tempo_epoch_para_calendario`: `dia_semana` pode sair negativo (datas antes de 1969-12-28).
- `fmt_le_especificador`: `D O U` e `P` também são aceitos; `a/A` não são; o número acumulado não zera no `$`.
- `escritor_int_zeros`: negativo sai com bytes abaixo de `'0'`.
- `utf8_abrevia_meio`: no ramo longo `cap` é ignorado.
- `oid_para_texto`: devolve 0 se um arco passa de 32 bits (sem NUL).

## Divergência conhecida (fora do diferencial)
- `fmt_data_hora` `%a %A %b %B` com `dia_semana`/`mes` **negativo**: a original lê um ponteiro antes da
  tabela (lixo/crash); a portada escreve `XXX`. Os geradores só usam valores >= 0 nesses dois campos.

## Limites do teste
- `fmt_data_hora`: formato até ~14 pedaços, cap < 900.
- Strings até ~300 bytes; não testado: ponteiro nulo onde a original não checa, `str_copia_ou_null` com
  sobreposição, `latin1_para_utf8` com aliasing.
- [SUPOSIÇÃO] Nomes e semântica das funções.

# Fase 3 TXT-1 — resultado

Rascunho de trabalho, sem commit. Exe `D3_280_x64.exe` (sha256 753d5f79…, conforme o escopo; não recalculei).

## Placar
- **[PROVA]** 20/20 do LOTE1 + `b1c7c0` (auxiliar de `b1c970`) implementadas. **Nenhuma pulada**: nenhuma chama
  malloc/lock nem usa global gravável; `10ef30`/`10f070` só usam o import `strncmp` (IAT `0x140fc2630`, stub no runner).
- **[PROVA]** `txta_runner`: 400.000 casos por função, seeds 1, 0x5eed e 987654321: 8.400.000 casos por seed,
  **0 diferenças** (retorno + arena inteira de 4 KiB).
- **[PROVA]** Sensibilidade: 3 defeitos injetados numa cópia (decodifica, hex_codifica, str_str_n) foram acusados.
- **[PROVA]** Build completo (clang, Linux) sem erro/aviso no filtro; `ctest` 7 passaram, 3 pulados (`*_vs_original`,
  faltou Unicorn/D3_EXE no python padrão). MSVC não compilado.

## Arquivos
`include/d3priv/txt_a.hpp`, `src/portable/txt_a.cpp`, `tools/txta_runner.cpp`, `CMakeLists.txt`.

```
cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release && cmake --build <build> --target txta_runner
<build>/txta_runner D3_280_x64.exe 400000 --seed 1   # 0x5eed, 987654321
```

## Comportamentos que diferem do esperado / do CSV ([PROVA], assembly; portados fielmente)
- `utf8_codifica` (10f100) com cp > 0x7FFFFFFF grava **2 bytes `FF BD`**, não o U+FFFD em 3 bytes.
- `utf8_para_utf16` (10f910) **não valida bytes de continuação**: soma `(acc<<6)+byte` e subtrai o offset.
  Retorno de sequência truncada é `-comprimento_do_lider`. `C0 80` vira 0 e encerra como terminador.
- `utf8_para_utf16`: no NUL, `usados_src` não conta o NUL e `usados_dst` conta. Idem `utf16_para_utf8`.
  `utf16_tam_em_utf8` **conta** o NUL em `consumidas`.
- `utf16_para_utf8` devolve o comprimento do caractere que não coube (1..4), não o total que faltou.
- `str_copy_n`/`str_cat_n`/`hex_codifica`: `dst + cap - 1` dá a volta com cap enorme (copy grava só o NUL; cat devolve 0).
- `str_str_n`: `n - len + 1` com wrap (n = INT64_MIN vira positivo).
- `hex_parse_u32`: n < 0 devolve true com 0; caractere inválido soma 0xFFFFFFFF.

## Limites do teste
- `i32/i64/u32/u64_para_texto`, `log2`: domínio amostrado (especiais + aleatórios), não exaustivo.
- Não testado (a original derrubaria): ponteiro NULL onde ela não checa; `n` enorme com `cap` enorme em `hex_codifica`.
- `utf8_para_utf16`/`utf16_para_utf8` com cap até 450 unidades / 900 bytes.
- Aliasing gerado só em `str_copy_n`, `str_cat_n` e `hex_codifica`.
- **[SUPOSIÇÃO]** Nomes e semântica das funções.

# TXT-2 — path / string variants / integer parse

Files: `include/d3priv/txt_b.hpp`, `src/portable/txt_b.cpp`, `tools/txtb_runner.cpp`, `CMakeLists.txt`. No commit.

## Result [PROOF]
27 functions, seeds 1, 7 and 12345, 400k cases per function and per seed (10,8M per seed): **0 differences**.
Each side runs in its own arena; the runner compares the return and the whole arena.

    cmake -S . -B /tmp/txt2b -DCMAKE_BUILD_TYPE=Release && cmake --build /tmp/txt2b --target txtb_runner -j8
    /tmp/txt2b/txtb_runner D3_280_x64.exe 400000 --seed 1     # idem 7 e 12345

Sensitivity: 5 mutations in a copy (normalize ending in NUL, `<=` replaced by `<` in the parse,
last separator, token cap, unsigned comparison in cat_cap) were all flagged.

## Implemented
| address (0x140…) | function |
|---|---|
| 10fc90 | str_igual |
| 10fd50 / 10ff70 | str_str_n_guarda / str_rstr_n_guarda |
| 10fd70 / 10ff30 | str_chr_n / str_rchr_n |
| 10fdb0 / 10fda0 | caminho_extensao / _apos_ponto |
| 10fe20 / 10fee0 | caminho_nome_base / caminho_ultimo_separador |
| 110b40 / 110210 / 110c10 | caminho_detecta / poe / tira_separador |
| 110520 / 1105a0 | caminho_copia_barra_invertida / normaliza_separador |
| 110460 / 110b70 | caminho_junta / caminho_separa |
| 178a30 / 178a50 / 178ab0 | char_no_conjunto / str_cat_cap / str_cat_cap_n |
| 178b00 / 1789a0 | str_prefixo_comum / str_token |
| c1c2b0 | digito_base36 |
| c1c940 / c1ca50 | parse_u32_base / parse_u64_base (cores) |
| c1c650 / c1c730 / c1c810 | parse_i32 / parse_u32 / parse_i64 |

The wrappers with a limit (c1c8f0, c1c9c0, c1ca00) have no function of their own: they are inside the three
`parse_*` and are exercised by them.

## Skipped
- `str_igual_n` (10fcc0): already in txt_a.
- 10fcf0 / 10fd20 (neighbors, outside the batch): call 110f60/110f70. [ASSUMPTION] they are comparisons
  with locale, by the CSV's pattern for this family; I did not open them.
- 10fe10, 110710: only a `jmp` to 10fe20 / 110520.

## Corrections to the CSV `txt-puras.csv` [PROOF]
- `caminho_ultimo_separador`: returns the **last** separator **character**, not the start of the last sequence.
- `parse_i32` (and u32/i64): the `bool*` receives 1 on **overflow**; it is not "ok".
- Parse cores: `(char c0, const char* resto, const char** fim, u32 base, bool* estouro, max)`.
  They skip neither space nor sign.
- `str_cat_cap(_n)`: leave a return in rax (bytes copied, or the length of dst if full).
  `str_prefixo_comum` returns the prefix size.

## Reproduced quirks (do not "fix")
- `normaliza_separador`: if the first separator falls on the last byte of `cap`, it comes out **without NUL**.
  `caminho_junta` inherits this.
- `normaliza_separador` returns NULL with null dst or cap<=0; `copia_barra_invertida` returns dst.
- `str_token`: cap=1 consumes the whole input and returns false; cap=0 does not limit; with empty input
  it does not write `out`.
- `str_cat_cap(_n)`: math in 32 bits; cap above 4 GiB or n<-1 may copy `src` without limit.
- `caminho_separa`: negative capdir copies the whole path into `dir`.

## Outside the differential coverage
- base=0 passed directly to the cores (division by zero in both).
- Overlaps with unlimited copy (they would leave the arena).
- Strings above ~300 bytes; lengths >= 2 GiB.
- MSVC: I did not compile here; only gcc on Linux.

Note: `work/` is in `.gitignore`, so this file only exists in the worktree.

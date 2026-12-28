# TXT-2 — caminho / variantes de string / parse de inteiro

Arquivos: `include/d3priv/txt_b.hpp`, `src/portable/txt_b.cpp`, `tools/txtb_runner.cpp`, `CMakeLists.txt`. Sem commit.

## Resultado [PROVA]
27 funções, seeds 1, 7 e 12345, 400k casos por função e por seed (10,8M por seed): **0 diferenças**.
Cada lado roda na sua arena; o runner compara o retorno e a arena inteira.

    cmake -S . -B /tmp/txt2b -DCMAKE_BUILD_TYPE=Release && cmake --build /tmp/txt2b --target txtb_runner -j8
    /tmp/txt2b/txtb_runner D3_280_x64.exe 400000 --seed 1     # idem 7 e 12345

Sensibilidade: 5 mutações numa cópia (normaliza terminando em NUL, `<=` trocado por `<` no parse,
último separador, cap do token, comparação sem sinal no cat_cap) foram todas acusadas.

## Implementadas
| endereço (0x140…) | função |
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
| c1c940 / c1ca50 | parse_u32_base / parse_u64_base (núcleos) |
| c1c650 / c1c730 / c1c810 | parse_i32 / parse_u32 / parse_i64 |

Os wrappers com limite (c1c8f0, c1c9c0, c1ca00) não têm função própria: estão dentro dos três
`parse_*` e são exercitados por eles.

## Puladas
- `str_igual_n` (10fcc0): já está em txt_a.
- 10fcf0 / 10fd20 (vizinhas, fora do lote): chamam 110f60/110f70. [SUPOSICAO] são comparações
  com locale, pelo padrão do CSV para essa família; não abri.
- 10fe10, 110710: só `jmp` para 10fe20 / 110520.

## Correções ao CSV `txt-puras.csv` [PROVA]
- `caminho_ultimo_separador`: devolve o **último caractere** separador, não o início da última sequência.
- `parse_i32` (e u32/i64): o `bool*` recebe 1 em **estouro**; não é "ok".
- Núcleos de parse: `(char c0, const char* resto, const char** fim, u32 base, bool* estouro, max)`.
  Não pulam espaço nem sinal.
- `str_cat_cap(_n)`: deixam retorno em rax (bytes copiados, ou o comprimento de dst se cheio).
  `str_prefixo_comum` devolve o tamanho do prefixo.

## Peculiaridades reproduzidas (não "consertar")
- `normaliza_separador`: se o primeiro separador cai no último byte de `cap`, sai **sem NUL**.
  `caminho_junta` herda isso.
- `normaliza_separador` devolve NULL com dst nulo ou cap<=0; `copia_barra_invertida` devolve dst.
- `str_token`: cap=1 consome a entrada toda e devolve false; cap=0 não limita; com entrada vazia
  não grava `out`.
- `str_cat_cap(_n)`: contas em 32 bits; cap acima de 4 GiB ou n<-1 podem copiar `src` sem limite.
- `caminho_separa`: capdir negativo copia o caminho inteiro em `dir`.

## Fora da cobertura do diferencial
- base=0 passada direto aos núcleos (divisão por zero nas duas).
- Sobreposições com cópia sem limite (sairiam da arena).
- Strings acima de ~300 bytes; comprimentos >= 2 GiB.
- MSVC: não compilei aqui; só gcc no Linux.

Obs.: `work/` está no `.gitignore`, então este arquivo só existe no worktree.

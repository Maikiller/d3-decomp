# F4 — taxonomia de status (placar honesto)

Vocabulário de `status` nos CSVs `docs/data/f4*.csv`, para separar decomp fiel de verdade
do que é provisório ou biblioteca. Régua intacta (byte-exato no harness diferencial);
o que muda é **o que conta no placar**.

| status | conta? | significado |
|---|---|---|
| `feito` | **sim (fiel)** | reimpl portável byte-exata, legível, 0-dif nas 3 sementes |
| `feito-translit` | não (provisório) | byte-exato mas transliterado disasm→C++ por script (ilegível / sem semântica). Andaime: prova bounds+comportamento; **reescrever à mão** quando passarmos pelo subsistema com o laço de pseudocódigo |
| `biblioteca` | não | terceiros (LZMA/7-zip, zlib, CRT…). Política de fronteira: **linkar, não decompilar**. Reimpl mantida só como referência |
| `pulado` | não | não reimplementada (recursiva/grande/sem contrato claro); nota no CSV |
| `pendente` | não | não tentada ainda |

## Tags na nota (não mudam o status)
- `le-global-runtime` — a função lê um ponteiro **global populado em runtime** (não tabela const).
  O 0-dif prova que a lógica é fiel para qualquer memória apontada; o global só precisa estar
  populado quando religarmos no binário. Dependência, não defeito.
- `dom-restrito` — 0-dif validado num **domínio** (ex.: mês 0–11, N múltiplo de 16). Fiel **se**
  a restrição for o contrato real do chamador. ~18 funções; a maioria é contrato legítimo.
  Candidatas a re-teste de domínio amplo se a régua exigir.

## Placar (HEAD pós-reclassificação)
- **669 `feito`** (fiel limpo) · 26 `feito-translit` · 5 `biblioteca` · 27 `pulado` · 210 `pendente`
- Produção bruta da onda: 700 → **669 fiéis** após tirar lib (5) e translit (26).

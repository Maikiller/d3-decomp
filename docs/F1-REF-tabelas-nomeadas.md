# Tabelas de ponteiros sem RTTI — o que despacham

Alvo: `D3_280_x64.exe` (sha256 753d5f79…). Análise estática (capstone sobre bytes lidos pela análise estática; decompilação Ghidra para os consumidores).

## Resultado
3523 funções com nome em `func-nomeadas-tab.csv`: **2252 forte**, **1271 hipótese**.
Das hipóteses, 826 são nomes **genéricos** (`dyn_init_*` e seus `atexit_`), que só dizem o papel da função. Nomes com conteúdo: 2697.
1207 linhas são destrutores registrados por `atexit`: não estão na tabela, e as colunas `tabela`/`indice` são as do inicializador que os registra.

## 1. 0x140fc4f08, 0x140fc3c80, 0x140fc5d30 e vizinhas: array `.CRT$XC` (inicializadores estáticos C++)
**Não são tabelas de dispatch.** A hipótese do briefing está refutada.

**Prova:** `__scrt_common_main_seh` (`0x140c71270`) chama `_initterm(&DAT_140fc2918, &DAT_140fc6d10)`. O `refscan` partiu esse array único em 85 "tabelas", quebrando nos nulos e nas entradas fora do catálogo. Todo ponteiro não nulo do intervalo (2174) é chamado uma vez, em ordem, antes do WinMain. Não há índice que mapeie para nomes.
(`_initterm_e(0x140fc6d38, 0x140fc6d50)` é o array de inicializadores C.)

**O que os inicializadores fazem**
- **686 registram um `ComplexTypeDescriptor`** (vtable `0x140fce978`, confirmada por RTTI). O nome da struct é a string estática em `objeto+8`; `+0x18` aponta para o array de campos; `+0x20` é o número de entradas. Nome: `reg_type_<Struct>`.
- **686 montam o array de campos** de cada uma dessas structs (entradas de 0xC0 bytes, via `0x1401895e0` e variantes). A ligação é pelo endereço do array. Nome: `fields_<Struct>`.
  Conferência: em 534 o número de chamadas de construtor é igual a `n`; em 152 é menor (o resto seria preenchido inline: suposição); em nenhum é maior, e nenhuma escrita sai de `[F, F+n*0xC0)`.
- Os tipos primitivos gravam vtables RTTI `TypeDescriptorClass_DT_*`: `reg_type_DT_*`.
- Os demais recebem `init_<1ª string>` (hipótese), `init_<classe RTTI>_<global>` (forte) ou `dyn_init_<n>` (genérico).
- Os `init_ui_*` chamam `0x14017da10` com strings `UI_*`; o M3 já cobre as ações de UI, e o nome daqui é só a 1ª string.

Maiores fatias (contagem de linhas do CSV por fatia):

| tabela | entradas | reg_type | fields | init_ | genérico | atexit (fora da tabela) |
|---|---|---|---|---|---|---|
| `0x140fc4f08` | 320 | 160 | 160 | 0 | 0 | 160 |
| `0x140fc3c80` | 192 | 95 | 95 | 2 | 0 | 97 |
| `0x140fc5d30` | 161 | 25 | 25 | 99 | 12 | 135 |
| `0x140fc3238` | 88 | 38 | 38 | 1 | 11 | 49 |
| `0x140fc4aa0` | 68 | 34 | 34 | 0 | 0 | 34 |
| `0x140fc3a58` | 67 | 38 | 18 | 1 | 10 | 44 |
| `0x140fc2be0` | 62 | 31 | 31 | 0 | 0 | 31 |
| `0x140fc4340` | 59 | 28 | 28 | 3 | 0 | 30 |
| `0x140fc37a8` | 58 | 4 | 4 | 45 | 5 | 49 |
| `0x140fc4d20` | 56 | 27 | 27 | 0 | 2 | 29 |
| `0x140fc5ab0` | 55 | 3 | 3 | 0 | 49 | 52 |
| `0x140fc4520` | 52 | 25 | 25 | 0 | 2 | 26 |

Método dos nomes: interpretação linear de cada inicializador (constantes, gravações globais, chamadas). Desvios condicionais não são seguidos; são raros (38 funções).

## 2. 0x1411b9d48 / 0x1411b9e30 / 0x1411b9f58: kernels escolhidos por CPUID
Consumidor `0x140109820` (também é um inicializador): copia um de três blocos de 40 qwords para `0x141841f50`: `0x1411b9e10` (AVX), `0x1411b9cd0` (SSE) ou `0x1411b9f50` (sem SSE). O slot 0 (0x10/0x10/0x4) não é ponteiro.
**Prova:** seleção e cópia. **Suposição:** serem rotinas DSP do FMOD (há strings `fmod_codec.cpp` por perto). Nome `kern_<variantes>_s<slot>`: o "forte" vale só para variante e slot.

## 3. 0x14118b1b0 e 0x14118e500/0x14118e550: libcurl `struct Curl_ssl`
Structs `multi` (`0x14118b190`, comparada em `0x140c3aab0`) e `schannel` (`0x14118e4e0`, apontada por `0x141414940` e `0x141414a30`).
**Prova:** strings `multi`/`schannel`, `curl 8.4.0` no binário, e o layout de `lib/vtls/vtls_int.h` da tag curl-8_4_0 encaixa (nulos em `attach_data`/`detach_data`). Nomes dos campos = forte. Stubs genéricos compartilhados (`0x140113ee0`, `0x140113ef0`, `0x140113190`, `0x1401857e0`, `0x140181b60`) não foram nomeados.

## 4. 0x1413de050: stubs de ligação tardia
`0x140119040`/`0x1401190a0` chamam `0x14011d430` (testa a versão do Windows) e saltam pelo próprio slot, que `0x14011d430` regrava com a implementação escolhida. `0x140119100` repete nos slots 2 a 33. **Suposição:** primitivas de `Blizzard::Thread` (strings vizinhas).
`0x1413de170` e `0x1413de800` contêm só o stub `0x140113ef0` repetido (consumidores: `0x140119100` para a primeira; a segunda não foi analisada). Nada a nomear.

## 5. Sem prova suficiente (nome por índice, hipótese)
- `0x1411c3178`, `0x1411d3608`: provável FreeType (strings BDF/PCF e `sfnt-table`/`tt-cmaps` por perto).
- `0x1411b9468`: provável FMOD (`fmod_profile.cpp`).
- `0x1411fdae8`: parte de um grupo de tabelas apontadas por `0x1411f55b8..`; biblioteca não identificada.

## Não coberto
As demais tabelas sem RTTI fora do `.CRT$XC` (1474 linhas no CSV original contando as acima; 1077 têm 1 entrada só) não foram analisadas uma a uma.

## Ressalva sobre o catálogo
472 endereços do CSV não são inícios de função em `ghidra.txt`: são inicializadores e destrutores de `atexit` que o catálogo não lista (os inicializadores são funções de fato, pois `_initterm` os chama). Quem importar o CSV pelo catálogo precisa criar essas funções antes.

## Reproduzir
Em `work/ref/`, com a ponte em 7813: `python3 dump.py && python3 nomeia.py && python3 extra.py && python3 md.py`. `nomeia.py`/`extra.py` leem os CSVs de `work/ref/` e o catálogo `work/ghidra.txt`.

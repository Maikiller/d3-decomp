# Trilha CATÁLOGO: expansão via .pdata

**Resultado: a .pdata não acrescenta nenhuma função.** Todos os 52.591 inícios não encadeados já estão no catálogo.
`ghidra-v2.txt` é idêntico byte a byte a `work/ghidra.txt`
(sha256 `79f028b786ef348b4ecd4e41c7496d164021a19034b49b4309ad8e8072a2adf5`) e `novas-funcoes.txt` está vazio (0 linhas).

Binário: `D3_280_x64.exe`, sha256 `753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4`,
lido pela análise estática (Ghidra 12.1.4). Image base `0x140000000`, confirmada em `list_segments`.

## Números (prova: leitura do binário)

| item | valor |
|---|---|
| `.text` | `0x140001000`–`0x140fc0a00` |
| `.pdata` | `0x141873000`–`0x141940600` (841.216 bytes; 460 bytes nulos no fim) |
| entradas `.pdata` | **70.063** |
| encadeadas descartadas (`UNW_FLAG_CHAININFO`) | **17.472** |
| inícios primários | **52.591** |
| funções **novas** | **0** |
| catálogo v2 | 59.680 F (igual ao antigo) |
| catálogo sem entrada na `.pdata` | 7.089 |
| cobertura da `.pdata` sobre o `.text` | 15.219.990 de 16.513.536 bytes (92,17%) |

Flags de `UNWIND_INFO`: 0 = 27.629; 1 = 37; 2 = 14.182; 3 = 10.743; 4 = 17.472. Versão 1 em todas.
Nenhuma entrada indireta (bit 0 do UnwindRVA) e nenhum `UNWIND_INFO` fora do `.rdata`.
As entradas estão ordenadas, sem sobreposição e todas dentro do `.text`.

## Cruzamento

- NOVAS em `func-em-tabela.txt` (19.953): **0**. Em `-rva` e `-abs`: 0.
- NOVAS em `func-eh4.txt` (4.455): **0**.
- Os zeros decorrem de não haver novas. Os endereços desses arquivos já estavam todos no catálogo.

## Prova do formato

Primeiros 48 bytes da `.pdata` (`0x141873000`):

```
e0100000 8e150000 58513a01   begin 0x10e0  end 0x158e  unwind 0x13a5158
90150000 d4150000 c8b92501   begin 0x1590  end 0x15d4  unwind 0x125b9c8
e0150000 24180000 c8b92501   begin 0x15e0  end 0x1824  unwind 0x125b9c8
30180000 741a0000 c8b92501   begin 0x1830  end 0x1a74  unwind 0x125b9c8
```

- `UNWIND_INFO` em `0x1413a5158`: `01 39 0b 00` (versão 1, flags 0: primária).
- `UNWIND_INFO` em `0x14125b9c8`: `01 0a 04 00` (versão 1, flags 0).
- Encadeada `0x140002766`–`0x140002e0d`, `UNWIND_INFO` em `0x1413a5230`: `21 2c 08 00 …` (`0x21` = versão 1, flags 4).

## Onde estão os alvos "sem função" (achado extra, `alvos.py`)

**Os 472 alvos do nomeia-tab** (funções de `func-nomeadas-tab.csv` fora do catálogo; contagem reproduzida exatamente):
- **Nenhum tem entrada na `.pdata` nem cai em faixa `R` do catálogo.** 459 vêm logo após `CC`/`C3`, 13 não; 471 alinhados em 16.
- Exemplo `0x14002c490`: `48 8d 0d …  e9 …  cc cc` (`lea rcx,[rip+…]; jmp …`), um stub folha sem prólogo.
- Em x64, função folha que não mexe na pilha dispensa entrada na `.pdata`.

**Os ~9.925 do refscan2:** a lista não foi salva e o critério exato não está disponível, então **não reproduzi o número**.
Meu recálculo (DWORD alinhado em 4 de `.rdata`/`.data`, RVA em `.text`, alinhado em 16, fora do catálogo) deu **8.011**:

| onde cai | qtd |
|---|---|
| meio de entrada primária | 3.492 |
| meio de entrada encadeada | 341 |
| início de entrada encadeada | 529 |
| sem `.pdata`, dentro de faixa do catálogo | 313 |
| sem `.pdata`, fora de faixa, após `CC`/`C3` | 1.851 |
| sem `.pdata`, fora de faixa, outros | 1.485 |

Esse conjunto contém ruído: um DWORD qualquer pode parecer um RVA.

## Limites e ressalvas

- **Fins divergentes (medido):** nos 52.591 inícios comuns, a faixa `R` do catálogo que contém o início termina igual ao
  `EndRVA` em 43.735, depois em 5.703 e antes em 3.153. As `R` antigas foram mantidas, como pede o briefing.
- **Fragmentos encadeados fora do catálogo:** 49 entradas encadeadas começam fora de qualquer faixa `R`
  (ex.: `0x1401bae8f`, `0x1401baf10`, `0x140214da8`). São continuações, então não viraram função.
- **Suposição:** o zero de novas se explica por o Ghidra já usar a `.pdata` para criar funções. Não verifiquei isso no Ghidra.

## Recomendação (hipótese, não executada)

A premissa "a `.pdata` recupera o que falta" não se confirma. As candidatas a função ausente são folhas sem `.pdata`.
O próximo passo seria criá-las a partir dos endereços referenciados: primeiro os 472 (inicializadores e `atexit`, já
nomeados), depois os alvos "fora de faixa após `CC`/`C3`", validando cada um pela desmontagem.

## Reproduzir

Na raiz do repositório, com a análise estática aquecida:
`python3 -I work/cat/pdata.py` (gera as duas saídas e imprime os números) e `python3 -I work/cat/alvos.py` (seção de alvos).

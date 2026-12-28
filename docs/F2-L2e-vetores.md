# Fase 2 L2e: 5 clones vetoriais do slot +0x108

Exe `D3_280_x64.exe` (sha256 `753d5f79…`), análise estática. **[PROVA]** = pseudo-código, assembly ou execução. **[SUPOSIÇÃO]** = inferência.

## Resultado: 0 DIFERENÇAS

| seed | total (inclui a revalidação das agregadas) |
|---|---|
| 7 | 3150000 casos, 0 diferencas |
| 12345 | 3150000 casos, 0 diferencas |

Comparado por caso: retorno, stream, `out` inteiro, região de arena e contagem de log. `outro` = retorno 1 (fim do buffer).

| função | rodada | seed | casos | difs | ret0 | ret2 | outro |
|---|---|---|---|---|---|---|---|
| `dt_ivector2d` | real | 7 | 200000 | 0 | 146530 | 0 | 53470 |
| `dt_ivector2d` | real | 12345 | 200000 | 0 | 146404 | 0 | 53596 |
| `dt_ivector2d` | componentes mutados | 7 | 100000 | 0 | 44928 | 37705 | 17367 |
| `dt_ivector2d` | componentes mutados | 12345 | 100000 | 0 | 45094 | 37893 | 17013 |
| `dt_ivector2d` | ramo invertido | 7 | 100000 | 0 | 61317 | 20560 | 18123 |
| `dt_ivector2d` | ramo invertido | 12345 | 100000 | 0 | 61270 | 20179 | 18551 |
| `dt_vector2d` | real | 7 | 200000 | 0 | 146318 | 0 | 53682 |
| `dt_vector2d` | real | 12345 | 200000 | 0 | 146080 | 0 | 53920 |
| `dt_vector2d` | componentes mutados | 7 | 100000 | 0 | 61194 | 20325 | 18481 |
| `dt_vector2d` | componentes mutados | 12345 | 100000 | 0 | 61161 | 20434 | 18405 |
| `dt_vector2d` | ramo invertido | 7 | 100000 | 0 | 44964 | 37875 | 17161 |
| `dt_vector2d` | ramo invertido | 12345 | 100000 | 0 | 44862 | 37670 | 17468 |
| `dt_vector3d` | real | 7 | 200000 | 0 | 137759 | 0 | 62241 |
| `dt_vector3d` | real | 12345 | 200000 | 0 | 138061 | 0 | 61939 |
| `dt_vector3d` | componentes mutados | 7 | 100000 | 0 | 48973 | 27396 | 23631 |
| `dt_vector3d` | componentes mutados | 12345 | 100000 | 0 | 48773 | 27248 | 23979 |
| `dt_vector3d` | ramo invertido | 7 | 100000 | 0 | 31609 | 47073 | 21318 |
| `dt_vector3d` | ramo invertido | 12345 | 100000 | 0 | 31529 | 47393 | 21078 |
| `dt_vector4d` | real | 7 | 200000 | 0 | 134706 | 0 | 65294 |
| `dt_vector4d` | real | 12345 | 200000 | 0 | 134783 | 0 | 65217 |
| `dt_vector4d` | componentes mutados | 7 | 100000 | 0 | 40757 | 33280 | 25963 |
| `dt_vector4d` | componentes mutados | 12345 | 100000 | 0 | 40549 | 33248 | 26203 |
| `dt_vector4d` | ramo invertido | 7 | 100000 | 0 | 23378 | 53759 | 22863 |
| `dt_vector4d` | ramo invertido | 12345 | 100000 | 0 | 23207 | 53622 | 23171 |
| `dt_rgbacolor` | real | 7 | 200000 | 0 | 134685 | 0 | 65315 |
| `dt_rgbacolor` | real | 12345 | 200000 | 0 | 134226 | 0 | 65774 |
| `dt_rgbacolor` | componentes mutados | 7 | 100000 | 0 | 40720 | 33443 | 25837 |
| `dt_rgbacolor` | componentes mutados | 12345 | 100000 | 0 | 40401 | 33194 | 26405 |

## O que o binário faz [PROVA]

| função | instância real | comp. | ramo real | gravação em `out` |
|---|---|---|---|---|
| `185c80` IVECTOR2D | `0x1413e0860` | 2 | int (`14146e280`) | +0, +4 |
| `186020` VECTOR2D | `0x1413e0898` | 2 | float (`14146e290`) | +0, +4 |
| `186480` VECTOR3D | `0x1413e08d0` | 3 | float (`14146e2a0`) | +0, +4, +8 |
| `1869c0` VECTOR4D | `0x1413e0908` | 4 | float (`14146e2b0`) | +0, +4, +8, +C |
| `188070` RGBACOLORVALUE | `0x14146f190` | 4 | sempre float, sem global | +C, +0, +4, +8 |

- Componente i = `self->campos + i*0xC0`. Lê todos, mesmo após erro; retorna o 1º erro na ordem de leitura. O argumento `d` é ignorado.
- Int x float: `global == [0x1413e03b8]` (descritor de float) escolhe `1889a0`; senão `188b80`. Comparado em cada chamada.
- Descritores reais dos componentes: `bits=32`, `flags=0x1` (sem MinMax, sem half).

## Divergência do briefing

O briefing diz "chama o `+0x108` do tipo do componente". **O binário não faz isso**: há `CALL` direto a `0x1401889a0` / `0x140188b80` (assembly de `185c80` e `188070` [PROVA]; pseudo-código nos outros três). Implementei como o binário: chamadas diretas a `bits_ler_float` / `bits_ler_int_minmax`.

## Implementação

- `d3priv::GlobaisVetor g_vetor`: ponteiros para os 5 globais do exe. **Quem hospeda precisa preenchê-los antes de chamar** (nulos = crash). O runner aponta para a imagem; um futuro hook na DLL terá de fazer o mesmo (base + RVA).
- `tools/desc_runner.cpp`: 5 thunks em `nossas()` (o slot `+0x108` das classes aponta p/ os nossos na rodada "nossa" e é restaurado) e `roda_vetores`.

## Cobertura das rodadas

- **real:** instância e descritores montados pelos inicializadores do exe. Como não há MinMax, só dá ok ou fim de buffer.
- **componentes mutados:** cópia do descritor com `bits` 0..32, MinMax/half aleatórios e limites NaN/inf; cobre retorno 2 e a ordem dos erros.
- **ramo invertido:** troca o global (para os dois lados) e restaura, exercitando o outro ramo.
- **Sensibilidade do runner** (N=2000, cópia em `/tmp`): ordem RGBA trocada = 1835 difs; "retorna o último erro" = 304 difs, **só** nas rodadas mutadas/invertidas.

## Limites

- Cada vetorial tem um único alvo real (a própria instância): os casos variam stream, posição e conteúdo inicial de `out`.
- Que nenhum outro código reescreva os globais `14146e280..e2b0` em jogo é [SUPOSIÇÃO]; os xrefs de `e280` e `e2b0` mostram só o inicializador e leituras aparentes (não auditei cada um). Nossa versão lê o global a cada chamada, como a original.
- Build da DLL no MSVC não testado (só Linux).

## Reproduzir

```
g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno -Iinclude tools/desc_runner.cpp src/portable/bits.cpp -o /tmp/desc_runner
/tmp/desc_runner D3_280_x64.exe work/ref/func-nomeadas-tab.csv 200000 --seed 7
/tmp/desc_runner <mesmos args> --seed 12345
```

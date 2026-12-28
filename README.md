# d3-decomp

[![CI](https://github.com/Maikiller/d3-decomp/actions/workflows/ci.yml/badge.svg)](https://github.com/Maikiller/d3-decomp/actions/workflows/ci.yml)
![status](https://img.shields.io/badge/status-work_in_progress-orange)
![exact](https://img.shields.io/badge/byte--id%C3%AAntico-11.500_fun%C3%A7%C3%B5es_(~19.5%25)-yellow)
![language](https://img.shields.io/badge/C%2FC%2B%2B20-MSVC_19.42-blue)
[![license](https://img.shields.io/badge/license-MIT-green)](LICENSE)

Decompilação *matching* do cliente **Diablo III 2.8.0 (Windows x64)**.

O objetivo é escrever código C/C++ que, compilado com o mesmo compilador do jogo, gere
**os mesmos bytes** do executável original, função por função. Projeto em andamento, sem
fins comerciais, para estudo e preservação.

> **English:** work-in-progress matching decompilation of the Diablo III 2.8.0 x64 client.
> No game binaries or assets are included; you need your own copy.

## Progresso (28/12/2026)

| Métrica | Valor |
|---|---:|
| Funções no universo de matching | ~59.100 |
| **Funções byte-idênticas (`exact`)** | **11.500 (~19,5%)** |
| Bytes de código nessas funções | 521.773 (~3,4% do `.text`) |
| Funções só com as instruções iguais (`struct`) | 1.234 |

As funções pequenas foram feitas primeiro; por isso a porcentagem em bytes é bem menor que a
em número de funções. `struct` significa que as instruções batem, mas as referências externas
ainda não foram provadas: **não conta como pronta**.

O registro completo está em [`docs/data/matched.csv`](docs/data/matched.csv). `src/matched/`
também tem tentativas que ainda não casaram; só vale o que está no registro.

## O que já foi feito

- **Mapa do executável:** 70.063 entradas da `.pdata` separadas em 52.591 funções primárias e
  17.472 fragmentos encadeados, mais ~6.500 funções folha sem `.pdata`.
- **Classificação:** código do jogo separado de bibliotecas (zlib, CRT, FMOD, protobuf e
  outras), com grupos por subsistema, ações de interface e mensagens de rede.
- **Compilador identificado:** MSVC 19.42.34435 (VS 2022 17.12), pelo Rich header.
- **Matching:** o C é compilado e comparado byte a byte com o original.
- **Relink:** resolve as relocações do nosso `.obj` e compara todos os bytes. É o que prova
  as funções que referenciam outras funções ou dados globais.
- **Reimplementações portáveis:** bits e atributos, animação, movimento, colisão, geometria,
  render, texto e utilidades, comparadas com o original por testes diferenciais. Servem de
  base para o matching, mas **não contam** no progresso.
- **`version.dll` de instrumentação:** roda a nossa função ao lado da original e compara.

## O que falta

1. As ~47.600 funções restantes, que em média são maiores e mais difíceis.
2. Funções em que o C está certo, mas o compilador ainda gera bytes diferentes.
3. Layout automático com o `link.exe` (hoje os endereços vêm do original).
4. Um executável completo gerado a partir do nosso fonte. **Ainda não existe.**

## Estrutura

| Pasta | Conteúdo |
|---|---|
| `src/matched/` | Um `.c` por função, com o endereço virtual no nome |
| `src/portable/`, `include/` | Reimplementações portáveis em C++20 |
| `src/win/` | `version.dll` de instrumentação |
| `tools/match/` | Compilar, comparar bytes e provar o relink |
| `tools/splat/` | Mapa de seções e funções |
| `tools/*_runner.cpp`, `tests/` | Testes diferenciais e unitários |
| `mapa/`, `docs/` | Catálogo de funções, método e notas por etapa (em português) |

## Como usar

O jogo não está incluído. É preciso ter a sua própria cópia do executável 2.8.0 x64, com SHA-256:

```
753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4
```

Coloque-o na raiz como `D3_280_x64.exe` (o Git o ignora).

**Núcleo portável e testes** (Linux x86_64, CMake 3.20+, C++20):

```sh
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
build/bits_runner ./D3_280_x64.exe --seed 1
```

**Matching de uma função** (exige um Windows com o MSVC acima, acessível por SSH; ajuste os
caminhos do compilador no início dos scripts):

```sh
export D3_BUILD_HOST=usuario@host D3_BUILD_PASS=...
tools/match/try_match.sh exemplo 0x140001000 6 src/matched/sub_140001000.c "/O2 /GS-"
```

O resultado é `EXACT`, `STRUCT` ou `NOMATCH`. Os `.bin` criados localmente contêm bytes do
jogo e **não devem ser enviados** ao repositório. Método em [`docs/MATCHING.md`](docs/MATCHING.md).

Algumas notas em `docs/` são registros de etapas anteriores e citam arquivos não publicados.

## Como contribuir

Veja [CONTRIBUTING.md](CONTRIBUTING.md). Em resumo: pegue no registro uma função que
ainda não seja `exact`, **abra uma issue dizendo qual endereço vai atacar** (para ninguém
moer a mesma função duas vezes), escreva o C que compila nos mesmos bytes, prove e mande o PR.
Issues e PRs em inglês são bem-vindos, mesmo com os docs em português.

## Licença

[MIT](LICENSE) para o trabalho original deste repositório, com os limites descritos em
[NOTICE.md](NOTICE.md). O MinHook tem licença própria (BSD de 2 cláusulas).

Projeto não oficial, sem vínculo com a Blizzard Entertainment.

# Fase 3 — escopo das folhas puras de texto / string / util de dados (só análise)

Data: 2026-12-24. Binário `D3_280_x64.exe`, sha256 `753d5f79…dd23cc4`. Lista completa: `txt-puras.csv`.
Endereços abaixo sem o prefixo `0x140`.

## Método

- **[PROVA]** Análise direta no exe (só leitura) com `.pdata` + capstone. A análise estática respondia `pronto`, mas
  `procedure_pseudo_code` de `10f910` não voltou em 60 s. Não há pseudo-código neste escopo.
- Varredura de pureza pelo fecho de chamadas diretas: 59.281 funções, 8.127 sem marca (sem chamada indireta,
  TLS, lock, `.data` fora o cookie, nem import fora de mem*/str*/math).
- Excluídos os endereços `0x140…` citados em `src/`, `include/`, `tools/`, `tests/`, `config/`.
- **[PROVA]** As contas vêm do assembly lido. **[SUPOSIÇÃO]** Nomes, semântica e layouts de struct.
- **Limites:** só li os candidatos selecionados por constante, laço de byte e vizinhança; não li os ~1.400
  marcados pela heurística. Folhas sem `.pdata` que só são chamadas por ponteiro ficam fora da varredura
  (os 10 comparadores do CSV vieram dos `lea` nos chamadores de `qsort`/`bsearch`, e o fecho de pureza não os cobre).
- `f1-m4-grupos-jogo.csv` quase não ajudou: a biblioteca de strings (`10ef00–110c40`) está sem grupo.

## Contagem

| Classe | Qtde |
|---|---|
| pura, LOTE1 | 20 |
| pura, lote 2 | 79 |
| estado (amostra) | 19 |

## LOTE1 (20)

| Família | Funções | Gerador |
|---|---|---|
| String C (7) | `110500` `10f460` `10fb00` `10f400` `10ef30` `10f070` `10fe80` | G-cstr, G-par, G-copia, G-busca |
| UTF-8/16 (7) | `10f100` `1102e0` `110400` `10fb50` `10f800` `10f5e0` `10f910` | G-cp, G-utf8, G-utf16 |
| Número ↔ texto e bytes (6) | `b1c5e0` `b1c6c0` `b1c970` (+`b1c7c0`) `c1d8b0` `b1be50` `180cb0` | G-int, G-bytes, G-hex, G-u64 |

Ordem: `110500` e cópias → buscas (precisam de `strncmp` na IAT) → `10f100`/`1102e0`/`110400` → conversões em
bloco → números.

## Geradores

Misturar ~80% dirigido e ~20% bytes brutos. Todo buffer de entrada termina em NUL dentro de uma página com
folga; saídas pré-preenchidas com o mesmo padrão nos dois lados e comparadas inteiras (pega escrita a mais).

- **G-cstr:** comprimento 0–300, alfabeto pequeno, bytes ≥ 0x80.
- **G-par:** par com prefixo comum, iguais, um prefixo do outro, mesmo ponteiro, NULL.
- **G-copia:** cap em {0, 1, len-1, len, len+1}; dst com e sem NUL dentro de cap; src NULL.
- **G-busca:** agulha extraída do palheiro (início, meio, fim), ausente, vazia, maior; n negativo, 0 e curto.
- **G-cp:** fronteiras 7F/80, 7FF/800, FFFF/10000, 1FFFFF, 3FFFFFF, 7FFFFFFF, 80000000, surrogates.
- **G-utf8:** válido, truncado, continuação solta, overlong, líder F8–FF, surrogate codificado, > 10FFFF;
  cap em torno do tamanho exato; `n` -1 e explícito.
- **G-utf16:** par válido, alto sem baixo, baixo solto, alto na última unidade; cap exato e menor.
- **G-int:** 0, ±1, ±9, ±10, potências de 10 ± 1, INT_MIN/MAX nas larguras 32 e 64.
- **G-bytes / G-hex:** n 0–64; maiúsculas, minúsculas, letras g–z, pontuação, NUL no meio.
- **G-u64:** 0, potências de 2 ± 1, bits aleatórios.
- Lote 2: **G-caminho** (`/`, `\`, pontos, repetidos, raiz), **G-num** (sinal, `0x`, octal, base 2–36,
  estouro), **G-cmp** (structs com campos empatados, extremos, NaN).

## Armadilhas

1. **Surrogate:** `10f100` e `10f5e0` não rejeitam surrogate solto (saem 3 bytes). `10f910` e `10f100` não se
   comportam como um codificador estrito; não usar `std::codecvt`.
2. **UTF-8 antigo:** até 6 bytes. `10f100` troca só > 7FFFFFFF por U+FFFD; `10f910` troca > 10FFFF.
3. **Leitura sem limite:** `1102e0` não recebe tamanho; `10f910` confere o comprimento do líder contra o fim,
   mas com `n` < 0 o fim é o máximo. Buffer com folga.
4. **Tabelas de salto** dentro da `.text` (`10f5e0`, `10f910`, `1102e0`, `110980`): o desmonte linear passa
   por cima delas.
5. **IAT:** `10fcc0` (e portanto `10ef30`, `10f070`) chama `strncmp`; `c7437a`/`c74374`/`c74380`/`c74386`/
   `c7438c`/`c74392` são thunks de `memmove`/`memcpy`/`strchr`/`strstr`/`memcmp`/`memset`. O runner precisa
   preencher essas entradas. Comparar só o que a original usa do retorno (sinal de `memcmp`).
6. **Divisão:** as divisões por 10 e 1e9 são por multiplicação. `div` real por `base` em `c1c940`/`c1ca50`
   (lote 2): base 0 derruba; gerar só base ≥ 2.
7. **Overflow de parse:** `c1c940`/`c1ca50` marcam estouro por `bool`; `b1be50` não marca (desloca e perde os
   bits altos) e aceita letras g–z como dígitos 16–35.
8. **Overflow em comparador:** `41d970`, `830fa0`, `1d8340` devolvem a subtração; não trocar por `<`/`>`.
9. **Aliasing:** `10f400`, `1105a0`, `110460` e `1101b0` leem e escrevem o mesmo buffer; incluir `src == dst`
   e sobreposição parcial (com `dst` antes de `src` pode correr até o limite).
10. **`cap - 1` sem guarda:** `1789a0` com cap 0; `1892b0` com n ≤ 0 lê antes do buffer.
11. **Ponteiros para `.rdata`:** `10fda0`/`10fdb0`/`10fe20` devolvem a string vazia do exe com NULL; comparar
    como "fora do buffer".
12. **Retornos:** funções `bool` só definem `al`; `110500` devolve 64 bits.
13. **6 argumentos:** `10f5e0` e `10f910`; 5: `c1d8b0`. Conferir o que o `gen.py` suporta.

## Estado (Fase 4)

- **[PROVA]** Dependem de locale da CRT: `10ff90`, `1100a0` (`isalnum`), `110c40` (`isspace`), `110d00`
  (`tolower`), `10f4a0`/`10efd0` (`_stricmp`/`_strnicmp`).
- **[PROVA]** Conversão ANSI por Win32: `10f220`, `10f500`. Parse de float por CRT: `b1c4f0`, `c1c2e0`,
  `189150`. Format por `vsprintf` ou chamada indireta: `1102a0`, `110d60`.
- **[PROVA]** Comparadores que leem global: `3a82a0`, `7009b0`.
- **Não achado [SUPOSIÇÃO]:** parse/format próprio de float, base64 e crc/adler fora da camada já barrada.
  Só procurei por constante e vizinhança; isso não prova que não existem.

## Lote 2 (ordem sugerida)

1. Caminhos (`10fda0`…`110b70`, `1105a0`): mesma biblioteca do LOTE1, gerador único.
2. `ca6b80–ca7050` (string ASCII e UTF-8) e os comparadores.
3. Format próprio (`b75280`–`b75ff0`, `c1b980`, `c1ba60`, `c1bfc0`).
4. Parse inteiro (`c1c2b0`–`c1ca50`): pinar antes a assinatura (args na pilha).
5. Antes de portar, confirmar se `c67520` e `c6e060–c6e1e0` são biblioteca de terceiros **[SUPOSIÇÃO]**
   (parser de IP e X.509); se forem, ficam fora.

Não listados: a família de decodificação UTF-8 com estado (`b6e3d0–b6f300`, `c1b550–c1b710`; o `c1b830` já
está portado) e as árvores (`113b10`, `113740`, `176a70`, `176cb0`), que pedem gerador de struct ligada.

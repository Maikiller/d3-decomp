# Fase 3 PURAS-CORE lote 2: fita, tabelas e hash (`5dxxxx`)

Binário `D3_280_x64.exe`. Endereços sem o prefixo `0x140`. Tudo portado do assembly.

## Resultado
**[PROVA]** 27 de 27 funções com 0 diferenças nas seeds 1, 2 e 0x5eed1234 (450.000 casos por função e seed).
São 22 das 33 candidatas da região e 5 auxiliares chamadas por elas. 27 mutantes (um por função), 27 acusados.

Nomes e semântica são **[SUPOSIÇÃO]**; assinatura, layout e ordem de leitura/escrita vêm do assembly.

## Puladas (11)
`5dc4f0 5df8c0 5df9c0 5dfac0 5dfb00 5dfb50 5dfba0 5dfcb0 5dfd20 5dfe90 5dff00`: terminam em `jmp` para um
ponteiro lido de memória ou argumento (callback). O fecho de chamadas diretas não as marcava como impuras,
porque o `jmp` indireto parecia tabela de salto.

## Limites (domínio não testado)
- `evento_indice` (`5dad10`): a original não termina se o código não existir; a nossa devolve -1 nesse caso. O runner
  só testa códigos existentes e compara a posição da linha, não o ponteiro.
- NaN com bits diferentes só é tolerado em saída float (`nan_only`; máximo 3,1%, em `fita_segue_anexos`).

## Reproduzir
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target fita_a_runner
build/fita_a_runner D3_280_x64.exe --seed 1 --jobs 14
```

# Fase 3 PURAS-CORE lotes 3 e 4: cor/curva e estado de UI (`51xxxx–59xxxx`)

Binário `D3_280_x64.exe`. Endereços sem o prefixo `0x140`. Tudo portado do assembly.

## Resultado
**[PROVA]** 152 de 152 funções com 0 diferenças nas seeds 1, 2 e 0x5eed1234:
- `cor_a` (38): cor, partícula, medidor, movimento com freada, colisão por instância, som/reverb.
- `ui_a` (114): filtros de evento, estado com máscara de alteração, chaves/hash, coleções, pool de `0x14`, construtores.

São 135 das 154 candidatas da região e 17 auxiliares chamadas por elas. 152 mutantes (um por função), 152 acusados.
Cada função roda 450.000 casos por seed; as que mexem em blocos grandes (nomes de 512 bytes, construtores,
filtros de evento) rodam 112.500.

Nomes e semântica são **[SUPOSIÇÃO]**; assinatura, layout e ordem de leitura/escrita vêm do assembly.

## Puladas (19)
- Callback por `jmp` indireto: `51caf0 552360 552390 552400 56a5c0 56a630 56a680 56a6f0 56a740 56a8a0 574750 580cd0`.
- Biblioteca: protobuf (`520d70 526110 569c90 56e940`), iostream da STL (`538260 5383a0`), `FMOD_ErrorString` (`5923c0`).

## Achados
- 19 filtros de evento de UI são a mesma função com outro tipo: viraram uma tabela (`kFiltrosEventoUi`).
- `523c50` (`estado_alvo`): quando há alvo, a original grava em `out+0xc` 4 bytes não inicializados da pilha. A nossa
  não grava; o runner tira essa palavra da comparação.
- `52c090`–`52c110`: quinto pool do mesmo formato dos quatro do lote 1; o template foi para `core_pool.hpp`.
- `59d490` compara com `ucomiss` sem testar paridade: NaN conta como igual a zero.
- `582680` lê o primeiro `u32` do elemento de `0x28` bytes; as outras funções do grupo leem a tabela de `0x80`.

## Limites (domínio não testado)
- Construtores gravam endereços de vtable do exe como constante; servem para comparar, não para chamar.
- Tabelas hash: número de baldes potência de 2 (até 8). Pool: capacidade >= 1 e ids coerentes com o índice.
- `powf`, `cosf` e `log10f` são da libm do Linux nos dois lados; a CRT do Windows pode dar outro último bit.
- NaN com bits diferentes só é tolerado em saída float (`nan_only`; máximo 1,6%, em `colisao_atualiza`).

## Reproduzir
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target cor_a_runner ui_a_runner
build/cor_a_runner D3_280_x64.exe --seed 1 --jobs 14
build/ui_a_runner  D3_280_x64.exe --seed 1 --jobs 14
```

# Fase 3 PURAS-CORE lote 1: pano/partícula (`4dxxxx–4fxxxx`)

Binário `D3_280_x64.exe`. Endereços sem o prefixo `0x140`. Tudo portado do assembly.

## Resultado
**[PROVA]** 53 de 53 funções com 0 diferenças nas seeds 1, 2 e 0x5eed1234 (450.000 casos por função e seed).
São as 45 candidatas da região e 8 auxiliares chamadas por elas (`1d14d0 1d1510 57d4c0 57f8b0 57f3e0 4d4b80
3c60a0 4aea30`). Nenhuma pulada. 53 mutantes (um por função), 53 acusados.

Nomes e semântica são **[SUPOSIÇÃO]**; assinatura, layout e ordem de leitura/escrita vêm do assembly.

## Arquivos
- `include/d3priv/pano_a.hpp`, `src/portable/pano_a.cpp`, `tools/pano_a_runner.cpp`
- `src/portable/core_apoio.hpp`: leitura/escrita por offset e min/max do SSE, para os lotes PURAS-CORE
- `src/portable/core_pool.hpp` e `tools/core_pool_gen.hpp`: template dos pools e seus geradores (usados também em `ui_a`)
- `tools/core_harness.hpp`: harness comum, derivado do `utila_runner`, com o mesmo critério de comparação.
  Diferenças: um processo por função (paralelo, e crash vira falha daquela função), IAT resolvida por nome
  (import fora da lista de math/mem aborta) e `--so` com nome exato. `TOTAL` conta funções com diferença.

## Achados
- Quatro pools do mesmo formato (passos `0x168` em blocos, `0x2b18`, `0x94`, `0x27c`): um template cobre todos.
- `4dc520` e auxiliares: introsort da STL para u64. Função pura de biblioteca, instanciada no jogo.
- `4d3f50` devolve os 8 primeiros bytes do item em `rax` e só o dword +8 pelo ponteiro.
- `4e79d0` compara o índice com o número de vértices, mas indexa triângulos: aceita índice além do fim. Mantido.
- `4f8720` usa `ucomiss` sem testar paridade: NaN conta como igual.
- `4d5370` empurra sempre o mesmo ponto (`p+4`) contra todas as cápsulas.

## Limites (domínio não testado)
- Pools: capacidade >= 1 (com 0 a original escreve fora) e ids coerentes com o índice.
- `4dc710`: faixa não vazia. `4d3f50`: `n >= 1`. `4ef190`: até 16 ossos.
- `tabela_valor` (`4f17a0`) lê antes da tabela com índice negativo; testado até -5, como a original.
- NaN com bits diferentes nos dois lados só é tolerado em saída float (coluna `nan_only`; máximo 1% dos casos,
  em `instancia_atualiza_esfera`).

## Reproduzir
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build --target pano_a_runner
build/pano_a_runner D3_280_x64.exe --seed 1 --jobs 14
```

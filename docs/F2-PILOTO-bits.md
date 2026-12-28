# Fase 2 — Piloto: primitivas de leitura de bits (lote 1)

24/12/2026. Primeira decompilação de um subsistema inteiro, como molde do pipeline da Fase 3.

## Por que este alvo
O alvo inicial ("leitura de arquivos") revelou-se reflexivo e emaranhado com descritores montados em runtime
(ver `F1`/`escopo`), ruim como molde. O **decodificador de bits** (serialização de rede) é puro, autocontido
(bits→valor) e conferível byte-a-byte sem harness de runtime — melhor prova do pipeline.

## Entregue
- `include/d3priv/bits.hpp`, `src/portable/bits.cpp`: as **11 funções** reimplementadas em C++ portável.
- `tools/bits_runner.cpp`: valida cada uma contra a original do exe mapeado (ms_abi + mmap em 0x140000000).

| nossa | original | papel |
|---|---|---|
| bits_iniciar | 0x14018a040 | inicia o stream |
| bits_alinhar_byte | 0x140189c80 | alinha pos ao byte |
| bits_ler | 0x140189ca0 | lê N bits (LSB-first) |
| bits_ler_bytes_be | 0x140189d40 | lê bytes big-endian |
| bits_ler_bool | 0x140189ea0 | 1 bit → 0/1 |
| bits_ler64 | 0x140189fa0 | até 64 bits |
| bits_ler_blob | 0x140189ed0 | bloco de bytes alinhado |
| bits_ler_string | 0x140189db0 | string (0 embutido → erro 2) |
| half_para_float | 0x140189bc0 | half(16) → float |
| bits_ler_int_minmax | 0x140188b80 | int com MinMax (descritor) |
| bits_ler_float | 0x1401889a0 | float half/cru com MinMax |

## Validação
`bits_runner` compara, por caso aleatório: retorno (eax), os 4 campos do `BitStream`, a saída byte-a-byte,
o buffer intacto e a contagem de chamadas de log (desvio de 0x140170f40 para um stub). O refill da vtable real
(`XDecoder`, 0x14105af38) é chamado pelos dois lados. Sequências de 1..16 operações no mesmo stream, além de
chamadas isoladas; half exaustivo (65.536 valores).

**Resultado: ~23,6M casos em 4 seeds (7/42/123/2026), 0 diferenças.**

### Armadilhas confirmadas (seguem o assembly, não o pseudo-C)
- `bits_ler_float`: NaN é **rejeitado** (`v>=min && !(v>max)`); o pseudo-C do Ghidra aceitava.
- `half_para_float`: só `h==0` vira 0.0; sem tratamento de denormal/inf/NaN (fórmula inteira).
- `CampoDesc`: min@0x20, max@0x28, flags@0x30, bits@0x4c (offsets fixados por static_assert).
- Escrita parcial preservada no erro; `bits_ler_bytes_be` com `n` fora de múltiplo de 8 lê até o fim.

## Reproduzir
```
cmake --build build --target bits_runner   # ou: g++ -std=c++20 -O2 -Iinclude tools/bits_runner.cpp src/portable/bits.cpp -o build/bits_runner
./build/bits_runner <D3_280_x64.exe> 300000 --seed 7
```

## O que o piloto prova (molde da Fase 3)
RE no Ghidra → reimplementação portável → validação diferencial byte-a-byte contra a original, incluindo estado e
efeitos (log). O mesmo molde serve a cada lote da Fase 3. Falta a troca viva na DLL (thunk/detour) — as 11 têm
≥19 bytes, comportam o jmp de 5; entra quando este subsistema for ligado na DLL.

## Próximo (L2)
Família do slot `+0x108` (28 funções, vários wrappers/clones de `188b80`/`1889a0` por largura), quantizadores
(0x1408c03a0…), e os codificadores-espelho (`18a0d0`…) para teste ida-e-volta.

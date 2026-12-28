# Fase 3, frente mini (0x360000-0x36ffff, "minimapa")

Binário `D3_280_x64.exe`. Endereços sem o prefixo `0x140`. Nomes e semântica são **[SUPOSIÇÃO]**.

## Resultado
**10 puras novas, todas com 0 diferenças** nas seeds 1, 2 e 0x5eed1234, 450000 casos por função e por seed.
Nenhuma pulada. 10 mutantes (um por função), 10 acusados (`mini_runner <exe> --mutantes`).

| addr | nome | assinatura | difs (3 seeds) |
|---|---|---|---|
| `361110` | `grade_fracao_ff` | `float(const void* g)` | 0 |
| `3617e0` | `grade_celula_marcada` | `i32(const float* pos, const void* g)` | 0 |
| `361ad0` | `mapa_zera_c90` | `void(void* m)` | 0 |
| `361af0` | `mapa_reinicia_cac` | `void(void* m)` | 0 |
| `361b70` | `mapa_objeto_aceito` | `i32(const void* obj, const void* def)` | 0 |
| `363860` | `mapa_estado_constroi` | `void*(void* o)` | 0 |
| `3646e0` | `lista_busca_por_id` | `void*(const void* c, u32 id)` | 0 |
| `364bf0` | `marcador_modo1` | `void(void* o, u32 a, u32 b)` | 0 |
| `364c00` | `marcador_modo2` | `void(void* o, u32 a)` | 0 |
| `364c10` | `lista_tem_item_valido` | `i32(const void* c)` | 0 |

- `3617e0` reusa `mundo_para_celula` (`362a30`, rnd_b).
- `361b70` incorpora os callees `73a830`, `737a20`, `73d040`, `73c620`, `73cdf0` (fora da faixa) como código
  interno, sem exportar.

## Levantamento da faixa
- 265 funções com entrada no Ghidra; 15 puras pelo fecho de chamadas diretas; 250 impuras (a maioria por
  `.data` em callees).
- 5 das 15 já estavam portadas: `361070`, `3616f0`, `3628f0` (util_a), `362a30`, `362ac0` (rnd_b).
- O cookie é `0x141415000`, checado em `c70de0`; referências a ele não contam como impureza.
- Fecho próprio (capstone); saltos por registrador não foram validados.

## Limites
- Os layouts de struct saem do assembly; nos testes só os campos lidos têm valores dirigidos.
- Os geradores de `grade_*` usam grades de até 30x30; índices com wrap de 32 bits não são exercitados.
- `364c10`: listas de até 3 nós, 5 grupos e 2 itens; `3646e0`: até 8 nós.

## Reproduzir
```
cmake -S . -B bld3b && cmake --build bld3b --target mini_runner
./bld3b/mini_runner D3_280_x64.exe --seed 1
```

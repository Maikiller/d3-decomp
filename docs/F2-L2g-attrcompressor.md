# Fase 2 L2g: AttributeCompressor (D3 2.8.0 x64), resultado

Exe `753d5f79…`. **Não commitado.** **[PROVA]** = pseudo-código, assembly ou execução. **[SUPOSIÇÃO]** = inferência.

## Entregue (12 funções, `d3priv::`)

| endereço | nossa | o que é |
|---|---|---|
| `8c0510` / `8c06c0` | `attr_uncompressed_ler/gravar` | tipo 0 |
| `8c03a0` / `8c0530` | `attr_boundedint_ler/gravar` | tipo 1 |
| `8c0430` / `8c05a0` | `attr_float16_ler/gravar` | tipo 3 |
| `8c0480` / `8c0600` | `attr_floatvar_ler/gravar` | tipo 4 |
| `8c00c0` / `8c0160` | `attr_ler` / `attr_gravar` | despacho pela tabela |
| `77c4f0` | `attr_compressor_de` | acessor |
| `8c0080` | `attr_chave` | `(tem ? param : -1) << 12 \| id` |

Arquivos: `include/d3priv/attr.hpp`, `src/portable/attr.cpp`, `tools/attr_runner.cpp`, `CMakeLists.txt`.
O despacho usa o global `g_attr_tabela` (quem hospeda aponta para `0x14176ac30`).

## Validação

```
cmake -S . -B <build> && cmake --build <build> --target attr_runner
<build>/attr_runner <D3_280_x64.exe> 200000 --seed 7       # e --seed 12345
```

| seed | casos | diferenças |
|---|---|---|
| 7 | 3.802.000 | 0 |
| 12345 | 3.802.000 | 0 |

200.000 casos por linha (o abort fora da faixa tem 2.000):
- **A, diferencial** (retorno, stream, buffer com guardas, `AttrVal` inteiro, contagem de log): os 12 alvos, mais compressor nulo no `8c00c0` e índice além da tabela no `8c0160`.
- **B, ida-e-volta** (grava original/nossa × lê original/nossa): as 4 classes e o despacho.
- **C, abort** (`8c0530` fora de `[min,max]`, em fork): os dois lados saem no assert, sem escrever.

`ctest`: 10/10, com 3 pulados (`*_vs_original`, sem `D3_EXE`/Unicorn).

### Controle negativo (cópias mutadas de `attr.cpp`)

| mutação | resultado |
|---|---|
| limiar float `<` → `<=` | 2.453 difs |
| sem o log fora da faixa no `ler` BoundedInt | 44.137 difs |
| `id > 0x5CC` → `0x5CD` | **0 difs na 1ª versão do runner**; 3.593 após a correção |
| `ler` Uncompressed só escreve se ok | 107.946 difs |

A correção foi plantar um compressor nas entradas `0x5CD..0x5CF`: a memória ali é zero, e o ramo nulo escondia o limite.

## Tabela real [PROVA, execução]

`0x1400907f0` rodou no runner (só o alloc, o atexit e o log desviados) e a tabela foi usada nos testes do despacho.
- 1485 ids (`0..0x5CC`), 38 objetos compartilhados.
- uncompressed 579, boundedint 564, float16 219, floatvar 121: bate com as chamadas de fábrica do L2f.
- Os 35 pares `(min,max)` conferem; `bits` coerente em todos.
- **Novo:** ids `0x4C7` e `0x4C8` têm compressor **nulo**. `8c00c0` devolve 2; `8c0160` desreferenciaria nulo (crash no original). A nossa replica isso: não chamar `attr_gravar` com esses ids. Isso não foi testado no `gravar`.

## Fidelidade: detalhes

- `8c0600`: NaN e `|f| >= 65536` vão em 32 bits [PROVA, `comiss`].
- Espaço no `gravar`: `limite < pos + n`, 64 bits sem sinal; `8c0530` testa espaço antes da faixa.
- `attr_ler` Uncompressed escreve em `val` mesmo com erro.

## Riscos e limites

- Sem detour: nada entrou na DLL (`funcoes.lista`/`gen.py` intocados), então não há teste dentro do jogo.
- O assert do `8c0530` vira `g_bits_abort`/`std::abort` (sem a mensagem original), como nos codificadores do L2d.
- Objetos sintéticos cobrem parâmetros fora dos reais (bits 0..32, faixas 0/1 e de 32 bits); os reais entram pelo despacho.
- `work/` está no `.gitignore`: este arquivo existe **só no worktree**; copiar antes de `clean`.

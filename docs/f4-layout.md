# F4 — verificação offline em massa (layout das frentes paralelas)

Decompilação byte-a-byte de funções **PURAS/LEAF escalares** do exe, verificada
offline pelo harness diferencial (chama a ORIGINAL mmapeada × reimpl portável,
mesmos bits de entrada, compara bit a bit em 3 sementes). `difs=0` = prova.

## Triagem (como o pool foi achado)
`tools/` (scratchpad `triage.py`) varre `objdump -d` de todo `.text`, agrupa
instruções por função via `.pdata` COM COSTURA, e classifica.

**Costura de chunks** (crítico): funções otimizadas são partidas em vários chunks
`.pdata`; os de continuação têm `UNW_FLAG_CHAININFO` com um `RUNTIME_FUNCTION`
apontando pro pai. A triagem segue essa cadeia e CONCATENA todos os chunks de
uma raiz → corpo + bounds COMPLETOS (senão uma primária com saída-antecipada em
`ret` parece "folha completa" sendo fragmento; 5.710 funções são multi-chunk).

Filtros: deref de arg-ponteiro (`[rcx|rdx|r8|r9]`) → TIER B; deref de base
NÃO-arg/pilha/rip (ponteiro carregado) → TIER B **encadeado** (defer); exclui
indireto, sem-`ret` (noreturn), hardware (`cpuid/gs:/…`), escreve-global, grande.

Resultado honesto (`docs/data/f4-offline-candidatos.csv`, ≥4 insn):
- **TIER A** (escalar/float, auto-random-safe): **44** — float 14, int 30
- **TIER B FLAT** (arg-ponteiro em offset fixo, arena direta, REPARTÍVEL): **162** — float 49, int 113
- **TIER B ENCADEADO** (deref de ponteiro carregado — defer por função): 567 — float 183, int 384
- `leaf_le_global`: 76 (lê tabela global — só depois de confirmar const)
- `chama_text`: 31.048 (passe transitivo, fase futura)
- defer adicional **PADDING** (store largo grava byte de pilha não-inicializado →
  saída não-determinística): subconjunto do FLAT, detectado NO TESTE (difs em lixo), não na triagem.

## Arquivos (uma frente por fonte — NUNCA compartilhado)
| Papel | Fonte (reimpl + registrador) | CSV (pool, marca `feito`) |
|---|---|---|
| infra registro | `src/portable/f4.cpp`, `include/d3priv/f4.hpp` | — |
| runner (genérico) | `tools/f4_runner.cpp` | — |
| **float** | `src/portable/f4_float.cpp` → `registrar_f4_float()` | `docs/data/f4-float.csv` |
| int-médio  | `src/portable/f4_int_med.cpp` → `registrar_f4_int_med()` | `docs/data/f4-int-med.csv` |
| int-pequeno  | `src/portable/f4_int_small.cpp` → `registrar_f4_int_small()` | `docs/data/f4-int-small.csv` |

Cada frente edita **só o seu** `.cpp` e `.csv`. O runner central só muda ao
**nascer uma frente nova** (uma linha `registrar_f4_<frente>()` no `main`) — nunca por lote.

## Como adicionar uma função (trabalho de lote)
1. `objdump` da função (via `.pdata` begin/end), decodificar a semântica.
2. Reimplementar em C++ **portável** no `f4_<frente>.cpp` (ver regra abaixo).
3. `f4_add(va, "nome", SIG_x, (void*)&nome);` no `registrar_f4_<frente>()`.
4. Assinatura nova? Novo `SIG_*` em `f4.hpp` + um `case` no `switch` do runner.
5. Compilar e rodar; só marcar `feito` no CSV quando `difs=0`.

## Assinaturas (enum `F4Sig`)
`SIG_I_F` int(float) · `SIG_F_FF` float(float,float) · `SIG_F_5F` float(4 reg+1 pilha)
· `SIG_F_9F` float(4 reg+5 pilha). ABI win64 resolvida pelo tipo de ponteiro
(`__attribute__((ms_abi))` na original); args 5+ float vão pela pilha automaticamente.

## Regra de reimplementação (anti-cheat)
- **Portável de verdade**: C++ puro. Para float, **intrinsics SSE** (`<immintrin.h>`)
  são permitidos e recomendados — mapeiam 1:1 na instrução (`divss`/`sqrtss`/`maxss`/
  `cvttss2si`), garantindo IEEE bit-exato sem o compilador reordenar. **Não** é asm.
- **Proibido**: chamar a original, inline asm, ou qualquer truque que passe `difs=0`
  sem reimplementar a lógica.
- Ordem das operações FP = ordem do disassembly (crítico p/ arredondamento).
- Compilar com `-ffp-contract=off -fno-math-errno` (flags da lib).

## Verificação
```
cmake --build build --target f4_runner
build/f4_runner D3_280_x64.exe 400000
```
`difs=0` em 3 sementes × N. **Convenção**: em retorno float, `NaN==NaN` é tolerado
(payload de NaN não é comportamento significativo; depende de flags). Em retorno int,
comparação estrita. Executor valida `difs=0`; o equipe revisa portabilidade e commita.

## Calibração TIER A (fase 1, fechada)
Frente float, 4/4 `difs=0` (1,2M casos cada): `floor_to_int` (0x1401c47f0),
`fmod_pos` (0x1403d0d70), `quad_max_root` (0x1404d2b60, raiz de quadrática com
arg de pilha + sqrt + ramos), `det3` (0x14018acb0, produto triplo, 9 floats).

## Motor TIER B (arena) — `tools/f4b_runner.cpp` + `src/portable/f4b.cpp`
Para funções com ARG-PONTEIRO (FLAT): harness arena auto-contido (Arena/Rng
próprios, independente do core_harness/f4_runner). Buffer de bytes único; cada
arg aponta p/ uma região disjunta (R0=0, R1=0x100, R2=0x180); preenche aleatório
(floats especiais + ints), copia p/ 2 lados, chama original (ms_abi) × reimpl,
compara o BUFFER INTEIRO + retorno (ponteiro devolvido normalizado p/ offset);
NaN==NaN tolerado em campo float. Reimpl opera sobre `char*` com offsets fixos,
espelhando loads/stores; FP com intrinsics SSE 1:1.
Fan-out TIER B flat: cada frente = `src/portable/f4b_<frente>.cpp` + CSV próprio
(`docs/data/f4b-flat-{float,int}.csv`); runner próprio OU registro no f4b_runner.
Calibração fechada, 4/4 `difs=0` (1,8M casos): `grid_map` (0x140362a30),
`norm4` (0x1405aefd0), `quad_setup` (0x1404c1f70), `str_ctor` (0x14012d3d0).

## CSVs por frente (pool costurado)
`f4-float.csv` (A float) · `f4-int-med.csv` (A int) · `f4-int-small.csv`
(A int, worker) · `f4b-flat-float.csv` (Bflat float) · `f4b-flat-int.csv`
(Bflat int). Cada frente puxa do seu, marca `feito` ao `difs=0`.

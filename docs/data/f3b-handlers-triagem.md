# F3b: triagem dos recv handlers por forma do código

Fonte: `docs/F3B-alvos-rede.csv` (`tipo_alvo=recv_handler`), `D3_280_x64.exe` (somente leitura), limites de `work/cat/ghidra-v2.txt`.
Dados: `f3b-handlers-triagem.csv`. Reprodução: `python3 tools/f3b_triagem_handlers.py` (`--ghidra` se `work/` não existir no checkout; `--dis VA` desmonta uma função). Classificação estática: nada foi executado.

## Placar

| categoria | linhas | funções únicas (VA) |
|---|---|---|
| setter_fino | 3 | 3 |
| thunk_forwarder | 3 | 3 |
| complexo | 232 | 169 |
| total | 238 | 175 |

As 238 linhas são 175 funções: há handlers compartilhados entre opcodes (ex.: `0x14089f9d0` em 30 linhas; `0x1407f2d00`, `0x1407f2fa0` e `0x140405ea0` em 10 cada). O CSV mantém uma linha por linha de entrada.

Os 4 exemplos conhecidos batem (o script aborta se algum falhar).

## setter_fino (1º lote)

O 1º lote é só os 3 exemplos já conhecidos. Cada um usa um getter diferente, portanto não há handlers agrupáveis no mesmo manager.

| singleton_va | handler | VA | escrita | valor | entradas no despacho (r12 = msg) |
|---|---|---|---|---|---|
| `0x1401c96b0` | recv_EndOfTickMessage | `0x1401ca030` | `+0x120`, 4 B | ecx | ecx = msg+0xc (`0x1405b6a74`) |
| `0x14073f020` | recv_PlayerIntValMessage | `0x1401c2330` | `+0xd694`, 4 B | edx | ecx = msg+8, edx = msg+0xc (`0x1405b5ef0`) |
| `0x140778500` | recv_WorldStatusMessage | `0x140261860` | `+0x40`, 4 B | edx | ecx = msg+8, edx = msg+0xc (`0x1405b69dd`) |

### O que o harness precisa saber sobre os getters

Dois dos três **não são singletons sem argumento**: recebem em ecx o valor que o handler repassa sem tocar.

- `0x1401c96b0`: `mov rax,[global]; add rax,0x7b8`. Singleton puro.
- `0x14073f020(ecx = índice)`: ecx = -1 devolve NULL. Caso contrário faz uma chamada indireta pela IAT (pelo padrão, TLS; não confirmado) e devolve `[[[ret]]+0x140] + 0x60 + índice*0xe7f0`. Não há checagem de limite, e o handler não testa NULL (índice -1 escreve em `0xd694`).
- `0x140778500(ecx = chave)`: chama `0x1402615b0(ecx)`, que percorre uma coleção (iterador `0x140262120`) procurando `[item+0x10] == ecx`, e soma 8 ao resultado. Se não achar, devolve 8 (ponteiro inválido), e o handler escreve em `0x48`.

No CSV, `singleton_va` é o alvo da call, mesmo quando o getter é indexado. Os handlers aparecem como `void(msg* rcx)` na lista de entrada, mas estes três recebem campos da msg em registradores.

## thunk_forwarder

| handler | VA | alvo_call | lea de global |
|---|---|---|---|
| recv_FloatingAmountMessage | `0x1401c0400` | `0x1401c57f0` | nenhum |
| recv_FloatingGBIDAmountMessage | `0x1401c08c0` | `0x1401c57f0` | nenhum |
| recv_PreloadACDDataMessage_op005 | `0x140253970` | `0x1402535f0` | `0x14162da70` |

Os dois Floating* compartilham o alvo `0x1401c57f0` e passam argumentos extras pela pilha.

## Quase-encaixes (ficaram em complexo)

### Quase setter_fino (`QUASE_SETTER` no CSV: escreve no retorno de uma call, até 2 call/jmp e 40 instruções)

| handler | VA | detalhe que desqualifica |
|---|---|---|
| recv_KillCountMessage | `0x1405bbe90` | **Candidato mais próximo.** Uma call (`0x14073f020`, índice = msg+8), mas testa NULL e os valores vêm de memória da msg (+0xc, +0x10, +0x14 para `+0x60`, `+0x64`, `+0x68`), não de registrador. |
| recv_aux_ChatMessage | `0x14035d070` | 2 calls, guardas, e o valor é calculado (float de xmm1 convertido mais retorno de call) em `+0xd988` e `+0xd98c`. |
| recv_aux_ANNDataMessage_op316 | `0x1403e7de0` | 2 calls, escreve também num global; o byte `+0x4ab` é derivado por `neg`/`sbb`. |
| recv_DWordDataMessage_op546 | `0x1404f2170` | Desvios e alocação preguiçosa; escreve edx em `+0x18` de um objeto obtido via `rcx+0x18`. |
| recv_CrafterLevelUpMessage, recv_HirelingSwapMessage_op504, recv_TimedEventStartedMessage_op258 | `0x140348c80`, `0x140348d20`, `0x1404e08a0` | Inserção em coleção (call `0x140172fc0`, desvios, várias escritas); só se parecem na contagem de calls. |

Se o critério do 1º lote for ampliado para aceitar "guarda de NULL + campos lidos da msg", `KillCount` entra. `recv_QuestMeterMessage` (`0x14058b4b0`) tem a mesma forma, mas com 3 call/jmp (lookup, conversão de um campo e tail-jmp de notificação), por isso não leva a marca.

### Quase thunk (`QUASE_THUNK`: call de getter seguida de um encaminhamento)

| handler | VA | getter | encaminha para |
|---|---|---|---|
| recv_aux_SimpleMessage_op252 | `0x1404dab60` | `0x1401ba3b0` | `0x1404dabd0` |
| recv_aux_SimpleMessage_op454 | `0x14042da70` | `0x14036fb10` | `0x14037efe0` |
| recv_aux_AssignSkillMessage_op114 | `0x140407ab0` | (não é getter: chama `0x140409b00` duas vezes, sobre `global+0xf8` e `global+0x30`) | `0x140409b00` |

## Critérios aplicados

- setter_fino: exatamente uma call direta, sem desvios, indiretas ou escritas fora de pilha/retorno; de 1 a 8 escritas em `[retorno+off]` com valor de registrador de entrada ou imediato; até 40 instruções.
- thunk_forwarder: exatamente um call/jmp direto, sem desvios e sem escrita fora da pilha; até 40 instruções.
- O limite de 8 escritas é a leitura que fiz de "poucas"; nenhum handler ficou de fora só por causa dele.

# F3b: triage of recv handlers by code shape

Source: `docs/F3B-alvos-rede.csv` (`tipo_alvo=recv_handler`), `D3_280_x64.exe` (read-only), boundaries from `work/cat/ghidra-v2.txt`.
Data: `f3b-handlers-triagem.csv`. Reproduction: `python3 tools/f3b_triagem_handlers.py` (`--ghidra` if `work/` does not exist in the checkout; `--dis VA` disassembles one function). Static classification: nothing was executed.

## Scoreboard

| category | rows | unique functions (VA) |
|---|---|---|
| setter_fino | 3 | 3 |
| thunk_forwarder | 3 | 3 |
| complexo | 232 | 169 |
| total | 238 | 175 |

The 238 rows are 175 functions: some handlers are shared between opcodes (e.g. `0x14089f9d0` in 30 rows; `0x1407f2d00`, `0x1407f2fa0` and `0x140405ea0` in 10 each). The CSV keeps one row per input row.

The 4 known examples match (the script aborts if any of them fails).

## setter_fino (1st batch)

The 1st batch is only the 3 already known examples. Each uses a different getter, so there are no handlers that can be grouped under the same manager.

| singleton_va | handler | VA | write | value | dispatch entries (r12 = msg) |
|---|---|---|---|---|---|
| `0x1401c96b0` | recv_EndOfTickMessage | `0x1401ca030` | `+0x120`, 4 B | ecx | ecx = msg+0xc (`0x1405b6a74`) |
| `0x14073f020` | recv_PlayerIntValMessage | `0x1401c2330` | `+0xd694`, 4 B | edx | ecx = msg+8, edx = msg+0xc (`0x1405b5ef0`) |
| `0x140778500` | recv_WorldStatusMessage | `0x140261860` | `+0x40`, 4 B | edx | ecx = msg+8, edx = msg+0xc (`0x1405b69dd`) |

### What the harness needs to know about the getters

Two of the three **are not argument-less singletons**: they receive in ecx the value that the handler passes through untouched.

- `0x1401c96b0`: `mov rax,[global]; add rax,0x7b8`. Pure singleton.
- `0x14073f020(ecx = índice)`: ecx = -1 returns NULL. Otherwise it makes an indirect call through the IAT (by the pattern, TLS; not confirmed) and returns `[[[ret]]+0x140] + 0x60 + índice*0xe7f0`. There is no bounds check, and the handler does not test for NULL (index -1 writes to `0xd694`).
- `0x140778500(ecx = chave)`: calls `0x1402615b0(ecx)`, which walks a collection (iterator `0x140262120`) looking for `[item+0x10] == ecx`, and adds 8 to the result. If not found, it returns 8 (invalid pointer), and the handler writes to `0x48`.

In the CSV, `singleton_va` is the call target, even when the getter is indexed. The handlers appear as `void(msg* rcx)` in the input list, but these three receive msg fields in registers.

## thunk_forwarder

| handler | VA | call_target | global lea |
|---|---|---|---|
| recv_FloatingAmountMessage | `0x1401c0400` | `0x1401c57f0` | none |
| recv_FloatingGBIDAmountMessage | `0x1401c08c0` | `0x1401c57f0` | none |
| recv_PreloadACDDataMessage_op005 | `0x140253970` | `0x1402535f0` | `0x14162da70` |

The two Floating* share the target `0x1401c57f0` and pass extra arguments on the stack.

## Near matches (left in complexo)

### Near setter_fino (`QUASE_SETTER` in the CSV: writes to the return of a call, up to 2 call/jmp and 40 instructions)

| handler | VA | disqualifying detail |
|---|---|---|
| recv_KillCountMessage | `0x1405bbe90` | **Closest candidate.** One call (`0x14073f020`, index = msg+8), but it tests for NULL and the values come from msg memory (+0xc, +0x10, +0x14 to `+0x60`, `+0x64`, `+0x68`), not from a register. |
| recv_aux_ChatMessage | `0x14035d070` | 2 calls, guards, and the value is computed (converted float from xmm1 plus a call return) at `+0xd988` and `+0xd98c`. |
| recv_aux_ANNDataMessage_op316 | `0x1403e7de0` | 2 calls, also writes to a global; byte `+0x4ab` is derived by `neg`/`sbb`. |
| recv_DWordDataMessage_op546 | `0x1404f2170` | Branches and lazy allocation; writes edx at `+0x18` of an object obtained via `rcx+0x18`. |
| recv_CrafterLevelUpMessage, recv_HirelingSwapMessage_op504, recv_TimedEventStartedMessage_op258 | `0x140348c80`, `0x140348d20`, `0x1404e08a0` | Insertion into a collection (call `0x140172fc0`, branches, several writes); they only look alike in call count. |

If the 1st batch criterion is widened to accept "NULL guard + fields read from msg", `KillCount` gets in. `recv_QuestMeterMessage` (`0x14058b4b0`) has the same shape, but with 3 call/jmp (lookup, conversion of one field and notification tail-jmp), so it does not get the mark.

### Near thunk (`QUASE_THUNK`: getter call followed by a forward)

| handler | VA | getter | forwards to |
|---|---|---|---|
| recv_aux_SimpleMessage_op252 | `0x1404dab60` | `0x1401ba3b0` | `0x1404dabd0` |
| recv_aux_SimpleMessage_op454 | `0x14042da70` | `0x14036fb10` | `0x14037efe0` |
| recv_aux_AssignSkillMessage_op114 | `0x140407ab0` | (not a getter: calls `0x140409b00` twice, on `global+0xf8` and `global+0x30`) | `0x140409b00` |

## Criteria applied

- setter_fino: exactly one direct call, no branches, indirect calls or writes outside stack/return; 1 to 8 writes to `[retorno+off]` with an input register value or immediate; up to 40 instructions.
- thunk_forwarder: exactly one direct call/jmp, no branches and no writes outside the stack; up to 40 instructions.
- The limit of 8 writes is my reading of "few"; no handler was left out only because of it.

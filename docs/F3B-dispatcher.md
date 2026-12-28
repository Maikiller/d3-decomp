# F3B — Recv dispatcher and batch capture point (24/12/2026)

Author: team . Confirmed by objdump on our `D3_280_x64.exe`. It is the basis for the handler capture DLL.

## Dispatch mechanics (confirmed byte by byte)
In the body of the recv dispatcher, the handler selection is an MSVC x64 jump table:

```
1405b2de4  cmp eax,0x22d                      ; opcode em eax; > 0x22d (557) -> default
1405b2de9  ja  0x1405ba5e1
1405b2def  cdqe                               ; rax = opcode
1405b2df1  lea rsi,[0x140000000]              ; base da imagem
1405b2df8  mov ecx,[rsi+rax*4+0x5ba910]       ; RVA (DWORD) do handler na tabela
1405b2dff  add rcx,rsi                        ; rcx = base + RVA = VA do handler
1405b2e02  mov r13d,1
1405b2e08  jmp rcx                            ; TAIL-CALL pro handler
```

- **opcode->handler table**: VA `0x1405ba910`, `0x22e` (558) entries, each a DWORD = RVA relative to `0x140000000`. It is the SOURCE OF TRUTH of the mapping (better than the blizzless report, which mixed RVA/VA).
- Opcodes without a handler point to the default `0x1405ba5e1`. Distinct RVAs != default = number of real handlers (matches the ~175 unique ones of the triage).
- First entries checked: op0=0x1405b2e7e, op2=0x1405b99e3, op3=0x1405b9a02, op4=0x1405b9a26...

## Batch capture point (CORRECTED — hook on F2's prologue, not on the jmp)
The dispatch lives in TWO functions: F1 `0x1405b2940`–`0x5b2d89` (prep) and **F2 (the dispatcher function) starts at `0x1405b2d90`**, contains the jump-table `jmp` at `0x5b2ddc`/`0x5b2e08` and all the cases up to `~0x5ba900`.

F2 has a standard MSVC prologue, hookable like any function (same as `msg_ler`, which `seq_capture` already hooks):
```
1405b2d90  mov rax,rsp                 ; prólogo (sem branch nos 1os bytes -> MinHook ok)
1405b2d93  mov [rax+0x10],rbx ...      ; salva não-voláteis
1405b2daf  sub rsp,0x3e0               ; frame + stack cookie
...
1405b2dcf  mov r12,rcx                 ; r12 = rcx = MSG decodificada
1405b2ddc  mov eax,[r12+0x4]           ; opcode = [msg+4]
```

**F2 entry convention**: `rcx` = pointer to the decoded msg; **opcode at `[rcx+4]`** (same layout as `msg_ler`'s `seq_capture`). F2 runs the case + the handler and returns — it is a normal CALL, so a prologue hook sees entry AND return (natural pre/post), WITHOUT needing to convert jmp→call.

**Therefore: a single hook on F2's prologue (`0x1405b2d90`) captures ALL opcodes.** The detour reads the opcode from `[rcx+4]`, takes a pre snapshot of the msg, calls the original (runs case+handler), captures `ret_final`/post effect, writes one record per dispatch. It is the exact mirror of `msgler_seq_detour` (src/win/seq_capture.cpp), swapping the target for F2 — reuses hook_engine, thunk, report, trigger.

(The hook on the internal `jmp rcx` `0x5b2e08` was discarded: it is a 2-byte tail jmp in the middle of the function, not feasible to instrument without overwriting the neighboring case.)

## What is missing to close the DLL
- **Contract**: the trace FORMAT (args + subcalls + effect) comes from the team in `docs/F3B-traco-formato.md` (Phase 2). The interception mechanics above do not depend on it; only the encoding of what is recorded waits for the contract.
- Reuse from the getter pipeline: post-login trigger (do not stall the handshake), `copia_segura` (VirtualQuery), periodic flush (the getter trace got truncated without flush -> avoid).
- Batch capture arms the single hook; filters by a list of opcodes of interest (from the triage) for a smaller trace per session.

## Real structure of the cases (refinement 24/12 — corrects the "326 handlers" reading)
The table points to **355 active cases** (non-default), NOT to handlers. Each case is a block in the dispatcher body that reads the msg fields from `[r12+off]` (r12 = deserialized msg) and, at the end, `jmp 0x1405ba655` (common epilogue). The case shape is **heterogeneous**:
- **109 cases = simple trampoline**: 1 single external `call` = the real handler (e.g. op2 0x1405b99e3 → `call 0x140253e30`). There "opcode→handler" is clean.
- **232 cases = inline logic**: 2..54 `call`s (deserialization/validation helpers + the work). In these the "handler" is inline in the case itself; there is no single call that is "the handler".

So there is NO single clean number of "handlers": 175 (blizzless names) / 341 cases-with-call / 158 (1st call/case) / 542 (all calls) measure different things. **The stable and unambiguous number is 355 ACTIVE OPCODES.**

### Architecture recommendation (for the team's replay)
Validate at the **OPCODE** level (case + subcalls), do not try to isolate "handler vs helper":
- The single hook at `0x1405b2e08` already captures per opcode (rax). The natural unit is the whole case.
- The replay reproduces the case given r12 (the msg) + stubbed subcalls, and compares the effect. It covers the 355 without classifying internal calls.
- The 175 with a name (blizzless) are the documented opcodes; the ~180 remaining ones are valid but anonymous — naming is optional.
- Material delivered: `docs/data/f3b-opcode-handler-real.csv` (opcode, 1st external call, n_calls/case) — useful for the 109 simple trampolines; for the 232 inline ones, the unit is the case.

## Status
Analysis ready and independent of the format. My next step: detour skeleton (hook at 0x1405b2e08, tail-call->call+capture) as soon as the team fixes the format. Until then, capture-plan + this analysis cover my front.

# M3b: receive fixups and repeated names

Exe: `D3_280_x64.exe` (2.8.0 x64), read-only. The bytes below were read directly from the file (PE mapping by section).

**REA bridge (7819):** did not respond in this round (`read_bytes` and `resolve_containing_procedure` timed out, up to 600 s). The containment of each target was decided by the exe's `.pdata` and by the catalog ranges. `resolve_containing_procedure` and `inspect_address_context` did **not** confirm anything.

## Result

- The 325 distinct targets of the jump table are **`case` blocks inside `FUN_1405b2d90`**, not separate functions.
- Assigned to a function: **325 of 325** (all to `0x1405b2d90`). Without a function: **0**. New functions to create: **none**.
- What is missing from the catalog are the dispatcher body ranges: Ghidra has only `1405b2d90-1405b2e0a` and `1405ba5e1-1405ba68f`.

## Jump table format

`0x1405b2ddc` (46 bytes):

```
418b442404 83c0fe 3d2d020000 0f87f2770000 4898 488d3508d2a4ff 8b8c8610a95b00 4803ce 41bd01000000 ffe1
```

| Bytes | Instruction | Meaning |
|---|---|---|
| `418b442404` | `mov eax,[r12+4]` | opcode (`r12` = msg) |
| `83c0fe` | `add eax,-2` | base: opcode 2 |
| `3d2d020000 0f87f2770000` | `cmp eax,0x22d; ja 0x1405ba5e1` | 558 entries (opcodes 2..0x22f); outside that, default |
| `488d3508d2a4ff` | `lea rsi,[rip-0x5b2df8]` | `rsi = 0x140000000` (image base) |
| `8b8c8610a95b00` | `mov ecx,[rsi+rax*4+0x5ba910]` | table at `0x1405ba910`, scale 4 |
| `4803ce ffe1` | `add rcx,rsi; jmp rcx` | entries are 32-bit RVAs |

Start of the table (`0x1405ba910`): `7e2e5b00 e1a55b00 e3995b00 029a5b00 269a5b00 3b9a5b00 679a5b00 509a5b00`, that is, opcode 2 -> `0x1405b2e7e`, opcode 3 -> `0x1405ba5e1`, opcode 4 -> `0x1405b99e3`.
End (`0x1405bb1b8`): `e1a55b00 b3a55b00 c8a55b00 2e975b00`. At `0x1405bb1c8` (`cd6c5b00 846d5b00`) it is already another table.

## Proof that the targets belong to the dispatcher

- `.pdata` has **one** `RUNTIME_FUNCTION` `{begin 0x1405b2d90, end 0x1405bb210, unwind 0x1412eadcc}`. It covers the code, the cold blocks and the tables. The previous one ends at `0x1405b2d8a` and the next starts at `0x1405bb230`.
- Unwind info: `193f11002e783c002a683d00267485002664840026348300…`.
- None of the 325 targets is the start of a `.pdata` entry, a catalog `F` start or a `call rel32` destination (scan of `E8` bytes in `.text`).
- The blocks use the dispatcher frame (`rbp`, `r12` = msg, `r13d` = 1). Example, opcode 5 at `0x1405b9a02`: `4d8d4c2414 458b442410 418b54240c 418b4c2408 e8…`.

## Distribution (560 opcodes)

| Destination | Opcodes |
|---|---|
| own code (325 distinct targets) | 342 |
| "only acknowledges" `0x1405b2e7e` | 13 |
| default `0x1405ba5e1` | 205 (203 via the table, plus 1 and 560, blocked by the `cmp`) |

The script checks that each opcode's destination equals the `caso_recv` of `docs/data/m3b-opcode-classe.csv`.

## Columns of `m3b-recv-completo.csv`

- `inicio_funcao`: always `0x1405b2d90`.
- `no_catalogo`: 1 if the **handler address** falls in a current catalog `R` range. Only the default (205 rows) does. The 325 targets and the "only acknowledges" give 0.
- `nome`: **block label** (`caso_recv_<Tipo>_opNNN`, lowest opcode when the block is shared), `recv_ack` or `recv_padrao`. Do not record as a function. The names of the called functions remain in `docs/data/m3b-dispatch-handlers.csv`.
- `confianca`: applies to the **opcode x size cross-check**. Address and function are proven in all rows.
  - `forte` (229 rows): the block accesses payload (`[r12+8..]`, before `r12` is rewritten) and everything fits in the size that `GetMessageInfo` gives the opcode. In 186 the last byte accessed is exactly the size, in 8 up to 4 bytes are left over and in 35 more than 4 are left over.
  - `hipotese` (331 rows): 113 with code and no per-field proof, 13 "only acknowledges" and 205 default.
- `forte` is a consistency test: it could refute the pair, but does not prove it on its own, especially when there is slack.

The only access beyond the size: opcode 559 (`0x1405b972e`, size `0x10`), `lea rbx,[r12+0x10]` (`498d5c2410`). The block copies `0x10` bytes and uses `[r12+0x10]` as the start of a variable section. It is compatible with a fixed header plus tail (**assumption**), and the row was left as `hipotese`.

## 16 repeated names

Scope: strong+medium names tied to more than one function (16 names, 37 functions). Resolution in `m3b-nomes-desambiguados.csv`:

- **13 sends and 2 receives of the same opcode** (`CurrencyModified`, `CurrencyCounterUpdate`): suffix `_<endereço VA em hex>`. The address is unique and does not depend on order.
- **1 receive with disjoint opcodes**, `recv_SNODataMessage`: `_op465` (`0x1403ea050`) and `_op260` (`0x1404e0720`).

List of the 16:

- Receive: `recv_CurrencyCounterUpdateMessage`, `recv_CurrencyModifiedMessage`, `recv_SNODataMessage`.
- Send: `AssignSkillMessage_op110`, `BoolDataMessage_op183`, `BoolDataMessage_op411`, `DyeItemMessage_op355`, `EnchantAffixMessage`, `IntDataMessage_op033`, `InventoryRequestUseMessage`, `LogoutContextMessage_op027`, `SNODataMessage_op478`, `SimpleMessage_op188`, `SimpleMessage_op318`, `StashIconStateMessage_op038`, `TradeMessage_op185` (prefix `envia_`).

No new name collides with an existing name in the two CSVs.

The criterion is only uniqueness. It does not say what distinguishes the functions (**they were not decompiled**).

## Pending items and risks

- There are 6 more repeated names only among the `fraca` entries (22 in total). They were left out of scope.
- Four functions have names with different roles and need a decision before recording: `0x140353b90` and `0x140353620` (`recv_*` and `envia_*`), `0x1401d9a30` and `0x1401dea00` (several `envia_*`).
- Two blocks have a nested indirect jump (`0x1405b6c8c` and `0x1405b701c`). Their branches were not included in the field analysis.

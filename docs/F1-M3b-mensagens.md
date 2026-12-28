# F1/M3b: network messages (opcode → type → functions)

Exe 2.8.0 x64, SHA-256 `753d5f79…`. Extractor: `tools/f1_m3b_mensagens.py` (capstone, read-only, ~2 s).

```sh
python3 tools/f1_m3b_mensagens.py   # na raiz do repositório; gera os 3 CSVs em work/
```

## blizzless addresses: what each one is in our exe

| Address | What was assumed | What it is |
|---|---|---|
| `0x1408a6e00` | opcode→class table | **function** with `switch`: `GetMessageInfo(opcode, &tipo, &tamanho, &nome)` |
| `0x1405ba910` | recv dispatcher | **jump table** of the dispatcher `FUN_1405b2d90` |
| `0x1404a33f0` | send | correct: `xor r9d,r9d; jmp 0x1404a33d0` |
| `0x1404a3350` | send | 6 callers; serializes via `0x14089f970`. Not used here |

## Format, proven by bytes

The excerpts below were read by static analysis and are identical to those in the file.

**GetMessageInfo** (`0x1408a6e00`):

```
33c0 ffc9 488902 418900 81f92f020000 0f87781a0000 4863c1 4c8d15e09175ff
410fb68402608c8a00 418b8c8294888a00 4903ca ffe1
```

- `dec ecx; cmp ecx,0x22f`: opcodes 1..0x230 (560).
- Byte index at `0x1408a8c60` (`00 00 01 02 03 03 04 04…`), 32-bit RVAs at `0x1408a8894` (`697a8a00 786e8a00 996e8a00…`).
- Each case does `*rdx = [global]`, `*r8 = tamanho`, `*r9 = 0x140fc6ead`. That byte is `00`: the per-opcode name was removed in the release.

**Type object.** The global points to a `.?AVXTypeDescriptor@@` (vtable `0x140fce828`) with `+0` vtable and `+8 const char* nome`. Example of opcode 1:

```
0x141405510: 3069404101000000                  -> 0x141406930
0x141406930: 28e8fc4001000000 20a10d4101000000 -> vtable, nome em 0x1410da120
0x1410da120: "TryConsoleCommand"
```

The extractor requires the vtable in all objects.

**Receive** (`FUN_1405b2d90`, at `0x1405b2ddc`):

```
418b442404 83c0fe 3d2d020000 0f87f2770000 4898 488d3508d2a4ff 8b8c8610a95b00 4803ce 41bd01000000 ffe1
```

- `opcode = [msg+4]`, range 2..0x22f (558 entries).
- Table at `0x1405ba910`: `7e2e5b00 e1a55b00 e3995b00…`.
- 203 opcodes go to the default `0x1405ba5e1`, 13 only acknowledge (`0x1405b2e7e`) and 342 have code (325 distinct cases).
- The case code is inline in the dispatcher. Ghidra did not follow the jump, so **none of the 325 cases belongs to a catalog function**.

**Send** (`0x1404a33d0`): `894a04 488bca 66448902 44884a02 e9…`, that is, `msg+4 = opcode`, `msg+0 = tamanho (u16)`, `msg+2 = r9b`.

## Numbers

| Item | Value |
|---|---|
| Opcodes / with type | 560 / 557 |
| Distinct types (names) | 242 |
| Send sites / with literal opcode | 156 / 155 |
| Size at send equal to GetMessageInfo's | 153 / 155 |

| Origin | Strength | Functions | Leave "unknown" |
|---|---|---|---|
| receive | strong | 110 | 110 |
| receive | medium | 3 | 3 |
| receive | weak (`recv_aux_*`) | 62 | 62 |
| send | strong | 108 | 107 |
| send | medium | 37 | 35 |
| send | weak | 2 | 2 |

**Named functions (strong + medium): 256, of which 253 leave "unknown"** (today 41.378 of 59.680). Strong only: 218, of which 217 from "unknown". The weak ones are not counted.

## Criteria

Receive (only functions called by cases of a single message type):

- **strong**: receives the message or one of its fields and has no other use in the exe (call/jmp, `lea`, pointer in `.rdata`/`.data`).
- **medium**: receives the pointer to the whole message, but has other uses. `blob_*` is also medium: it queries GetMessageInfo to open an embedded message.
- **weak** (`recv_aux_*`): exclusive to the case, but no message data was seen in the arguments.

Send:

- **strong**: the function sends a single type, is up to 0x100 bytes and the size matches.
- **medium**: sends a single type, but is larger (sending is part of what it does).
- **weak**: sends several types.

Suffix `_opNNN`: generic types (`ANNDataMessage`, `IntDataMessage`…) serve several opcodes.

## Strong proof and assumption

**Strong:**

- The opcode → type map is a direct reading of the binary.
- The size at send matches GetMessageInfo in 153/155, by two independent paths.
- `FUN_1404bfca0` (`recv_RevealSceneMessage`) contains the log `"Client received scene reveal message for <%s>…"`.

**Hypothesis:**

- All function names. The exclusivity rule says which message the function serves, not what it does. The names are descriptive, not original symbols.
- Only one handler was checked against its own string. The others were not decompiled one by one.
- The argument analysis is linear per block. The send one follows address order, not flow.
- There are 16 repeated names among different functions (for example, several emitters of the same message). They still need to be disambiguated before recording in the catalog.

## Pending items

- 2 sends of `IntDataMessage` (opcode 33) pass size 8 and the registered one is 12 (`0x140362c27`, `0x1403630bf`). No explanation.
- 1 send site without a literal opcode.
- 18 indirect calls in the receive cases were not resolved.
- Create in Ghidra the functions or the `switch` of `0x1405b2e08`, so the dispatcher body enters the catalog.
- The calls of `0x1404a3350` and other send paths were left out.

## Files

`work/` is in `.gitignore`.

- `work/m3b-opcode-classe.csv`: 560 rows.
- `work/m3b-dispatch-handlers.csv`: 238 rows (opcode, handler; includes the weak ones).
- `work/m3b-envio.csv`: 155 rows (emitters; separate because it is not a `switch`).

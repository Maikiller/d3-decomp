# Phase 3b — message serialization engine (REA)

## ✅ msg_gravar VALIDATED 0-diff (24/12) — network engine COMPLETE
Real session of the maintainer (send, test server): **2074 calls of msg_gravar, 0
differences** in seq_replay_grav (format v2: msg snapshot + ENC/WBLOB/
WATTR events). 1 encode hooked (generic). With msg_ler (0-diff, 161668) the REDE-MOTOR
is closed: message reading and writing validated against the game.

## ✅ msg_ler VALIDATED 0-diff (24/12) — subcall sequence
Real session of the maintainer (test server): **161.668 calls of msg_ler, 0 differences** in
seq_replay (sequence of leaves + ret + pos_bits). The real capture caught a REA bug:
`cmp r14,[rip+...]` compares the type with the VALUE at 0x141405398/0x1414053a0 (0x141405790 /
0x1414057f0), not with these addresses — fixed. 1 decode hooked (decode is generic,
descriptor-driven). msg_gravar is missing (same track, encode vtbl+0x100).

Pair of functions that (de)serialize a network message from the opcode,
driven by a type descriptor. They reuse already decompiled parts.

## msg_ler — RVA 0x8a6aa0  (recv: stream → msg)
Signature (ms_abi): `int msg_ler(int opcode /*rcx*/, msg* out /*rdx*/, int /*r8, ignorado*/, BitStream* /*r9*/)`
1. `GetMessageInfo(opcode, &tipo, &tam, &nome)` — if 0, returns 2 (opcode without type).
2. `field_reader_raiz(&campo, tipo, 0)` (0x189640).
3. `tipo->vtbl[+0x108](tipo, out, &campo, stream)` — **decode** (family already decompiled); writes `out[0]=tam` (u16).
4. Special cases by type/opcode (type globals; opcode 0x50/0x51): `189ed0`, `1754a0`(→c74374 CRT thunk), `8c00c0` (attr, we already have it).
Return: 0 ok; 2 invalid opcode; != from decode propagated.

## msg_gravar — RVA 0x8a6c60  (send: msg → stream)
Signature: `int msg_gravar(msg* /*rcx*/, BitStream* /*rdx*/)`; opcode comes from `msg[+4]`.
1. `GetMessageInfo(msg[4], ...)` → type.
2. `field_reader_raiz(&campo, tipo, 0)`.
3. `tipo->vtbl[+0x100](tipo, msg, &campo, stream)` — **encode** (pair of the decode).
4. Special write cases: `18a2c0`, etc.

## TypeDescriptor vtable
- `+0x100` = encode (msg→bits)
- `+0x108` = decode (bits→msg)  ← family already 0-diff in Phase 2/3

## BitStream (confirmed in the disassembly)
`vtbl@0, buffer@8, limite_bits@0x10, pos_bits@0x18`. Matches ours.

## Validation by capture (offline)
Detour on `msg_ler`: capture INPUT = opcode + BitStream struct (32B) +
bit buffer (`limite_bits/8` bytes, pointed to by `buffer@8`); OUTPUT = resulting
`msg` struct + final `pos_bits` of the stream + return. In the replay, rebuild
the BitStream in the arena (local buffer, `buffer@8`→`local_de_va`), call our
`msg_ler` (which calls the original decode via vtable, exe mapped at 0x140000000),
compare msg + pos_bits + return.

## Dependencies (network batch)
- ✓ GetMessageInfo (netmsg), attr 8c00c0, decode +0x108 (family)
- ▶ field_reader_init/raiz/bitpos_align8 (0x189920/189640/189c80)
- ▶ bit_read_byte/n (0x189d40/189ed0)
- msg_ler/msg_gravar engine

## Size of the msg struct (for capture)
`GetMessageInfo` returns `tam` = size of the message struct; the engine writes it into
`*(uint16_t*)msg` (msg[0]). So the detour captures `*(uint16_t*)msg` output bytes.

## Why msg_ler is NOT validated offline by execution (24/12)
- The decode (`vtbl[+0x108]`) of some types is an **import thunk** (e.g. type of op 0x2 →
  `0x140c743a4`, jump via IAT). In the hand-mapped exe the IAT is not resolved → crash on call.
- The output `msg` struct needs to come **constructed** (internal pointers); zeroed, the decode crashes.
- So running the original (or ours) offline over synthetic state is not feasible (the *original* crashes).

### Possible validation methods for the engine
1. **Subcall sequence (recommended):** in game, hook msg_ler + its subfunctions
   (GetMessageInfo, field_reader_raiz, decode, bits_ler_blob, attr_ler) and record the order/args/returns.
   In the replay, run our msg_ler with the leaves *stubbed* from the trace and require the SAME
   sequence + same return. Validates the orchestrator without executing the decode or building the msg.
2. **Capture of the constructed state:** capture the initial `out` + all buffers it points to (arena already
   supports it via `local_de_va`), restore and execute. More fragile (unknown/deep msg layout).
3. **Reviewed faithful translation:** accept the engine as a faithful copy (reviewed instruction by instruction against the
   disassembly), since all leaves are 0-diff and the control flow was translated literally.

## Plan of the "subcall sequence" method (approved 24/12)
The engine now calls its leaves by injection (`MotorFolhas`): production uses the real ones,
replay uses stubs. Three parts:

### 1. SEQ format (include/d3priv/trace_seq.hpp) — one record per msg_ler call
- Record header: `opcode`, `pos_bits_ini`, `pos_bits_fim`, `ret_final`, `n_eventos`.
- Events in order (each one: `tipo_ev` + fields):
  - `GMI` {tipo_va, tam, ret_gmi, nome_va}  (get_message_info)
  - `FRR` {tipo_va, extra_va}               (field_reader_raiz)
  - `DEC` {tipo_va, r, pos_bits_pos} + BLOB(out[0..tam]) post-decode
  - `BLOB` {offset_out, n, pos_bits_depois, ret}   (bits_ler_blob in case A/B)
  - `ATTR` {offset_out, pos_bits_depois, ret}      (attr_ler at opcode 0x50/0x51)
- `SeqReg` carries `limite_bits` of the stream (to reproduce `bytes_livres` in cases A/B).
Packed, little-endian, reuses the Writer (blobs).

### 2. SEQ capturer in the DLL (src/win)
Hooks: msg_ler (0x8a6aa0) + fixed leaves GetMessageInfo (0x8a6e00), field_reader_raiz
(0x189640), bits_ler_blob (0x189ed0), attr_ler (0x8c00c0) + the DECODE (dynamic:
in the msg_ler detour, after get_message_info, read decode_addr = `(*(void***)tipo)[0x108/8]`
and install a hook on it once per address).
TLS: `gravando`, `nivel`. msg_ler sets gravando and nivel=0; each leaf/decode records an
event only if `gravando && nivel==0`, and does nivel++/-- around the original — that way the
INSIDE of the decode (nivel≥1) does not pollute. DEC also records the snapshot of out (tam bytes).
Normalizes exe VAs to the canonical base (reuses norm() from trace_capture). Records into the Writer.

### 3. SEQ replay (offline) — tools/
Runs `d3priv::msg_ler_com(stubs, opcode, out, 0, &stream)` where the stubs consume the
events in order: they check tipo_ev+args, return the recorded return; the DECODE stub
copies the snapshot of out and sets stream.pos_bits = pos_bits_pos. The BLOB/ATTR stubs set
stream.pos_bits = pos_bits_depois and return the recorded `ret`. The replay sets stream.limite_bits
= SeqReg.limite_bits. At the end it requires: all events consumed, equal ret_final, equal
pos_bits_fim. 0 diffs = engine validated. (adjustment 24/12: without pos_bits/ret/limit the
real replay would give a false positive in cases A/B and opcodes 0x50/0x51.)

Then: msg_gravar (8a6c60) on the same track (encode vtbl+0x100).

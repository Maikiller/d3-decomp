# F3b — Global read-set of the captured handlers

Globals that each handler **READS** to decide/compute (besides the msg), extracted from the
disasm of the exe (`D3_280_x64.exe`), following 1–2 levels of subcalls. Input for the
**capture pointer closure** (team): adding these globals as ROOTS makes the
PRE contain the read-set → stateful handlers become replayable.

Data in `f3b-readset-globais.csv`. Columns: `opcode, global_va, tipo, profundidade, instr, obs`.

## How it was extracted
- `objdump -d -M intel` on the exe mapped at 0x140000000.
- Exact function boundaries via `.pdata` (x64 exception table) — avoids leaking into adjacent functions.
- Starting at the handler entry, follows `call` (always) and `jmp` to a function start (tailcall), depth ≤ 2, budget of 40 functions.
- Records RIP-relative reads (`mov reg,[rip]`, `test/cmp [rip]`, `movss/movups [rip]`, `lea`), resolving the absolute VA.
- **Only `.data` (writable)** goes in here — these are state root candidates. `.rdata` constants (floats, strings, RO tables) were excluded (they do not change, no need to be a root).
- Script: `scratchpad/readset2.py`.

## Types
- `ptr`  — QWORD load from `.data` = pointer to an object. **Main root**: the closure must follow the deref (the object and its fields are the real read-set).
- `flag` — `test/cmp/and/or` on the global = decision bit/value (branch). Include the region in the snapshot.
- `dado` — small load/direct vector from `.data` = scalar/vector state read directly. Include the region.

## Reading (root singletons)
Two singletons dominate the read-set:
- **`0x1416f5250`** — read by op50, op159, op211, op151. "Global/world" manager (op50 reaches the container at `[+0xa20]`; the lookup finds the target entity).
- **`0x141707b10`** — behind the getter `0x14073f020` (op210, op55; also appears in op50). Hero/player manager keyed by an id from msg.

Other ptr to follow: `0x1417657d0` (op50, depth 2), `0x141475b90` (op50), `0x141415000`/`0x141672fa0`/`0x14152db90` (op151).

## op50 branch (the case that was not replayable)
The conditional write of op50 (+0xe4=4 vs +0xd4=u16) depends on the **flag `0x1416f5280`**
(`test DWORD [0x1416f5280], 0x40000000`, depth 2) and on fields of the entity found in the
container `0x1416f5250`. With these two in the PRE (flag + container object), the reimpl
now has the branch inputs → op50 becomes deterministic/replayable.

## Caveats
- Depth ≤ 2: state read deeper (e.g. inside the float subfunctions of op50) is not listed; increase the depth if an input is missing.
- The "real" read-set of op50 is the **entity** found by the lookup in the container — it is not a fixed global, it is reached dynamically from `0x1416f5250`. So the solution is for the closure to follow pointers from these roots, not to list fixed addresses.
- op23/op474 fall into the **default case** (0x1405ba5e1 = log stub) — they are not real handlers; they were left out.

# Phase 3b — §Effect: dynamic capture of writes (v2)

Goal: validate byte by byte the EFFECT of each network handler (what the case of
dispatcher F2 writes into game memory), not only the input message. Without this,
the stable trace (v1) only proves input+return; the ~232 "complex" handlers (which mutate
state) cannot be validated.

## Why NOT page-guard / write-watch
- `GetWriteWatch` only works on memory allocated with `MEM_WRITE_WATCH` — the game heap is not.
- Page-guard (`PAGE_GUARD`) + VEH over the live heap is intrusive: per-page faults during
  the whole session, performance risk, race with other threads and possible trigger of
  integrity checks. The PC is the maintainer's work machine → unacceptable risk.

## Adopted mechanism: pointer closure, READ-ONLY
Per sample (up to `efeito_k=16` per opcode), around the original handler call:

1. **Roots**: the msg (`rcx`, `msg_tam`) and the ~10 known singletons (globals that
   hold a state pointer — `singleton_va` from the triage).
2. **Closure (BFS, depth 3)**: scans the regions for 8-byte values that look like a
   pointer to writable COMMIT memory (`VirtualQuery`), and follows up to a ceiling
   (`≤48 regiões`, `≤48 KB` per sample, window `0x100`/object, `0x200`/singleton).
3. **PRE**: photographs each region (via `copia_segura` — never a raw deref).
4. Runs the **original** (the handler writes wherever it wants).
5. **POST**: photographs the SAME regions again; `diff` reveals the changed ones.
6. Emits `Snap{base_ptr, len, pré, pós}` only for the regions that changed.

Safety guarantee: **nothing is written/protected in game memory** — only `VirtualQuery`
and read copies. It cannot corrupt state or crash the game; the worst case (reading
an invalid address) is blocked by `copia_segura`/`VirtualQuery`.

## Noise from other threads
The game is multithreaded: during the window of the original, another thread may write to a
region of the closure → spurious `Snap`. Mitigation in the replay: with `efeito_k` samples per opcode,
we vote for the bytes that change in ALL samples (deterministic effect of the handler) vs those
that change only in some (noise). That is why `efeito_k` matters beyond cost.

## Coverage and limits
- Covers any handler whose effect is reachable from the msg/singletons in ≤3 hops — the
  majority of recv (object derived from an id in the msg, or a known singleton).
- False negative: write to an object outside the closure (unreachable) → `Snap` does not appear.
  Measurable by the known-target cross-checks (see below); if missing, increase the
  depth/roots or add the static target of the opcode.
- `Evento` (case subcalls) is left for v2.1 (hook on the `handler_real` of the trampolines,
  records args[4]+ret) — complements the Snap for return-only handlers.

## Correctness cross-check (proves the closure)
4 opcodes have a statically known write target (triage). The closure `Snap` MUST
contain that target:
- op 159 `recv_EndOfTickMessage` → singleton `0x1401c96b0`, writes `+0x120` (4B)
- op 211 `recv_WorldStatusMessage` → singleton `0x140778500`, writes `+0x40` (4B)
- op 210 `recv_KillCountMessage` → singleton `0x14073f020`, writes `+0x60/+0x64/+0x68`
- op 256 `recv_TimedEventStartedMessage` → singleton `0x140172fc0`, several

If the closure diff matches these offsets, the mechanism is proven; the reimpl of each one
(replay side) then validates post-original vs post-ours byte by byte.

## Limitation discovered (op50, 25/12) — read-set, not just write-set
EFFECT capture (write-set) alone is NOT enough to validate a complex handler. Case op50:
- Data-dependent effect: 12/15 samples write `+0xe4=4`; 3/15 write u16 at `+0xd4`
  (variable value), without touching `+0xe4`. ≥2 data-dependent paths.
- The branch and the values depend on state that the trace does NOT contain: flags read (e.g.
  `test [rax+0x2c],0x400000`, `test [0x1416f5280],0x40000000`), lookup result in a
  container, inputs of float subcalls. This is the handler's **read-set**.
- So one cannot derive the POST from (msg + write-set pre) alone: reproducing it
  would require modeling this state — it becomes rewriting the mechanics, not a verifiable reimpl.

Consequence: a DETERMINISTIC reimpl is only validatable if the capture photographs the INPUTS
that the handler read. Only the FLAT setters (read only the msg) are validatable with the current
write-set — and these almost never fire in gameplay. For the complex ones, two ways out:
  (a) capture the READ-SET (instrument the handler's reads — memory record/replay),
      heavy and intrusive (decide with the maintainer, touches the live PC); or
  (b) full manual decode of the mechanics, handler by handler (real decomp, large).
The direction is the maintainer's decision. The capture+replay tool is proven; the bottleneck is the
stateful nature of the gameplay handlers.

## Format (contract)
`include/d3priv/trace_hdlr.hpp`, header `versao=2`, `efeito_k=16`. Per record:
`HdlrReg` → `msg_tam` bytes (msg pre) → `n_eventos×Evento(48B)` →
`n_snaps×(SnapCab 16B + len pré + len pós)`. The v2 trace records ONLY the samples (compact).

# F3b — Opcode capture trace format (capture ↔ replay contract)

Contract between the **in-game capture** (version.dll/trigger, team side) and the **offline
replay/validation** (tools/*_runner, team side). The capture writes EXACTLY in this layout; the replay reads it,
feeds our reimpl and compares. Little-endian, packed.

## Architecture decisions the format assumes
- **Unit = OPCODE (the whole CASE)**, not "handler vs helper" (ref. docs/F3B-dispatcher.md):
  355 active opcodes; 109 cases are a trampoline to a standalone handler, 232 have inline logic.
  Validating at the opcode level covers both without classifying internal calls.
- **Single capture point:** hook on the **prologue of the dispatcher function F2 = `0x1405b2d90`**
  (standard MSVC prologue; ref. docs/F3B-dispatcher.md, section fixed in a011761). F2 is a normal
  call and RETURNS, so a prologue hook sees entry AND return (natural pre/post), WITHOUT the
  jmp→call trick. It mirrors `msgler_seq_detour`, swapping the target for F2. On entry: `rcx`=pointer to the
  decoded msg, **opcode at `[rcx+4]`** (same layout that seq_capture already knows). One
  record per dispatch (per opcode).
- **Validation by SUBCALL SEQUENCE** (extends the msg_ler track): the reimpl is validated if,
  given the same input msg and the same recorded leaf returns, it reproduces the SAME
  sequence of subcalls with the SAME args, PLUS the same direct write effect (see §Effect).

## Offline shortcut (does NOT use this trace)
Opcodes whose case is a trampoline to a **standalone handler** (function with its own prologue,
callable) can be validated by **pure offline differential** — mmap of the exe, get_singleton stub,
call the original via ms_abi, compare with the reimpl (see tools/handlers_runner.cpp, Phase 1). These
do NOT need in-game capture. The capture/this format focus on the **inline cases** and handlers that
branch on the return value of a leaf (they need the recorded returns).

## Header (once, at the start of the file)
```
char       magic[8];      // "D3HDLR\0\0"
uint32     versao;        // 1
uint32     _reservado;
uint8      sha_exe[32];   // SHA-256 do exe capturado (replay confere se != 0)
uint64     base_imagem;   // 0x140000000 (normalização de VAs)
uint32     janela_snap;   // tamanho fixo (bytes) de cada janela de snapshot de objeto
uint32     _reservado2;
```

## Record (one per fired opcode)
Captured at F2's prologue (`0x1405b2d90`): `rcx` = msg pointer; opcode read from `[rcx+4]`.
```
uint32     opcode;        // de [rcx+4]
uint32     _reservado;
uint64     msg_ptr;       // rcx na entrada = ponteiro da msg (p/ normalizar escritas em [msg_ptr+off])
uint32     msg_tam;       // bytes do snapshot PRÉ da msg que seguem
uint32     n_eventos;     // subcalls externas do case, em ordem
uint32     n_snaps;       // objetos com snapshot pré/pós (ver §Efeito)
int32      ret_final;     // retorno de F2 (eax) no retorno do hook
// seguem, nesta ordem:
//   msg_tam bytes      — snapshot PRÉ da msg (de msg_ptr)
//   n_eventos eventos  — struct Evento
//   n_snaps snaps      — struct Snap
```
(No `handler_va`: with the hook on F2, the target is fixed; the identity of the case is the `opcode`.)

### Evento (one external subcall of the case)
```
uint64     alvo_va;       // VA normalizada do alvo do call
uint64     args[4];       // rcx, rdx, r8, r9 no momento do call
uint64     ret;           // rax no retorno (p/ get_singleton = ponteiro do objeto)
```

## §Effect — pre/post snapshots (v1 PROPOSAL, to be validated with real data)
The DIRECT write effect of the case (e.g. the `mov [base+off],val` of the thin setters) does not appear in the
events. It is captured by pre/post snapshot of the regions the case may write: the msg (`[msg_ptr]`,
post at the end of the record) and each **pointer returned by a subcall** (candidate written object).

```
struct Snap {
  uint64   base_ptr;      // ponteiro real no processo (de um Evento.ret ou msg_ptr)
  uint8    pre[janela_snap];
  uint8    pos[janela_snap];
}
```
The replay: gives the reimpl the `pre` in an arena in place of `base_ptr`, the args and the `ret` of the stubbed
leaves; runs; compares the arena with `pos`. 0-diff in ALL snaps + post msg + event sequence
= opcode validated.

**To be FINALIZED with the first real inline cases** (hence `versao`=1 and `janela_snap` in the
header): (a) window size per object type; (b) whether pointers outside {ret, r12} need
a snapshot (globals written directly) — if so, the capture adds Snaps with the `base_ptr` of the global;
(c) cases that allocate/insert into a collection (may need more than a fixed window). We decide this
when the detour brings the first records of an inline group, not before.

## Status
- Phase 1 (thin standalone): validated by offline shortcut, WITHOUT this trace (commit a903321).
- Phase 2 (inline/stateful cases): uses this format. Header + Record + Evento = stable;
  §Effect to be closed with real data.

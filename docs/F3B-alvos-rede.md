# Phase 3b — targets of the stateful network capture (A1, 24/12/2026)

Executor: team. Data source: `docs/F3B-alvos-rede.csv`.

**Offline** survey (did NOT need the game) to keep the maintainer's capture session short: when he logs in and exercises the states, the DLL already knows what to hook.

## What the CSV is
255 targets, ordered by priority (getters first, then handlers by confidence):
- **17 `OnlineService` state getters** — read a field of `this` (party/social/guild/store/achievements/bnet). **All 17 already ported** in `src/portable/online_svc.cpp`; validation by capture is still missing.
- **238 receive handlers** (`recv_*`) — handle one network message per opcode. Confidence: **122 strong, 32 medium, 84 weak** (`recv_aux_*`).

Columns: `rva, va, nome, tipo_alvo, grupo_estado, assinatura_provavel, confianca, opcode, classe_msg, portado, obs`.

`grupo_estado` = game activity that exercises the target (trade, guild, group/party, friends/social, store/currency, quest/rift, items, world/scene, player/hero, chat, achievements…), derived from the message name/class. `generico/blob` (72) and `generico/controle` (40) are generic containers (GenericBlob/ANN/Int/SNO) that serve several opcodes — less specific.

## Address confirmation (checked on OUR exe, objdump + capstone)
The blizzless-extended addresses **mixed RVA/VA and were not reliable**. Check on `D3_280_x64.exe` (SHA 753d5f79…), prologue/shape matching:
- `GetMessageInfo` (opcode→type table) VA **0x1408a6e00**: `xor eax,eax; dec ecx; mov [rdx],rax; mov [r8],eax; cmp ecx,0x22f; ja…` ✓ (opcodes 1..0x230).
- Recv dispatcher `FUN_1405b2d90` @0x1405b2ddc: `mov eax,[r12+4]; add eax,-2; cmp eax,0x22d; ja 0x1405ba5e1; cdqe; lea rsi,[jump-table 0x1405ba910]` ✓ (range 2..0x22f).
- Send `0x1404a33d0`: `mov [rdx+4],ecx; mov rcx,rdx; mov [rdx],r8w; mov [rdx+2],r9b; jmp 0x1404e53a0` ✓.
- Samples checked: handler op5 `0x140253970` (valid prologue), getter `0x1402551a0` = `mov eax,[rcx+0x958]; ret` ✓.

The RVAs per handler come from the **jump table read from the exe itself** by capstone (`tools/f1_m3b_mensagens.py`), rebuilt on every generation — confirmation by construction.

## Two corrections to the roadmap (real state of the working tree)
1. **The "7 missing OnlineService getters" (roadmap A1) are ALL already ported** in `online_svc.cpp`:
   `0x693640`→`os_groups_campo_688`, `0x7ee8a0`→`os_achievements_campo_d0`, `0x4a2b10`→`os_client_campo_164_eq0`,
   `0x56fe10`→`os_service_campo_c68`, `0x51e660`→`os_social_campo_b0_3dw_ne0`, `0x616100`→`os_party_ptr_a40`, `0x63a1c0`→`os_social_ptr_568`.
   Only **validation by capture** is missing (the `ptr_*` pointers are trivial: `lea rax,[rcx+off]; ret`).
2. **The network engine (serialization) is already 0-diff** (`docs/F3b-rede-motor.md`, 24/12): `msg_ler` (161.668 calls) and `msg_gravar` (2.074 calls) validated against a real session of the maintainer. REDE-MOTOR is closed — the next leap is the STATE (handlers + getters of this CSV), not the engine.

## B1 capture plan (order) — endorsed by the team (24/12)
The capture session needs the maintainer (game running). Order by value:
1. **OnlineService getters (17)** — exercise: open a group, join a guild, friends list, store, achievements. Pipeline already proven (obj_capture → replay_runner).
2. **Strong handlers (122)** — each opcode received in a real scenario, by state group. Highest value first: group/party (12), store/currency (9), quest/rift (9), items (5), trade (1), guild (1), friends (2); then world/scene and player/hero.
3. **Last:** `recv_aux_*` (weak, 84) and `generico/blob` (72) — generic containers, lowest value per capture.

Hard rule: do NOT start B1 without the maintainer present and authorizing; neither log into the game nor touch his PC on your own.

## Regeneration
```sh
python3 tools/f1_m3b_mensagens.py   # regenera work/m3b-*.csv (gitignored, intermediarios)
python3 tools/f3b_alvos_rede.py     # consolida docs/F3B-alvos-rede.csv
```

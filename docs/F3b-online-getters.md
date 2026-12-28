# OnlineService:: scalar getters — batch 1 (network-services front)

## Done: 5
All confirmed in static analysis (pseudocode + instructions).

| RVA (VA) | Function (`d3priv::`) | Offset | Width | Original |
|---|---|---|---|---|
| 0x2551a0 (0x1402551a0) | os_party_campo_958 | 0x958 | 4 | MOV EAX,[RCX+0x958] |
| 0x573040 (0x140573040) | os_service_campo_438 | 0x438 | 4 | MOV EAX,[RCX+0x438] |
| 0x61fa60 (0x14061fa60) | os_party_campo_7f8 | 0x7f8 | 4 | MOV EAX,[RCX+0x7f8] |
| 0x693640 (0x140693640) | os_groups_campo_688 | 0x688 | 4 | MOV EAX,[RCX+0x688] |
| 0x7ee8a0 (0x1407ee8a0) | os_achievements_campo_d0 | 0xd0 | 1 | MOVZX EAX,byte [RCX+0xd0] |

## Skipped: scalars with computation (confirmed on the bridge)
Briefing rule: anything beyond "reads and returns" = skip. They are trivial and can go into the next batch, if approved.

| VA | Class | Pseudocode |
|---|---|---|
| 0x1404a2b10 | ClientService | `*(int*)(this+0x164) == 0` (SETZ AL) |
| 0x14061ef40 | BnetParty | `*(qword*)(this+0x9e0) != 0` |
| 0x14061ef80 | BnetParty | `*(qword*)(this+0x9f8) != 0` |
| 0x14061fa50 | BnetParty | `*(qword*)(this+0xa08) != 0` |
| 0x1406201f0 | BnetParty | `*(qword*)(this+0xa00) != 0` |

Note: the CSV says `int`; they are `bool` (AL only). The four BnetParty ones do `XOR EAX,EAX` first.
In 0x1404a2b10 the high bits of RAX are undefined: compare only 1 byte.

## Skipped: return a pointer (for later)
- 0x14056fe10 BnetService: qword [this+0xc68]
- 0x140616100 BnetParty: this+0xa40
- 0x14063a1c0 BnetSocial: this+0x568
- 0x1406b2fc0 BnetStore: this+0x2f0
- 0x140653a30 BnetGames: this+0x458 conditional on byte [this+0x4a0]
- 0x140616950 BnetParty: copies 12 bytes to `out` and returns it
- 0x1407ee1e0 CachingAchievementsInterface: hashmap lookup
- 0x1406b0eb0 BnetStore: hashmap search

## Skipped: non-trivial (per the CSV, not rechecked on the bridge)
- Compares an argument, not a field of this: 0x1405ede30
- Compares with a global: 0x1405fe5f0, 0x140573180
- 2nd indirection or chain: 0x1405fe5d0, 0x14061ef20, 0x14056fc40, 0x14061e9b0, 0x14062d6f0
- Call, Id comparison, search, loop or hash: 0x14051e660, 0x14061fa70, 0x14061fa90, 0x14069d5f0,
  0x1406556a0, 0x140677430, 0x14061fd60, 0x14063a760, 0x14061fca0, 0x1405dd110, 0x1405eda00,
  0x14069d650, 0x14061ef90, 0x1405731d0, 0x14063a7a0, 0x140618a20, 0x1405dcaa0, 0x140658450

## Verification
- `cmake -S . -B bld3b >/dev/null && cmake --build bld3b --target replay_runner`: compiles.
- Synthetic trace (outside the repo): correct = "0 diferencas (5 registros)", rc=0; with an altered return
  = 5 differences, rc=1. This tests only the fit of the adapters, it does **not** validate against the game.

## Pending
- Real validation depends on the object capturer. The blob of arg 0 (this) needs to cover offset+width
  (minimum 0x95c for the largest), otherwise the adapter reports "blob de this ausente ou curto".

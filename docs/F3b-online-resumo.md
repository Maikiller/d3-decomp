# Classification of the 222 small `OnlineService::` candidates

- **pure: 44**
- **state: 106** (of these, 42 are deleting destructors)
- **uncertain: 72**
- total: 222; bridge failures: 0

## Criterion applied

- `estado`: mutation, allocation/release, callback, operation dispatch or clock.
- `incerta`: looks like a query, but depends on a vcall, temporary with possible allocation, mutable global/singleton or unopened callee. Does not go into track 3a without extra analysis.
- Class based on static reading (assembly of the 222; callees opened only when they decided the class). Nothing was validated by execution.
- `this_ignorado`: rcx is not read (or is only overwritten). Signatures with `?` are guesses.

## 15 simplest pure ones

| address | bytes | C++ class | signature | what it does |
|---|---|---|---|---|
| 0x1402551a0 | 7 | BnetParty | `uint32 __fastcall(this*)` | getter: reads [this+0x958] |
| 0x140573040 | 7 | BnetService | `uint32 __fastcall(this*)` | getter: reads [this+0x438] |
| 0x14061fa60 | 7 | BnetParty | `uint32 __fastcall(this*)` | getter: reads [this+0x7f8] |
| 0x140693640 | 7 | BnetGroups | `uint32 __fastcall(this*)` | getter: reads [this+0x688] |
| 0x14056fe10 | 8 | BnetService | `void* __fastcall(this*)` | getter: reads qword [this+0xc68] |
| 0x140616100 | 8 | BnetParty | `void* __fastcall(this*)` | returns address this+0xa40 |
| 0x14063a1c0 | 8 | BnetSocial | `void* __fastcall(this*)` | returns address this+0x568 |
| 0x1406b2fc0 | 8 | BnetStore | `void* __fastcall(this*)` | returns address this+0x2f0 |
| 0x1407ee8a0 | 8 | Achievements | `uint8 __fastcall(this*)` | getter: reads byte [this+0xd0] |
| 0x1405ede30 | 10 | BnetChat | `bool __fastcall(this_ignorado, const obj* rdx)` | compares [rdx+8]==2 |
| 0x1404a2b10 | 11 | ClientService | `bool __fastcall(this*)` | [this+0x164]==0 |
| 0x14061ef40 | 13 | BnetParty | `int __fastcall(this*)` | [this+0x9e0]!=NULL |
| 0x14061ef80 | 13 | BnetParty | `int __fastcall(this*)` | [this+0x9f8]!=NULL |
| 0x14061fa50 | 13 | BnetParty | `int __fastcall(this*)` | [this+0xa08]!=NULL |
| 0x1406201f0 | 13 | BnetParty | `int __fastcall(this*)` | [this+0xa00]!=NULL |

## Recurring patterns

- **42 deleting destructors** of 52–100 bytes, almost all with the same template (`dtor(this); if (flags&1) delete(this,sizeof)` via 0x140175470). The `sizeof` of each class is in the CSV's reason — useful for the structs.
- **`JMP` thunks** (5–15 bytes): the smallest of the CSV are almost never pure; the class is that of the target.
- **BnetParty**: 3 pointer slots at `this+0x9f8/0xa00/0xa08` (plus `0x9e0`); several getters/predicates over them. IDs at `this+0x7dc` (16 bytes) and `this+0x7ec` (12 bytes).
- **Reusable pure helpers**: 0x1406e81b0 (128-bit equal), 0x1406e81e0 (96-bit equal), 0x1406e9e10 / 0x1406e9e30 (zeroed Id), 0x1404a1170 (predicate over `obj+0x150`), 0x1404a0290 / 0x1404a01a0 (id with default), 0x1403e3d70 and 0x140214e90 (hashmap/hashset search), 0x140175420 (FNV).
- **Inline hash** with multipliers `0xff51afd7ed558ccd` / `0xc4ceb9fe1a85ec53` (finalizer of 64-bit MurmurHash3) in several lookups.
- **Singleton** 0x1405db520 (`[0x141672fa0]+0x20`): whatever goes through it cannot be validated by pointer only.
- Reasons of the uncertain ones by marker: `vcall` 30, `temp+global` 11, `vcall+global` 5, `vcall+temp` 4, `temp+callee` 3, `callee` 2, `alloc?` 2, `global` 2, `temp` 2, `callee+temp` 2, `callback` 1, `global+vcall indireta` 1, `alloc temp` 1, `relógio` 1, `alloc temp+vcall` 1, `vcall+relógio` 1, `temp+alloc` 1, `alloc` 1, `callee+global` 1.

## Risks for track 3a

- Globals 0x14107a158, 0x14107a14c (default ids) and 0x1416f2ac8 were treated as constants; there are many xrefs and I did not check whether any writes. Confirm before validating offline.
- Pure ones with hashmap/chained pointers require a snapshot of the object graph, not only of the bytes of `this`.
- 0x1407ee1e0 does a fatal assert if the key does not exist: validate only with present keys.
- 0x1405dd110 uses the global stack cookie (0x141415000) and ignores rcx; the output is deterministic.

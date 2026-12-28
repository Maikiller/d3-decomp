# Phase 2 pilot: file reading scope (D3 2.8.0 x64)

Analysis only, nothing decompiled to source. Tool: static analysis (Ghidra 12.1.4, sha256 `753d5f79…`).
**[PROOF]** = read in the pseudocode, bytes or strings by REA. **[ASSUMPTION]** = my inference.

## Summary

- The file reader is **reflective**: the struct comes ready in the blob and the type descriptor only converts `SerializeData {offset,size}` into pointers (vtable slot `+0xf0`). There is no `Parse<Formato>` per format.
- The "purest" code of the `dados-serializacao` group (bit-packed decoder, "outside of MinMax bounds") is **network, not file**.
- Proposed batch 1: **26 functions** (20 pure, 6 not) of the fixup. Only **about 11 have real logic**; the rest are getters and predicates of 3 to 22 bytes. The target of "20–40 pure functions with substance" does not exist in the file path.

## Entry points found

| # | Function | What it does | Class |
|---|---|---|---|
| E1 | `0x1406feae0` | Asset load: gets the descriptor by the group id (`0x1408c70f0`), copies the struct from the file (`0x1406ded30`) and calls `+0xf0` | [PROOF]. Static (I/O) |
| E2 | `0x1406fec70` | In-memory variant: builds `ctx={0, base, size, cb, lista}` and calls `+0xf0` | [PROOF] |
| E3 | `0x1406fa2c0` | Struct `+0xf0`: walks the fields and recurses | [PROOF] |
| E4 | `0x14071c550`, `0x140782200`, `0x1407d6510` | Loaders of `LevelAreaServerData`, `GlobalServerData`, `WorldServerData` (names read in the descriptor). They call E1 and then open a `.svr` (`0x1406fed40`) | [PROOF]. Static |
| E5 | `0x1406f7e30` (slot `+0x108`) and `0x1408a6200` | Bit decoder. `0x1408a6200` uses `XDecoder` and logs "incoming network packet" | [PROOF]. **Network** |

Other direct callers of E1: `0x1401b3440`, `0x1401b7920`, `0x140567860` (specific post-load). [PROOF]

`.gam`: that string is not in the exe (search `\.gam`). "GameBalance" exists as a group name. That the `.gam` tables go through E1 is an **[ASSUMPTION]**: I did not trace the GameBalance loader. `ReadSerializedData<T>(recordSize)`, cited in memory, belongs to the C# server (blizzless port), not to this exe. [ASSUMPTION]

## TypeDescriptor vtable (51 classes, 40 slots, 501 distinct functions, 492 in `dados-serializacao`)

| slot | role | evidence |
|---|---|---|
| `+0x10` | type size | [PROOF] constants |
| `+0x60` / `+0x68` | "needs step X?" (`+0x68` guards the fixup) | [PROOF] |
| `+0x78` | computes the type flags (`0x140188e10`) | [PROOF] |
| `+0xf0` | **load fixup** (offset→pointer) | [PROOF] |
| `+0xf8` | free | [PROOF] in the variable array |
| `+0xe8`, `+0xd0` | write the struct into a buffer (save/cook) | [ASSUMPTION], read in the pseudocode |
| `+0x100` / `+0x108` / `+0x110` | encode bits / decode bits / fill randomly | [PROOF] |
| `+0x90`, `+0x98`, `+0xa0`, `+0xa8`, `+0xb8`–`+0xe0` | traversals, text, copy, init | [ASSUMPTION] partial; not classified one by one |

## Fixup subtree

```
0x1406feae0 (E/S) ─ 0x1406ded30 (lê) ─ +0xf0 do tipo raiz
 0x1406fa2c0 struct ─┬ 0x1406fa3d0 array fixo ─ +0xf0 elemento
                     ├ 0x1406fa490 opcional   ─ +0xf0 elemento
                     ├ 0x1406fa4f0 array variável/cstring ─ 0x140733a40 ─ (memcpy | aloca | lê)
                     ├ 0x1406fa7e0 variante
                     ├ 0x1407315a0 fórmula ─ 0x1408cdfd0 (bytecode BBE)
                     ├ 0x1407331d0 string+fórmula ─ 0x1407339c0
                     ├ 0x1407329d0 tagmap (hash, aloca)
                     └ 0x140113190 nada (40 tipos)
```

The calls are **virtual**. `work/chamadas.tsv` and `procedure_callers` do not show them (`0x1406fa2c0` has 0 direct callers). The tree was built from the RTTI vtable.

## Pure × static (what was read and classified)

| Set | Pure | Static/conditional |
|---|---|---|
| Batch 1 (26 rows) | 20 | 6: `6fa2c0`, `6fa4f0`, `733a40`, `181d80`, `185200`, `181c10` |
| Fixup left for later | 0 | `07315a0`, `07331d0`, `07329d0`, `188e10` |
| Load and loaders (E1, E2, E4) | 0 | 5 |

"Pure" applies to the function **body**. `6fa3d0`, `6fa490` and `6fa7e0` make virtual calls that may reach the conditional ones.
The 867 of the group were **not** classified one by one.

The 6 non-pure ones become **deterministic** if the runner fixes: `ctx+0x00=0` (zero-copy), `ctx+0x20=0` (no hash), `0x14146f1c8/1cc/dce0=0` and descriptor flags already computed. With that `0x140733a40` is just `return base+offset`, without bounds checking. [PROOF]

## Why this batch is cohesive and checkable

- It is a complete path: blob + descriptor → struct with pointers, for struct, fixed array, variable array, cstring, optional, variant and scalars.
- Check: copy the blob into two arenas **at the same base address** (the written pointers are absolute), run original × ours and compare byte by byte.
- Dependencies: closed, except CRT and the branches that the configuration above does not execute (allocation, I/O, hash) and `0x140188e10` (stays original).

### Risks for the runner (decide before decompiling)

1. **Descriptors are built at runtime.** In the image, the field table (`desc+0x18`) is zero; initializers such as `0x14005af40` fill it. [PROOF] The runner needs **(a)** to run these initializers, or **(b)** to fabricate synthetic descriptors pointing to the original vtables (`0x140fce978` etc.). I recommend (b): fields `0x08` type, `0x10` offset, `0x30` flags, `0x38` element, `0x44` count, `0x40` SerializeData position, `0x60/0x78` variant. That (b) is enough is an [ASSUMPTION].
2. **3- and 6-byte functions** do not accept a 5-byte `jmp` with slack and are shared among classes (ICF). In the DLL, keep the originals; the real swap is the ~11 with logic.
3. **Hooks:** the known pitfall of volatile registers (cross-function optimization) applies here; use an ASM thunk.
4. The sizes in `lote1.csv` come from REA's `procedure_info`.

## Alternative (if the goal is to exercise the template, not "file")

The bit decoder is purer and more substantial: `0x140189ca0` (reads N bits), `0x140189d40`, `0x140189c80`, `0x140189bc0` (half→float), `0x140189db0` (string), `0x140188b80` (int with MinMax), `0x1401889a0` (float) and the slot `+0x108` family (28 distinct functions). Input and output are bytes→struct.
Caveats: it is **network protocol**; `189ca0`/`189d40` have a virtual refill in the stream; there is a log via `0x140170df0` on error. **Changing the pilot target is the orchestrator/maintainer's decision**; I did not build a `lote1.csv` for it.

## Following batches

- **L2:** formula, string+formula and tagmap (`07315a0`, `0x1408cdfd0`, `07331d0`, `0x1407339c0`, `07329d0`) and the flags computation (`0x140188e10` + slots `+0x128`/`+0x138`).
- **L3:** complete load (`6feae0`, `6fec70`, `6ded30`) and post-loads/`.svr` loaders. Needs the game.
- **L4:** bit decoder/encoder (network).
- **L5:** `arquivos-patch` (118). I only looked at the names in the CSV (V2Patch, LegacyPatch, PatchOnDemand, Version::*): they look like update/installation [ASSUMPTION]. The `tact*`/CASC readers seen in RTTI are library.

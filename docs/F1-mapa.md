# Phase 1: the library map (2nd pass)

22/12/2026. Sources: REA (static analysis), the RTTI of `Diablo III64.exe` 2.8.0 x64 and the Ghidra catalog.
Redo: `python3 -I tools/f1_mapa.py` (seconds with the cache in `work/`; `--refresh` queries REA again).

## Result

| Group | Confirmed (functions / bytes) | Hypothesis (functions / bytes) |
|---|---:|---:|
| generated (protobuf messages) | 8.313 / 2.251.971 | 3.042 / 400.339 |
| library | 1.763 / 612.199 | 3.128 / 862.567 |
| shared | 63 / 2.970 | 222 / 24.113 |
| game | 4 / 1.556 | 1.767 / 262.888 |
| unknown | | 41.378 / 10.965.652 |

Total: 59.680 functions, 15.384.255 bytes.

- **27% of the bytes (4,15 MB, 16.531 functions) are not code to decompile by hand**: 2,87 MB confirmed and 1,29 MB by hypothesis.
- **71% remains "unknown".** It is not all game: it includes the Microsoft runtime and C libraries, which leave neither RTTI nor a path.
- **The game has almost no direct proof.** 1.767 functions are in classes without a namespace (`GFXD3D11`, `CActorMovement`,
  `UIDialogBox`): the name suggests the game, but does not prove it.

## How each group is proven

1. `.c/.cpp/.cc` file path cited by the function. Headers do not count.
2. Text exclusive to the library (curl, zlib, CASC).
3. RTTI: 1.796 vtables. The class namespace tells the library.
4. **Inheritance in RTTI:** whatever inherits from `google::protobuf::Message` or `MessageLite` was generated from a `.proto`,
   whatever the namespace.
5. Hypothesis: function called only by an already known group (direct call graph), or name prefix (`tact`, `cas`, `dm`).

**Error fixed in review:** the first version of this pass treated the `D3` namespace as proof of game and counted 2.704
confirmed functions. By inheritance, 2.700 of them are only protobuf messages, that is, generated code.

## Measured error

Hiding half of the confirmed functions and propagating from the rest:

| Library | Hidden | Right | Wrong | Not reached |
|---|---:|---:|---:|---:|
| FMOD | 116 | 19 | 0 | 97 |
| protobuf | 221 | 29 | 0 | 192 |

It made no mistakes, but reaches only about 15%, because the graph has no calls by pointer or by vtable. The measurement holds for these two
libraries; the name-prefix hypotheses were not measured.

## The hypothesis "up to 0x140722400 is only game" fell

There are 886 confirmed library or generated functions in that range (637 are D3 protos), plus 751 by hypothesis. Even so, it is
where the game concentrates: of the 24.413 functions there, 22.733 are "game" or "unknown". The address serves to prioritize, not to classify.

## What is missing

- Indirect calls (vtable and pointer) in the graph.
- Signatures of the Microsoft runtime, zlib and curl.
- Group the game code by part (camera, graphics, interface, files), for the Phase 3 order.

## Files

- `mapa/funcoes.csv`: endereco, tamanho, grupo, nome, evidencia, confianca.
- `mapa/classes.csv`: classe, vtable, n_virtuais, grupo, rotulo, confianca.

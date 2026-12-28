# P3: real orphans grouped by subsystem

Everything here is a grouping **hypothesis**. Per-function list: `work/cat/orfaos-agrupados.csv`.

## How many there are

4.163 orphans minus the exclusions = **1385 real orphans** (415966 bytes).

| Excluded | Count | Degree |
|---|---:|---|
| unwind funclets (list `work/ref/func-eh4.txt`) | 2291 | proof (FH4 table) |
| NVAPI stubs (ID in `ecx` + cache via `0x14185e458`) | 446 | pattern checked on all 446, distinct IDs; that it is `nvapi64.lib` is an assumption |
| continuations (only `jcc` target of another function) | 40 | strong |
| stub <=32 B without reference | 1 | proof |

Link that keeps each one in the list:

| Link | Count |
|---|---:|
| thunk target | 663 |
| funclet target (destructor) | 407 |
| tail-call/call | 192 |
| only loose/orphan block (undetermined) | 94 |
| no reference (undetermined) | 28 |
| lea | 1 |

The two "undetermined" rows (122) may be dead code; without them the core is 1263.
The previous analysis estimated ~1.293 + ~126 undetermined and counted 412 NVAPI stubs without reference; here the stubs with a reference only from a loose block also came out.

## Game or library

| Type | Count | Reading |
|---|---:|---|
| game (named group) | 473 | goes into Phase 3 in the group |
| undefined below 0x140722400 | 323 | probably game, only by the range (F1-mapa hypothesis) |
| undefined / utility above that | 72 | cannot tell |
| library (`lib:*`) | 471 | do not decompile; use the library |
| generated (`gerado:*`) | 46 | regenerate from the .proto, do not decompile |

Game candidates: **796**. Library + generated: **517**.

## Distribution by group

| Group | Functions | Bytes | high | medium | low |
|---|---:|---:|---:|---:|---:|
| indefinido | 389 | 108591 | 0 | 0 | 0 |
| lib:bgs-sdk | 287 | 57366 | 2 | 211 | 74 |
| rede-online | 279 | 87846 | 17 | 233 | 29 |
| interface-ui | 130 | 51848 | 2 | 46 | 82 |
| lib:CASC | 55 | 9133 | 2 | 35 | 18 |
| lib:FMOD | 48 | 42791 | 0 | 43 | 5 |
| gerado:bgs-sdk | 38 | 18028 | 0 | 10 | 28 |
| lib:Blizzard | 34 | 3661 | 2 | 19 | 13 |
| dados-serializacao | 18 | 2260 | 0 | 1 | 17 |
| lib:protobuf | 14 | 2942 | 1 | 6 | 7 |
| arquivos-patch | 13 | 3721 | 0 | 5 | 8 |
| render-d3d | 13 | 2282 | 0 | 6 | 7 |
| gerado:protos do D3 | 8 | 15076 | 0 | 1 | 7 |
| itens-inventario | 6 | 2778 | 0 | 2 | 4 |
| lib:7-zip | 6 | 221 | 0 | 4 | 2 |
| lib:CRT (MS) | 6 | 3236 | 0 | 2 | 4 |
| mundo-mapas | 6 | 785 | 2 | 0 | 4 |
| utilitarios-comuns | 6 | 351 | 0 | 0 | 6 |
| lib:cross-ssl (bgs) | 5 | 261 | 0 | 5 | 0 |
| lib:curl | 5 | 736 | 0 | 3 | 2 |
| movimento-fisica | 5 | 879 | 0 | 0 | 5 |
| lib:ATL (MS) | 3 | 192 | 0 | 1 | 2 |
| lib:MPQ (Blizzard) | 3 | 189 | 0 | 0 | 3 |
| sistema-memoria | 3 | 52 | 1 | 0 | 2 |
| lib:ICU | 1 | 82 | 0 | 0 | 1 |
| lib:PCRE | 1 | 350 | 0 | 1 | 0 |
| lib:blz | 1 | 69 | 0 | 0 | 1 |
| lib:runtime C++ (MS) | 1 | 5 | 0 | 0 | 1 |
| lib:thunk KERNEL32 | 1 | 235 | 0 | 0 | 1 |

## By address range

| Range | Orphans | Largest groups |
|---|---:|---|
| 0x140100000-0x1401fffff | 83 | indefinido 27, lib:Blizzard 16, dados-serializacao 7, interface-ui 7 |
| 0x140200000-0x1402fffff | 144 | indefinido 58, interface-ui 44, rede-online 37, dados-serializacao 2 |
| 0x140300000-0x1403fffff | 86 | indefinido 50, interface-ui 18, rede-online 10, mundo-mapas 3 |
| 0x140400000-0x1404fffff | 120 | indefinido 48, interface-ui 36, rede-online 26, render-d3d 4 |
| 0x140500000-0x1405fffff | 155 | rede-online 68, indefinido 40, interface-ui 23, render-d3d 4 |
| 0x140600000-0x1406fffff | 245 | rede-online 132, indefinido 95, gerado:bgs-sdk 7, arquivos-patch 3 |
| 0x140700000-0x1407fffff | 22 | indefinido 15, dados-serializacao 3, rede-online 2, mundo-mapas 1 |
| 0x140800000-0x1408fffff | 31 | indefinido 12, gerado:bgs-sdk 10, lib:bgs-sdk 3, mundo-mapas 2 |
| 0x140900000-0x1409fffff | 36 | lib:bgs-sdk 30, lib:cross-ssl (bgs) 5, rede-online 1 |
| 0x140a00000-0x140afffff | 41 | lib:Blizzard 16, gerado:bgs-sdk 9, indefinido 8, lib:protobuf 7 |
| 0x140b00000-0x140bfffff | 115 | lib:bgs-sdk 69, lib:CASC 39, lib:protobuf 5, indefinido 1 |
| 0x140c00000-0x140cfffff | 53 | lib:FMOD 30, lib:CASC 14, lib:curl 4, lib:CRT (MS) 2 |
| 0x140d00000-0x140dfffff | 111 | lib:bgs-sdk 57, indefinido 30, lib:FMOD 16, gerado:bgs-sdk 4 |
| 0x140e00000-0x140efffff | 121 | lib:bgs-sdk 103, gerado:bgs-sdk 7, arquivos-patch 4, indefinido 4 |
| 0x140f00000-0x140fc0fff | 22 | lib:bgs-sdk 21, indefinido 1 |

## Largest blocks

Sequence of neighboring orphans of the same group (gap up to 0x1000, no orphan of another group in between).

| Start | End | Orphans | Group |
|---|---|---:|---|
| 0x140b30890 | 0x140b31d20 | 30 | lib:bgs-sdk |
| 0x140e00390 | 0x140e00fa0 | 20 | lib:bgs-sdk |
| 0x140e1b660 | 0x140e1c5a0 | 18 | lib:bgs-sdk |
| 0x140b59410 | 0x140b5b580 | 17 | lib:bgs-sdk |
| 0x140f3d8d0 | 0x140f416a0 | 15 | lib:bgs-sdk |
| 0x1405e1de0 | 0x1405e25f0 | 12 | rede-online |
| 0x14090f280 | 0x140910ad0 | 11 | lib:bgs-sdk |
| 0x140df85a0 | 0x140dfa4c0 | 11 | lib:bgs-sdk |
| 0x140de3d50 | 0x140de48b0 | 9 | lib:bgs-sdk |
| 0x140e27dc0 | 0x140e29410 | 9 | lib:bgs-sdk |
| 0x14011a850 | 0x14011c270 | 8 | indefinido |
| 0x1402282c0 | 0x140228710 | 8 | interface-ui |
| 0x1406a3a40 | 0x1406a6db0 | 8 | rede-online |
| 0x140e166e0 | 0x140e17bf0 | 8 | lib:bgs-sdk |
| 0x14012e660 | 0x14012e810 | 7 | lib:Blizzard |
| 0x1402a1c50 | 0x1402a2a80 | 7 | interface-ui |
| 0x14051da50 | 0x14051dca0 | 7 | rede-online |
| 0x1405e27d0 | 0x1405e2890 | 7 | rede-online |
| 0x1406436e0 | 0x140644150 | 7 | rede-online |
| 0x140ce5260 | 0x140ce7ed0 | 7 | lib:FMOD |
| 0x140dc4cd0 | 0x140dc5750 | 7 | indefinido |
| 0x140e02520 | 0x140e02660 | 7 | lib:bgs-sdk |
| 0x14011e770 | 0x14011fae0 | 6 | indefinido |
| 0x1403414e0 | 0x1403429c0 | 6 | indefinido |
| 0x140602d80 | 0x140603ac0 | 6 | indefinido |

## Method and weight of evidence

Vote per function (largest sum wins; tie = undefined):

- **rtti** (5): the orphan loads a class vtable. The reference is proof; the group comes from the rules of `tools/f1_grupos.py`.
- **str** (3): own string with a specific term. Short list of terms, chosen by hand.
- **ref** (3): group of whoever references it (tail call, parent function of the funclet via FH4, whoever loads the thunk); requires 60% agreement. The reference is static proof; inheriting the group is an assumption.
- **call** (2) / **glob** (1,5): group of the callees and of the `.data` globals used by a single group. CRT/ATL/kernel32 do not vote; below 0x140722400 no library votes by call (the game calls libs).
- **neighbors** (1): labeled functions on both sides up to 0x4000. The weakest signal.
- Starting labels: `docs/data/f1-m4-grupos-jogo.csv` and library/generated from `mapa/funcoes-v1.csv`; an orphan with high/medium confidence becomes a source for others (2 extra passes).

Confidence: high = has rtti of the group; medium = sum >= 3; low = the rest. **There is no measured hit rate.**

## Calibration (31 pseudocodes, static analysis)

Reading of an earlier version of the rules, which led to two corrections:

- `blz` stream vtable (inline log) marked network/UI code as `lib:blz`: it no longer counts;
- a call to a library function pulled game code into the lib (e.g. `0x1402eb550` as CASC): restricted.

Terms seen in the sample were also added (`Error_Party_*`, `>>> Bnet...`, `sUI...`). The sample was used to tune, so it does not serve as a measure of accuracy; the final rules were not re-sampled.

About 120 `rede-online` functions come from `Error_Party/Group/Clan_*` and `>>> Bnet...` strings: they are online service callbacks that show an error on screen and can be read together with `interface-ui`.

## Caveats

- A static reference does not prove that the function runs; many destructors only run on an exception path.
- The group of an instantiated template (container, smart pointer) reflects who uses it, not the owner of the code.
- Source `lib:*` labels in `funcoes-v1.csv` were already hypotheses; an error in them propagates.
- The reference search is by byte pattern (`call`/`jmp`/`lea` rel32), may have false positives.

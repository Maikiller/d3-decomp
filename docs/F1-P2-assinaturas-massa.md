# P2: mass signatures over the "nao sei" (D3 2.8.0 x64)

## Result
- Before: **37.565** "nao sei" (mapa/funcoes-v1.csv). **1685** left (551 high, 1134 medium). **35880** remain.
- Output: `work/cat/assinaturas-massa.csv`. It only contains functions that are "nao sei" today (checked by script).

| library | high | medium | total |
|---|--:|--:|--:|
| CASC | 183 | 377 | 560 |
| bgs-sdk | 47 | 164 | 211 |
| FreeType | 51 | 153 | 204 |
| curl | 52 | 138 | 190 |
| protobuf | 26 | 139 | 165 |
| Domino | 21 | 141 | 162 |
| FMOD | 69 | 3 | 72 |
| bnl::checkout (Blizzard) | 59 | 7 | 66 |
| telemetry (SDK) | 22 | 3 | 25 |
| Blizzard | 13 | 0 | 13 |
| XML (expat?) | 0 | 9 | 9 |
| bc (Blizzard) | 4 | 0 | 4 |
| PCRE | 2 | 0 | 2 |
| libvorbis | 1 | 0 | 1 |
| thunk CRYPT32 | 1 | 0 | 1 |
| **total** | **551** | **1134** | **1685** |

By rule: string in the function itself 559 (550 high; 9 medium, all from the XML parser); neighborhood 1125 (medium); import thunk 1 (high).

## CRT, STL, ICU and ATL: almost nothing came out
- **CRT:** `__chkstk`, `__security_check_cookie` and `__GSHandlerCheck` were found by bytes, but v1 already classifies them.
- **STL:** I found no container error message (`vector<T> too long` and the like) nor MSVCP thunk among the "nao sei".
- **ICU:** it is a DLL (icuuc57/icuin57). Calling ICU does not make the function ICU code, so I did not mark it.
- **ATL:** no new direct proof.
- The gain came from the static libs with their own text (CASC/TACT, bgs-sdk, FreeType, curl, protobuf, Domino, FMOD, bnl::checkout).

## Method
- **High:** the function references a string of the library, inside its address range. The regex per range is in `work/cat/p2_massa.py`.
- **Medium, neighborhood:** a single step, without graph propagation. The function is between two anchors of the same lib (string or v1 "confirmado"), with a gap of up to 16 and no other label in between.
- The bytes came from static analysis; disassembly was done with capstone over the `ghidra-v2.txt` catalog of the main repository.

## Expected precision
| measure (gap 16) | hit rate | what it is worth |
|---|---|---|
| holdout (half of the anchors hidden) | 541/545 (99%) | optimistic: measures only contiguity between anchors |
| neighborhood against v1 labels not used as anchor | 1810/1901 (95%) | the v1 labels are also hypotheses |

- Of the 91 disagreements, at least 31 are naming (v1 "bgs-sdk" × here "bnl::checkout"). Others come from unnamed v1 ranges or "Blizzard" inside the protobuf/telemetry block.
- **Assumption, not measured:** high ≥ 97%; medium 90% to 95%.
- I checked 30 medium ones by looking at callers, calls and strings, without reading pseudocode. I saw no clear contradiction, but several have no direct link to the lib.

## Risks and assumptions
- **Lib names** come from my knowledge of the strings; I did not compare byte by byte with reference binaries.
- **"XML (expat?)"** (9, medium): the XML parser is proven by the string; being expat is an assumption.
- **"telemetry (SDK)" and "bnl::checkout"** are descriptive labels; the canonical name is still to be decided.
- **0x140ed88e0** (bgs-sdk, medium, 1.705 B) has only a `blz` header as text: treat as weak.

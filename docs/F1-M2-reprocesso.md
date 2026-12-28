# M2: reprocessing of the bad groups (D3 2.8.0 x64)

Input: `docs/data/f1-m2-assinaturas-runtime.csv`. Output: `work/cat/m2-corrigido.csv` (same columns, same 5.555 rows, same order).

## What changed
| rule | rows | group | confidence |
|---|--:|---|---|
| D3 protos below 0x140700000 (OnlineService) | 685 | same | medium → low |
| D3 protos from 0x140940000 on, outside the bignum | 69 | same | medium → low |
| D3 protos at 0x140a4xxxx | 40 | → libtommath/libtomcrypt (hypothesis) | medium → low |
| CRT (MS) | 0 | same | was already separated |
| **Total** | **794** | 40 changed group | 794 changed confidence |

No row was removed. The demoted ones carry the note "reprocesso: ..." in the `evidencia` column.

## CRT (MS): separation by proof
| confidence | proof | rows |
|---|---|--:|
| high | import thunk | 73 |
| high | Ghidra name (neither string nor import) | 35 |
| medium | wrapper that calls the CRT through the IAT | 46 |
| medium | neighborhood | 22 |
| medium | FID_conflict name | 2 |

- The 70% of M2-verify applies only to the 70 medium ones. None of them has proof by string or thunk, so **none was promoted**.
- The wrapper uses an import, but that only proves who is called, not that the function belongs to the CRT. The 3 errors in the sample are wrappers.
- The 35 high ones by Ghidra name were kept. They were not in the sample, which only measured medium ones.
- Three rows verified as **wrong** remain as medium CRT, since the briefing did not ask for per-row correction: `0x140b8bc70` (CASC), `0x140e3de00` (Domino allocator) and `0x140eaa530` (game code).

## Totals before and after
| library | high before | medium before | high after | medium after | low after |
|---|--:|--:|--:|--:|--:|
| D3 protos (generated) | 0 | 1375 | 0 | 581 | 754 |
| bgs-sdk | 0 | 950 | 0 | 950 | 0 |
| FMOD | 0 | 901 | 0 | 901 | 0 |
| bgs-sdk (generated) | 0 | 679 | 0 | 679 | 0 |
| CASC | 60 | 493 | 60 | 493 | 0 |
| curl | 32 | 409 | 32 | 409 | 0 |
| CRT (MS) | 108 | 70 | 108 | 70 | 0 |
| Blizzard | 0 | 78 | 0 | 78 | 0 |
| cross-ssl (bgs) | 0 | 78 | 0 | 78 | 0 |
| PCRE | 1 | 63 | 1 | 63 | 0 |
| zlib | 12 | 40 | 12 | 40 | 0 |
| bzip2 | 10 | 32 | 10 | 32 | 0 |
| libtommath/libtomcrypt (hypothesis) | 0 | 0 | 0 | 0 | 40 |
| protobuf | 0 | 34 | 0 | 34 | 0 |
| 7-zip | 0 | 24 | 0 | 24 | 0 |
| thunk KERNEL32 | 23 | 0 | 23 | 0 | 0 |
| telemetry (generated) | 0 | 19 | 0 | 19 | 0 |
| C++ runtime (MS) | 3 | 16 | 3 | 16 | 0 |
| thunk IMM32 | 12 | 0 | 12 | 0 | 0 |
| ICU | 5 | 0 | 5 | 0 | 0 |
| Domino | 0 | 4 | 0 | 4 | 0 |
| ATL/COM (MS) | 4 | 0 | 4 | 0 | 0 |
| thunk D3D9 | 3 | 0 | 3 | 0 | 0 |
| thunk MSACM32 | 3 | 0 | 3 | 0 | 0 |
| thunk VERSION | 3 | 0 | 3 | 0 | 0 |
| MPQ (Blizzard) | 0 | 2 | 0 | 2 | 0 |
| thunk WS2_32 | 2 | 0 | 2 | 0 | 0 |
| thunk ADVAPI32 | 2 | 0 | 2 | 0 | 0 |
| thunk CRYPT32 | 1 | 0 | 1 | 0 | 0 |
| thunk D3DCOMPILER_47 | 1 | 0 | 1 | 0 | 0 |
| thunk D3D11 | 1 | 0 | 1 | 0 | 0 |
| thunk DBGHELP | 1 | 0 | 1 | 0 | 0 |
| thunk USER32 | 1 | 0 | 1 | 0 | 0 |
| **TOTAL** | 288 | 5267 | 288 | 4473 | 794 |

## Proof and assumption
- **Measured (M2-verify sample):** inside 0x140700000–0x14093FFFF, 15 of 16 correct. Below 0x140700000, 0 of 32. Outside these two ranges, 0 of 4 (3 in the bignum, 1 in the rest).
- **Assumption:** the 0x140a4xxxx block being libtommath/libtomcrypt. The only basis is the code shape (`0x140a4bb60` looks like `mp_mul`). That it is not protobuf is what the sample indicates, with 3 cases.
- **Optimistic estimate:** the remaining medium ones (4.473) would be close to 99% precision. The calculation uses the same sample that defined the rule, so it is not an independent measurement.
- The 0x140a4xxxx block also has 21 PCRE rows and 1 telemetry row, which were not changed.

## Test and limit
- The rule was applied to the existing CSV, importing `reprocessa()` from `tools/f1_assinaturas.py`. Assertions on the range boundaries and on the columns/addresses passed.
- `main()` ran to the end with real `.rdata` and zeroed `.text`/`.data`. This only tests the code path, not the numbers.
- **The full re-run was not done:** the static analysis `read_bytes` timed out three times. The input CSV predates the OnlineService fix, so a re-run may give counts different from these.

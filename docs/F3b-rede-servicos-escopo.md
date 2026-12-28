# M2: precision of the "medium" classifications (D3 2.8.0 x64)

## Result

- Sample: **289** of 5.267 functions (random, stratified, proportional with a minimum of 10; seed 20261223).
- Verdicts: 181 yes, 68 probable, 40 no.
- **Overall precision weighted by population: 81%** (about 4.268 of 5.267). The simple sample average (86%) overestimates, because the small libraries were oversampled.
- **Without "D3 protos (generated)": 99,5%** (3.892 functions). The only remaining errors are 3 wrappers labeled "CRT (MS)".
- **"D3 protos (generated)": 29%** (15/52). Needs reprocessing.

## Precision per library

"Precision" = (yes + probable) / sample. Wilson 95% CI.

| library | medium pop. | sample | yes | probable | no | precision | 95% CI |
|---|--:|--:|--:|--:|--:|--:|---|
| D3 protos (generated) | 1375 | 52 | 14 | 1 | 37 | 29% | 18%–42% |
| bgs-sdk | 950 | 36 | 8 | 28 | 0 | 100% | 90%–100% |
| FMOD | 901 | 34 | 28 | 6 | 0 | 100% | 90%–100% |
| bgs-sdk (generated) | 679 | 26 | 25 | 1 | 0 | 100% | 87%–100% |
| CASC | 493 | 19 | 14 | 5 | 0 | 100% | 83%–100% |
| curl | 409 | 16 | 11 | 5 | 0 | 100% | 81%–100% |
| Blizzard | 78 | 10 | 4 | 6 | 0 | 100% | 72%–100% |
| cross-ssl (bgs) | 78 | 10 | 3 | 7 | 0 | 100% | 72%–100% |
| CRT (MS) | 70 | 10 | 2 | 5 | 3 | 70% | 40%–89% |
| PCRE | 63 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| zlib | 40 | 10 | 9 | 1 | 0 | 100% | 72%–100% |
| protobuf | 34 | 10 | 7 | 3 | 0 | 100% | 72%–100% |
| bzip2 | 32 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| 7-zip | 24 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| telemetry (generated) | 19 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| C++ runtime (MS) | 16 | 10 | 10 | 0 | 0 | 100% | 72%–100% |
| Domino | 4 | 4 | 4 | 0 | 0 | 100% | 100%–100% |
| MPQ (Blizzard) | 2 | 2 | 2 | 0 | 0 | 100% | 100%–100% |

## Cause of the main error (D3 protos)

- **Read from the exe:** `OnlineService::` (BnetParty, BnetGuild, Chat, BnetGames etc.) is code with its own logging (`' BnetParty::...'`, `' BnetGames::...'`), not generated protobuf.
- **Read in the project code:** `tools/f1_mapa.py` has `GEN_NS = {"OnlineService": "protos do D3 (gerado)"}`. M2 inherited this label as an anchor and propagated it through the call graph.
- **The error is also in the base (F1):** `mapa/funcoes.csv` has 626 "D3 protos" functions by `OnlineService::` vtable. They were not sampled here (they are not M2-medium). The pattern indicates they are game code, marked as "generated/confirmed".
- **Distribution of the 1.375 medium protos by address**

| range | population | sample: ok / no |
|---|--:|---|
| < 0x140700000 (OnlineService) | 685 | 0 / 32 |
| 0x140700000–0x14093FFFF (actual protobuf) | 581 | 15 / 1 |
| 0x140a4xxxx (bignum) | 40 | 0 / 3 |
| rest | 69 | 0 / 1 |

- **Bignum:** `140a4bb60` has the shape of libtommath's `mp_mul` (limit 512, `mp_int` operands), next to `calloc` and CryptoAPI. Being libtommath/libtomcrypt is an **assumption from the code shape**. Not being protobuf is clear. The link to OnlineService comes from 6 to 7 call levels above.

## Wrong classifications

| function | M2 said | what it appears to be |
|---|---|---|
| 0x14055ff70 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140560020 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140574410 | D3 protos (generated) | OnlineService: builds Season/Leaderboard state; game code |
| 0x1405df320 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1405edb80 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1405f2480 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1405f5af0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1405f7790 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1405f7a40 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1405fadb0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406131e0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140614050 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x14061dba0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140625a50 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140658380 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140660390 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140662000 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140666040 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140675cd0 | D3 protos (generated) | OnlineService: handler with Bnet* log; game code |
| 0x14067d5e0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x14068e620 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x140690f70 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x14069a090 | D3 protos (generated) | OnlineService: handler with Bnet* log; game code |
| 0x14069b630 | D3 protos (generated) | OnlineService: handler with Bnet* log; game code |
| 0x14069d9f0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406a8650 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406abfa0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406b8c70 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406bf9e0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406bfae0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406d8fd0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1406e84f0 | D3 protos (generated) | hand-written code of OnlineService:: (party/chat/guild/matchmaking), not generated protobuf |
| 0x1408fdcc0 | D3 protos (generated) | code that fills a bgs message (generated bgs ctor); not a D3 proto |
| 0x140a469e0 | D3 protos (generated) | bignum library (mp_mul with limit 512, calloc, CryptoAPI): libtommath/libtomcrypt |
| 0x140a4b9f0 | D3 protos (generated) | bignum library (mp_mul with limit 512, calloc, CryptoAPI): libtommath/libtomcrypt |
| 0x140a4bb60 | D3 protos (generated) | bignum library (mp_mul with limit 512, calloc, CryptoAPI): libtommath/libtomcrypt |
| 0x140b8bc70 | CRT (MS) | memcpy of n*0x24 in the middle of the patch manifest: CASC code |
| 0x140e2b730 | D3 protos (generated) | blz func_poly thunk to bgs-sdk code (140e2b140) |
| 0x140e3de00 | CRT (MS) | _aligned_malloc with hook; 59 Domino callers: Domino allocator |
| 0x140eaa530 | CRT (MS) | fclose of GameTesting::StartFPSCollection: game code |

## Recommendation

**Integrate** (keep as "hypothesis", not "confirmed"):
- FMOD, bgs-sdk (generated), bgs-sdk, CASC, curl: samples of 16 to 36, no error; CI lower bound between 81% and 90%.
- PCRE, zlib, bzip2, 7-zip, telemetry, protobuf, C++ runtime, cross-ssl, Blizzard: no error, but a sample of 10 (lower bound of 72%). The code is recognizable in most.
- Domino and MPQ: full census (4 and 2).

**Reprocess:**
- **D3 protos (generated):** do not integrate as is.
  1. Remove `OnlineService` from `GEN_NS` (classify as game/online) and run F1 and M2 again.
  2. As a provisional filter, accept only the range 0x140700000–0x14093FFFF (581 functions; 15 of 16 in the sample).
  3. Move the 0x140a4xxxx cluster to a bignum/crypto library.
- **CRT (MS):** review the wrappers (rule "wrapper of N B only calls X"). Several belong to Domino, CASC or the game. It is only 70 functions. Labeling them "CRT wrapper, unknown owner" is more honest. `runtime C++` can be integrated.

## Proof x assumption

- **Read from the exe (REA/Ghidra, read-only):** pseudocode of the 289 functions, referenced strings, direct calls and references, vtables/RTTI, source paths.
- **"yes" (181):** evidence in the function itself or a short link to a strong anchor, or unmistakable code shape. The identification of algorithms (LzFind, zlib, bzip2, PCRE/sljit, codecs) comes from my knowledge of these libraries; there was no byte-by-byte comparison with the reference binary.
- **"probable" (68):** consistent by neighborhood or callers, without its own proof. It weighs on bgs-sdk (28 of 36), where the precision is the least independent from M2's own rule.
- **Limits:**
  - A single evaluator, judging with dossiers in which the pseudocode was truncated at about 420 characters.
  - Indirect calls do not appear in the graph.
  - "bgs-sdk" includes `bnl::checkout` and utilities whose exact sublib was not proven. They count as library, but the name may be wrong.

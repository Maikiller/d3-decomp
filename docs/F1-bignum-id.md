# Identification of the bignum group 0x140a4xxxx (D3 2.8.0 x64)

## Verdict
- **It is not D3 code nor protobuf.** The bignum is **libtommath** (high confidence, ~95%), used by **snowcrypt** (name read from RTTI) to verify RSA with SHA-256.
- **libtomcrypt: no evidence.** Do not claim it.
- No "tommath", "Tom St Denis", "LibTomCrypt" or "LTC_" string in the exe (`strings` ASCII; UTF-16 only for tommath/tomcrypt). The libtommath identification comes from constants and code shape, not from a name.
- Version ~1.2.x: **assumption** (`mp_init_size` with minimum 3 + `calloc`; not compared with the source).

## Ranges (catalog work/ghidra.txt; 198 functions in 0x140a40000-0x140a50000)
| range | functions | what it is | basis |
|---|--:|---|---|
| 0x140a40000-0x140a4308f | 33 | probably **sljit** (PCRE JIT) | strong assumption |
| 0x140a43090-0x140a45e1f | 32 | SHA-256 + RSA (snowcrypt) | constants read |
| 0x140a45e20-0x140a4bccf | 72 | libtommath | constants and shape |
| 0x140a4bcd0-0x140a4ffff | 61 | rest: bgs-sdk/telemetry (protobuf) and unlabeled | map/strings |

The boundaries between ranges come from the call graph and from samples; not every function was opened.

## Read from the exe (proof)
libtommath:
- `0x140a4bb60`: 28-bit digit (`and 0xfffffff`, `shr 0x1c`), 32-bit digits; limits `0x200` (512) and `0x100` (256); calls `0x140a47390` on the comba path. It is the shape of `s_mp_mul_digs` (M2 called it `mp_mul`).
- `mp_int` = used@0, alloc@4, sign@8, dp@0x10 (`0x140a45f20`, `0x140a45e60`).
- `0x140a45f20`: minimum 3 digits, `calloc(n,4)`, error `-2` (= `MP_MEM`). Shape of `mp_init_size`.
- `0x140a45e60`: zeroes `alloc*4` bytes, `free`, zeroes the struct (`mp_clear`).
- `0x140a49de0` (`mp_clamp`), `0x140a4a420` (`mp_exch`): body matches.
- `0x140a4a5f0`: base 2^28 and multiplication by -3 (shape of `mp_div_3`).
- `0x140a4b6c0`: `CryptAcquireContext` with "Microsoft Base Cryptographic Provider v1.0" (string at `0x1411582a0`), flags `0xf0000020`/`0xf0000028`, `CryptGenRandom`: Windows random generator, like the libtommath one.

SHA-256 / RSA / snowcrypt:
- `0x140a43110`: SHA-256 IV (`6a09e667`...`5be0cd19`).
- `0x140a43b90` (7300 bytes): SHA-256 rotations; `0x140a45820`: `pshufb`/`paddd` with the K constants at `0x141157b50-0x141157c4f`; `0x140a45d70`: `cpuid`.
- `0x141157b10`: PKCS#1 v1.5 SHA-256 DigestInfo prefix (`30 31 30 0d 06 09 60 86 48 01 65 03 04 02 01 05 00 04 20`), returned with size 19 by `0x140a43460`.
- RTTI `.?AVRSAPublicKey@snowcrypt@@` (vtable `0x14106e4e0`): constructor `0x140a43480`, destructor `0x1405dc9a0`.
- User: `OnlineService::Warden3ClientImpl` (`0x1405dd3b0` builds the key, the DigestInfo and calls `0x140a43630`); `0x1405dd110` calls SHA-256 `0x140a43090`. The Warden label comes from the map. That this validates the signature of Warden modules is an **assumption**.

sljit (outside the request, but it changes the range):
- `0x140a40a20`/`0x140a40cd0`: return early if the error field at `[rcx]` is non-zero; allocator in blocks of `0xff0` (`0x140a3a5a0`); the callers are at `0x140a2xxxx-0x140a3xxxx`.
- PCRE strings at `0x140a1ec8d+` ("argument not compiled in 8 bit mode", "missing capturing bracket"), in the function that calls `0x140a42c90`.

## Suggestion for the map (not applied)
- `0x140a45e20-0x140a4bccf`: library / libtommath.
- `0x140a43090-0x140a45e1f`: library / snowcrypt (SHA-256, RSA).
- `0x140a40000-0x140a4308f`: library / PCRE (sljit), confirm first.

## Method
- REA bridge 7816: status "ready", but `search_strings` and `procedure_pseudo_code` did not respond in time (300 s timeout). Analysis done with `strings` and `objdump` directly on the exe (read-only) and with `work/chamadas*.tsv`.

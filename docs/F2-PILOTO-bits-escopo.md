# Phase 2 pilot: Batch 1 of the bit reading primitives (D3 2.8.0 x64)

Analysis only, nothing decompiled to source. REA bridge 7812 (Ghidra 12.1.4, sha256 `753d5f79…`).
**[PROOF]** = read in pseudocode, assembly or bytes by REA. **[ASSUMPTION]** = inference.

## Summary

- Batch 1: **11 functions** (`bits-lote1.csv`): the 7 requested, plus `189ea0`, `189ed0`, `189fa0` (same level, found among the callers of `ca0`/`d40`) and the init `18a040`. Adding the 4 is the orchestrator's decision.
- The concrete stream exists in the exe: **`XDecoder`**, vtable `0x14105af38`. Its "refill" is `0x140170dd0` = `mov eax,1; ret`. **There is no real refill nor IO**: end of buffer only returns 1. [PROOF]
- There is no byteswap nor clz: the dependencies close within the batch, except the log.
- Only `half_para_float` is "pure" in the strict sense; the others change `s->pos`. All are deterministic.

## Minimal stream interface [PROOF]

```c
struct BitStream {              // 0x20 bytes
    const BitStreamVtbl* vtbl;  // +0x00  XDecoder: 0x14105af38
    const uint8_t* dados;       // +0x08
    uint64_t limite_bits;       // +0x10  n_bytes * 8
    uint64_t pos_bits;          // +0x18
};
struct BitStreamVtbl {
    void* (*dtor)(BitStream*, int);   // +0x00  não usado pelo lote
    int   (*refill)(BitStream*);      // +0x08  0 = segue lendo; !=0 = erro (retornado)
};
```

There is no bit accumulator nor counter: everything comes from `pos_bits`.
`XEncoder` uses the same layout, but its `+0x08` (`0x14018a090`) aborts.

### `CampoDesc` (only what the batch reads) [PROOF]

| off | type | use |
|---|---|---|
| `+0x20` | int32 or float | minimum |
| `+0x28` | int32 or float | maximum |
| `+0x30` | byte | `0x10` = has MinMax; `0x80` = half (float only) |
| `+0x4c` | int16 (signed) | number of bits |

## Pseudo-summary

Returns: `0` ok, `1` end of buffer (refill value), `2` invalid value.

- **`18a040` init:** writes `dados`, `limite = n*8`, `pos = 0`. Does not write the vtable.
- **`189c80` align:** `pos = (pos+7) & ~7`; returns 0.
- **`189ca0` read N bits:** `*out = 0`. While `n > 0`: if `pos >= limite`, calls refill (≠0: exits with the code). `k = min(8-(pos&7), n)`; `n -= k`; `*out |= ((dados[pos>>3] >> (pos&7)) & ((1<<k)-1)) << n`; `pos += k`.
- **`189d40` read bytes BE:** `*out = 0`. While `n != 0`: same check; `*out = (*out<<8) | dados[pos>>3]`; `pos += 8`; `n -= 8`.
- **`189ea0` bool:** `ca0(1)`; on success writes int32 0/1.
- **`189fa0` 64 bits:** `*out = 0`; in chunks `k = min(n,32)`: `*out = (*out<<k) | ca0(k)`.
- **`189ed0` blob:** aligns; `bits = n*8`; while `bits >= 32` reads `d40(32)` and writes the 4 bytes from highest to lowest; the rest (8/16/24) likewise.
- **`189db0` string:** aligns; while `len > 4` (strict) reads `d40(32)` and writes byte by byte; the rest with `d40(8)`; any 0 byte returns 2; at the end writes `\0` and returns 0.
- **`189bc0` half→float:** if `h == 0` → 0.0f; otherwise bits = `(((h>>10)&0x1f)<<23) + 0x38000000 | (h&0x3ff)<<13 | (h&0x8000)<<16`. Thus `0x8000` becomes -2^-15 and exponent 31 becomes a finite number.
- **`188b80` int:** `ca0(d->bits)`; with flag `0x10`: `v += min` (sum with wrap); if `v < min || v > max` (signed): log, returns 2 without writing.
- **`1889a0` float:** `ca0(d->bits)`; with `0x80` converts the low 16 bits with `bc0`; without, reinterprets the 32 bits. With `0x10`, by the assembly (`comiss/jc`, `comiss/jbe`), accepts **if and only if** `v >= min && !(v > max)`. So NaN `v` or NaN `min` is rejected and NaN `max` is accepted.

### Pitfalls

1. **NaN in `1889a0`:** Ghidra's pseudo-C accepts NaN `v`; the assembly rejects it. Write from the assembly. [PROOF]
2. **Partial write on error:** `ca0`, `d40`, `fa0`, `db0`, `ed0` leave partial garbage in the output. Reproduce it.
3. **Domain of `n`:** in `ca0`/`d40` above 32 the 32-bit shift wraps around. In `d40`, `n` that is not a multiple of 8 makes the counter overflow and read to the end of the buffer (ends with 1).
4. **vtable in the portable code:** do not use C++ `virtual`. In the Itanium ABI (Linux runner) the destructor takes 2 slots and the refill would come from `+0x08`. Use an explicit pointer table with `ms_abi`.

## Harness

New hand-written runner (`tools/bits_runner.cpp`), reusing `Arena`, `Rng` and `Stats` from `tools/orig_runner.cpp`. The `gen.py`/`funcoes.lista` generator does not describe struct arguments, and the functions have `call`, outside the current `NATIVO` class.

1. **Load:** map the exe at `0x140000000` (same as `Arena::carrega`). Before `mprotect`, redirect `0x140170f40` (66 bytes) to an `ms_abi` stub that counts the call and returns 0. That way `170df0` never runs nor reads the log global. Our version calls an equivalent hook and compares the count.
2. **Stream:** `vtbl` = original `0x14105af38` (original refill, no stub), for both sides. Each side receives **its own** `BitStream`, pointing to the **same** buffer (read-only).
3. **Buffer:** random bytes, `n_bytes` from 0 to 64, allocated with slack. Put the end against a `PROT_NONE` page in a separate pass to catch reads beyond the limit.
4. **Initial state:** random `pos` in `0..limite+16` (covers unaligned, edge and past the end).
5. **Outputs:** two areas filled with the same pattern (`0xA5`), larger than needed.
6. **Comparison:** return (only `eax`; `void` in `18a040`), whole output byte by byte, the 4 fields of the stream, buffer intact and number of log calls. Float by bits (`memcmp`).
7. **Sequences:** besides isolated calls, programs of 1 to 16 randomly chosen operations over the same stream, comparing after each one.

| Function | Inputs |
|---|---|
| `ca0` | `n` 0..32 |
| `d40` | `n` ∈ {0,8,16,24,32}; extra pass with non-multiples |
| `fa0` | `n` 0..64 |
| `ed0`, `db0` | `len` 0..32; output ≥ `len+1`; for `db0`, bias without zeros and with a planted zero |
| `bc0` | exhaustive, 65536 values |
| `188b80` | `bits` 0..32; random and edge min/max; random flags |
| `1889a0` | `bits` 32 (raw) or 16 (half); min/max/value from the pool of specials (NaN, ±inf, ±0) |

Suggested order: `18a040`, `c80`, `ca0`, `d40`, `bc0`, then the composite ones.
In the composite ones the original calls the originals and ours calls ours, so validate the leaves first.

In the DLL: the 11 are ≥ 19 bytes, they fit a 5-byte `jmp`. [PROOF] The project's ASM thunk rule for volatile registers applies. [ASSUMPTION] that some caller depends on this.

## Left for L2 or later

- **Slot `+0x108` family** (28 functions): `6f7eb0`, `6f7ed0`, `6f7f60`, `6f8000`, `6f8090`, `6f8190`, `6f81f0`, `6f8290`, `6f82b0`, `6f8330`, `6f8370`, `6f8460`, `732150` etc. Several are wrappers or clones of `188b80`/`1889a0` per width.
- **Quantizers with parameters in the object:** `1408c03a0`, `1408c0430`, `1408c0480`, `1408c0510` (another vtable family [ASSUMPTION]).
- **Encoders (mirror):** `18a060` (set pos), `18a070` (align), `18a0d0` (write N bits), `188c20` and the like. They serve as a round-trip test.
- **Packet layer:** `1408a6200` (32-bit header: 24-bit size + flags; decompression/cipher [ASSUMPTION]) and `1408a6aa0` (calls `ed0`).
- Out: `189c10`, `189c30` (RNG) and `189ae0`, `189b20` (symbol table), unrelated neighbors.

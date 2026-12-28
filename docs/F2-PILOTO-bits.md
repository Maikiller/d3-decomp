# Phase 2 — Pilot: bit reading primitives (batch 1)

24/12/2026. First decompilation of a whole subsystem, as a template for the Phase 3 pipeline.

## Why this target
The initial target ("file reading") turned out to be reflective and tangled with descriptors built at runtime
(see `F1`/`escopo`), a bad template. The **bit decoder** (network serialization) is pure, self-contained
(bits→value) and checkable byte by byte without a runtime harness — a better proof of the pipeline.

## Delivered
- `include/d3priv/bits.hpp`, `src/portable/bits.cpp`: the **11 functions** reimplemented in portable C++.
- `tools/bits_runner.cpp`: validates each one against the original of the mapped exe (ms_abi + mmap at 0x140000000).

| ours | original | role |
|---|---|---|
| bits_iniciar | 0x14018a040 | initializes the stream |
| bits_alinhar_byte | 0x140189c80 | aligns pos to the byte |
| bits_ler | 0x140189ca0 | reads N bits (LSB-first) |
| bits_ler_bytes_be | 0x140189d40 | reads big-endian bytes |
| bits_ler_bool | 0x140189ea0 | 1 bit → 0/1 |
| bits_ler64 | 0x140189fa0 | up to 64 bits |
| bits_ler_blob | 0x140189ed0 | aligned byte block |
| bits_ler_string | 0x140189db0 | string (embedded 0 → error 2) |
| half_para_float | 0x140189bc0 | half(16) → float |
| bits_ler_int_minmax | 0x140188b80 | int with MinMax (descriptor) |
| bits_ler_float | 0x1401889a0 | half/raw float with MinMax |

## Validation
`bits_runner` compares, per random case: return (eax), the 4 fields of `BitStream`, the output byte by byte,
the intact buffer and the log call count (redirect of 0x140170f40 to a stub). The refill of the real vtable
(`XDecoder`, 0x14105af38) is called by both sides. Sequences of 1..16 operations on the same stream, besides
isolated calls; exhaustive half (65.536 values).

**Result: ~23,6M cases on 4 seeds (7/42/123/2026), 0 differences.**

### Confirmed pitfalls (they follow the assembly, not the pseudo-C)
- `bits_ler_float`: NaN is **rejected** (`v>=min && !(v>max)`); Ghidra's pseudo-C accepted it.
- `half_para_float`: only `h==0` becomes 0.0; no handling of denormal/inf/NaN (integer formula).
- `CampoDesc`: min@0x20, max@0x28, flags@0x30, bits@0x4c (offsets fixed by static_assert).
- Partial write preserved on error; `bits_ler_bytes_be` with `n` not a multiple of 8 reads to the end.

## Reproduce
```
cmake --build build --target bits_runner   # ou: g++ -std=c++20 -O2 -Iinclude tools/bits_runner.cpp src/portable/bits.cpp -o build/bits_runner
./build/bits_runner <D3_280_x64.exe> 300000 --seed 7
```

## What the pilot proves (Phase 3 template)
RE in Ghidra → portable reimplementation → byte-by-byte differential validation against the original, including state and
effects (log). The same template serves each Phase 3 batch. The live swap in the DLL (thunk/detour) is missing — the 11 are
≥19 bytes, they fit the 5-byte jmp; it comes in when this subsystem is enabled in the DLL.

## Next (L2)
Slot `+0x108` family (28 functions, several wrappers/clones of `188b80`/`1889a0` per width), quantizers
(0x1408c03a0…), and the mirror encoders (`18a0d0`…) for a round-trip test.

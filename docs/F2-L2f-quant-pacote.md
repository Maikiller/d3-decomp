# Phase 2 L2f: scope of the quantizers and the packet layer (D3 2.8.0 x64)

Analysis only, nothing decompiled. Exe `753d5f79…`. Sources: static analysis (pseudocode) and `objdump` of the same exe (assembly).
**[PROOF]** = read in pseudocode, assembly, bytes or RTTI. **[ASSUMPTION]** = inference. Full table: `l2f.csv`.

## Recommendation

- **L2g (decompile now), 10 functions:** 8 quantizer methods + the 2 attribute dispatchers (`8c00c0`, `8c0160`). They are small and the primitives they use are already in `bits.cpp`.
- **L2h (later):** `8a6aa0` / `8a6c60` (message). They depend on the table of 0x230 ids (`8a6e00`).
- **Boundary, do not decompile:** `8a6200`, `8a6940` + zlib, packet pool and buffers, factories and destructors of the compressors.

## 1. Quantizers

They are the `AttributeCompressor` hierarchy (RTTI) [PROOF]. Vtable: `+0x00` dtor, `+0x08` write, `+0x10` read. The 4 addresses of the briefing are the `ler` ones; the neighbors `0530..06c0` are the `gravar` ones.

| class (vtable) | type (`+8`) | params in the object | read | write |
|---|---|---|---|---|
| Uncompressed (`1410df4c0`) | 0 | `+0x18` bits=32 | `8c0510` | `8c06c0` |
| BoundedInt (`1410df4e0`) | 1 | `+0x18` min, `+0x1c` max, `+0x20` bits | `8c03a0` | `8c0530` |
| Float16 (`1410df500`) | 3 | `+0x18` bits=16 | `8c0430` | `8c05a0` |
| FloatVariable (`1410df520`) | 4 | none | `8c0480` | `8c0600` |

- Signatures [PROOF]: `ler(self, BitStream*, AttrVal*)` returns 0 ok / 1 end / 2 invalid; `gravar(...)` returns 1 ok / 0 no space. The value is at `AttrVal+0xC`.
- Pure: they only call `bits_ler`, `bits_ler_bool`, `bits_gravar`, `bits_gravar_bool`, `half_para_float`, `float_para_half` (all already done) and the log/assert on error.
- `bits` of BoundedInt = `floor(log2(max-min)) + 1` (`8c01a0` + `17d940`) [PROOF]. Range 0 or 1 gives 1 bit.

### Where the parameters come from [PROOF]

The static initializer `0x1400907f0` fills a table at `0x14176ac30`, stride `0x40`, compressor at `+0x30`, obtained from the factories `8c01a0/0250/02c0/0330`. The objects are shared (cache by type and range, list `1417f0090`).
Factory calls in the initializer: BoundedInt 564, Uncompressed 579, Float16 219, FloatVariable 121. The id limit is `0x5CD`.

The 35 `(min,max)` pairs of BoundedInt, `x` = number of attributes:

```
(-4095,16383)x1 (-1,2)x1 (-1,3)x1 (-1,6)x4 (-1,7)x3 (-1,8)x2 (-1,9)x2 (-1,11)x2 (-1,23)x3
(-1,28)x2 (-1,30)x4 (-1,31)x1 (-1,70)x2 (-1,77)x1 (-1,99)x1 (-1,100)x1 (-1,20000)x1 (-1,16777214)x1
(0,1)x440 (0,2)x4 (0,3)x3 (0,4)x4 (0,5)x1 (0,14)x1 (0,15)x3 (0,31)x1 (0,32)x1 (0,70)x1 (0,99)x1
(0,128)x1 (0,255)x12 (0,511)x4 (0,910)x1 (0,4095)x3 (0,16777215)x50
```

### Harness: possible, following the `desc_runner` template

- Synthetic object `{vtbl original, tipo, next=0, min, max, bits}`; call original × ours and compare return, stream, buffer, `AttrVal` and log count. No need for alloc nor to run the initializer.
- For `8c00c0` / `8c0160`: fill the image table (`14176ac30 + id*0x40 + 0x30`) with synthetic objects.
- **[ASSUMPTION]** that the synthetic object is enough; the code read does not access other fields.

### Pitfalls for L2g [PROOF]

- `8c0510` writes to `v+0xC` even on error (`bits_ler` zeroes `*out` first). The other three `ler` only write if ok.
- `8c03a0`: 32-bit sum and signed comparison.
- `8c0530`: tests the space **before** the range; out of range is a `noreturn` assert (in the runner, do not generate or intercept).
- `8c0600`: `comiss` with NaN falls into the 32-bit branch. Threshold 65536.0, strict on both sides. Requires `bits+1` free.
- `half_para_float` / `float_para_half` are not IEEE: keep the already validated ones.
- `8c00c0` rejects `id > 0x5CC` and a null compressor; `8c0160` tests nothing.

## 2. Packet layer

### `0x1408a6200`: receive and framing (boundary) [PROOF]

`int(void* ctx, RecvBuf{ptr, len@8, consumido@0xC}* b, cb(ctx, dados, n, int* continuar))`. Called only by `1404e5c80` (dispatch case 2), with `cb = 1404e5d10`.

1. While `len >= 4` and `continuar`: reads 32 bits with `XDecoder` (vtable `14105af38`, the same as in the harnesses).
2. Header: bits 0..23 = size (includes the 4); bit 31 = compressed; bit 30 = flush mode; bit 29 = zlib reset.
3. Size `> 0x8000`: logs and returns 0. Size larger than available: returns 1 (partial packet).
4. If compressed: `8a6940(flush = bit30 ? 2 : 3, reset = bit29, ...)` into a TLS buffer of 0x8000.
5. Calls `cb` and adds the size to `consumido`.

- **Decompression: yes.** `8a6940` is a wrapper of **zlib 1.2.11** (string `"1.2.11"`, `z_stream` of 0x58 bytes in TLS `+0x80`). Library. The stream persists between packets, so the output depends on the connection history.
- **Cipher: none in `8a6200`.** If it exists, it is below, in the socket layer **[ASSUMPTION]** (I did not read it).
- I found no previous classification of zlib in the map (`mapa/funcoes.csv` has the `8a6xxx` as "nao sei"). RTTI shows LZMA (`NCompress`), which does not appear in this path.
- The body does not reject size `< 4`: size 0 only leaves the loop if `cb` says to stop.
- The header parser is pure, but it is inline. It can be validated later with a fake `cb` and without bit 31; it is not worth it today.

### `0x1408a6aa0`: message body (serialization) [PROOF]

`int(int id, Msg* out, int cap, BitStream* s)`; called only by `1404e5d10`.

1. `8a6e00(id)` returns type descriptor and size; null descriptor returns 2.
2. Calls the descriptor's `+0x108` (family already decompiled) and writes the size into `out`.
3. Special cases:
   - `PTR 141405398` (40 ids, e.g. `0x23`, `0x24`, `0x30`): extra blob via `189ed0`, with limit `0x8000` and a check of what remains in the stream.
   - `PTR 1414053a0` (id `0x22F`): the same, with a 0x10-byte layout.
   - id `0x50`: one attribute (`8c00c0`); id `0x51`: `n` attributes.

The briefing's "calls `189ed0`" is only the blob (`bits_ler_blob`, already done).

### Send

`1408a6c60` is the mirror (`+0x100`, `bits_gravar_blob`, `8c0160`; on failure restores the position) [PROOF]. `1404e60f0` writes the message starting at bit 32, writes the size in the first 32 bits and calls `1405d7850`; I saw no deflate or flags there [PROOF for `60f0`]. `1404e54d0` follows the same pattern (I only looked at the calls); `1404e5740` was not analyzed.

## Limits of this analysis

- `8a6e00`: I read the beginning of the switch and extracted the id → descriptor table by script (557 ids, 242 distinct pointers). I did not read the 0x230 cases.
- `1400907f0` was analyzed by assembly with a script; the pairs came from tracking `ecx/edx` (none undetermined), without execution.
- zlib and socket were not read inside.
- `1404e5d10` (callback) only in part: it decodes a header with the descriptor `141405370`, calls `8a6aa0` and compares with the Protocol Hash (`8a6050`).

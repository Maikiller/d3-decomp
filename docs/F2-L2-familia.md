# Phase 2 L2: slot `+0x108` family (decode bits), D3 2.8.0 x64

Analysis only, nothing decompiled. REA bridge 7812 (Ghidra 12.1.4, sha256 `753d5f79…`).
**[PROOF]** = read in pseudocode, assembly, bytes or RTTI. **[ASSUMPTION]** = inference.

## Numbers

- **28 distinct functions** in slot `+0x108` (index 33), covering **53 `*TypeDescriptor` classes** from RTTI (`work/rtti_vtables.json`): 51 with 40 slots and 2 with 41. [PROOF]
  The previous scope said "51 classes"; the 28 functions match.

| type | functions | classes |
|---|---|---|
| clone/wrapper | **13** | 37 |
| new | **7** | 8 |
| stub (assert/purecall) | **8** | 8 |

`stub` is a third category, outside the briefing's `clone|nova`: they decode nothing.
**To implement: 20.** The 8 stubs remain original.

Complete enumeration (address, classes, signature, note): `l2-familia.csv`.

## Common signature [PROOF]

```c
int decode(TypeDesc* self /*rcx*/, void* out /*rdx*/, const CampoDesc* d /*r8*/, BitStream* s /*r9*/);
// 0 ok, 1 fim do buffer, 2 valor inválido
```

Only the type of `out` changes. The stubs are `noreturn` and use no arguments.

## Clones/wrappers (13)

| function | primitive | args / effect |
|---|---|---|
| `6f8290` | `188b80` | `(out, d, s)`, tail-jmp |
| `6f7eb0` | `1889a0` | `(out, d, s)`, tail-jmp |
| `6f8330` | `189ca0` | `(s, out, (int16)d->bits)`, tail-jmp, no MinMax |
| `6f8000` | `188b80` (inline) | same semantics, int32 |
| `6f7ed0` | `188b80` (inline) | writes uint8 |
| `6f8460` | `188b80` (inline) | writes uint16 |
| `6f81f0` | `189fa0` | same pattern in int64 |
| `732150` | `189ca0` | raw float, no half |
| `185c80`, `186020` | 2× `1889a0` or `188b80` | 2-component vector |
| `186480` | 3× same | 3-vector |
| `1869c0` | 4× same | 4-vector |
| `188070` | 4× `1889a0` | RGBA, writes to `+0xC, +0, +4, +8` |

Points the runner has to reproduce:

- **`6f7ed0` / `6f8460`:** MinMax is tested in int32 and only then is the value truncated. [PROOF]
- **`732150`:** by the assembly, accepts if and only if `v >= min && !(v > max)`, same as `1889a0`. The pseudo-C would accept NaN `v`. [PROOF]
- **Vectors:** all components are read even after an error (the stream advances), and the return is the first code ≠ 0. [PROOF]
- **Int × float in the vectors:** decided by a global per template, filled in a static initializer (`0x14002cf00`, `14002d170`, `14002d2b0`, `14002d430`). IVector2D receives the int pointer (`[0x1413e0398]`); Vector2D/3D/4D receive the float one (`[0x1413e03b8]`). In the image the globals are zero (checked at `14146e280`), so **the runner needs to fill them in**, otherwise all fall into the int branch. [PROOF]
- **Component descriptors:** they are built by `1401895e0`, which leaves `bits=0`; slot `+0x118` of the element type (via `0x140189820`) is called next. That it fills `bits`/`flags` is an **[ASSUMPTION]** (I did not read `+0x118`). In the runner, use a synthetic `CampoDesc`.

## New (7)

| function | input → effect on stream / output |
|---|---|
| `6f8190` flag | reads 1 bit; sets or clears bit `d[+0x60] & 31` of `*out` |
| `6f7f60` char array | reads `len` with `d->bits`; if `len >= d[+0x44]` returns 2; otherwise string (`189db0`) |
| `6f7e30` struct | walks `self[+0x20]-1` fields (stride `0xC0`, type `+8`, offset `+0x10`); stops at the 1st error |
| `6f82b0` optional | reads a bool into `out + tamanho_elemento`; if 1, decodes the element into `out` |
| `6f8090` fixed array | fixed count `d[+0x44]` or, with flag `0x08`, read with `d[+0x4e]` bits and written to `out+d[+0x48]`; N virtual calls |
| `6f8370` variable array | reads **8 bits** of count; writes the size in bytes into the SerializeData (`out + d[+0x40] + 4`); decodes into `*out` |
| `6f84f0` variant | discriminator at `out + self[+0x60]`, read before the loop; decodes the fields with tag (`+0x78`) `-1` or equal to it |

Pitfalls [PROOF]:

- **Arrays and optional** pass the **same** `d` to the element (bits and MinMax come from the container field).
- **`6f8370` does not allocate** and does not compare the count with a maximum: `*out` must already have room for up to 255 elements.
- **`6f8090`** accepts a negative count (signed comparison): writes and does not iterate.
- **`6f7f60`** accepts a negative `len`, which reaches `189db0` as a huge uint32.
- **`6f84f0`** does not write the discriminator; it has to be in `out` on entry.
- The temporary built by `189640` in the two arrays is not used afterwards: no need to reproduce it.

## Stubs (8) [PROOF]

`185970` NULL, `187c80` TRANSLATEABLE, `6f8340` STRING, `7316b0` FORMULA, `732bf0` TAGMAP, `732e00` ANIM_TAG, `733330` STRING_FORMULA (assert `0x140171830` and exit `0x140176250`), and `c743a4` (`_purecall`, XTypeDescriptor).

## Dependencies

- **Batch 1, already validated:** `188b80`, `1889a0`, `189ca0`, `189ea0`, `189fa0`, `189db0`.
- **New trivial accessors:** `188d10` (`self[+0x18] + i*0xC0`), `189840` (`out + d[+0x40]`), `189850` (`d[+0x78]`), `6f9980` (reads the discriminator). `189640`/`189920` only initialize the temporary.
- **Virtuals:** `+0x10` (element size) and `+0x108` (recursion).

## Proposed order

| stage | functions | why |
|---|---|---|
| 1 | `6f8290`, `6f7eb0`, `6f8330` | tail-jmps; validate the harness of the 4-arg signature |
| 2 | `6f8000`, `6f7ed0`, `6f8460`, `6f81f0`, `732150` | scalars; one template per width covers the four integers |
| 3 | `6f8190`, `6f7f60` | own logic, no virtual |
| 4 | 5 vectors | require `188d10` and the globals filled in |
| 5 | `6f7e30`, `6f82b0`, `6f8090`, `6f8370`, `6f84f0` | recursive; need synthetic descriptors and vtables |

Totals per stage: 3 + 5 + 2 + 5 + 5 = 20.

**[ASSUMPTION]** for stage 5: a synthetic vtable with only `+0x10` and `+0x108` (pointing to original leaves on one side and ours on the other) is enough to validate the recursive ones.

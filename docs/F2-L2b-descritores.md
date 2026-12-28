# Phase 2 L2b: TypeDescriptor and harness of the aggregates (D3 2.8.0 x64)

Analysis only. Bridge 7812 did not need to be used: I read the same exe (`D3_280_x64.exe`, read-only) with capstone, and tested a prototype in a Linux process.
**[PROOF]** = assembly, bytes or execution. **[ASSUMPTION]** = inference. Fields: `l2b-desc.csv`.

## Recommendation: path (a), real instances

Running the original initializers in the runner works. [PROOF] There is no need to synthesize descriptors for the aggregates; synthetic only for edge cases.
This replaces recommendation (b) of `docs/F2-escopo-leitura-arquivo.md`.

| prototype measurement | result |
|---|---|
| initializers called | 1.420, 0 failures |
| composite types in the list / fields | 687 / 5.333 |
| `bits` pass (`+0x118` on every field) | 0 failures |
| structs without variable array, cstring or stub (`0x1406f7e30`, random buffer) | 522 structs: 81.261 ok, 23.139 error, 0 crash |
| with prepared pointers (slot `+0x108` of each type) | 650 structs: 46.435 ok, 18.565 error, 0 crash |
| excluded | 35 with stub type, 2 for recursion above 16 levels |

This is a smoke test **of the originals**: there is no differential yet, because the aggregates have not been decompiled.

## Layout [PROOF]

- `0x140188d10(self,i)` = `self[+0x18] + i*0xC0`. Stride **0xC0** confirmed.
- Primitive instance (`DT_*`): 0x38 bytes, `vtable` and `nome`. Composite instance: `+0x18` fields, `+0x20` n, `+0x58` next.
- `n` includes the sentinel (`nome==NULL`). The `+0x10` of struct/variant (`0x140181c70`) returns the sentinel's `offset`. `0x1406f7e30` walks `n-1`; `0x1406f84f0` stops at the sentinel.
- `+0x10` of FIXEDARRAY, VARIABLEARRAY, CSTRING, CHARARRAY and FLAG asserts: **they cannot be an element type**.

## In the image

The instances exist in `.data`, but incomplete: only the **base** `vtable` (`XTypeDescriptor`, `0x140fce828`) and `nome`. Derived vtable, `+0x18/+0x20` and the field arrays (BSS, zeroed) only appear after the initializers. The vector globals (`0x14146e280..e2b0`) are also BSS. [PROOF]

Examples (instances):

| type | instance |
|---|---|
| FIXEDARRAY / VARIABLEARRAY / CSTRING / OPTIONAL | `0x1413e0748` / `0780` / `07f0` / `0828` |
| CHARARRAY / FLAG | `0x1413e05c0` / `06d8` |
| Variant (only one: `DspEffect`) | `0x1413f6180`, fields `0x1416ca6c0` |
| struct `LevelArea` (size 40) | `0x1413fbea0`, fields `0x141707680`, init `0x14005af40` + `0x14005c1c0` |

## Initializers

Entries of the `.CRT$XC` array (`0x140fc2918..0x140fc6d10`), **in array order**, filtered by `work/ref/func-nomeadas-tab.csv` (it is in the main checkout):

- names `reg_type_*`, `fields_*`, `init_VariantTypeDescriptor*`, `init_TypeDescriptorClass*`;
- plus `0x14002d0a0`, `0x14002d0c0` (instances `0x14146f158/f190`, without them 18 fields are left without a vtable);
- plus `0x14004a860` (builds the variant fields).

Then, the pass the game does at `0x1408a60e0`: for each type in the list `[0x14146f1d0]` (next at `+0x58`), for each field up to the sentinel, call `0x140189820(campo)`. Without it `bits` stays 0.

Environment the runner needs to provide (beyond what `bits_runner` already does):

| item | reason |
|---|---|
| map the image RWX (or re-protect afterwards) | initializers write to `.data`/BSS |
| `0x140c71174` (atexit) → `ret 0` | CRT not initialized |
| `0x140c70ed4` / `0x140c70e68` (static init) → stubs: if `*g==0` writes -1; footer writes 1 | they use CRT |
| `gs` pointing to a fake TEB: `[gs:0x58]` → TLS vector, epoch at `+0x60` = `INT32_MIN` | per-thread statics |
| `0x140170f40` (log) → stub | already exists |

## Plan per aggregate

Common: initialize once; `out` and arenas at the **same addresses** for original and ours (snapshot, reset, compare return, stream, whole `out`, arena and log). `out` starts identical and zeroed or with a pattern.

**Important:** inside the recursion the calls go through the vtable, so "our aggregate" would call original leaves. That already validates the aggregate. To validate end to end, write our pointers (`ms_abi`) into slot `+0x108` of the classes during the "ours" round and restore afterwards.

| function | real data available (fields) | prepare | edges (mutate a copy of the descriptor) |
|---|---|---|---|
| `6f7e30` struct | 687 types | nothing besides the pointers of the internal arrays | struct with only the sentinel (`n=1`). `n=0` gives a huge loop: do not test |
| `6f8090` fixed | 149 (13 with count in the stream) | nothing if simple element | count > max (ret 2), negative count |
| `6f82b0` optional | 56 | `out+tam(E)` initialized the same (read failure uses the old value) | short stream |
| `6f8370` var/cstring | 226 + 10 | `*(void**)out` = block of `256*tam(E)`, recursive; SerializeData at `out+serialize_off` | count 0 and 255, short stream |
| `6f84f0` variant | 1 (`DspEffect`, 47 branches, disc at `out+0`, tags 0..9) | write the discriminator into `out` beforehand | disc without a matching tag |
| `6f7f60` char array | 107 | `out` >= `max_count` | `len >= max` (ret 2), `bits=32` with negative len |
| `6f8190` flag | 46 | `*out` with random pattern | `flag_bit` 0..31 and >= 32 (bts uses mod 32) |

In the prototype, to save arena, all elements of a variable array share the same child blocks. It holds as is, since both sides receive the same preparation.

## DT_FLAG and DT_CHARARRAY with synthetic CampoDesc: **yes**

Non-recursive and they ignore `self`. [PROOF]

- FLAG: only `+0x60`.
- CHARARRAY: `+0x4c` (bits) and `+0x44` (max).

**Attention:** `CampoDesc` in `include/d3priv/bits.hpp` has `sizeof == 0x50`; FLAG reads at `+0x60` (and the variant at `+0x78`). The struct needs to grow to `0xC0` (adjust the `static_assert`).

## Suggested order

1. `6f8190` and `6f7f60` (synthetic, directly in `bits_runner`).
2. Real descriptor loader in the runner (the init section of the prototype).
3. `6f7e30`, `6f8090`, `6f82b0`; then `6f8370` and `6f84f0`.

## Limits and assumptions

- That the initializer filter covers **all** the game's types is an [ASSUMPTION]; it covers everything the 687 composites reference.
- Meaning of the `flags` bits beyond `0x08/0x10/0x80`: not investigated.
- 37 structs were left out of the test (stubs and deeply recursive ones).
- `l2b-proto/proto.cpp`: throwaway prototype (maps, initializes, dumps, smoke). Reads `inits.txt` and `vt.txt` from the current directory: the list above and `endereço classe` from `work/rtti_vtables.json`.

# Phase 2 L2g: AttributeCompressor (D3 2.8.0 x64), result

Exe `753d5f79…`. **Not committed.** **[PROOF]** = pseudocode, assembly or execution. **[ASSUMPTION]** = inference.

## Delivered (12 functions, `d3priv::`)

| address | ours | what it is |
|---|---|---|
| `8c0510` / `8c06c0` | `attr_uncompressed_ler/gravar` | type 0 |
| `8c03a0` / `8c0530` | `attr_boundedint_ler/gravar` | type 1 |
| `8c0430` / `8c05a0` | `attr_float16_ler/gravar` | type 3 |
| `8c0480` / `8c0600` | `attr_floatvar_ler/gravar` | type 4 |
| `8c00c0` / `8c0160` | `attr_ler` / `attr_gravar` | dispatch by table |
| `77c4f0` | `attr_compressor_de` | accessor |
| `8c0080` | `attr_chave` | `(tem ? param : -1) << 12 \| id` |

Files: `include/d3priv/attr.hpp`, `src/portable/attr.cpp`, `tools/attr_runner.cpp`, `CMakeLists.txt`.
The dispatch uses the global `g_attr_tabela` (the host points it to `0x14176ac30`).

## Validation

```
cmake -S . -B <build> && cmake --build <build> --target attr_runner
<build>/attr_runner <D3_280_x64.exe> 200000 --seed 7       # e --seed 12345
```

| seed | cases | differences |
|---|---|---|
| 7 | 3.802.000 | 0 |
| 12345 | 3.802.000 | 0 |

200.000 cases per row (the out-of-range abort has 2.000):
- **A, differential** (return, stream, buffer with guards, whole `AttrVal`, log count): the 12 targets, plus null compressor in `8c00c0` and index beyond the table in `8c0160`.
- **B, round trip** (writes original/ours × reads original/ours): the 4 classes and the dispatch.
- **C, abort** (`8c0530` outside `[min,max]`, in fork): both sides exit at the assert, without writing.

`ctest`: 10/10, with 3 skipped (`*_vs_original`, without `D3_EXE`/Unicorn).

### Negative control (mutated copies of `attr.cpp`)

| mutation | result |
|---|---|
| float threshold `<` → `<=` | 2.453 diffs |
| without the out-of-range log in the BoundedInt `ler` | 44.137 diffs |
| `id > 0x5CC` → `0x5CD` | **0 diffs in the 1st version of the runner**; 3.593 after the fix |
| Uncompressed `ler` only writes if ok | 107.946 diffs |

The fix was to plant a compressor in entries `0x5CD..0x5CF`: the memory there is zero, and the null branch hid the limit.

## Real table [PROOF, execution]

`0x1400907f0` ran in the runner (only alloc, atexit and log redirected) and the table was used in the dispatch tests.
- 1485 ids (`0..0x5CC`), 38 shared objects.
- uncompressed 579, boundedint 564, float16 219, floatvar 121: matches the factory calls of L2f.
- The 35 `(min,max)` pairs match; `bits` consistent in all.
- **New:** ids `0x4C7` and `0x4C8` have a **null** compressor. `8c00c0` returns 2; `8c0160` would dereference null (crash in the original). Ours replicates this: do not call `attr_gravar` with these ids. This was not tested in `gravar`.

## Fidelity: details

- `8c0600`: NaN and `|f| >= 65536` go in 32 bits [PROOF, `comiss`].
- Space in `gravar`: `limite < pos + n`, unsigned 64 bits; `8c0530` tests space before the range.
- Uncompressed `attr_ler` writes to `val` even on error.

## Risks and limits

- No detour: nothing went into the DLL (`funcoes.lista`/`gen.py` untouched), so there is no in-game test.
- The assert of `8c0530` becomes `g_bits_abort`/`std::abort` (without the original message), as in the L2d encoders.
- Synthetic objects cover parameters outside the real ones (bits 0..32, ranges 0/1 and 32-bit); the real ones come in through the dispatch.
- `work/` is in `.gitignore`: this file exists **only in the worktree**; copy before `clean`.

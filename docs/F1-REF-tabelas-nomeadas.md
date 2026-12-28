# Pointer tables without RTTI — what they dispatch

Target: `D3_280_x64.exe` (sha256 753d5f79…). Static analysis (capstone over bytes read by static analysis; Ghidra decompilation for the consumers).

## Result
3523 functions with a name in `func-nomeadas-tab.csv`: **2252 strong**, **1271 hypothesis**.
Of the hypotheses, 826 are **generic** names (`dyn_init_*` and their `atexit_`), which only tell the function's role. Names with content: 2697.
1207 rows are destructors registered by `atexit`: they are not in the table, and the `tabela`/`indice` columns are those of the initializer that registers them.

## 1. 0x140fc4f08, 0x140fc3c80, 0x140fc5d30 and neighbors: `.CRT$XC` array (C++ static initializers)
**They are not dispatch tables.** The briefing's hypothesis is refuted.

**Proof:** `__scrt_common_main_seh` (`0x140c71270`) calls `_initterm(&DAT_140fc2918, &DAT_140fc6d10)`. `refscan` split this single array into 85 "tables", breaking at nulls and at entries outside the catalog. Every non-null pointer of the interval (2174) is called once, in order, before WinMain. There is no index that maps to names.
(`_initterm_e(0x140fc6d38, 0x140fc6d50)` is the C initializer array.)

**What the initializers do**
- **686 register a `ComplexTypeDescriptor`** (vtable `0x140fce978`, confirmed by RTTI). The struct name is the static string at `objeto+8`; `+0x18` points to the field array; `+0x20` is the number of entries. Name: `reg_type_<Struct>`.
- **686 build the field array** of each of these structs (entries of 0xC0 bytes, via `0x1401895e0` and variants). The link is by the array address. Name: `fields_<Struct>`.
  Check: in 534 the number of constructor calls equals `n`; in 152 it is smaller (the rest would be filled inline: assumption); in none is it larger, and no write leaves `[F, F+n*0xC0)`.
- The primitive types write RTTI vtables `TypeDescriptorClass_DT_*`: `reg_type_DT_*`.
- The others get `init_<1ª string>` (hypothesis), `init_<classe RTTI>_<global>` (strong) or `dyn_init_<n>` (generic).
- The `init_ui_*` call `0x14017da10` with `UI_*` strings; M3 already covers the UI actions, and the name here is only the 1st string.

Largest slices (count of CSV rows per slice):

| table | entries | reg_type | fields | init_ | generic | atexit (outside the table) |
|---|---|---|---|---|---|---|
| `0x140fc4f08` | 320 | 160 | 160 | 0 | 0 | 160 |
| `0x140fc3c80` | 192 | 95 | 95 | 2 | 0 | 97 |
| `0x140fc5d30` | 161 | 25 | 25 | 99 | 12 | 135 |
| `0x140fc3238` | 88 | 38 | 38 | 1 | 11 | 49 |
| `0x140fc4aa0` | 68 | 34 | 34 | 0 | 0 | 34 |
| `0x140fc3a58` | 67 | 38 | 18 | 1 | 10 | 44 |
| `0x140fc2be0` | 62 | 31 | 31 | 0 | 0 | 31 |
| `0x140fc4340` | 59 | 28 | 28 | 3 | 0 | 30 |
| `0x140fc37a8` | 58 | 4 | 4 | 45 | 5 | 49 |
| `0x140fc4d20` | 56 | 27 | 27 | 0 | 2 | 29 |
| `0x140fc5ab0` | 55 | 3 | 3 | 0 | 49 | 52 |
| `0x140fc4520` | 52 | 25 | 25 | 0 | 2 | 26 |

Naming method: linear interpretation of each initializer (constants, global writes, calls). Conditional branches are not followed; they are rare (38 functions).

## 2. 0x1411b9d48 / 0x1411b9e30 / 0x1411b9f58: kernels chosen by CPUID
Consumer `0x140109820` (also an initializer): copies one of three blocks of 40 qwords to `0x141841f50`: `0x1411b9e10` (AVX), `0x1411b9cd0` (SSE) or `0x1411b9f50` (no SSE). Slot 0 (0x10/0x10/0x4) is not a pointer.
**Proof:** selection and copy. **Assumption:** that they are FMOD DSP routines (there are `fmod_codec.cpp` strings nearby). Name `kern_<variantes>_s<slot>`: "strong" applies only to variant and slot.

## 3. 0x14118b1b0 and 0x14118e500/0x14118e550: libcurl `struct Curl_ssl`
`multi` structs (`0x14118b190`, compared at `0x140c3aab0`) and `schannel` (`0x14118e4e0`, pointed to by `0x141414940` and `0x141414a30`).
**Proof:** `multi`/`schannel` strings, `curl 8.4.0` in the binary, and the layout of `lib/vtls/vtls_int.h` of tag curl-8_4_0 fits (nulls in `attach_data`/`detach_data`). Field names = strong. Shared generic stubs (`0x140113ee0`, `0x140113ef0`, `0x140113190`, `0x1401857e0`, `0x140181b60`) were not named.

## 4. 0x1413de050: late-binding stubs
`0x140119040`/`0x1401190a0` call `0x14011d430` (tests the Windows version) and jump through their own slot, which `0x14011d430` rewrites with the chosen implementation. `0x140119100` repeats this in slots 2 to 33. **Assumption:** `Blizzard::Thread` primitives (neighboring strings).
`0x1413de170` and `0x1413de800` contain only the stub `0x140113ef0` repeated (consumers: `0x140119100` for the first; the second was not analyzed). Nothing to name.

## 5. Without enough proof (name by index, hypothesis)
- `0x1411c3178`, `0x1411d3608`: probably FreeType (BDF/PCF and `sfnt-table`/`tt-cmaps` strings nearby).
- `0x1411b9468`: probably FMOD (`fmod_profile.cpp`).
- `0x1411fdae8`: part of a group of tables pointed to by `0x1411f55b8..`; library not identified.

## Not covered
The other tables without RTTI outside `.CRT$XC` (1474 rows in the original CSV counting the ones above; 1077 have only 1 entry) were not analyzed one by one.

## Caveat about the catalog
472 addresses of the CSV are not function starts in `ghidra.txt`: they are initializers and `atexit` destructors that the catalog does not list (the initializers are in fact functions, since `_initterm` calls them). Anyone importing the CSV through the catalog needs to create these functions first.

## Reproduce
In `work/ref/`, with the bridge on 7813: `python3 dump.py && python3 nomeia.py && python3 extra.py && python3 md.py`. `nomeia.py`/`extra.py` read the CSVs from `work/ref/` and the catalog `work/ghidra.txt`.

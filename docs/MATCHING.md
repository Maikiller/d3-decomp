# D3 decomp — MATCHING architecture (wowdecomp style)

**Purpose:** build OUR `D3_280_x64.exe` **byte-identical** to the original from
our source. The "done" criterion for a function = our C++ compiled with the
**original toolchain** produces **the same bytes**. Progress = **% of functions matched**.

## Target / toolchain
- Original: PE32+ x64, ImageBase `0x140000000`, entry `0x140c713e4`, sha256 `753d5f79…`.
- Compiler: **MSVC 19.42.34435 / VS 2022 17.12 / toolset v143**, linker 14.42 (from the Rich header).
- Exact flags (/O2 /Ob? /GS- etc.): infer by asm-diff. Build on Windows/Windows build host on `H:\`.

## Phases
- **Phase 0 — lossless splat (DONE):**
  - `tools/splat/manifest.json`: sections, data dirs, base, entry, sha256.
  - `tools/splat/functions_pdata.csv`: **70.063 functions** (RUNTIME_FUNCTION of `.pdata`),
    covering 14,5 MB of 15,7 MB of `.text`.
  - **Proof:** carving the file into [headers | sections | gaps | overlay] reassembles
    **byte-identical** (sha256 matches). Our offset map is exact.
  - `tools/splat/slots_text.csv`: function slots joining `.pdata` + F1 map →
    **94,3% of `.text` covered** (14,85/15,75 MB). The ~0,9 MB remaining are almost
    all `int3` padding between functions; a few blocks of 3–17 KB are left to investigate
    (e.g. `0x14000f8bc` 17 KB — probably data-in-text / jump tables).
- **Phase 1 — byte-identical baseline (DONE, incremental):** `tools/build_exe.py` templates
  on the original and **injects the bytes that WE compiled** (matched) per function; the non-matched
  ones use the original bytes. With 1 matched function injected (`sub_140001000`, offset 0x400),
  `sha256(out/D3_280_x64.exe) == original` → **byte-identical**. With each matched function, more
  of the image comes from our source; the build **always** produces the byte-identical exe as long as the
  matched ones match. Ledger in `docs/data/matched.csv`, bytes in `src/matched/*.bin`.
  - **Stretch (future):** pure relink via `link.exe` + data defined in the source (today the
    data/`.rsrc`/headers/cert come from the original as a template — ongoing decomp standard).
  - Note: the generated image (`out/`) is Blizzard's own as long as it matches 100% — NOT versioned.
- **Phase 2 — asm-diff:** compare the bytes of OUR compiled function × original.
- **Phase 3 — match function by function:** write C++ → compile → asm-diff → iterate until
  0 byte diff, replacing the raw one. **Seeds:** the ~1.720 behavior reimpls
  (they are not matching, but speed up writing).

## What does NOT count
0-diff behavior (differential harness) **is not matching**. Only identical bytes count.

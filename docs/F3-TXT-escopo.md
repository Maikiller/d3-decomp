# Phase 3 — scope of the pure text / string / data util leaves (analysis only)

Date: 2026-12-24. Binary `D3_280_x64.exe`, sha256 `753d5f79…dd23cc4`. Full list: `txt-puras.csv`.
Addresses below without the `0x140` prefix.

## Method

- **[PROOF]** Direct analysis on the exe (read-only) with `.pdata` + capstone. The static analysis answered `pronto`, but
  `procedure_pseudo_code` of `10f910` did not return in 60 s. There is no pseudocode in this scope.
- Purity sweep by direct call closure: 59.281 functions, 8.127 without a mark (no indirect call,
  TLS, lock, `.data` other than the cookie, nor import other than mem*/str*/math).
- Excluded the `0x140…` addresses cited in `src/`, `include/`, `tools/`, `tests/`, `config/`.
- **[PROOF]** The math comes from the assembly read. **[ASSUMPTION]** Names, semantics and struct layouts.
- **Limits:** I only read the candidates selected by constant, byte loop and neighborhood; I did not read the ~1.400
  marked by the heuristic. Leaves without `.pdata` that are only called by pointer are outside the sweep
  (the 10 comparators of the CSV came from the `lea` in the callers of `qsort`/`bsearch`, and the purity closure does not cover them).
- `f1-m4-grupos-jogo.csv` barely helped: the string library (`10ef00–110c40`) has no group.

## Count

| Class | Count |
|---|---|
| pure, LOTE1 | 20 |
| pure, batch 2 | 79 |
| state (sample) | 19 |

## LOTE1 (20)

| Family | Functions | Generator |
|---|---|---|
| C string (7) | `110500` `10f460` `10fb00` `10f400` `10ef30` `10f070` `10fe80` | G-cstr, G-par, G-copia, G-busca |
| UTF-8/16 (7) | `10f100` `1102e0` `110400` `10fb50` `10f800` `10f5e0` `10f910` | G-cp, G-utf8, G-utf16 |
| Number ↔ text and bytes (6) | `b1c5e0` `b1c6c0` `b1c970` (+`b1c7c0`) `c1d8b0` `b1be50` `180cb0` | G-int, G-bytes, G-hex, G-u64 |

Order: `110500` and copies → searches (need `strncmp` in the IAT) → `10f100`/`1102e0`/`110400` → block
conversions → numbers.

## Generators

Mix ~80% directed and ~20% raw bytes. Every input buffer ends in NUL inside a page with
slack; outputs pre-filled with the same pattern on both sides and compared whole (catches extra writes).

- **G-cstr:** length 0–300, small alphabet, bytes ≥ 0x80.
- **G-par:** pair with common prefix, equal, one a prefix of the other, same pointer, NULL.
- **G-copia:** cap in {0, 1, len-1, len, len+1}; dst with and without NUL inside cap; src NULL.
- **G-busca:** needle extracted from the haystack (start, middle, end), absent, empty, longer; n negative, 0 and short.
- **G-cp:** boundaries 7F/80, 7FF/800, FFFF/10000, 1FFFFF, 3FFFFFF, 7FFFFFFF, 80000000, surrogates.
- **G-utf8:** valid, truncated, loose continuation, overlong, lead F8–FF, encoded surrogate, > 10FFFF;
  cap around the exact size; `n` -1 and explicit.
- **G-utf16:** valid pair, high without low, loose low, high in the last unit; exact and smaller cap.
- **G-int:** 0, ±1, ±9, ±10, powers of 10 ± 1, INT_MIN/MAX in widths 32 and 64.
- **G-bytes / G-hex:** n 0–64; uppercase, lowercase, letters g–z, punctuation, NUL in the middle.
- **G-u64:** 0, powers of 2 ± 1, random bits.
- Batch 2: **G-caminho** (`/`, `\`, dots, repeated, root), **G-num** (sign, `0x`, octal, base 2–36,
  overflow), **G-cmp** (structs with tied fields, extremes, NaN).

## Pitfalls

1. **Surrogate:** `10f100` and `10f5e0` do not reject a loose surrogate (3 bytes come out). `10f910` and `10f100` do not
   behave like a strict encoder; do not use `std::codecvt`.
2. **Old UTF-8:** up to 6 bytes. `10f100` replaces only > 7FFFFFFF with U+FFFD; `10f910` replaces > 10FFFF.
3. **Unbounded read:** `1102e0` receives no size; `10f910` checks the lead length against the end,
   but with `n` < 0 the end is the maximum. Buffer with slack.
4. **Jump tables** inside `.text` (`10f5e0`, `10f910`, `1102e0`, `110980`): linear disassembly runs
   over them.
5. **IAT:** `10fcc0` (and therefore `10ef30`, `10f070`) calls `strncmp`; `c7437a`/`c74374`/`c74380`/`c74386`/
   `c7438c`/`c74392` are thunks of `memmove`/`memcpy`/`strchr`/`strstr`/`memcmp`/`memset`. The runner needs
   to fill in these entries. Compare only what the original uses from the return (sign of `memcmp`).
6. **Division:** divisions by 10 and 1e9 are by multiplication. Real `div` by `base` in `c1c940`/`c1ca50`
   (batch 2): base 0 crashes; generate only base ≥ 2.
7. **Parse overflow:** `c1c940`/`c1ca50` mark overflow by `bool`; `b1be50` does not mark it (shifts and loses the
   high bits) and accepts letters g–z as digits 16–35.
8. **Overflow in comparator:** `41d970`, `830fa0`, `1d8340` return the subtraction; do not replace with `<`/`>`.
9. **Aliasing:** `10f400`, `1105a0`, `110460` and `1101b0` read and write the same buffer; include `src == dst`
   and partial overlap (with `dst` before `src` it may run up to the limit).
10. **Unguarded `cap - 1`:** `1789a0` with cap 0; `1892b0` with n ≤ 0 reads before the buffer.
11. **Pointers to `.rdata`:** `10fda0`/`10fdb0`/`10fe20` return the exe's empty string with NULL; compare
    as "outside the buffer".
12. **Returns:** `bool` functions only set `al`; `110500` returns 64 bits.
13. **6 arguments:** `10f5e0` and `10f910`; 5: `c1d8b0`. Check what `gen.py` supports.

## State (Phase 4)

- **[PROOF]** Depend on the CRT locale: `10ff90`, `1100a0` (`isalnum`), `110c40` (`isspace`), `110d00`
  (`tolower`), `10f4a0`/`10efd0` (`_stricmp`/`_strnicmp`).
- **[PROOF]** ANSI conversion by Win32: `10f220`, `10f500`. Float parse by CRT: `b1c4f0`, `c1c2e0`,
  `189150`. Format by `vsprintf` or indirect call: `1102a0`, `110d60`.
- **[PROOF]** Comparators that read a global: `3a82a0`, `7009b0`.
- **Not found [ASSUMPTION]:** own float parse/format, base64 and crc/adler outside the already barred layer.
  I only searched by constant and neighborhood; that does not prove they do not exist.

## Batch 2 (suggested order)

1. Paths (`10fda0`…`110b70`, `1105a0`): same library as LOTE1, single generator.
2. `ca6b80–ca7050` (ASCII and UTF-8 string) and the comparators.
3. Own format (`b75280`–`b75ff0`, `c1b980`, `c1ba60`, `c1bfc0`).
4. Integer parse (`c1c2b0`–`c1ca50`): pin the signature first (args on the stack).
5. Before porting, confirm whether `c67520` and `c6e060–c6e1e0` are a third-party library **[ASSUMPTION]**
   (IP and X.509 parser); if they are, they stay out.

Not listed: the family of stateful UTF-8 decoding (`b6e3d0–b6f300`, `c1b550–c1b710`; `c1b830` is already
ported) and the trees (`113b10`, `113740`, `176a70`, `176cb0`), which require a linked struct generator.

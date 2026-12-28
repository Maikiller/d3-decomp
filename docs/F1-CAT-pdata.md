# CATALOG track: expansion via .pdata

**Result: .pdata adds no function.** All 52.591 non-chained starts are already in the catalog.
`ghidra-v2.txt` is byte-for-byte identical to `work/ghidra.txt`
(sha256 `79f028b786ef348b4ecd4e41c7496d164021a19034b49b4309ad8e8072a2adf5`) and `novas-funcoes.txt` is empty (0 lines).

Binary: `D3_280_x64.exe`, sha256 `753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4`,
read by static analysis (Ghidra 12.1.4). Image base `0x140000000`, confirmed in `list_segments`.

## Numbers (proof: reading the binary)

| item | value |
|---|---|
| `.text` | `0x140001000`–`0x140fc0a00` |
| `.pdata` | `0x141873000`–`0x141940600` (841.216 bytes; 460 null bytes at the end) |
| `.pdata` entries | **70.063** |
| chained discarded (`UNW_FLAG_CHAININFO`) | **17.472** |
| primary starts | **52.591** |
| **new** functions | **0** |
| catalog v2 | 59.680 F (same as the old one) |
| catalog without a `.pdata` entry | 7.089 |
| `.pdata` coverage of `.text` | 15.219.990 of 16.513.536 bytes (92,17%) |

`UNWIND_INFO` flags: 0 = 27.629; 1 = 37; 2 = 14.182; 3 = 10.743; 4 = 17.472. Version 1 in all of them.
No indirect entry (bit 0 of UnwindRVA) and no `UNWIND_INFO` outside `.rdata`.
The entries are sorted, without overlap and all inside `.text`.

## Cross-check

- NEW in `func-em-tabela.txt` (19.953): **0**. In `-rva` and `-abs`: 0.
- NEW in `func-eh4.txt` (4.455): **0**.
- The zeros follow from there being no new ones. The addresses in these files were already all in the catalog.

## Proof of the format

First 48 bytes of `.pdata` (`0x141873000`):

```
e0100000 8e150000 58513a01   begin 0x10e0  end 0x158e  unwind 0x13a5158
90150000 d4150000 c8b92501   begin 0x1590  end 0x15d4  unwind 0x125b9c8
e0150000 24180000 c8b92501   begin 0x15e0  end 0x1824  unwind 0x125b9c8
30180000 741a0000 c8b92501   begin 0x1830  end 0x1a74  unwind 0x125b9c8
```

- `UNWIND_INFO` at `0x1413a5158`: `01 39 0b 00` (version 1, flags 0: primary).
- `UNWIND_INFO` at `0x14125b9c8`: `01 0a 04 00` (version 1, flags 0).
- Chained `0x140002766`–`0x140002e0d`, `UNWIND_INFO` at `0x1413a5230`: `21 2c 08 00 …` (`0x21` = version 1, flags 4).

## Where the "no function" targets are (extra finding, `alvos.py`)

**The 472 nomeia-tab targets** (functions from `func-nomeadas-tab.csv` outside the catalog; count reproduced exactly):
- **None has a `.pdata` entry or falls in a catalog `R` range.** 459 come right after `CC`/`C3`, 13 do not; 471 are 16-aligned.
- Example `0x14002c490`: `48 8d 0d …  e9 …  cc cc` (`lea rcx,[rip+…]; jmp …`), a leaf stub with no prologue.
- On x64, a leaf function that does not touch the stack does not need a `.pdata` entry.

**The ~9.925 of refscan2:** the list was not saved and the exact criterion is not available, so **I did not reproduce the number**.
My recalculation (4-aligned DWORD from `.rdata`/`.data`, RVA in `.text`, 16-aligned, outside the catalog) gave **8.011**:

| where it falls | qty |
|---|---|
| middle of a primary entry | 3.492 |
| middle of a chained entry | 341 |
| start of a chained entry | 529 |
| no `.pdata`, inside a catalog range | 313 |
| no `.pdata`, outside a range, after `CC`/`C3` | 1.851 |
| no `.pdata`, outside a range, others | 1.485 |

This set contains noise: any DWORD can look like an RVA.

## Limits and caveats

- **Diverging ends (measured):** across the 52.591 common starts, the catalog `R` range that contains the start ends equal to
  `EndRVA` in 43.735, after it in 5.703 and before it in 3.153. The old `R` were kept, as the briefing asks.
- **Chained fragments outside the catalog:** 49 chained entries start outside any `R` range
  (e.g. `0x1401bae8f`, `0x1401baf10`, `0x140214da8`). They are continuations, so they did not become functions.
- **Assumption:** the zero new ones is explained by Ghidra already using `.pdata` to create functions. I did not verify this in Ghidra.

## Recommendation (hypothesis, not executed)

The premise "`.pdata` recovers what is missing" is not confirmed. The missing-function candidates are leaves without `.pdata`.
The next step would be to create them from the referenced addresses: first the 472 (initializers and `atexit`, already
named), then the "outside a range after `CC`/`C3`" targets, validating each one by disassembly.

## Reproduce

At the repository root, with static analysis warmed up:
`python3 -I work/cat/pdata.py` (generates both outputs and prints the numbers) and `python3 -I work/cat/alvos.py` (targets section).

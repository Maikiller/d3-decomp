# CATALOG track: leaf functions from reference targets

**Result: 472 candidates, 472 accepted, 0 rejected.** The catalog goes from 59.680 to **60.152** functions.

Binary `D3_280_x64.exe` (sha256 `753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4`),
`.text` read by static analysis and disassembled locally with capstone 5.0.7.

## Candidates

| source | addresses | outside the catalog |
|---|---|---|
| `func-em-tabela.txt` | 19.953 | 0 |
| `func-em-tabela-rva.txt` | 7.459 | 0 |
| nomeia-tab (`f1-ref-func-nomeadas-tab.csv`) | 3.523 distinct | **472** |

All candidates come from nomeia-tab. The other two lists were already entirely in the catalog.

## Acceptance rule (`leaf.py`)

1. Before the target: `CC`, `C3`, alignment `nop`, or (16-aligned target / immediate `jmp`) a `jmp` that ends the previous function.
2. Outside the catalog's `R` ranges.
3. Flow followed from the target: everything disassembles, every path ends in `ret`/`jmp`/`int3`, without invading the next
   catalog function, without overlapping another accepted leaf.

## Numbers (proof: reading the binary)

| item | value |
|---|---|
| preceded by `CC` | 344 |
| preceded by `C3` | 115 |
| preceded by `jmp rel32` (`E9`) | 12 |
| preceded by `jmp [rip+d]` (`48 FF 25`) | 1 (`0x1400464b0`) |
| 16-aligned | 471 |
| last byte of the body: `jmp` / `ret` (highest address) | 275 / 197 |
| size min / median / max | 8 / 19 / 451 bytes |
| total bytes | 13.223 |
| with `call` / that touch `rsp` or do `push` | 0 / 0 (true leaves) |
| bodies with gaps | 0 |
| **accepted among the 4.163 orphans** | **0** |

The zero among orphans is expected: `sem-chamador.txt` only has functions that are already in the catalog (0 of the 21.747 outside it).
These 472 are new functions, so they do not reduce the number of orphans.

`0x1400464b0` was rejected on the 1st run, because the rule did not account for an indirect `jmp` before the target.
I added the case, since the target is 16-aligned and the `jmp` ends the previous function.

## Proof: bytes before the target and first instructions

```
0x14002c490  antes: cc cc cc cc cc cc
  48 8d 0d 81 9e 43 01            lea rcx, [rip+0x1439e81]
  e9 14 96 0f 00                  jmp 0x140125ab0                 fim 0x14002c49c
0x14002c2f0  antes: 28 e9 84 4e c4 00   (jmp rel32 da função anterior)
  48 8d 0d 19 cc f8 00            lea rcx, [rip+0xf8cc19]
  e9 78 4e c4 00                  jmp 0x140c71174                 fim 0x14002c2fc
0x1400464b0  antes: ff 25 f8 c1 f7 00   (jmp indireto da função anterior)
  48 8d 0d b9 0c 45 01            lea rcx, [rip+0x1450cb9]
  e9 34 e3 1a 00                  jmp 0x1401f47f0                 fim 0x1400464bc
0x140046790  antes: 05 ad 80 5e 01 c3
  48 8b 0d 29 82 3a 01            mov rcx, [rip+0x13a8229]
  48 c7 c0 ff ff ff ff            mov rax, -1
  66 90                           nop
  48 ff c0                        inc rax
  80 3c 01 00                     cmp byte ptr [rcx+rax], 0
  75 f7                           jne 0x1400467a0                 fim 0x1400467b0
0x140fc0980  antes: e9 61 52 1b ff c3
  48 b8 00 00 00 00 00 00 00 80   movabs rax, 0x8000000000000000
  48 85 05 8f 6e 46 00            test [rip+0x466e8f], rax
  75 0c                           jne 0x140fc099f
  48 8b 0d 76 6e 46 00            mov rcx, [rip+0x466e76]
  e9 41 52 1b ff                  jmp (cauda)
  c3                              ret                             fim 0x140fc09a0
```

Check in Ghidra (`inspect_native_instruction` and `resolve_containing_procedure`), at `0x14002c490`,
`0x140046790`, `0x1400464b0` and `0x140fc0980`: the first instruction decodes the same and there is no procedure at the address.
This is a sample of 4, not of the 472.

## Outputs

- `leaf-novas.txt`: 472 lines `inicio fim` (exclusive end).
- `ghidra-v2.txt`: old catalog with the 472 `F`/`R` inserted in order. No old line was lost (the script checks).
- `leaf.py`: reproduces everything with `python3 -I work/cat/leaf.py`.

## Limits (assumption x proof)

- **Assumption:** the "end" comes from the static flow; there is no `.pdata` to confirm it.
- **No edges:** I did not generate `C`/`J` lines for the new functions.
- **Out of scope, not added:** six tail `jmp` destinations of these leaves are also not in the catalog:
  `0x140125ab0`, `0x14012f8a0`, `0x1404f9c40`, `0x1404fe4d0`, `0x140a86bd0`, `0x140ad1810`.
  None falls in an `R` range. They are candidates for a next round; I did not validate them.
- `func-em-tabela-abs.txt` was not among the briefing inputs; I checked that it also has no address outside the catalog.

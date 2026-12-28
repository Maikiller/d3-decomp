# Matching

A function is done when our source, compiled with the original compiler, gives the same bytes as
the game. Equivalent behaviour is not enough.

## Target

| | |
|---|---|
| Executable | Diablo III 2.8.0, PE32+ x64, image base `0x140000000` |
| SHA-256 | `753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4` |
| Compiler | MSVC 19.42.34435 (Visual Studio 2022 17.12, toolset 14.42), from the Rich header |
| Usual flags | `/O2 /GS-`; C++ sources add `/TP`, and `/EHsc` or `/EHa` when there is unwinding |

## Levels of proof

`tools/match.py` compiles the source, applies the relocations of the object file and compares
every byte with the original.

| `proof` | `refs` | Meaning |
|---|---|---|
| `exact` | `none` | Same bytes, and the function refers to nothing outside itself |
| `exact` | `proven` | Same bytes, and every target is known from our side: the symbol name carries its address, or it is a constant whose contents were compared |
| `exact` | `derived` | Same code, but the address of at least one symbol was read from the original, because its name does not carry one |
| `scaffold` | | Same bytes, but the source needs invented code: a made-up parent function for an exception funclet, or a wrong body for another function of the game. Not counted as done |
| `struct` | | Same code, but a reference is wrong: another address, another constant, or one symbol used for two addresses. Not counted as done |

To turn `derived` into `proven`, name the symbols after their addresses: `sub_140176250` for
functions, `g_14146dcf0` for data. Do not use placeholder strings or numbers: constants are
compared too.

## Setup

The tools are configured through environment variables:

| Variable | Value |
|---|---|
| `D3_EXE` | Path of the game executable (default: `D3_280_x64.exe` at the repository root) |
| `D3_MSVC` | Toolset folder, such as `C:\...\VC\Tools\MSVC\14.42.34433` |
| `D3_WINSDK` | SDK include folder, such as `C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0` |
| `D3_JOBS` | Parallel compiler processes (default: 4) |

The toolset folder is named `14.42.34433`, but its `cl.exe` must report 19.42.34435. The tools
stop if it reports anything else.

To compile on another machine, also set:

| Variable | Value |
|---|---|
| `D3_BUILD_HOST` | `user@host` of a Windows machine with OpenSSH |
| `D3_BUILD_DIR` | An existing scratch folder on that machine, without spaces, such as `C:\d3build` |
| `D3_SSH`, `D3_SCP` | Commands to use instead of `ssh` and `scp` (optional) |

Use an SSH key. Each run creates its own subfolder and removes it at the end.

## Working on a function

1. Pick one with `tools/ledger.py todo` and disassemble it from your copy of the game.
2. Write `src/nonmatching/sub_<address>.c`.
3. Run `tools/match.py try 0x<address> --flags "/O2 /GS-"`. It prints the first difference.
4. When it matches, repeat with `--save`: the source moves to `src/matched/` and the ledger is
   updated.

Hints:

- Local arrays need `/GS-`: the game was built without stack cookies.
- Exception funclets and generated destructors come out of the parent that makes the compiler
  emit them. The tool tries every function in the object file. The parent has to be the real
  one, matching in the same source file; otherwise the result is `scaffold`.
- A function that relies on a callee preserving volatile registers cannot match alone: both have
  to be in the same source file.
- `data/functions.csv` comes from `.pdata` and static analysis. Origins marked `hypothesis` can be
  wrong, and a few sizes include the function that follows. Use `--size` to override them.

## Rebuilding the executable

`tools/match.py verify` writes our linked bytes to `build/matched/`. `tools/build_exe.py` takes a
copy of the original, blanks the region of every `exact` function, writes our bytes there and
compares the SHA-256.

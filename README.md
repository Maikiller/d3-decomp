# d3-decomp

[![CI](https://github.com/Maikiller/d3-decomp/actions/workflows/ci.yml/badge.svg)](https://github.com/Maikiller/d3-decomp/actions/workflows/ci.yml)
![status](https://img.shields.io/badge/status-work_in_progress-orange)
![exact](https://img.shields.io/badge/byte--identical-11%2C500_functions_(~19.5%25)-yellow)
![language](https://img.shields.io/badge/C%2FC%2B%2B20-MSVC_19.42-blue)
[![license](https://img.shields.io/badge/license-MIT-green)](LICENSE)

Matching decompilation of the **Diablo III 2.8.0 (Windows x64)** client.

The goal is to write C/C++ that, compiled with the same compiler as the game, produces
**the same bytes** as the original executable, function by function. Work in progress,
non-commercial, for study and preservation.

> No game binaries or assets are included — you need your own copy.
> The stage notes under `docs/` are written in Portuguese; issues and PRs in English are welcome.

## Progress (2026-12-28)

| Metric | Value |
|---|---:|
| Functions in the matching universe | ~59,100 |
| **Byte-identical functions (`exact`)** | **11,500 (~19.5%)** |
| Code bytes in those functions | 521,773 (~3.4% of `.text`) |
| Functions with matching instructions only (`struct`) | 1,234 |

Small functions were done first, which is why the share by bytes is much lower than the share
by function count. `struct` means the instructions match but the external references are not
proven yet: **it does not count as done**.

The full ledger is in [`docs/data/matched.csv`](docs/data/matched.csv). `src/matched/` also
holds attempts that have not matched yet; only what is in the ledger counts.

## What is done

- **Executable map:** 70,063 `.pdata` entries split into 52,591 primary functions and
  17,472 chained fragments, plus ~6,500 leaf functions with no `.pdata`.
- **Classification:** game code separated from libraries (zlib, CRT, FMOD, protobuf and
  others), grouped by subsystem, UI actions and network messages.
- **Compiler identified:** MSVC 19.42.34435 (VS 2022 17.12), from the Rich header.
- **Matching:** the C is compiled and compared byte for byte against the original.
- **Relink:** resolves the relocations of our `.obj` and compares every byte. This is what
  proves functions that reference other functions or global data.
- **Portable reimplementations:** bits and attributes, animation, movement, collision,
  geometry, render, text and utilities, compared against the original with differential
  tests. They are a basis for matching but **do not count** toward progress.
- **Instrumentation `version.dll`:** runs our function alongside the original and compares.

## What is left

1. The remaining ~47,600 functions, which are on average larger and harder.
2. Functions where the C is correct but the compiler still emits different bytes.
3. Automatic layout with `link.exe` (addresses currently come from the original).
4. A complete executable built from our source. **It does not exist yet.**

## Layout

| Folder | Contents |
|---|---|
| `src/matched/` | One `.c` per function, with the virtual address in the name |
| `src/portable/`, `include/` | Portable C++20 reimplementations |
| `src/win/` | Instrumentation `version.dll` |
| `tools/match/` | Compile, compare bytes and prove the relink |
| `tools/splat/` | Section and function map |
| `tools/*_runner.cpp`, `tests/` | Differential and unit tests |
| `mapa/`, `docs/` | Function catalog, method and per-stage notes (in Portuguese) |

## Usage

The game is not included. You need your own copy of the 2.8.0 x64 executable, with SHA-256:

```
753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4
```

Put it at the repository root as `D3_280_x64.exe` (Git ignores it).

**Portable core and tests** (Linux x86_64, CMake 3.20+, C++20):

```sh
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
build/bits_runner ./D3_280_x64.exe --seed 1
```

**Matching a single function** (requires a Windows box with the MSVC above, reachable over
SSH; adjust the compiler paths at the top of the scripts):

```sh
export D3_BUILD_HOST=user@host D3_BUILD_PASS=...
tools/match/try_match.sh example 0x140001000 6 src/matched/sub_140001000.c "/O2 /GS-"
```

The result is `EXACT`, `STRUCT` or `NOMATCH`. The `.bin` files created locally contain game
bytes and **must not be committed**. The method is described in
[`docs/MATCHING.md`](docs/MATCHING.md).

Some notes under `docs/` are records of earlier stages and reference files that are not published.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). In short: pick a function from the ledger that is not
yet `exact`, **open an issue stating which address you will take** (so two people don't grind
the same function), write C that compiles to the same bytes, prove it and send a PR. Issues
and PRs in English are welcome even though the docs are in Portuguese.

## License

[MIT](LICENSE) for the original work in this repository, with the limits described in
[NOTICE.md](NOTICE.md). MinHook has its own license (2-clause BSD).

Unofficial project, not affiliated with Blizzard Entertainment.

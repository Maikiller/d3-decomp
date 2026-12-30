<div align="center">

# d3-decomp

**Matching decompilation of the Diablo III 2.8.0 (Windows x64) client**

[![CI](https://github.com/Maikiller/d3-decomp/actions/workflows/ci.yml/badge.svg)](https://github.com/Maikiller/d3-decomp/actions/workflows/ci.yml)
[![license](https://img.shields.io/badge/license-MIT-green)](LICENSE)
[![compiler](https://img.shields.io/badge/MSVC-19.42.34435-257de0)](docs/MATCHING.md)
[![contributions](https://img.shields.io/badge/contributions-welcome-257de0)](CONTRIBUTING.md)

[Progress](#progress) · [Quick start](#quick-start) · [How matching works](docs/MATCHING.md) · [Contribute](CONTRIBUTING.md)

</div>

The goal is C/C++ that, built with the game's own compiler, produces **the same bytes** as the
original executable, function by function. It is a work in progress, non-commercial, for study
and preservation.

> No game binaries or assets are included. You need your own copy of the game.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/img/progress-dark.svg">
  <img src="docs/img/progress-light.svg" width="100%" alt="Progress by function count, code bytes, function size and origin, with a map of the code section">
</picture>

<details>
<summary><b>Exact numbers and levels of proof</b></summary>

<!-- progress:begin -->
| Metric | Value |
|---|---:|
| Known functions | 59,703 |
| **Byte-identical functions (`exact`)** | **25,776 (43.2%)** |
| Code bytes in those functions | 2,048,103 (13.3%) |
| … with no external reference | 3,323 |
| … with every reference proven | 13,238 |
| … with some address read from the original (`derived`) | 9,215 |
| Same bytes, but with invented code around them (`scaffold`, not counted) | 1,417 |
| Same code, wrong reference (`struct`, not counted) | 39 |
<!-- progress:end -->

</details>

Small functions were done first, so the share by bytes is much lower than the share by count.
[`docs/MATCHING.md`](docs/MATCHING.md) explains what each level of proof means.

**What does not exist yet:** an executable built entirely from this source. `tools/build_exe.py`
puts our compiled functions into a copy of the original, which still provides the data, the
resources and every function that is not matched.

## Layout

| Path | Contents |
|---|---|
| `src/matched/` | One file per function in the ledger, named after its virtual address |
| `src/nonmatching/` | Attempts that do not match yet: good starting points |
| `data/matched.csv` | The ledger: size, level of proof and compiler flags of each function |
| `data/functions.csv` | Every known function, with its probable origin (game, library, generated) |
| `data/*.csv` | Names recovered from the executable: classes, UI actions, network messages, source files |
| `tools/` | Compile, compare, verify and rebuild |
| `tests/` | Tests for the tools; they need neither the game nor MSVC |

## Quick start

Requirements: Python 3.12+, MSVC 19.42.34435 (Visual Studio 2022 17.12, toolset 14.42) on
Windows or on a Windows machine reachable over SSH, and the 2.8.0 x64 executable with SHA-256
`753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4`, saved as
`D3_280_x64.exe` at the repository root (Git ignores it).

```sh
python tools/ledger.py todo --max 64        # small functions that are still open
python tools/match.py try 0x140001000       # compile one function and compare it
python tools/match.py verify                # recompile and check the whole ledger
python tools/build_exe.py                   # rebuild the executable with our functions
```

The compiler settings are in [`docs/MATCHING.md`](docs/MATCHING.md#setup).

## Contributing

Help is welcome, from a single function to better tooling: see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[MIT](LICENSE) for the original work in this repository, within the limits described in
[NOTICE.md](NOTICE.md). Unofficial project, not affiliated with Blizzard Entertainment.

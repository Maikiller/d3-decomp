# Contributing

Thanks for your interest! This is a non-commercial *matching* decompilation project.
All help is welcome — from matching a single function to improving the tooling or the
documentation.

> The per-stage notes under `docs/` are written in Portuguese. Issues and PRs in
> English are welcome.

## Before you start

1. Read the [README](README.md) and the method in [`docs/MATCHING.md`](docs/MATCHING.md).
2. You need **your own copy** of the `Diablo III 2.8.0 x64` client (SHA-256 in the
   README). **No game bytes go into the repository.**
3. For real matching you need a Windows box with **MSVC 19.42.34435 (VS 2022 17.12)**,
   reachable over SSH. The portable core and the tests, however, build on any Linux
   x86_64 (see the CI).

## Pick a function (avoid duplicate work)

- The ledger is [`docs/data/matched.csv`](docs/data/matched.csv). Only what is listed
  there with `exact` in the proof column counts.
- Pick a function that is **not yet `exact`** (unlisted, or `struct`).
- **Open an issue stating which address you will attack** before you start, so that
  two people don't grind the same function. Comment on the issue when you are done.
- Nearly all the small functions are already done; the ones left are, on average,
  larger and harder.

## The matching cycle

1. Write the `.c` in `src/matched/sub_<VA>.c` (the virtual address goes in the name).
2. Compile and compare byte for byte:
   ```sh
   export D3_BUILD_HOST=user@host D3_BUILD_PASS=...
   tools/match/try_match.sh mynick 0x140001000 6 src/matched/sub_140001000.c "/O2 /GS-"
   ```
   The result is `EXACT`, `STRUCT` or `NOMATCH`.
3. `STRUCT` (instructions match, references not proven yet) **does not count as done**.
   To promote it to `exact`, prove the relink with
   [`tools/match/relink_check.py`](tools/match/relink_check.py).
4. Record the result in `docs/data/matched.csv`.

## Rules

- **Nothing from the game in the repository:** no `.exe`, `.dll`, `.obj`, `.bin` or
  assets. The `.gitignore` already blocks these; double-check before committing.
- The portable reimplementations in `src/portable/` are compared against the original
  with differential tests — keep the standard (seeds, zero differences).
- One PR per track/topic, with a description of what was proven and how.
- Before opening the PR, run `ctest` (everything that does not need the exe must pass).

## License of your contribution

By contributing, you agree that your original work is licensed under the
[MIT](LICENSE) license, with the limits in [NOTICE.md](NOTICE.md).

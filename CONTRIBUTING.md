# Contributing

This is a non-commercial matching decompilation. Issues and pull requests in English or
Portuguese are welcome.

1. Set up the compiler as described in [docs/MATCHING.md](docs/MATCHING.md).
2. Choose a function with `python tools/ledger.py todo` and
   [open an issue](https://github.com/Maikiller/d3-decomp/issues/new/choose) with its address, so
   that two people do not work on the same one.
3. Match it, then save it with `python tools/match.py try 0x<address> --save`.
4. Before the pull request, run:

   ```sh
   python tools/ledger.py progress --write
   python tools/ledger.py check
   python -m unittest discover tests
   ```

## Rules

- **Nothing from the game goes into the repository:** no executables, objects, assets or dumps.
- Write C or C++. No inline assembly and no byte arrays standing in for code.
- Name external symbols after their addresses, and use the real constants.
- Attempts that do not match are useful too: put them in `src/nonmatching/`, outside the ledger.
- Keep each pull request to one subject.

CI cannot compile the functions, because it has neither the game nor the compiler. A maintainer
runs `tools/match.py verify` on the new entries before merging.

By contributing, you agree that your original work is licensed under the [MIT](LICENSE) license,
within the limits in [NOTICE.md](NOTICE.md).

# F4 — status taxonomy (honest scoreboard)

Vocabulary of `status` in the CSVs `docs/data/f4*.csv`, to separate truly faithful decomp
from what is provisional or library. The bar is intact (byte-exact in the differential harness);
what changes is **what counts in the scoreboard**.

| status | counts? | meaning |
|---|---|---|
| `feito` | **yes (faithful)** | byte-exact portable reimpl, readable, 0-diff on the 3 seeds |
| `feito-translit` | no (provisional) | byte-exact but transliterated disasm→C++ by script (unreadable / without semantics). Scaffolding: proves bounds+behavior; **rewrite by hand** when we go through the subsystem with the pseudocode loop |
| `biblioteca` | no | third parties (LZMA/7-zip, zlib, CRT…). Boundary policy: **link, do not decompile**. Reimpl kept only as reference |
| `pulado` | no | not reimplemented (recursive/large/without a clear contract); note in the CSV |
| `pendente` | no | not attempted yet |

## Tags in the note (do not change the status)
- `le-global-runtime` — the function reads a **global pointer populated at runtime** (not a const table).
  The 0-diff proves that the logic is faithful for any memory pointed to; the global only needs to be
  populated when we reconnect it in the binary. A dependency, not a defect.
- `dom-restrito` — 0-diff validated on a **domain** (e.g. month 0–11, N a multiple of 16). Faithful **if**
  the restriction is the caller's real contract. ~18 functions; most are a legitimate contract.
  Candidates for a wide-domain re-test if the bar requires it.

## Scoreboard (HEAD post-reclassification)
- **669 `feito`** (cleanly faithful) · 26 `feito-translit` · 5 `biblioteca` · 27 `pulado` · 210 `pendente`
- Gross output of the wave: 700 → **669 faithful** after removing lib (5) and translit (26).

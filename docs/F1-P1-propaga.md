# P1: group propagation through the reference edge

**Everything here is a HYPOTHESIS.** A reference edge proves neither execution nor authorship.

## Result
Of the **7.603** "nao sei" functions with an anchor, **263 gained a group** (3,5%).

| group | by `lea` | by table (`data`) | total |
|---|---|---|---|
| game | 126 | 0 | **126** |
| library | 111 | 26 | **137** |
| generated | 0 | 0 | **0** |
| **total** | 237 | 26 | **263** |

| no new group | functions |
|---|---|
| ambiguous (detail below) | 6.125 |
| no `lea` or `data` edge (only `call`/`outro`) | 1.215 |
| **total** | **7.340** |

### The 6.125 ambiguous ones, by reason
| reason | functions |
|---|---|
| `lea`: all referrers are "nao sei" | 3.212 |
| `data`: table without a consumer/name that gives a group | 2.827 |
| `lea`: referrer outside the catalog (with or without "nao sei") | 50 |
| `lea`: mixed group (among themselves, with "nao sei", outside the catalog or "compartilhada") | 36 |

## Rules applied
- **`lea`:** the `referenciador` of the edges is the address of the **instruction**, not the function start, as the briefing said. The owner function was found by `endereco`+`tamanho` from `funcoes-v1.csv`. There is only a group if all `lea` referrers agree on game, library or generated.
- **`data`:** only two table families have a name that identifies the owner: `Curl_ssl` (libcurl) and `freetype_tbl_*` (FreeType). The second is the weakest, because the name comes from neighboring strings.
- **RTTI:** no `data` slot of the 7.603 falls in a vtable from `tabelas-rtti.csv`. The rule "game RTTI => game" applied to none.
- Single pass, over the v1 groups. There was no iteration from the newly assigned groups.

## Pending decision: `CRT$XC` array
Most of the `data` ambiguous ones come from static initializers. The consumer of the array is the CRT's `_initterm`, which only executes them. Inheriting its group would mark D3 code as library, so **no group was assigned**.

Functions of the 7.603 still without a group that have a name in `func-nomeadas-tab.csv`:

| prefix | functions |
|---|---|
| `atexit_*` | 982 |
| `reg_type_*` | 730 |
| `fields_*` | 686 |
| `dyn_init_*` | 294 |
| `init_*` | 220 |
| `kern_*` | 48 |
| `tbl_*` | 17 |
| `lazybind_*` | 1 |

(`atexit_*` and part of the others come in by name and not necessarily through the table.)

**Candidate for a next round:** `reg_type_*` and `fields_*` (**1.416** functions) register descriptors of the game's reflection system. `classes.csv` already marks `ComplexTypeDescriptor` and `TypeDescriptorClass_DT_*` as **game** (`jogo`). Classifying them as `jogo` (or `gerado`) by name is defensible, but departs from the briefing's rule and needs the orchestrator's decision.

`kern_*` was left out because "FMOD" is only an assumption in `tabelas-nomeadas.md`. `tbl_*` and `lazybind_*` have no identified library or group.

## Reproduce
At the repository root: `python3 work/cat/p1-propaga.py`. It reads the edges and tables from `work/ref/`, without using the bridge.

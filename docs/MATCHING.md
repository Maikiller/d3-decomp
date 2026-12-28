# D3 decomp — arquitetura de MATCHING (estilo wowdecomp)

**Finalidade:** buildar o NOSSO `D3_280_x64.exe` **byte-idêntico** ao original a partir
do nosso fonte. Critério de "pronto" de uma função = o nosso C++ compilado com o
**toolchain original** produz **os mesmos bytes**. Progresso = **% de funções matched**.
Ver regra [[feedback_d3_wowdecomp_matching]].

## Alvo / toolchain
- Original: PE32+ x64, ImageBase `0x140000000`, entry `0x140c713e4`, sha256 `753d5f79…`.
- Compilador: **MSVC 19.42.34435 / VS 2022 17.12 / toolset v143**, linker 14.42 (do Rich header).
- Flags exatas (/O2 /Ob? /GS- etc.): inferir por asm-diff. Build no Windows/host Windows de build em `H:\`.

## Fases
- **Fase 0 — splat lossless (FEITA):**
  - `tools/splat/manifest.json`: seções, data dirs, base, entry, sha256.
  - `tools/splat/functions_pdata.csv`: **70.063 funções** (RUNTIME_FUNCTION da `.pdata`),
    cobrindo 14,5 MB de 15,7 MB de `.text`.
  - **Prova:** o carve do arquivo em [headers | seções | gaps | overlay] reassembla
    **byte-idêntico** (sha256 confere). Nosso mapa de offsets está exato.
  - `tools/splat/slots_text.csv`: slots de função unindo `.pdata` + mapa F1 →
    **94,3% do `.text` coberto** (14,85/15,75 MB). Os ~0,9 MB restantes são quase
    todos padding `int3` entre funções; sobram poucos blocos de 3–17 KB a investigar
    (ex.: `0x14000f8bc` 17 KB — provável data-in-text / jump tables).
- **Fase 1 — baseline byte-idêntico (FEITA, incremental):** `tools/build_exe.py` templa
  no original e **injeta os bytes que NÓS compilamos** (matched) por função; o não-matched
  usa os bytes originais. Com 1 função matched injetada (`sub_140001000`, offset 0x400),
  `sha256(out/D3_280_x64.exe) == original` → **byte-idêntico**. A cada função casada, mais
  da imagem vem do nosso fonte; o build **sempre** gera o exe byte-idêntico enquanto os
  matched baterem. Ledger em `docs/data/matched.csv`, bytes em `src/matched/*.bin`.
  - **Stretch (futuro):** relink puro via `link.exe` + dados definidos no fonte (hoje os
    dados/`.rsrc`/headers/cert vêm do original como template — padrão de decomp em curso).
  - Nota: a imagem gerada (`out/`) é a própria da Blizzard enquanto 100% bate — NÃO versionada.
- **Fase 2 — asm-diff:** comparar bytes da NOSSA função compilada × original.
- **Fase 3 — casar função a função:** escrever C++ → compilar → asm-diff → iterar até
  0 diff de bytes, substituindo o bruto. **Sementes:** as ~1.720 reimpls de comportamento
  (não são matching, mas aceleram a escrita).

## O que NÃO conta
Comportamento 0-dif (harness diferencial) **não é matching**. Só bytes idênticos contam.

# Loop de asm-diff (matching byte-idêntico)

1. **Extrair original** (Linux, como d3rea):
   `objdump -d --start-address=0xVA --stop-address=0xEND -M intel D3_280_x64.exe`
2. **Escrever C** em `src/matched/sub_<va>.c` (convenção MS x64: args rcx,rdx,r8,r9 / xmm0-3).
3. **Compilar no MSVC original** (host Windows de build, H:\VS2022BT, toolset 14.42):
   `cl /nologo /c /O2 /Fo<obj> <c>` e `dumpbin /disasm:bytes <obj>`.
4. **Comparar bytes** com o original. 0 diff = `matched`. Senão, ajustar C/flags e iterar.

Toolchain: cl 19.42.34444 (14.42.34433). Alvo original: build 34435 (servicing a refinar se divergir).
Workspace host Windows de build: H:\d3build\match. Ledger: docs/data/matched.csv.

## Ferramenta automatica
`tools/match/try_match.sh <agent> <va_hex> <size> <cfile> [cl_flags]`
Compila o C na host Windows de build (workspace H:\d3build\match\<agent>), extrai os bytes do .text,
compara ao original. MATCH -> grava src/matched/sub_<va>.bin e imprime MATCH. Senao NOMATCH + os dois lados.
Iterar o C (e flags: /O2 /O1 /Ox /Os) ate MATCH. Resultados centralizam em src/matched.

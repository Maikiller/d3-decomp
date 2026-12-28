# Fase 3 RND-1 — resultado

**20/20 funções do LOTE1 implementadas, 0 diferenças. Nenhuma pulada.** Sem commit.

## Arquivos
- `include/d3priv/rnd_a.hpp`, `src/portable/rnd_a.cpp` (novos)
- `tools/rnda_runner.cpp` (novo)
- `CMakeLists.txt` (`rnd_a.cpp` na lib + alvo `rnda_runner`)

## Validação [PROVA]
```
cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release && cmake --build <build>
<build>/rnda_runner D3_280_x64.exe 400000 --seed <7|12345|99991>
```
- 600.000 casos por função por seed (400k dirigidos+brutos + 200k extremos), 3 seeds: **0 diferenças** (rc=0).
- `ctest`: 10/10 sem falha; 3 pulados (`*_vs_original`, sem `D3_EXE`/Unicorn).
- O harness acusa erro: a 1ª rodada achou 18.451 difs em `396900` (saída sobreposta ao retângulo;
  strict aliasing `float*`/`i32*` no porte). Corrigido com `memcpy`.
- `nan_only` (matrizes, projeções, `18c940`): os dois lados dão NaN com payload diferente. Não conta como
  diferença. [SUPOSIÇÃO] causa: o compilador troca a ordem de operandos em somas/produtos.

## Funções (RVA sem 0x140)
`34aed0 83a550 276320 e708d0 1d1950 5a1ad0 4fd8b0 396900 5a0130 59fd00 4d0a50 18acb0 18a990 18a420
18ad60 e43340 18d160 18d1f0 18d2b0 18c940`

## Assinaturas e layout [PROVA] (capstone no exe; a ponte só para `/estado`)
- mat4 linha-major, vetor-linha (translação em 12..14). `18ad60` escreve no 2º argumento.
- `18d160(out, h, aspecto, zn, zf, lh)` e `18d1f0(out, fovy, aspecto, zn, zf, lh)`: `lh==0` troca o sinal
  de `out[10]` (e de `out[11]` na perspectiva).
- `83a550`: `t` é o 4º argumento (`r9`). `59fd00(obj, f, p, centro)`: tipo i32 em `obj+4`.
- `e43340`: o w das linhas 0..2 sai como `m[11]` (vem dos `shufps`); o porte reproduz.
- Os nomes das funções e dos parâmetros são [SUPOSIÇÃO].

## Dependências injetadas (NÃO portadas, NÃO validadas)
- `mat4_perspectiva(..., TanfFn)`: a original chama `tanf` da UCRT pela IAT (`0x140fc2360`). O runner põe a
  `tanf` do host nos dois lados: valida a montagem da matriz, não a `tanf`.
- `vec3_gira_eixo_angulo(..., SinCosFn)`: o sincos é o estático do exe (`0x140c71c40`, usa o `sinf`
  vetorial `c722a0`). O runner chama o original nos dois lados. Na DLL, o hook precisa passar esse ponteiro.
  No runner vale o caminho SSE (`.data` 1415068 = 1); o caminho com CPU mais nova não foi testado.

## Reuso
`quat_rotaciona_vec3` (mov_a, `18c7b0`) e `round_f32_i32` (anim_a, `1c4820`). `mat4_mul` (mov_b) não foi
incluído: nenhuma das 20 o chama.

## Riscos
- `e43340`: a original exige `out` alinhado em 16; o porte não exige (mais permissivo).
- `396900`, `18d160`, `18d1f0` dividem sem guarda, como a original.
- Build MSVC/DLL não testado (só GCC no Linux). Funções ainda não entraram em `funcoes.lista`/hooks.
- `work/` está no `.gitignore`: este relatório só existe neste worktree.

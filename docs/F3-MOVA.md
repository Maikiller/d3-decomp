# Fase 3 MOV-A: resultado (24/12/2026)

14 funções portadas, **0 diferenças** contra as originais nas seeds 7, 12345 e 99991.

Exe: `D3_280_x64.exe` (sha256 `753d5f79…`, o mesmo da análise estática).

## Desvio do briefing
A análise estática não devolveu `procedure_pseudo_code`: a chamada de `17d5e0` + `18c760` estourou 100 s
(o mesmo sintoma registrado em `docs/F3-MOV-escopo.md`). Confirmei as 14 pelo **assembly**
(`objdump` no exe, só leitura, limites pelo `.pdata`, constantes lidas da `.rdata`).

## Arquivos
- `include/d3priv/mov_a.hpp`, `src/portable/mov_a.cpp`
- `tools/mova_runner.cpp`
- `CMakeLists.txt` (`mov_a.cpp` na lib; alvo `mova_runner`)

## Teste
    cmake -S . -B <build> && cmake --build <build> -j8
    <build>/mova_runner D3_280_x64.exe 2000000 --seed <7|12345|99991>

Por função e por seed: 2.000.000 casos comuns + 1.000.000 extremos.
Total por seed: 42.000.000 casos, 0 diferenças, 0 só no conteúdo do NaN, rc=0.

| VA | Função | Diferenças (3 seeds) |
|---|---|---|
| 17d5e0 | atan2_0_2pi | 0 |
| 18c760 | angulo_normaliza_0_2pi | 0 |
| 4e3f60 | angulo_diferenca | 0 |
| 5ac9e0 | aproxima_valor | 0 |
| 7e5ad0 | raiz_quadratica_tempo | 0 |
| 5aefd0 | quat_normaliza | 0 |
| 7e7c90 | vec2_normaliza | 0 |
| 7ebb60 | vec3_limita_50 | 0 |
| 7e8530 | vec3_reflete | 0 |
| 3aa220 | quat_mul | 0 |
| 18c7b0 | quat_rotaciona_vec3 | 0 |
| 5ad180 | quat_velocidade_angular | 0 |
| 18b8f0 | quat_interpola_curto | 0 |
| 834da0 | vec3_id_igual | 0 (≈1,23 M casos com retorno 1 por seed) |

Controle negativo (cópia temporária com `50.000004f` em `vec3_limita_50` e a soma reassociada em
`quat_rotaciona_vec3`): o runner acusou 140.589 e 41.820 diferenças.

`ctest`: 10/10 sem falha; 3 pulados (`crc32/hash/math_vs_original`, sem `D3_EXE`/Unicorn).

## Notas de fidelidade
- `angulo_normaliza_0_2pi` (e o trecho igual em `atan2` e `angulo_diferenca`): NaN ou `a < -16pi`
  entra como `-16pi`, então a saída é um número, não NaN.
- `atan2_0_2pi`: `|x| <= 1e-6` ou `x` NaN devolve `pi/2` se `y > 0`, senão `3pi/2`, sem normalizar.
- `aproxima_valor` e `vec3_reflete`: mantive o 1º argumento ignorado, para a assinatura bater com a original.
- `vec3_id_igual`: NaN conta como igual.

## Riscos
- A prova vale para g++ no Linux. No MSVC (DLL) a ordem dos operandos em NaN pode mudar; falta o
  modo comparar no jogo.
- Não há detour/glue no lado Windows (fora do escopo).
- `work/` está no `.gitignore`: este relatório não entra no commit e some se o worktree for limpo.

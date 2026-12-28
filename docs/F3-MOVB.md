# Fase 3 MOV-B: resultado (8 puras de transform, matriz e interseção)

Data: 2026-12-24. Exe `D3_280_x64.exe`, sha256 `753d5f79…3cc4`. Nada commitado.

## Placar

As 8 funções deram **0 diferenças** nas seeds 1, 2 e 3. A rodada final, com o código entregue, repetiu as
seeds 1 e 2. Cada função teve, por seed, 1.000.000 de casos comuns e dirigidos mais 500.000 extremos.

| Função | Endereço | difs | só NaN (seed 1) | retorno 1, comuns | retorno 1, extremos |
|---|---|---|---|---|---|
| transform_compoe | 0x1404dcd10 | 0 | 100034 | - | - |
| transform_interpola | 0x140eac880 | 0 | 68041 | - | - |
| transform_para_mat4 | 0x140eaca30 | 0 | 17047 | - | - |
| mat4_mul | 0x14018cac0 | 0 | 202251 | - | - |
| segmento_triangulo | 0x140eaf6f0 | 0 | 0 | 41,4% | 2,1% |
| raio_triangulo_ponto | 0x140eaece0 | 0 | 0 | 27,8% | 1,3% |
| raio_circulo_2d | 0x140eaee20 | 0 | 0 | 58,0% | 66,0% |
| esfera_uniao | 0x140eb3c10 | 0 | 37314 | 74,6% | 42,7% |

- "só NaN": os dois lados deram NaN no mesmo lugar, com bits diferentes. Não conta como diferença.
- `esfera_uniao`, ramos nos casos comuns (seed 1): s1 contém 217 mil, s2 contém 217 mil, une 565 mil.

## Como o runner compara

Cada caso usa um buffer de 256 floats (entradas e saídas), copiado para os dois lados e comparado inteiro,
mais o retorno. Parte dos casos sobrepõe a saída com as entradas (ou com a margem, na esfera). No
`mat4_mul` há também o caso in-place exato. O ponto de `raio_triangulo_ponto` é nulo em cerca de 1/4 dos casos.

## Prova de que o runner acusa erro

Mutações aplicadas numa cópia em `/tmp`, com N=200000. Todas as abaixo foram detectadas:

| Mutação | difs |
|---|---|
| compoe: ordem de uma soma | 30817 |
| compoe: ler a[3]/b[3] antes de escrever a posição | 2098 |
| interpola: escrever a escala antes da posição | 1474 |
| para_mat4: não reler a escala | 20972 |
| mat4_mul: ler b[0..1] depois da escrita | 610 |
| mat4_mul: antecipar a leitura de b[8] | 4505 |
| segmento: escrever t só quando acerta | 32748 |
| raio_triangulo: `>` no lugar de `>=` | 3 |
| círculo: NaN tratado diferente no max | 54740 |
| esfera: ler a margem antes de escrever out[3] | 1000 |

## Confirmação estática

Portei a partir do assembly (`.pdata` + capstone) e depois conferi o pseudo-código das 8 funções e de
`18b8f0` pela análise estática. A primeira chamada passou de 5 min; as seguintes responderam dentro do limite.

- O layout do transform (quat xyzw em 0..3, posição em 4..6, escala em 7) bate com o uso no código.
- **Correção ao escopo:** em `eaf6f0`, `t` não é escrito só no acerto. É escrito sempre que as baricêntricas
  passam, mesmo com retorno 0 (t <= -1e-4 ou NaN). Vale para o gancho em modo comparar.
- Com NaN, o pseudo-código de `eaee20` e `eb3c10` sugere outro resultado que o do assembly. Segui o
  assembly, e o diferencial confirma.
- `eaf6f0` ignora `raio[6]`. O limite de t (`t < raio[6] + 1e-4`) só existe em `eaece0`.

## Arquivos

- `include/d3priv/mov_b.hpp` (novo)
- `src/portable/mov_b.cpp` (novo)
- `tools/movb_runner.cpp` (novo)
- `CMakeLists.txt` (`mov_b.cpp` na lib e alvo `movb_runner`)

## Teste

```
cmake -S . -B /tmp/movb/build -DCMAKE_BUILD_TYPE=Release
cmake --build /tmp/movb/build --target movb_runner
/tmp/movb/build/movb_runner D3_280_x64.exe 1000000 --seed 1   # e --seed 2
```

`TOTAL difs=0`, código de saída 0.

## Riscos e pendências

- Validado só com g++ no Linux. Não compilei com MSVC; a prova final é o modo comparar no jogo.
- Não mexi em `funcoes.lista` nem em ganchos da DLL.
- `transform_interpola` reaproveita `quat_dot_sinal` e `quat_nlerp` de `math_anim`.
- Os nomes das funções continuam sendo sugestões.
- `work/` está no `.gitignore`: este relatório só existe no worktree.

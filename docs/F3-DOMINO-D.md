# F3 — Domino classe D (puras que passam por assert)

Faixa `0x140e40000–0x140e80000`. Arquivos: `include/d3priv/domino_d.hpp`,
`src/portable/domino_d.cpp`, `tools/domino_d_runner.cpp`.

**Resultado: 28 das 33 com 0 diferenças** (seeds 1, 2 e 0x5eed1234; 450 mil casos por função).

```
cmake --build bld3b --target domino_d_runner
./bld3b/domino_d_runner D3_280_x64.exe --seed 1
```

## Preparação do runner

- Roda os inicializadores `140109fd0..14010a100` (constantes SIMD).
- Liga a flag `14185e970`: o assert vira no-op. O original segue executando depois do assert,
  então os geradores também usam entradas inválidas (índice fora da faixa, contagem menor).
- Original e porte rodam no mesmo endereço de buffer, então ponteiros gravados comparam direto.

## Portadas (28)

| grupo | endereços |
|---|---|
| matemática / shapes | `e43160 e46e70 e56ce0 e57d10 e577e0 e59df0 e60fe0 e61980` |
| polytope / manifold | `e62da0 e62ee0 e63160 e634c0 e7c030 e7caf0` |
| height field / tree mesh | `e66700 e667c0 e67290 e684f0 e685b0 e68750` |
| hull builder | `e4ef20 e4fe40 e50170 e50250 e50380 e504b0 e50980 e50d10` |

## Ressalvas

- **`out+0x30..0x3f` das três `ComputeMass` (`e57d10`, `e577e0`, `e60fe0`) não é comparado.** O
  original grava ali lixo de pilha não inicializado (lido no assembly: slot `rsp` nunca escrito).
  O porte grava zero. O resto do buffer é comparado.
- `e50d10` só faz validações por assert: no release não tem efeito, e o porte é uma função vazia.
  O teste dela só prova que o original não altera a memória.
- `e50980` chama `e4e9e0` (lote 3, outra frente). Há uma cópia `static` dela em `domino_d.cpp`;
  dá para trocar pela versão pública na integração.
- `e4ef20` foi sugerida como `hull_cria_faces_iniciais`, mas o assembly calcula um centroide da
  malha. O nome ficou o do recon.
- Nas entradas do hull builder, do height field e da tree mesh, as estruturas são sintéticas,
  montadas pelos offsets lidos no assembly.

## Não portadas (5)

| addr | motivo |
|---|---|
| `e4dec0` | só despacha (tail call) para os solvers de joint `e69ff0 e6a630 e6d010 e70370 e73790 e75080 e776a0`; não é pura sem eles |
| `e55470` | função de separação, ~620 instruções; não portada nesta passada |
| `e55dc0` | ~1030 instruções; não portada |
| `e56d60` | ~620 instruções; não portada |
| `e66a50` | `dmHeightField_slot15`, ~440 instruções; não portada |

As quatro últimas não foram testadas: ficaram de fora pelo tamanho, não por divergência.

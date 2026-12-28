# Fase 3 — escopo das folhas puras de render-math / cor / util (só análise)

Data: 2026-12-24. Binário `D3_280_x64.exe`, sha256 `753d5f79…dd23cc4` (o do `/estado` da análise estática).
Lista completa: `rnd-puras.csv` (67 linhas). Endereços abaixo sem o prefixo `0x140`.

## Método

- **[PROVA]** Análise direto no exe (só leitura) com `.pdata` + capstone, o mesmo método do escopo de colisão.
  Da análise estática usei só o `/estado` (`pronto`); não pedi pseudo-código, então não há nenhum aqui.
- Varredura de pureza pelo fecho de chamadas diretas: 58.963 funções alcançadas, 6.328 sem marca de impureza,
  5.797 delas com mais de 8 bytes e fora do que o código já cita.
- Candidatas filtradas por constantes (cor, quantização), instruções de float e deslocamentos, depois leitura
  do assembly.
- **[PROVA]** Os grupos `render-d3d` e `utilitarios-comuns` de `f1-m4-grupos-jogo.csv` renderam só 25 puras pela
  varredura, quase todas acessoras ou hash, sem float. A matemática de render está em funções sem grupo.
- Excluídas as já portadas pelos endereços `0x140…` citados em `src/`, `include/`, `tools/`, `tests/`, `config/`.
- **Limites:** não li as 5.797 uma a uma. Nomes e semântica são **[SUPOSIÇÃO]** deduzida das contas. As linhas
  marcadas "não lida" ou "a pinar" não têm assinatura confirmada.

## Contagem

| Classe | Qtde |
|---|---|
| pura, LOTE1 | 20 |
| pura, lote 2 / outras | 37 |
| estado (amostra) | 10 |

## O que não achei

**[PROVA, só para funções com essas constantes]** Não apareceu função isolada de RGB↔HSV, sRGB/gamma,
565, 101010, morton/z-order, nem extração de planos de frustum a partir de VP. A busca por 2,2 / 0,4545 / 2,4 /
12,92 não achou nada em funções de até 700 bytes. **[SUPOSIÇÃO]** Esse trabalho está nos shaders, inline em
funções grandes ou em biblioteca. A busca por constante não prova que não existe.

## LOTE1 (20)

| Família | Funções | Gerador |
|---|---|---|
| Projeção e view (3) | `18d160` ortho, `18d1f0` perspectiva, `18d2b0` look-at | G-proj, G-lookat |
| Matriz (6) | `18acb0` → `18a990`, `18a420`; `18ad60`; `e43340`; `18c940` | G-mat, G-mat-rigida, G-eixo-angulo |
| Pack / cor / UV (3) | `5a1ad0`, `4fd8b0`, `396900` | G-pack, G-u8x4, G-ret-textura |
| Atenuação e intensidade (3) | `5a0130` → `59fd00`; `4d0a50` | G-ponto-raio, G-fator |
| Util numérica (5) | `34aed0`, `83a550`, `276320`, `e708d0`, `1d1950` | G-unit, G-intervalo, G-div, angulo, G-ray |

Ordem: util → pack → `18acb0` e matrizes → `18d160`/`18d2b0` → atenuação → `18d1f0` e `18c940` (precisam de
preparo no runner).

`18ad60`, `18acb0`, `18a990` e `18a420` já constavam como puras em `f3-anim-puras.csv` (lote 2) e não foram
portadas.

## Geradores

Misturar ~80% dirigido e ~20% bits brutos, como na colisão.

- **G-proj:** h e fovy plausíveis (fovy em (0,1; 3,0)), aspecto 0,5–2,5, zn 0,1–10, zf = zn + 1–1e4;
  `lh` 0 e 1; 5% com zn = zf ou h = 0.
- **G-lookat:** olho em ±1000; dir e cima unitários ou não; 10% paralelos ou nulos (ramos de 1e-6).
- **G-mat:** elementos em ±10; identidade; singulares (linha repetida); `out` sobreposto a `a`/`b` em `18ad60`.
- **G-mat-rigida:** quat unitário → 3x3 + translação, última coluna 0,0,0,1; buffers alinhados em 16.
- **G-eixo-angulo:** eixo unitário, ângulo em ±4π, e |ang/2| em torno de 0,000122 (atalho do sincos).
- **G-pack:** componentes em [-1,5; 1,5], mais ±1, ±0, NaN e inf.
- **G-u8x4:** quatro u8 com 0 e 255 frequentes e empates.
- **G-ret-textura:** larg/alt 1–8192 (5% zero), retângulo com x1 < x0 também.
- **G-ponto-raio:** distância em torno de 155 e 160.
- **G-fator:** tipo em {0, 6, 7, 8, 9}; f em [-0,1; 1,1] e em torno de 1e-6, 0,999999 e k/255.
- **G-unit / G-intervalo / G-div:** fronteiras exatas 0,5 e 0,9; a≈b; b em torno de 1e-6, negativo, zero.
- **angulo / G-ray:** os quatro quadrantes, |y/x| ≈ 1, x = 0; pontos coincidentes.

## Armadilhas

1. **IAT (`18d1f0`):** **[PROVA]** chama `tanf` de `api-ms-win-crt-math-l1-1-0.dll`. No runner Linux o exe
   mapeado não tem a IAT resolvida. Preencher a entrada com um `tanf` do host em ABI Win64 e usar o mesmo
   ponteiro no porte. Isso valida a montagem da matriz, não o `tanf` da UCRT.
2. **Despacho de CPU (`18c940`):** **[PROVA]** o sincos (`c71c40` → `c71c20`) lê um inteiro em `.data`
   (RVA `1415068`) e, com valor ≥ 2, usa outro caminho. No runner vale o valor inicial do arquivo (caminho
   SSE); no jogo o CRT pode ter subido o valor. **[SUPOSIÇÃO]** Para o porte, o mais seguro é chamar o `c71c40`
   original por ponteiro em vez de usar `std::sin`/`cos`.
3. **Divisão sem guarda:** `18d160`, `18d1f0`, `396900`, `362a30`, `362ac0`. Só float; não há `idiv` no LOTE1.
4. **NaN:** reproduzir o sentido de `comiss` + salto. Em `5a1ad0` NaN vira 0; `std::clamp` não faz isso.
5. **Alinhamento:** `e43340` usa `mulps` direto na saída; buffer desalinhado derruba os dois lados.
6. **Aliasing:** `18ad60` relê a entrada depois de escrever. Manter a ordem.
7. **Saída condicional:** `83a550` não escreve `t` quando b≈a; `18d2b0` e `1d1950` têm ramos sem normalizar.
   Pré-preencher os buffers igual nos dois lados.
8. **Retornos:** `18ad60`, `5a1ad0`, `e43340` devolvem o ponteiro de saída (comparar relativo ao buffer);
   `59fd00` e `83a550` devolvem só `al` (ignorar os bits altos); `f43ec0` (lote 2) devolve vetor em `xmm0`.
9. **`e708d0`:** aproximação racional própria; não trocar por `atan2f`.
10. **Funções de 5 ou 6 argumentos** (`18d160`, `18d1f0`, `18d2b0`) e de 9 (`18acb0`): conferir o que o
    `gen.py` suporta; senão, runner próprio, como nos lotes anteriores.

## Lote 2 (ordem sugerida)

1. Util e 2D simples: `3cad80`, `834d20`, `834d60`, `834e90`, `8f4260`, `8f4340`, `8e5b80`, `8f4530`
   (conferir duplicata de `eaee20`), `59cc20`, `3b64b0`, `376b40`.
2. Grade, retângulo e UI: `362a30`, `362ac0`, `1e2c70`, `1f06b0`, `586b40`, `586bf0`, `37d050`.
3. Assinatura a pinar: `584560` (parece skinning de pontos), `8f5100` → `8f43b0`, `4f93f0`, `4f9570`, `4f8d40`.
4. Pouco valor para render: hash, RNG, varint, byte swap e UTF (`175420`, `189c10`, `af8980`, `c1b830`…).

## Estado (Fase 4)

- **[PROVA]** Os helpers de cor do renderer (`18e530`, `1b0af0`) escrevem num bloco global (`141470d80`)
  indexado por thread. A conversão u8→/255 está embutida neles.
- **[PROVA]** A maior parte de `18d4e0–18eb00` toca `141470d80`, `1414720c8` ou tem chamada indireta.
- `cefcc0`, `d31de0`: só campos de objeto; pedem struct montada ou o harness no jogo.
- Fora do escopo: mistura/ganho de int16 e FFT (`ca9be0`, `d4xxxx`), que parecem áudio. **[SUPOSIÇÃO]**

## Pendências

- Confirmar assinaturas no pseudo-código (análise estática ou 7813), em especial `18d160`, `18d2b0` e `584560`.
- Levantar os prólogos para `funcoes.lista` (não feito).
- `work/` está no `.gitignore`: as duas saídas só existem neste worktree.

# Fase 3 — escopo das folhas puras de colisão/geometria (só análise)

Data: 2026-12-24. Binário: `D3_280_x64.exe`, sha256 `753d5f79…dd23cc4` (o do `/estado` da análise estática).
Lista completa: `col-puras.csv`. Endereços abaixo sem o prefixo `0x140`.

## Método

- **[PROVA]** A análise estática respondia `pronto`, mas duas chamadas de `procedure_pseudo_code` não voltaram
  (90 s e 150 s). Não há pseudo-código neste escopo.
- Li o exe (só leitura) com `.pdata` + capstone: varredura de pureza pelo fecho de chamadas (juntando os
  trechos encadeados do `.pdata`) e leitura manual do assembly.
- **[PROVA]** Em `f1-m4-grupos-jogo.csv` não achei, filtrando pelos nomes RTTI, grupo de primitivas de colisão
  (o que aparece é ragdoll, marcadores e GroupDefs). As primitivas são funções sem nome em `eab0f0–eb60b0`.
- Portadas excluídas pelos endereços citados em `src/portable`, `include/d3priv`, runners e `funcoes.lista`
  (nenhuma linha do CSV está nessa lista).
- **Limites:** não varri a fundo as puras de outras faixas (há candidatas com float em `14018…`, `1405d…`,
  `140d4…` não lidas). Chamadores são só de chamada direta. Nomes e semântica das structs são **[SUPOSIÇÃO]**
  deduzida das contas; as contas são **[PROVA]** (assembly).

## Contagem (59 linhas)

| Classe | Qtde |
|---|---|
| puras | 47 (20 no lote 1, 24 no lote 2, 3 fora) |
| estado | 11 (várias só pela marca automática, não lidas) |
| não classificada | 1 (`eac9b0`) |

## Layouts

```
AABB     f32[6]  = centro[3], semi[3]          (NÃO é min/max)
esfera   f32[4]  = centro[3], raio
raio     f32[6]  = orig[3], dir[3]   |  f32[7] = + tmax (+0x18)
tri      f32[9]  = v0, v1, v2
plano    f32[4]  = n[3], d           (n.p + d > 0 = fora)
frustum  f32[24] = 6 planos, normais para fora
cápsula  f32[7]  = p0[3], p1[3], raio
cilindro f32[5]  = base[3], altura, raio        (vertical, eixo Z)
OBB      f32[10] = quat xyzw, centro[3], semi[3]
ret2d    f32[4]  = minx, miny, maxx, maxy
```

## LOTE 1 (20)

| Família | Funções | Gerador |
|---|---|---|
| Ponto/esfera/caixa (5) | `eae470`, `eae020`, `eacc90`, `eab4f0`, `eab5a0` | caixa |
| Frustum (3) | `ead850`, `eae620`, `eae4f0` | frustum |
| Plano e 2D (3) | `eada30`, `eaf300`, `eabfb0` | tri, raio-plano, ret2d |
| Raio/esfera (2) | `eaf3a0` → `eaebe0` | raio-esfera |
| Raio/triângulo (3) | `eaf980` → `eaed80`, `eaf460` | raio-tri |
| Raio/caixa (2) | `eaefc0` → `eae9e0` | raio-caixa |
| Cápsula/cilindro (2) | `eb4a90`, `eae100` | cápsula, cilindro |

`eaefc0` precisa do helper `eafeb0` (5 args, lote 2): portar como função interna.
Todas as 20 têm no máximo 4 argumentos e não usam struct com ponteiro nem global mutável.

## Geradores dirigidos (meta: ~50% de acerto)

Float de bits aleatórios quase nunca acerta; "0 difs" cobriria só a rejeição. Misturar ~80% dirigido e ~20% bruto.

- **G-caixa:** centro em ±100, semi em [0, 20]; alguns semi negativos ou zero.
- **G-ponto-caixa / G-esfera-caixa:** ponto = `c + k*h`, `k` em [-2, 2] por eixo; incluir `k = ±1` exato.
  Raio em torno da distância real (×0,9 / 1,0 / 1,1).
- **G-esferas-aninhadas:** centro da menor a `d` em torno de `r1 - r2`.
- **G-frustum:** 6 normais unitárias de uma caixa girada, voltadas para fora; objeto dentro, cortando e fora.
  Planos aleatórios quase sempre rejeitam.
- **G-tri:** vértices em ±50; 5% colineares ou repetidos.
- **G-raio-tri:** sortear baricêntricas (inclusive 0, 1 e u+v=1), pegar o ponto e mirar da origem nele;
  metade dos casos com desvio; inverter o winding em metade.
- **G-raio-esfera / G-raio-caixa / G-raio-plano:** mirar em ponto perto da primitiva; dir unitária; 1/4 com
  origem dentro; componentes de dir iguais a 0 ou ±1e-7; `tmax` em torno do t esperado.
- **G-capsula / G-cilindro-esfera:** ponto `p0 + s*(p1-p0) + r'`, `s` em [-0,5; 1,5], `|r'|` em torno do raio;
  `p0 = p1` em 5%.
- **G-obb (lote 2):** quat unitário; ponto no espaço local com `k*h`, depois girado.

## Armadilhas

1. **NaN:** reproduzir o sentido de `comiss`+salto e a ordem de `minss`/`maxss` (devolvem o 2º operando se
   não ordenado). `std::min`, `fmin` e inverter `<` mudam o resultado.
2. **Divisão por zero:** `eaf300` divide por `n.dir` sem guarda; `eaf0a0` divide por `dir.z` (guardada em 1e-6)
   e `eb60b0` por área. Não há `idiv` no lote 1; o do lote 2 é `8cd940` (divisor 0 derruba o runner).
3. **Saída condicional:** muitas só escrevem no acerto, `eae9e0` devolve 1 sem escrever `t`, `eaf980` escreve
   `t` e pode devolver 0. Pré-preencher os buffers igual nos dois lados e comparar tudo.
4. **Aliasing:** `eab5a0` e `eada30` releem a entrada depois de escrever; também `eab670` e `eafc80` (lote 2).
   Gerar casos sobrepostos e manter a ordem.
5. **Argumento float na 4ª posição** (`eaefc0`, `eaeec0`): vem em `xmm3`.
6. **Retorno ponteiro** (`eb4a90`): `gen.py` só tem `void/i32/f32`. Usar runner próprio, como nos lotes
   anteriores, e comparar relativo ao buffer.
7. **Ponteiro nulo** é válido em `eabfb0`, `eaebe0`, `eaed80` (e `eae6a0`, `eae770`, `eafbe0`): gerar o caso.
8. **Tolerâncias exatas:** 1e-6, 1e-4 e 1,0001 (`eaf980`); copiar os bits das constantes de `.rdata`.
9. **Gancho na DLL:** funções de ~10 bytes (`eac2e0`, `eabfa0`) devem ficar fora. **[SUPOSIÇÃO]** não conferi
   o motor. Também não levantei os prólogos para `funcoes.lista`.

## Lote 2 (ordem sugerida)

1. Resto de raio: `eafeb0`, `eaeec0`, `eae6a0` (dá para subir ao lote 1), `eaf0a0`, `eaeba0`, `eae370`, `eae200`.
2. OBB: depende de portar `5ab8a0` e `18bc40` (já listadas no escopo de animação) → `eabe70`, `eab670`,
   `eafc80`, `eafbe0`, `eae770`.
3. Outras: `eb4f30`, `eb60b0`, `eb5ff0`, `eabf50`, grade (`837a60`, `8cd940`).
4. 2D de retângulo (provável UI): `eabba0`, `eabc50`, `eabce0`, `eabdc0`, `eac110`, `eac200`.

## Estado (fica para o harness no jogo)

- **[PROVA]** `eb4210` percorre árvore de esferas por ponteiros; `eb44f0`/`eb4650` chegam a chamada indireta.
- `eab320`, `eacd30`, `ead3a0`, `eb2850`, `eb31d0`, `eb3620`: chamada/salto indireto no fecho (marca automática).
- `eaa560`, `eaaf50`: global `14146dcd0`, escrita em `eaac89`/`eaad21`.

## Pendências

- Confirmar assinaturas no pseudo-código quando a ponte responder, principalmente o retorno de `eae200` e o
  eixo de `eb4f30`.
- `work/` está no `.gitignore`: as duas saídas só existem neste worktree.

# Fase 3 — escopo das folhas puras de animação (só análise)

Data: 2026-12-24. Binário: `D3_280_x64.exe`, sha256 `753d5f79…3cc4` (confirmado em `/estado` da análise estática).
Lista completa: `anim-puras.csv` (82 linhas). Endereços abaixo sem o prefixo `0x140`.

## Método

- **[PROVA]** O grupo `animacao-efeitos` de `f1-m4-grupos-jogo.csv` tem só 11 funções, todas destrutores ou
  gravação de vtable. Não há o que portar dali.
- Por isso varri o exe inteiro (`.pdata` + capstone): 58.209 funções alcançadas, 6.087 sem marca de impureza,
  416 delas com 3 ou mais instruções de ponto flutuante e ainda não portadas.
- Impura = fecho de chamadas diretas com chamada ou salto indireto, `gs:`, `lock`, `rdtsc`, `int` ou acesso
  a `.data` (menos o cookie de segurança).
- Os candidatos foram lidos no pseudo-código (análise estática, respondeu sem travar) e os do núcleo também em
  assembly.
- **Limite do filtro:** ele não vê ponteiro dentro de struct, e "pura" aqui não significa que a função
  aceita qualquer entrada (ver cuidados). As 416 não foram todas lidas.

## Contagem (conjunto listado no CSV)

| Classe | Qtde |
|---|---|
| puras, lote 1 (curvas/keyframes) | 22 |
| puras, lote 2 (pose, transform, matriz) | 14 |
| puras, outras (tempo, cor, decode, ângulo, geometria, ragdoll) | 22 |
| estado | 24 (13 do avaliador de curva + 11 do grupo) |

## Achado principal

**[PROVA]** Em `57d4c0–57f8d0` há um avaliador de curvas com keyframes (f32, i32, cor RGBA, vec3; com e sem
cache de índice; tempo em laço). As folhas são puras.
**[SUPOSIÇÃO]** São as curvas de partículas/efeitos (efeito por instância com mistura e fase).

```
Curva  (rcx): +0x00 i32 n | +0x04 f32 inicio_laco | +0x08 f32 fim_laco | +0x10 i32 tipo_modificador | +0x20 Chave*
Tempo       : +0x00 i32 modo | +0x04 i32 t | +0x08 i32 periodo | +0x0c f32 mistura | +0x10 f32 fase
Cache       : +0x00 i32 idx | +0x04 f32 t
Chaves (stride): f32 = {v, t} (8); cor = {rgba, t} (8); faixa = {min, max, t} (12); vec3 = {min[3], max[3], t} (28)
```

## Lote 1 proposto (22)

| Família | Funções | Gerador |
|---|---|---|
| Base (3) | `1c4820` arredonda, `57d6c0` escala i32, `57d700` escala cor | f32 com fronteiras |
| Busca de chave (4) | `57d9e0`, `57da10`, `57da40`, `57da70` (com cache) | curva + t |
| Avaliação simples (5) | `57e260`, `57e2f0`, `57e380`, `57e470`, `57dda0` | curva + t (+ cache) |
| Avaliação em faixa (6) | `57df60`, `57de60`, `57e020`, `57e570`, `57f8d0`, `57f450` | curva + frac + t |
| Tempo/fase (4) | `57f650`, `57f770`, `57f750`, `1e2a10` | curva + tempo |

Ordem de porte: base → busca → `57f8d0` → avaliações → tempo. Dependências só dentro do lote.
Todas têm no máximo 4 argumentos.

### O que o runner precisa de novo

Um domínio `curva`: montar a struct com `n` de 1 a ~16 e o ponteiro em +0x20 para um vetor de chaves no
mesmo buffer. Os dois lados têm de receber o mesmo endereço (rodar o original, salvar, restaurar, rodar o
porte) ou o ponteiro fica fora da comparação.

## Cuidados

1. **Índice -1:** se `t` < tempo da 1ª chave (ou `n` = 0), a busca devolve -1 e o avaliador lê antes do vetor.
   Deixar margem preenchida antes das chaves.
2. **`idiv` em `57f650`:** 32 bits. `INT_MIN / -1` derruba o runner. Limitar `t` e `periodo`.
3. **Retorno em `xmm0`:** `57f650` devolve float, embora o Ghidra mostre `ulonglong`. O pseudo-código também
   omite argumentos em `xmm` (`57e2f0`, `57da70`); vale o assembly.
4. **Cor em ponto fixo:** `(int)(x*256)`, produto e `>>8` por canal, truncando em 8 bits. Não "melhorar".
5. **Tempos iguais** entre chaves dão divisão por zero (NaN/inf). Gerar o caso de propósito.
6. **Cache:** em `57da70`, `h->idx` abaixo de -1 lê fora do vetor. Gerar só em `[-1, n-1]`.
7. **Funções curtas** (`57f750`, 24 bytes) podem não aceitar gancho na DLL. **[SUPOSIÇÃO]**

## Lote 2 (puras)

- Pose: `3a1c40`, `3a1e30`, `4d2140`, `eac920` (irmã de `eac880`, já portada).
- Transform/quat: `4a6e20`, `4ad7a0`, `4bf380`, `5ab8a0`, `eade80`.
- Matriz: `18ad60`, `18bc40`, `18acb0` (9 argumentos), `18a990`, `18a420`.

## Outras puras (no CSV, sem lote)

Curva de UI (`1e88e0`, lista ligada), lerp i32, timer, cor, decode de formato de vértice, ângulo, spline
Catmull-Rom (`eb52c0`), geometria e duas funções grandes de ragdoll. Há muito mais geometria em `eab–eb6`
que não é animação e não listei.

## Estado (fica para o harness no jogo)

- `57d020`: **[PROVA]** modificador por instância que consulta ator, atributos e RNG; `57d450/600/640/680`
  dependem dele.
- Os 8 avaliadores completos (`57e670`, `57e780`, `57e930`, `57ea00`, `57ed20`, `57eea0`, `57f010`, `57f1c0`)
  chegam ao modificador. **[SUPOSIÇÃO]** Com `Curva[+0x10] = 0` não tocam o jogo e poderiam entrar no
  diferencial depois do lote 1; falta conferir o `case 0` em assembly.
- Grupo `animacao-efeitos`: destrutores de `ManagedAnimation`, `AnimationController`, `BonePulse`.

## Pendências

- Nomes são sugestões (**[SUPOSIÇÃO]**), assim como o significado dos campos das structs.
- Assinaturas do lote 2 e das outras puras vêm quase todas só do pseudo-código. Confirmar no assembly.
- Não levantei os prólogos para `funcoes.lista`.
- `work/` está no `.gitignore`: as saídas só existem neste worktree.

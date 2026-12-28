# Fase 2 L2b: TypeDescriptor e harness das agregadas (D3 2.8.0 x64)

Só análise. Ponte 7812 não precisou ser usada: li o mesmo exe (`D3_280_x64.exe`, só leitura) com capstone, e testei um protótipo em processo Linux.
**[PROVA]** = assembly, bytes ou execução. **[SUPOSIÇÃO]** = inferência. Campos: `l2b-desc.csv`.

## Recomendação: caminho (a), instâncias reais

Rodar os inicializadores originais no runner funciona. [PROVA] Não é preciso sintetizar descritores para as agregadas; sintético só para casos de borda.
Isto substitui a recomendação (b) de `docs/F2-escopo-leitura-arquivo.md`.

| medida do protótipo | resultado |
|---|---|
| inicializadores chamados | 1.420, 0 falhas |
| tipos compostos na lista / campos | 687 / 5.333 |
| passe de `bits` (`+0x118` em todo campo) | 0 falhas |
| structs sem array variável, cstring nem stub (`0x1406f7e30`, buffer aleatório) | 522 structs: 81.261 ok, 23.139 erro, 0 crash |
| com ponteiros preparados (slot `+0x108` de cada tipo) | 650 structs: 46.435 ok, 18.565 erro, 0 crash |
| excluídas | 35 com tipo stub, 2 por recursão acima de 16 níveis |

Isso é teste de fumaça **dos originais**: ainda não há diferencial, porque as agregadas não foram decompiladas.

## Layout [PROVA]

- `0x140188d10(self,i)` = `self[+0x18] + i*0xC0`. Passo **0xC0** confirmado.
- Instância primitiva (`DT_*`): 0x38 bytes, `vtable` e `nome`. Instância composta: `+0x18` campos, `+0x20` n, `+0x58` próximo.
- `n` inclui a sentinela (`nome==NULL`). O `+0x10` de struct/variante (`0x140181c70`) devolve o `offset` da sentinela. `0x1406f7e30` percorre `n-1`; `0x1406f84f0` para na sentinela.
- `+0x10` de FIXEDARRAY, VARIABLEARRAY, CSTRING, CHARARRAY e FLAG faz assert: **não podem ser tipo de elemento**.

## Na imagem

As instâncias existem em `.data`, mas incompletas: só `vtable` **base** (`XTypeDescriptor`, `0x140fce828`) e `nome`. Vtable derivada, `+0x18/+0x20` e os arrays de campos (BSS, zerados) só aparecem após os inicializadores. Os globais dos vetores (`0x14146e280..e2b0`) também são BSS. [PROVA]

Exemplos (instâncias):

| tipo | instância |
|---|---|
| FIXEDARRAY / VARIABLEARRAY / CSTRING / OPTIONAL | `0x1413e0748` / `0780` / `07f0` / `0828` |
| CHARARRAY / FLAG | `0x1413e05c0` / `06d8` |
| Variant (única: `DspEffect`) | `0x1413f6180`, campos `0x1416ca6c0` |
| struct `LevelArea` (tam. 40) | `0x1413fbea0`, campos `0x141707680`, init `0x14005af40` + `0x14005c1c0` |

## Inicializadores

Entradas do array `.CRT$XC` (`0x140fc2918..0x140fc6d10`), **na ordem do array**, filtradas por `work/ref/func-nomeadas-tab.csv` (está no checkout principal):

- nomes `reg_type_*`, `fields_*`, `init_VariantTypeDescriptor*`, `init_TypeDescriptorClass*`;
- mais `0x14002d0a0`, `0x14002d0c0` (instâncias `0x14146f158/f190`, sem eles 18 campos ficam sem vtable);
- mais `0x14004a860` (monta os campos da variante).

Depois, o passe que o jogo faz em `0x1408a60e0`: para cada tipo na lista `[0x14146f1d0]` (próximo em `+0x58`), para cada campo até a sentinela, chamar `0x140189820(campo)`. Sem ele `bits` fica 0.

Ambiente que o runner precisa fornecer (além do que `bits_runner` já faz):

| item | motivo |
|---|---|
| mapear a imagem RWX (ou reproteger depois) | inicializadores escrevem em `.data`/BSS |
| `0x140c71174` (atexit) → `ret 0` | CRT não inicializado |
| `0x140c70ed4` / `0x140c70e68` (static init) → stubs: se `*g==0` grava -1; footer grava 1 | usam CRT |
| `gs` apontando p/ TEB falso: `[gs:0x58]` → vetor TLS, época em `+0x60` = `INT32_MIN` | statics por thread |
| `0x140170f40` (log) → stub | já existe |

## Plano por agregada

Comum: inicializar uma vez; `out` e arenas nos **mesmos endereços** para original e nossa (snapshot, reset, comparar retorno, stream, `out` inteiro, arena e log). `out` começa idêntico e zerado ou com padrão.

**Importante:** dentro da recursão as chamadas vão pela vtable, então "nossa agregada" chamaria folhas originais. Isso já valida a agregada. Para validar de ponta a ponta, gravar os ponteiros nossos (`ms_abi`) no slot `+0x108` das classes durante a rodada "nossa" e restaurar depois.

| função | dados reais disponíveis (campos) | preparar | bordas (mutar cópia do descritor) |
|---|---|---|---|
| `6f7e30` struct | 687 tipos | nada além dos ponteiros dos arrays internos | struct só com sentinela (`n=1`). `n=0` dá laço enorme: não testar |
| `6f8090` fixo | 149 (13 com contagem no stream) | nada se elemento simples | contagem > max (ret 2), contagem negativa |
| `6f82b0` opcional | 56 | `out+tam(E)` inicializado igual (falha de leitura usa o valor antigo) | stream curto |
| `6f8370` var/cstring | 226 + 10 | `*(void**)out` = bloco de `256*tam(E)`, recursivo; SerializeData em `out+serialize_off` | contagem 0 e 255, stream curto |
| `6f84f0` variante | 1 (`DspEffect`, 47 ramos, disc em `out+0`, tags 0..9) | gravar o discriminador em `out` antes | disc sem tag correspondente |
| `6f7f60` char array | 107 | `out` >= `max_count` | `len >= max` (ret 2), `bits=32` com len negativo |
| `6f8190` flag | 46 | `*out` com padrão aleatório | `flag_bit` 0..31 e >= 32 (bts usa mod 32) |

No protótipo, para economizar arena, todos os elementos de um array variável compartilham os mesmos blocos filhos. Vale como está, pois os dois lados recebem o mesmo preparo.

## DT_FLAG e DT_CHARARRAY com CampoDesc sintético: **sim**

Não recursivas e ignoram `self`. [PROVA]

- FLAG: só `+0x60`.
- CHARARRAY: `+0x4c` (bits) e `+0x44` (max).

**Atenção:** `CampoDesc` em `include/d3priv/bits.hpp` tem `sizeof == 0x50`; FLAG lê em `+0x60` (e a variante em `+0x78`). A struct precisa crescer para `0xC0` (ajustar o `static_assert`).

## Ordem sugerida

1. `6f8190` e `6f7f60` (sintético, direto no `bits_runner`).
2. Carregador de descritores reais no runner (o trecho de init do protótipo).
3. `6f7e30`, `6f8090`, `6f82b0`; depois `6f8370` e `6f84f0`.

## Limites e suposições

- Que o filtro de inicializadores cubra **todos** os tipos do jogo é [SUPOSIÇÃO]; cobre tudo que os 687 compostos referenciam.
- Significado dos bits de `flags` além de `0x08/0x10/0x80`: não investigado.
- 37 structs ficaram fora do teste (stubs e recursivas fundas).
- `l2b-proto/proto.cpp`: protótipo descartável (mapeia, inicializa, despeja, fumaça). Lê `inits.txt` e `vt.txt` do diretório atual: lista acima e `endereço classe` de `work/rtti_vtables.json`.

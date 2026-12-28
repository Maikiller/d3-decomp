# Fase 2 L2f: escopo dos quantizadores e da camada de pacote (D3 2.8.0 x64)

Só análise, nada decompilado. Exe `753d5f79…`. Fontes: análise estática (pseudo-código) e `objdump` do mesmo exe (assembly).
**[PROVA]** = lido em pseudo-código, assembly, bytes ou RTTI. **[SUPOSIÇÃO]** = inferência. Tabela completa: `l2f.csv`.

## Recomendação

- **L2g (decompilar agora), 10 funções:** 8 métodos dos quantizadores + os 2 despachos de atributo (`8c00c0`, `8c0160`). São pequenas e as primitivas que usam já estão em `bits.cpp`.
- **L2h (depois):** `8a6aa0` / `8a6c60` (mensagem). Dependem da tabela de 0x230 ids (`8a6e00`).
- **Fronteira, não decompilar:** `8a6200`, `8a6940` + zlib, pool e buffers de pacote, fábricas e destrutores dos compressores.

## 1. Quantizadores

São a hierarquia `AttributeCompressor` (RTTI) [PROVA]. Vtable: `+0x00` dtor, `+0x08` gravar, `+0x10` ler. Os 4 endereços do briefing são os `ler`; os vizinhos `0530..06c0` são os `gravar`.

| classe (vtable) | tipo (`+8`) | params no objeto | ler | gravar |
|---|---|---|---|---|
| Uncompressed (`1410df4c0`) | 0 | `+0x18` bits=32 | `8c0510` | `8c06c0` |
| BoundedInt (`1410df4e0`) | 1 | `+0x18` min, `+0x1c` max, `+0x20` bits | `8c03a0` | `8c0530` |
| Float16 (`1410df500`) | 3 | `+0x18` bits=16 | `8c0430` | `8c05a0` |
| FloatVariable (`1410df520`) | 4 | nenhum | `8c0480` | `8c0600` |

- Assinaturas [PROVA]: `ler(self, BitStream*, AttrVal*)` retorna 0 ok / 1 fim / 2 inválido; `gravar(...)` retorna 1 ok / 0 sem espaço. O valor fica em `AttrVal+0xC`.
- Puras: só chamam `bits_ler`, `bits_ler_bool`, `bits_gravar`, `bits_gravar_bool`, `half_para_float`, `float_para_half` (todas já feitas) e o log/assert no erro.
- `bits` do BoundedInt = `floor(log2(max-min)) + 1` (`8c01a0` + `17d940`) [PROVA]. Faixa 0 ou 1 dá 1 bit.

### De onde vêm os parâmetros [PROVA]

O inicializador estático `0x1400907f0` preenche uma tabela em `0x14176ac30`, passo `0x40`, compressor em `+0x30`, obtido das fábricas `8c01a0/0250/02c0/0330`. Os objetos são compartilhados (cache por tipo e faixa, lista `1417f0090`).
Chamadas de fábrica no inicializador: BoundedInt 564, Uncompressed 579, Float16 219, FloatVariable 121. O limite de id é `0x5CD`.

Os 35 pares `(min,max)` do BoundedInt, `x` = número de atributos:

```
(-4095,16383)x1 (-1,2)x1 (-1,3)x1 (-1,6)x4 (-1,7)x3 (-1,8)x2 (-1,9)x2 (-1,11)x2 (-1,23)x3
(-1,28)x2 (-1,30)x4 (-1,31)x1 (-1,70)x2 (-1,77)x1 (-1,99)x1 (-1,100)x1 (-1,20000)x1 (-1,16777214)x1
(0,1)x440 (0,2)x4 (0,3)x3 (0,4)x4 (0,5)x1 (0,14)x1 (0,15)x3 (0,31)x1 (0,32)x1 (0,70)x1 (0,99)x1
(0,128)x1 (0,255)x12 (0,511)x4 (0,910)x1 (0,4095)x3 (0,16777215)x50
```

### Harness: dá, no molde do `desc_runner`

- Objeto sintético `{vtbl original, tipo, next=0, min, max, bits}`; chamar original × nossa e comparar retorno, stream, buffer, `AttrVal` e contagem de log. Não precisa de alloc nem de rodar o inicializador.
- Para `8c00c0` / `8c0160`: preencher a tabela da imagem (`14176ac30 + id*0x40 + 0x30`) com objetos sintéticos.
- **[SUPOSIÇÃO]** que o objeto sintético basta; o código lido não acessa outros campos.

### Armadilhas para o L2g [PROVA]

- `8c0510` escreve em `v+0xC` mesmo com erro (`bits_ler` zera `*out` antes). Os outros três `ler` só escrevem se ok.
- `8c03a0`: soma de 32 bits e comparação com sinal.
- `8c0530`: testa o espaço **antes** da faixa; fora da faixa é assert `noreturn` (no runner, não gerar ou interceptar).
- `8c0600`: `comiss` com NaN cai no ramo de 32 bits. Limiar 65536.0, estrito dos dois lados. Exige `bits+1` livres.
- `half_para_float` / `float_para_half` não são IEEE: manter as já validadas.
- `8c00c0` rejeita `id > 0x5CC` e compressor nulo; `8c0160` não testa nada.

## 2. Camada de pacote

### `0x1408a6200`: recepção e enquadramento (fronteira) [PROVA]

`int(void* ctx, RecvBuf{ptr, len@8, consumido@0xC}* b, cb(ctx, dados, n, int* continuar))`. Chamado só por `1404e5c80` (caso 2 do despacho), com `cb = 1404e5d10`.

1. Enquanto `len >= 4` e `continuar`: lê 32 bits com `XDecoder` (vtable `14105af38`, a mesma dos harnesses).
2. Cabeçalho: bits 0..23 = tamanho (inclui os 4); bit 31 = comprimido; bit 30 = modo de flush; bit 29 = reset do zlib.
3. Tamanho `> 0x8000`: loga e retorna 0. Tamanho maior que o disponível: retorna 1 (pacote parcial).
4. Se comprimido: `8a6940(flush = bit30 ? 2 : 3, reset = bit29, ...)` para um buffer TLS de 0x8000.
5. Chama `cb` e soma o tamanho em `consumido`.

- **Descompressão: sim.** `8a6940` é wrapper de **zlib 1.2.11** (string `"1.2.11"`, `z_stream` de 0x58 bytes em TLS `+0x80`). Biblioteca. O stream persiste entre pacotes, então a saída depende do histórico da conexão.
- **Cifra: nenhuma em `8a6200`.** Se existe, está abaixo, na camada de socket **[SUPOSIÇÃO]** (não li).
- Não achei classificação anterior do zlib no mapa (`mapa/funcoes.csv` tem as `8a6xxx` como "nao sei"). O RTTI mostra LZMA (`NCompress`), que não aparece neste caminho.
- O corpo não rejeita tamanho `< 4`: tamanho 0 só sai do laço se `cb` mandar parar.
- O parser do cabeçalho é puro, mas está inline. Dá para validar depois com `cb` falso e sem o bit 31; hoje não vale.

### `0x1408a6aa0`: corpo da mensagem (serialização) [PROVA]

`int(int id, Msg* out, int cap, BitStream* s)`; chamado só por `1404e5d10`.

1. `8a6e00(id)` devolve descritor de tipo e tamanho; descritor nulo retorna 2.
2. Chama o `+0x108` do descritor (família já decompilada) e grava o tamanho em `out`.
3. Casos especiais:
   - `PTR 141405398` (40 ids, ex.: `0x23`, `0x24`, `0x30`): blob extra por `189ed0`, com limite `0x8000` e checagem do que resta no stream.
   - `PTR 1414053a0` (id `0x22F`): o mesmo, com layout de 0x10 bytes.
   - id `0x50`: um atributo (`8c00c0`); id `0x51`: `n` atributos.

O "chama `189ed0`" do briefing é só o blob (`bits_ler_blob`, já feito).

### Envio

`1408a6c60` é o espelho (`+0x100`, `bits_gravar_blob`, `8c0160`; em falha restaura a posição) [PROVA]. `1404e60f0` grava a mensagem a partir do bit 32, escreve o tamanho nos primeiros 32 bits e chama `1405d7850`; não vi deflate nem flags ali [PROVA para `60f0`]. `1404e54d0` segue o mesmo padrão (só olhei as chamadas); `1404e5740` não foi analisado.

## Limites desta análise

- `8a6e00`: li o começo do switch e extraí a tabela id → descritor por script (557 ids, 242 ponteiros distintos). Não li os 0x230 casos.
- `1400907f0` foi analisado pelo assembly com script; os pares saíram de rastreio de `ecx/edx` (nenhum indeterminado), sem execução.
- zlib e socket não foram lidos por dentro.
- `1404e5d10` (callback) só em parte: decodifica um cabeçalho com o descritor `141405370`, chama `8a6aa0` e compara com o Protocol Hash (`8a6050`).

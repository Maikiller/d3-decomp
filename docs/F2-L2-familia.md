# Fase 2 L2: família do slot `+0x108` (decodificar bits), D3 2.8.0 x64

Só análise, nada decompilado. Ponte REA 7812 (Ghidra 12.1.4, sha256 `753d5f79…`).
**[PROVA]** = lido em pseudo-código, assembly, bytes ou RTTI. **[SUPOSIÇÃO]** = inferência.

## Números

- **28 funções distintas** no slot `+0x108` (índice 33), cobrindo **53 classes** `*TypeDescriptor` do RTTI (`work/rtti_vtables.json`): 51 de 40 slots e 2 de 41. [PROVA]
  O escopo anterior dizia "51 classes"; as 28 funções conferem.

| tipo | funções | classes |
|---|---|---|
| clone/wrapper | **13** | 37 |
| nova | **7** | 8 |
| stub (assert/purecall) | **8** | 8 |

`stub` é uma terceira categoria, fora do `clone|nova` do briefing: não decodificam nada.
**A implementar: 20.** As 8 stubs ficam originais.

Enumeração completa (endereço, classes, assinatura, observação): `l2-familia.csv`.

## Assinatura comum [PROVA]

```c
int decode(TypeDesc* self /*rcx*/, void* out /*rdx*/, const CampoDesc* d /*r8*/, BitStream* s /*r9*/);
// 0 ok, 1 fim do buffer, 2 valor inválido
```

Só o tipo de `out` muda. As stubs são `noreturn` e não usam argumentos.

## Clones/wrappers (13)

| função | primitiva | args / efeito |
|---|---|---|
| `6f8290` | `188b80` | `(out, d, s)`, tail-jmp |
| `6f7eb0` | `1889a0` | `(out, d, s)`, tail-jmp |
| `6f8330` | `189ca0` | `(s, out, (int16)d->bits)`, tail-jmp, sem MinMax |
| `6f8000` | `188b80` (inline) | mesma semântica, int32 |
| `6f7ed0` | `188b80` (inline) | grava uint8 |
| `6f8460` | `188b80` (inline) | grava uint16 |
| `6f81f0` | `189fa0` | mesmo padrão em int64 |
| `732150` | `189ca0` | float cru, sem half |
| `185c80`, `186020` | 2× `1889a0` ou `188b80` | vetor de 2 componentes |
| `186480` | 3× idem | vetor de 3 |
| `1869c0` | 4× idem | vetor de 4 |
| `188070` | 4× `1889a0` | RGBA, grava em `+0xC, +0, +4, +8` |

Pontos que o runner tem de reproduzir:

- **`6f7ed0` / `6f8460`:** o MinMax é testado em int32 e só depois o valor é truncado. [PROVA]
- **`732150`:** pelo assembly, aceita se e só se `v >= min && !(v > max)`, igual a `1889a0`. O pseudo-C aceitaria `v` NaN. [PROVA]
- **Vetores:** todos os componentes são lidos mesmo após erro (o stream avança), e o retorno é o primeiro código ≠ 0. [PROVA]
- **Int × float nos vetores:** decidido por um global por template, preenchido em inicializador estático (`0x14002cf00`, `14002d170`, `14002d2b0`, `14002d430`). IVector2D recebe o ponteiro de int (`[0x1413e0398]`); Vector2D/3D/4D recebem o de float (`[0x1413e03b8]`). Na imagem os globais são zero (conferido em `14146e280`), então **o runner precisa preenchê-los**, senão todos caem no ramo int. [PROVA]
- **Descritores dos componentes:** são montados pelo `1401895e0`, que deixa `bits=0`; o slot `+0x118` do tipo elemento (via `0x140189820`) é chamado em seguida. Que ele preencha `bits`/`flags` é **[SUPOSIÇÃO]** (não li o `+0x118`). No runner, usar `CampoDesc` sintético.

## Novas (7)

| função | entrada → efeito no stream / saída |
|---|---|
| `6f8190` flag | lê 1 bit; liga ou desliga o bit `d[+0x60] & 31` de `*out` |
| `6f7f60` char array | lê `len` com `d->bits`; se `len >= d[+0x44]` retorna 2; senão string (`189db0`) |
| `6f7e30` struct | percorre `self[+0x20]-1` campos (stride `0xC0`, tipo `+8`, offset `+0x10`); para no 1º erro |
| `6f82b0` opcional | lê bool em `out + tamanho_elemento`; se 1, decodifica o elemento em `out` |
| `6f8090` array fixo | contagem fixa `d[+0x44]` ou, com flag `0x08`, lida com `d[+0x4e]` bits e gravada em `out+d[+0x48]`; N chamadas virtuais |
| `6f8370` array variável | lê **8 bits** de contagem; grava o tamanho em bytes no SerializeData (`out + d[+0x40] + 4`); decodifica em `*out` |
| `6f84f0` variante | discriminador em `out + self[+0x60]`, lido antes do laço; decodifica os campos com tag (`+0x78`) `-1` ou igual a ele |

Armadilhas [PROVA]:

- **Arrays e opcional** passam o **mesmo** `d` ao elemento (bits e MinMax vêm do campo do container).
- **`6f8370` não aloca** e não compara a contagem com máximo: `*out` já precisa ter espaço para até 255 elementos.
- **`6f8090`** aceita contagem negativa (comparação com sinal): grava e não itera.
- **`6f7f60`** aceita `len` negativo, que chega a `189db0` como uint32 enorme.
- **`6f84f0`** não grava o discriminador; ele tem de estar em `out` na entrada.
- O temporário montado por `189640` nos dois arrays não é usado depois: não precisa reproduzir.

## Stubs (8) [PROVA]

`185970` NULL, `187c80` TRANSLATEABLE, `6f8340` STRING, `7316b0` FORMULA, `732bf0` TAGMAP, `732e00` ANIM_TAG, `733330` STRING_FORMULA (assert `0x140171830` e saída `0x140176250`), e `c743a4` (`_purecall`, XTypeDescriptor).

## Dependências

- **Lote 1, já validado:** `188b80`, `1889a0`, `189ca0`, `189ea0`, `189fa0`, `189db0`.
- **Acessores triviais novos:** `188d10` (`self[+0x18] + i*0xC0`), `189840` (`out + d[+0x40]`), `189850` (`d[+0x78]`), `6f9980` (lê o discriminador). `189640`/`189920` só iniciam o temporário.
- **Virtuais:** `+0x10` (tamanho do elemento) e `+0x108` (recursão).

## Ordem proposta

| etapa | funções | por quê |
|---|---|---|
| 1 | `6f8290`, `6f7eb0`, `6f8330` | tail-jmps; validam o harness da assinatura de 4 args |
| 2 | `6f8000`, `6f7ed0`, `6f8460`, `6f81f0`, `732150` | escalares; um template por largura cobre os quatro inteiros |
| 3 | `6f8190`, `6f7f60` | lógica própria, sem virtual |
| 4 | 5 vetores | exigem `188d10` e os globais preenchidos |
| 5 | `6f7e30`, `6f82b0`, `6f8090`, `6f8370`, `6f84f0` | recursivas; precisam de descritores e vtables sintéticos |

Totais por etapa: 3 + 5 + 2 + 5 + 5 = 20.

**[SUPOSIÇÃO]** para a etapa 5: vtable sintética com só `+0x10` e `+0x108` (apontando para folhas originais de um lado e nossas do outro) basta para validar as recursivas.

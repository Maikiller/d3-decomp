# F1/M3b: mensagens de rede (opcode → tipo → funções)

Exe 2.8.0 x64, SHA-256 `753d5f79…`. Extrator: `tools/f1_m3b_mensagens.py` (capstone, só leitura, ~2 s).

```sh
python3 tools/f1_m3b_mensagens.py   # na raiz do repositório; gera os 3 CSVs em work/
```

## Endereços do blizzless: o que cada um é no nosso exe

| Endereço | O que se supunha | O que é |
|---|---|---|
| `0x1408a6e00` | tabela opcode→classe | **função** com `switch`: `GetMessageInfo(opcode, &tipo, &tamanho, &nome)` |
| `0x1405ba910` | recv dispatcher | **tabela de salto** do dispatcher `FUN_1405b2d90` |
| `0x1404a33f0` | envio | correto: `xor r9d,r9d; jmp 0x1404a33d0` |
| `0x1404a3350` | envio | 6 chamadores; serializa via `0x14089f970`. Não usado aqui |

## Formato, provado por bytes

Os trechos abaixo foram lidos pela análise estática (análise estática) e são idênticos aos do arquivo.

**GetMessageInfo** (`0x1408a6e00`):

```
33c0 ffc9 488902 418900 81f92f020000 0f87781a0000 4863c1 4c8d15e09175ff
410fb68402608c8a00 418b8c8294888a00 4903ca ffe1
```

- `dec ecx; cmp ecx,0x22f`: opcodes 1..0x230 (560).
- Índice de byte em `0x1408a8c60` (`00 00 01 02 03 03 04 04…`), RVAs de 32 bits em `0x1408a8894` (`697a8a00 786e8a00 996e8a00…`).
- Cada caso faz `*rdx = [global]`, `*r8 = tamanho`, `*r9 = 0x140fc6ead`. Esse byte é `00`: o nome por opcode foi retirado no release.

**Objeto do tipo.** O global aponta para um `.?AVXTypeDescriptor@@` (vtable `0x140fce828`) com `+0` vtable e `+8 const char* nome`. Exemplo do opcode 1:

```
0x141405510: 3069404101000000                  -> 0x141406930
0x141406930: 28e8fc4001000000 20a10d4101000000 -> vtable, nome em 0x1410da120
0x1410da120: "TryConsoleCommand"
```

O extrator exige a vtable em todos os objetos.

**Recepção** (`FUN_1405b2d90`, em `0x1405b2ddc`):

```
418b442404 83c0fe 3d2d020000 0f87f2770000 4898 488d3508d2a4ff 8b8c8610a95b00 4803ce 41bd01000000 ffe1
```

- `opcode = [msg+4]`, faixa 2..0x22f (558 entradas).
- Tabela em `0x1405ba910`: `7e2e5b00 e1a55b00 e3995b00…`.
- 203 opcodes vão para o padrão `0x1405ba5e1`, 13 só confirmam (`0x1405b2e7e`) e 342 têm código (325 casos distintos).
- O código dos casos está em linha no dispatcher. O Ghidra não seguiu o salto, então **nenhum dos 325 casos pertence a uma função do catálogo**.

**Envio** (`0x1404a33d0`): `894a04 488bca 66448902 44884a02 e9…`, ou seja, `msg+4 = opcode`, `msg+0 = tamanho (u16)`, `msg+2 = r9b`.

## Números

| Item | Valor |
|---|---|
| Opcodes / com tipo | 560 / 557 |
| Tipos (nomes) distintos | 242 |
| Sítios de envio / com opcode literal | 156 / 155 |
| Tamanho no envio igual ao de GetMessageInfo | 153 / 155 |

| Origem | Força | Funções | Saem do "não sei" |
|---|---|---|---|
| recepção | forte | 110 | 110 |
| recepção | média | 3 | 3 |
| recepção | fraca (`recv_aux_*`) | 62 | 62 |
| envio | forte | 108 | 107 |
| envio | média | 37 | 35 |
| envio | fraca | 2 | 2 |

**Funções nomeadas (forte + média): 256, das quais 253 saem do "não sei"** (hoje 41.378 de 59.680). Só fortes: 218, sendo 217 do "não sei". As fracas ficam fora da conta.

## Critérios

Recepção (só funções chamadas por casos de um único tipo de mensagem):

- **forte**: recebe a mensagem ou um campo dela e não tem outro uso no exe (call/jmp, `lea`, ponteiro em `.rdata`/`.data`).
- **média**: recebe o ponteiro da mensagem inteira, mas tem outros usos. `blob_*` também é média: consulta GetMessageInfo para abrir uma mensagem embutida.
- **fraca** (`recv_aux_*`): exclusiva do caso, mas não se viu dado da mensagem nos argumentos.

Envio:

- **forte**: a função envia um só tipo, tem até 0x100 bytes e o tamanho confere.
- **média**: envia um só tipo, mas é maior (o envio é parte do que ela faz).
- **fraca**: envia vários tipos.

Sufixo `_opNNN`: tipos genéricos (`ANNDataMessage`, `IntDataMessage`…) servem vários opcodes.

## Prova forte e suposição

**Forte:**

- O mapa opcode → tipo é leitura direta do binário.
- O tamanho no envio confere com GetMessageInfo em 153/155, por dois caminhos independentes.
- `FUN_1404bfca0` (`recv_RevealSceneMessage`) contém o log `"Client received scene reveal message for <%s>…"`.

**Hipótese:**

- Todos os nomes de função. A regra de exclusividade diz a qual mensagem a função serve, não o que ela faz. Os nomes são descritivos, não símbolos originais.
- Só um handler foi conferido por uma string própria. Os demais não foram decompilados um a um.
- A análise de argumentos é linear por bloco. A de envio segue a ordem dos endereços e não o fluxo.
- Há 16 nomes repetidos entre funções diferentes (por exemplo, vários emissores da mesma mensagem). Falta desambiguar antes de gravar no catálogo.

## Pendências

- 2 envios de `IntDataMessage` (opcode 33) passam tamanho 8 e o registrado é 12 (`0x140362c27`, `0x1403630bf`). Sem explicação.
- 1 sítio de envio sem opcode literal.
- 18 chamadas indiretas nos casos de recepção não foram resolvidas.
- Criar no Ghidra as funções ou o `switch` de `0x1405b2e08`, para o corpo do dispatcher entrar no catálogo.
- As chamadas de `0x1404a3350` e outros caminhos de envio ficaram de fora.

## Arquivos

`work/` está no `.gitignore`.

- `work/m3b-opcode-classe.csv`: 560 linhas.
- `work/m3b-dispatch-handlers.csv`: 238 linhas (opcode, handler; inclui as fracas).
- `work/m3b-envio.csv`: 155 linhas (emissores; separado porque não é `switch`).

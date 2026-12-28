# M3b: fixups da recepção e nomes repetidos

Exe: `D3_280_x64.exe` (2.8.0 x64), só leitura. Os bytes abaixo foram lidos direto do arquivo (mapeamento PE por seção).

**Ponte REA (7819):** não respondeu nesta rodada (`read_bytes` e `resolve_containing_procedure` estouraram o tempo, até 600 s). A contenção de cada alvo foi decidida pela `.pdata` do exe e pelas faixas do catálogo. `resolve_containing_procedure` e `inspect_address_context` **não** confirmaram nada.

## Resultado

- Os 325 alvos distintos da tabela de salto são **blocos `case` dentro de `FUN_1405b2d90`**, não funções separadas.
- Atribuídos a uma função: **325 de 325** (todos a `0x1405b2d90`). Sem função: **0**. Funções novas a criar: **nenhuma**.
- O que falta no catálogo são as faixas do corpo do dispatcher: o Ghidra tem só `1405b2d90-1405b2e0a` e `1405ba5e1-1405ba68f`.

## Formato da tabela de salto

`0x1405b2ddc` (46 bytes):

```
418b442404 83c0fe 3d2d020000 0f87f2770000 4898 488d3508d2a4ff 8b8c8610a95b00 4803ce 41bd01000000 ffe1
```

| Bytes | Instrução | Significado |
|---|---|---|
| `418b442404` | `mov eax,[r12+4]` | opcode (`r12` = msg) |
| `83c0fe` | `add eax,-2` | base: opcode 2 |
| `3d2d020000 0f87f2770000` | `cmp eax,0x22d; ja 0x1405ba5e1` | 558 entradas (opcodes 2..0x22f); fora disso, padrão |
| `488d3508d2a4ff` | `lea rsi,[rip-0x5b2df8]` | `rsi = 0x140000000` (base da imagem) |
| `8b8c8610a95b00` | `mov ecx,[rsi+rax*4+0x5ba910]` | tabela em `0x1405ba910`, escala 4 |
| `4803ce ffe1` | `add rcx,rsi; jmp rcx` | entradas são RVAs de 32 bits |

Início da tabela (`0x1405ba910`): `7e2e5b00 e1a55b00 e3995b00 029a5b00 269a5b00 3b9a5b00 679a5b00 509a5b00`, ou seja, opcode 2 -> `0x1405b2e7e`, opcode 3 -> `0x1405ba5e1`, opcode 4 -> `0x1405b99e3`.
Fim (`0x1405bb1b8`): `e1a55b00 b3a55b00 c8a55b00 2e975b00`. Em `0x1405bb1c8` (`cd6c5b00 846d5b00`) já é outra tabela.

## Prova de que os alvos são do dispatcher

- `.pdata` tem **uma** `RUNTIME_FUNCTION` `{begin 0x1405b2d90, end 0x1405bb210, unwind 0x1412eadcc}`. Ela cobre o código, os blocos frios e as tabelas. A anterior termina em `0x1405b2d8a` e a seguinte começa em `0x1405bb230`.
- Unwind info: `193f11002e783c002a683d00267485002664840026348300…`.
- Nenhum dos 325 alvos é início de entrada `.pdata`, início `F` do catálogo ou destino de `call rel32` (varredura de bytes `E8` em `.text`).
- Os blocos usam o quadro do dispatcher (`rbp`, `r12` = msg, `r13d` = 1). Exemplo, opcode 5 em `0x1405b9a02`: `4d8d4c2414 458b442410 418b54240c 418b4c2408 e8…`.

## Distribuição (560 opcodes)

| Destino | Opcodes |
|---|---|
| código próprio (325 alvos distintos) | 342 |
| "só confirma" `0x1405b2e7e` | 13 |
| padrão `0x1405ba5e1` | 205 (203 pela tabela, mais 1 e 560, barrados pelo `cmp`) |

O script confere que o destino de cada opcode é igual ao `caso_recv` de `docs/data/m3b-opcode-classe.csv`.

## Colunas de `m3b-recv-completo.csv`

- `inicio_funcao`: sempre `0x1405b2d90`.
- `no_catalogo`: 1 se o **endereço do handler** cai numa faixa `R` atual do catálogo. Só o padrão (205 linhas) cai. Os 325 alvos e o "só confirma" dão 0.
- `nome`: **rótulo de bloco** (`caso_recv_<Tipo>_opNNN`, menor opcode quando o bloco é compartilhado), `recv_ack` ou `recv_padrao`. Não gravar como função. Os nomes das funções chamadas continuam em `docs/data/m3b-dispatch-handlers.csv`.
- `confianca`: vale para o **cruzamento opcode x tamanho**. Endereço e função são provados em todas as linhas.
  - `forte` (229 linhas): o bloco acessa payload (`[r12+8..]`, antes de `r12` ser reescrito) e tudo cabe no tamanho que `GetMessageInfo` dá ao opcode. Em 186 o último byte acessado é exatamente o tamanho, em 8 sobram até 4 bytes e em 35 sobram mais de 4.
  - `hipotese` (331 linhas): 113 com código e sem prova por campo, 13 "só confirma" e 205 padrão.
- `forte` é teste de consistência: poderia refutar o par, mas não o prova sozinho, principalmente quando há folga.

Único acesso além do tamanho: opcode 559 (`0x1405b972e`, tamanho `0x10`), `lea rbx,[r12+0x10]` (`498d5c2410`). O bloco copia `0x10` bytes e usa `[r12+0x10]` como início de um trecho variável. É compatível com cabeçalho fixo mais cauda (**suposição**), e a linha ficou `hipotese`.

## 16 nomes repetidos

Escopo: nomes forte+média ligados a mais de uma função (16 nomes, 37 funções). Resolução em `m3b-nomes-desambiguados.csv`:

- **13 envios e 2 recepções de mesmo opcode** (`CurrencyModified`, `CurrencyCounterUpdate`): sufixo `_<endereço VA em hex>`. O endereço é único e não depende da ordem.
- **1 recepção com opcodes disjuntos**, `recv_SNODataMessage`: `_op465` (`0x1403ea050`) e `_op260` (`0x1404e0720`).

Lista dos 16:

- Recepção: `recv_CurrencyCounterUpdateMessage`, `recv_CurrencyModifiedMessage`, `recv_SNODataMessage`.
- Envio: `AssignSkillMessage_op110`, `BoolDataMessage_op183`, `BoolDataMessage_op411`, `DyeItemMessage_op355`, `EnchantAffixMessage`, `IntDataMessage_op033`, `InventoryRequestUseMessage`, `LogoutContextMessage_op027`, `SNODataMessage_op478`, `SimpleMessage_op188`, `SimpleMessage_op318`, `StashIconStateMessage_op038`, `TradeMessage_op185` (prefixo `envia_`).

Nenhum nome novo colide com nome existente nos dois CSVs.

O critério é só de unicidade. Ele não diz o que distingue as funções (**não foram decompiladas**).

## Pendências e riscos

- Há 6 nomes repetidos a mais só entre as entradas `fraca` (22 no total). Ficaram fora do escopo.
- Quatro funções têm nomes de papéis diferentes e precisam de decisão antes de gravar: `0x140353b90` e `0x140353620` (`recv_*` e `envia_*`), `0x1401d9a30` e `0x1401dea00` (vários `envia_*`).
- Dois blocos têm salto indireto aninhado (`0x1405b6c8c` e `0x1405b701c`). Os ramos deles não entraram na análise de campos.

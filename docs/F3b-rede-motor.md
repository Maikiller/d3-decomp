# Fase 3b — motor de serialização de mensagem (REA)

## ✅ msg_gravar VALIDADO 0-dif (24/12) — rede-motor COMPLETA
Sessão real do mantenedor (envio, servidor teste): **2074 chamadas de msg_gravar, 0
diferencas** no seq_replay_grav (formato v2: snapshot da msg + eventos ENC/WBLOB/
WATTR). 1 encode hookado (genérico). Com msg_ler (0-dif, 161668) a REDE-MOTOR
esta fechada: leitura e escrita de mensagem validadas contra o jogo.

## ✅ msg_ler VALIDADO 0-dif (24/12) — sequência de sub-chamadas
Sessão real do mantenedor (servidor teste): **161.668 chamadas de msg_ler, 0 diferenças** no
seq_replay (sequência de folhas + ret + pos_bits). A captura real pegou um bug da REA:
`cmp r14,[rip+...]` compara o tipo com o VALOR em 0x141405398/0x1414053a0 (0x141405790 /
0x1414057f0), não com esses endereços — corrigido. 1 decode hookado (decode é genérico,
dirigido por descritor). Falta msg_gravar (mesmo trilho, encode vtbl+0x100).

Par de funções que (des)serializam uma mensagem de rede a partir do opcode,
dirigido por descritor de tipo. Reusam peças já decompiladas.

## msg_ler — RVA 0x8a6aa0  (recv: stream → msg)
Assinatura (ms_abi): `int msg_ler(int opcode /*rcx*/, msg* out /*rdx*/, int /*r8, ignorado*/, BitStream* /*r9*/)`
1. `GetMessageInfo(opcode, &tipo, &tam, &nome)` — se 0, retorna 2 (opcode sem tipo).
2. `field_reader_raiz(&campo, tipo, 0)` (0x189640).
3. `tipo->vtbl[+0x108](tipo, out, &campo, stream)` — **decode** (família já decompilada); grava `out[0]=tam` (u16).
4. Casos especiais por tipo/opcode (globais de tipo; opcode 0x50/0x51): `189ed0`, `1754a0`(→c74374 thunk CRT), `8c00c0` (attr, já temos).
Retorno: 0 ok; 2 opcode inválido; != do decode propagado.

## msg_gravar — RVA 0x8a6c60  (send: msg → stream)
Assinatura: `int msg_gravar(msg* /*rcx*/, BitStream* /*rdx*/)`; opcode vem de `msg[+4]`.
1. `GetMessageInfo(msg[4], ...)` → tipo.
2. `field_reader_raiz(&campo, tipo, 0)`.
3. `tipo->vtbl[+0x100](tipo, msg, &campo, stream)` — **encode** (par do decode).
4. Casos especiais de escrita: `18a2c0`, etc.

## vtable do TypeDescriptor
- `+0x100` = encode (msg→bits)
- `+0x108` = decode (bits→msg)  ← família já 0-dif na Fase 2/3

## BitStream (confirmado no disassembly)
`vtbl@0, buffer@8, limite_bits@0x10, pos_bits@0x18`. Bate com o nosso.

## Validação por captura (offline)
Detour em `msg_ler`: capturar ENTRADA = opcode + struct do BitStream (32B) +
buffer de bits (`limite_bits/8` bytes, apontado por `buffer@8`); SAÍDA = struct
`msg` resultante + `pos_bits` final do stream + retorno. No replay, reconstruir
o BitStream na arena (buffer local, `buffer@8`→`local_de_va`), chamar a nossa
`msg_ler` (que chama o decode original via vtable, exe mapeado em 0x140000000),
comparar msg + pos_bits + retorno.

## Dependências (lote de rede)
- ✓ GetMessageInfo (netmsg), attr 8c00c0, decode +0x108 (família)
- ▶ field_reader_init/raiz/bitpos_align8 (0x189920/189640/189c80)
- ▶ bit_read_byte/n (0x189d40/189ed0)
- motor msg_ler/msg_gravar

## Tamanho da struct msg (p/ captura)
`GetMessageInfo` devolve `tam` = tamanho da struct da mensagem; o motor grava em
`*(uint16_t*)msg` (msg[0]). Logo o detour captura `*(uint16_t*)msg` bytes de saída.

## Por que msg_ler NÃO valida offline por execução (24/12)
- O decode (`vtbl[+0x108]`) de alguns tipos é um **thunk de import** (ex. tipo do op 0x2 →
  `0x140c743a4`, salto via IAT). No exe mapeado à mão o IAT não é resolvido → crash ao chamar.
- A struct `msg` de saída precisa vir **construída** (ponteiros internos); zerada, o decode crasha.
- Logo, rodar a original (ou a nossa) offline sobre estado sintético é inviável (a *original* crasha).

### Métodos de validação possíveis para o motor
1. **Sequência de sub-chamadas (recomendado):** no jogo, hookar msg_ler + suas sub-funções
   (GetMessageInfo, field_reader_raiz, decode, bits_ler_blob, attr_ler) e gravar a ordem/args/retornos.
   No replay, rodar a nossa msg_ler com as folhas *stubadas* a partir do traço e exigir a MESMA
   sequência + mesmo retorno. Valida o orquestrador sem executar o decode nem construir a msg.
2. **Captura do estado construído:** capturar `out` inicial + todos os buffers que aponta (arena já
   suporta via `local_de_va`), restaurar e executar. Mais frágil (layout de msg desconhecido/profundo).
3. **Tradução-fiel revisada:** aceitar o motor como cópia fiel (revisado instrução a instrução do
   disassembly), já que todas as folhas estão 0-dif e o controle foi traduzido literalmente.

## Plano do método "sequência de sub-chamadas" (aprovado 24/12)
O motor agora chama suas folhas por injeção (`MotorFolhas`): produção usa as reais,
replay usa stubs. Três peças:

### 1. Formato SEQ (include/d3priv/trace_seq.hpp) — um registro por chamada de msg_ler
- Cabeçalho do registro: `opcode`, `pos_bits_ini`, `pos_bits_fim`, `ret_final`, `n_eventos`.
- Eventos em ordem (cada um: `tipo_ev` + campos):
  - `GMI` {tipo_va, tam, ret_gmi, nome_va}  (get_message_info)
  - `FRR` {tipo_va, extra_va}               (field_reader_raiz)
  - `DEC` {tipo_va, r, pos_bits_pos} + BLOB(out[0..tam]) pós-decode
  - `BLOB` {offset_out, n, pos_bits_depois, ret}   (bits_ler_blob no caso A/B)
  - `ATTR` {offset_out, pos_bits_depois, ret}      (attr_ler no opcode 0x50/0x51)
- `SeqReg` carrega `limite_bits` do stream (p/ reproduzir `bytes_livres` nos casos A/B).
Empacotado, little-endian, reaproveita o Writer (blobs).

### 2. Capturador SEQ na DLL (src/win)
Hooks: msg_ler (0x8a6aa0) + folhas fixas GetMessageInfo (0x8a6e00), field_reader_raiz
(0x189640), bits_ler_blob (0x189ed0), attr_ler (0x8c00c0) + o DECODE (dinâmico:
no detour de msg_ler, após get_message_info, ler decode_addr = `(*(void***)tipo)[0x108/8]`
e instalar hook nele uma vez por endereço).
TLS: `gravando`, `nivel`. msg_ler seta gravando e nivel=0; cada folha/decode grava um
evento só se `gravando && nivel==0`, e faz nivel++/-- em volta da original — assim o
INTERIOR do decode (nivel≥1) não polui. DEC grava também o snapshot de out (tam bytes).
Normaliza VAs do exe p/ base canônica (reusa norm() do trace_capture). Grava no Writer.

### 3. Replay SEQ (offline) — tools/
Roda `d3priv::msg_ler_com(stubs, opcode, out, 0, &stream)` onde os stubs consomem os
eventos em ordem: conferem tipo_ev+args, devolvem o retorno gravado; o stub do DECODE
copia o snapshot de out e seta stream.pos_bits = pos_bits_pos. Os stubs BLOB/ATTR setam
stream.pos_bits = pos_bits_depois e retornam o `ret` gravado. O replay seta stream.limite_bits
= SeqReg.limite_bits. No fim exige: todos os eventos consumidos, ret_final igual, pos_bits_fim
igual. 0 difs = motor validado. (ajuste 24/12: sem pos_bits/ret/limite o
replay real daria falso positivo nos casos A/B e opcodes 0x50/0x51.)

Depois: msg_gravar (8a6c60) no mesmo trilho (encode vtbl+0x100).

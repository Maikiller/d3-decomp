# Fase 3b — alvos da captura de rede com estado (A1, 24/12/2026)

Executor: equipe. Fonte de dados: `docs/F3B-alvos-rede.csv`.

Levantamento **offline** (NÃO precisou do jogo) para deixar a sessão de captura do mantenedor curta: quando ele logar e exercitar os estados, a DLL já sabe o que hookar.

## O que é o CSV
255 alvos, ordenados por prioridade (getters primeiro, depois handlers por confiança):
- **17 getters de estado `OnlineService`** — leem campo de `this` (party/social/guild/loja/conquistas/bnet). **Todos os 17 já portados** em `src/portable/online_svc.cpp`; faltam validar por captura.
- **238 handlers de recepção** (`recv_*`) — tratam uma mensagem de rede por opcode. Confiança: **122 forte, 32 média, 84 fraca** (`recv_aux_*`).

Colunas: `rva, va, nome, tipo_alvo, grupo_estado, assinatura_provavel, confianca, opcode, classe_msg, portado, obs`.

`grupo_estado` = atividade do jogo que exercita o alvo (trade, guild, grupo/party, amigos/social, loja/moeda, quest/rift, itens, mundo/cena, jogador/heroi, chat, conquistas…), derivado do nome/classe da mensagem. `generico/blob` (72) e `generico/controle` (40) são contêineres genéricos (GenericBlob/ANN/Int/SNO) que servem vários opcodes — menos específicos.

## Confirmação dos endereços (conferido no NOSSO exe, objdump + capstone)
Os endereços blizzless-extended **misturavam RVA/VA e não eram confiáveis**. Conferência no `D3_280_x64.exe` (SHA 753d5f79…), prólogo/forma batendo:
- `GetMessageInfo` (tabela opcode→tipo) VA **0x1408a6e00**: `xor eax,eax; dec ecx; mov [rdx],rax; mov [r8],eax; cmp ecx,0x22f; ja…` ✓ (opcodes 1..0x230).
- Dispatcher recv `FUN_1405b2d90` @0x1405b2ddc: `mov eax,[r12+4]; add eax,-2; cmp eax,0x22d; ja 0x1405ba5e1; cdqe; lea rsi,[jump-table 0x1405ba910]` ✓ (faixa 2..0x22f).
- Envio `0x1404a33d0`: `mov [rdx+4],ecx; mov rcx,rdx; mov [rdx],r8w; mov [rdx+2],r9b; jmp 0x1404e53a0` ✓.
- Amostras conferidas: handler op5 `0x140253970` (prólogo válido), getter `0x1402551a0` = `mov eax,[rcx+0x958]; ret` ✓.

Os RVAs por handler vêm da **jump-table lida do próprio exe** por capstone (`tools/f1_m3b_mensagens.py`), reconstruída a cada geração — confirmação por construção.

## Duas correções ao roadmap (estado real do working tree)
1. **Os "7 getters de OnlineService que faltam" (roadmap A1) já estão TODOS portados** em `online_svc.cpp`:
   `0x693640`→`os_groups_campo_688`, `0x7ee8a0`→`os_achievements_campo_d0`, `0x4a2b10`→`os_client_campo_164_eq0`,
   `0x56fe10`→`os_service_campo_c68`, `0x51e660`→`os_social_campo_b0_3dw_ne0`, `0x616100`→`os_party_ptr_a40`, `0x63a1c0`→`os_social_ptr_568`.
   Falta só a **validação por captura** (os ponteiros `ptr_*` são triviais: `lea rax,[rcx+off]; ret`).
2. **O motor de rede (serialização) já está 0-dif** (`docs/F3b-rede-motor.md`, 24/12): `msg_ler` (161.668 chamadas) e `msg_gravar` (2.074 chamadas) validados contra sessão real do mantenedor. A REDE-MOTOR está fechada — o próximo salto é o ESTADO (handlers + getters deste CSV), não o motor.

## Plano de captura B1 (ordem) — endossado pelo equipe (24/12)
A sessão de captura precisa do mantenedor (jogo rodando). Ordem por valor:
1. **Getters OnlineService (17)** — exercitar: abrir grupo, entrar em guild, lista de amigos, loja, conquistas. Pipeline já provado (obj_capture → replay_runner).
2. **Handlers forte (122)** — cada opcode recebido num cenário real, por grupo de estado. Mais valor primeiro: grupo/party (12), loja/moeda (9), quest/rift (9), itens (5), trade (1), guild (1), amigos (2); depois mundo/cena e jogador/herói.
3. **Por último:** `recv_aux_*` (fraca, 84) e `generico/blob` (72) — contêineres genéricos, menor valor por captura.

Regra dura: NÃO iniciar B1 sem o mantenedor presente e autorizando; nem logar no jogo nem mexer no PC dele por conta própria.

## Regeneração
```sh
python3 tools/f1_m3b_mensagens.py   # regenera work/m3b-*.csv (gitignored, intermediarios)
python3 tools/f3b_alvos_rede.py     # consolida docs/F3B-alvos-rede.csv
```

# Fase 1 / M3 — Registro de ações de UI (0x140035190)

23/12/2026. Partiu do doc do blizzless-extended (que citava "411 callbacks de UI"
em 0x140035190). Medido no nosso exe `D3_280_x64.exe` (SHA 753d5f79…).

## O que é
`FUN_140035190` (0x140035190–0x140043f69, 60.890 bytes) é a rotina que REGISTRA as ações de UI.
Faz **1.324** chamadas (não 411) a `register` = `0x14017da10`, cada uma com **um só argumento** (RCX = ponteiro
para a string do nome da ação). O id devolvido (EAX) é gravado numa global consecutiva.

Padrão: `LEA RCX,[nome]; CALL 0x14017da10; MOV dword[global_id],EAX`.

**Não passa ponteiro de função** (conferido: 0 LEA RDX/R8/R9 p/ .text nas 1.324). Logo esta tabela dá o
VOCABULÁRIO de ações de UI e nomeia 1.324 GLOBAIS de id — não nomeia funções direto. O callback por id fica noutro lugar.

## Resultado (work/m3-ui-actions.csv)
1.324 linhas: `indice,nome,descritor_str,global_id`. Todas com nome ASCII limpo e global de id.
Prefixos: UIBattlenet 495, UI 413, UIGameOptions 105, UISkillsPane 26, UITransmute 18, UIRift 11, …
Ex.: UI_ToggleGameMenu→0x1413e2d?, UI_ChatHelp, UIRift_*, UITransmute_*.

## Ganho para o mapa
- Nomeia 1.324 globais de dado (0x1413e2c68 + passo) como `UIACT_<nome>` → saem do "não sei" (dado, não função).
- `0x14017da10` = `UI_RegistrarAcao(nome)->id`. `FUN_140035190` = `UI_RegistrarTodasAsAcoes`.
- Próximo: id→handler (consumo das globais) e as tabelas opcode→classe (0x1408a6e00) e salto do dispatcher,
  que SIM nomeiam funções de tratamento de mensagem.

Método = hipótese confirmada por REA (nomes lidos do .rdata do próprio exe).

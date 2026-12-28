# Phase 1 / M3 — UI action registry (0x140035190)

23/12/2026. Started from the blizzless-extended doc (which cited "411 UI callbacks"
at 0x140035190). Measured on our exe `D3_280_x64.exe` (SHA 753d5f79…).

## What it is
`FUN_140035190` (0x140035190–0x140043f69, 60.890 bytes) is the routine that REGISTERS the UI actions.
It makes **1.324** calls (not 411) to `register` = `0x14017da10`, each with **a single argument** (RCX = pointer
to the action name string). The returned id (EAX) is stored in a consecutive global.

Pattern: `LEA RCX,[nome]; CALL 0x14017da10; MOV dword[global_id],EAX`.

**It does not pass a function pointer** (checked: 0 LEA RDX/R8/R9 to .text in the 1.324). So this table gives the
VOCABULARY of UI actions and names 1.324 id GLOBALS — it does not name functions directly. The callback per id is elsewhere.

## Result (work/m3-ui-actions.csv)
1.324 rows: `indice,nome,descritor_str,global_id`. All with a clean ASCII name and an id global.
Prefixes: UIBattlenet 495, UI 413, UIGameOptions 105, UISkillsPane 26, UITransmute 18, UIRift 11, …
E.g.: UI_ToggleGameMenu→0x1413e2d?, UI_ChatHelp, UIRift_*, UITransmute_*.

## Gain for the map
- Names 1.324 data globals (0x1413e2c68 + step) as `UIACT_<nome>` → they leave "unknown" (data, not function).
- `0x14017da10` = `UI_RegistrarAcao(nome)->id`. `FUN_140035190` = `UI_RegistrarTodasAsAcoes`.
- Next: id→handler (consumption of the globals) and the opcode→class (0x1408a6e00) and dispatcher jump tables,
  which DO name message handling functions.

Method = hypothesis confirmed by REA (names read from the exe's own .rdata).

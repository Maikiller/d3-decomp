# OnlineService:: getters escalares — leva 1 (frente rede-serviços)

## Feitos: 5
Todos confirmados na análise estática (pseudo-código + instruções).

| RVA (VA) | Função (`d3priv::`) | Offset | Largura | Original |
|---|---|---|---|---|
| 0x2551a0 (0x1402551a0) | os_party_campo_958 | 0x958 | 4 | MOV EAX,[RCX+0x958] |
| 0x573040 (0x140573040) | os_service_campo_438 | 0x438 | 4 | MOV EAX,[RCX+0x438] |
| 0x61fa60 (0x14061fa60) | os_party_campo_7f8 | 0x7f8 | 4 | MOV EAX,[RCX+0x7f8] |
| 0x693640 (0x140693640) | os_groups_campo_688 | 0x688 | 4 | MOV EAX,[RCX+0x688] |
| 0x7ee8a0 (0x1407ee8a0) | os_achievements_campo_d0 | 0xd0 | 1 | MOVZX EAX,byte [RCX+0xd0] |

## Pulados: escalares com cálculo (confirmados na ponte)
Regra do briefing: algo além de "lê e retorna" = pular. São triviais e podem entrar na próxima leva, se aprovado.

| VA | Classe | Pseudo-código |
|---|---|---|
| 0x1404a2b10 | ClientService | `*(int*)(this+0x164) == 0` (SETZ AL) |
| 0x14061ef40 | BnetParty | `*(qword*)(this+0x9e0) != 0` |
| 0x14061ef80 | BnetParty | `*(qword*)(this+0x9f8) != 0` |
| 0x14061fa50 | BnetParty | `*(qword*)(this+0xa08) != 0` |
| 0x1406201f0 | BnetParty | `*(qword*)(this+0xa00) != 0` |

Obs.: o CSV diz `int`; são `bool` (só AL). Os quatro de BnetParty fazem `XOR EAX,EAX` antes.
No 0x1404a2b10 os bits altos de RAX ficam indefinidos: comparar só 1 byte.

## Pulados: retornam ponteiro (para depois)
- 0x14056fe10 BnetService: qword [this+0xc68]
- 0x140616100 BnetParty: this+0xa40
- 0x14063a1c0 BnetSocial: this+0x568
- 0x1406b2fc0 BnetStore: this+0x2f0
- 0x140653a30 BnetGames: this+0x458 condicional a byte [this+0x4a0]
- 0x140616950 BnetParty: copia 12 bytes para `out` e o devolve
- 0x1407ee1e0 CachingAchievementsInterface: lookup em hashmap
- 0x1406b0eb0 BnetStore: busca em hashmap

## Pulados: não triviais (pelo CSV, não reconferidos na ponte)
- Compara argumento, não campo de this: 0x1405ede30
- Compara com global: 0x1405fe5f0, 0x140573180
- 2ª indireção ou cadeia: 0x1405fe5d0, 0x14061ef20, 0x14056fc40, 0x14061e9b0, 0x14062d6f0
- Chamada, comparação de Id, busca, laço ou hash: 0x14051e660, 0x14061fa70, 0x14061fa90, 0x14069d5f0,
  0x1406556a0, 0x140677430, 0x14061fd60, 0x14063a760, 0x14061fca0, 0x1405dd110, 0x1405eda00,
  0x14069d650, 0x14061ef90, 0x1405731d0, 0x14063a7a0, 0x140618a20, 0x1405dcaa0, 0x140658450

## Verificação
- `cmake -S . -B bld3b >/dev/null && cmake --build bld3b --target replay_runner`: compila.
- Traço sintético (fora do repo): correto = "0 diferencas (5 registros)", rc=0; com retorno alterado
  = 5 diferenças, rc=1. Isso testa só o encaixe dos adaptadores, **não** valida contra o jogo.

## Pendente
- Validação real depende do capturador de objetos. O blob do arg 0 (this) precisa cobrir offset+largura
  (mínimo 0x95c para o maior), senão o adaptador reporta "blob de this ausente ou curto".

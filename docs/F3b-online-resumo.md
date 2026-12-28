# Classificação das 222 candidatas pequenas `OnlineService::`

- **pura: 44**
- **estado: 106** (destas, 42 são destrutores deletantes)
- **incerta: 72**
- total: 222; falhas da ponte: 0

## Critério aplicado

- `estado`: mutação, alocação/liberação, callback, despacho de operação ou relógio.
- `incerta`: parece consulta, mas depende de vcall, temporário com possível alocação, global mutável/singleton ou callee não aberto. Não entra no trilho 3a sem análise extra.
- Classe baseada em leitura estática (assembly das 222; callees abertos só quando decidiam a classe). Nada foi validado em execução.
- `this_ignorado`: rcx não é lido (ou só é sobrescrito). Assinaturas com `?` são palpite.

## 15 puras mais simples

| endereço | bytes | classe C++ | assinatura | o que faz |
|---|---|---|---|---|
| 0x1402551a0 | 7 | BnetParty | `uint32 __fastcall(this*)` | getter: lê [this+0x958] |
| 0x140573040 | 7 | BnetService | `uint32 __fastcall(this*)` | getter: lê [this+0x438] |
| 0x14061fa60 | 7 | BnetParty | `uint32 __fastcall(this*)` | getter: lê [this+0x7f8] |
| 0x140693640 | 7 | BnetGroups | `uint32 __fastcall(this*)` | getter: lê [this+0x688] |
| 0x14056fe10 | 8 | BnetService | `void* __fastcall(this*)` | getter: lê qword [this+0xc68] |
| 0x140616100 | 8 | BnetParty | `void* __fastcall(this*)` | retorna endereço this+0xa40 |
| 0x14063a1c0 | 8 | BnetSocial | `void* __fastcall(this*)` | retorna endereço this+0x568 |
| 0x1406b2fc0 | 8 | BnetStore | `void* __fastcall(this*)` | retorna endereço this+0x2f0 |
| 0x1407ee8a0 | 8 | Achievements | `uint8 __fastcall(this*)` | getter: lê byte [this+0xd0] |
| 0x1405ede30 | 10 | BnetChat | `bool __fastcall(this_ignorado, const obj* rdx)` | compara [rdx+8]==2 |
| 0x1404a2b10 | 11 | ClientService | `bool __fastcall(this*)` | [this+0x164]==0 |
| 0x14061ef40 | 13 | BnetParty | `int __fastcall(this*)` | [this+0x9e0]!=NULL |
| 0x14061ef80 | 13 | BnetParty | `int __fastcall(this*)` | [this+0x9f8]!=NULL |
| 0x14061fa50 | 13 | BnetParty | `int __fastcall(this*)` | [this+0xa08]!=NULL |
| 0x1406201f0 | 13 | BnetParty | `int __fastcall(this*)` | [this+0xa00]!=NULL |

## Padrões recorrentes

- **42 destrutores deletantes** de 52–100 bytes, quase todos com o mesmo molde (`dtor(this); if (flags&1) delete(this,sizeof)` via 0x140175470). O `sizeof` de cada classe está no motivo do CSV — útil para os structs.
- **Thunks `JMP`** (5–15 bytes): os menores do CSV quase nunca são puros; a classe é a do alvo.
- **BnetParty**: 3 slots de ponteiro em `this+0x9f8/0xa00/0xa08` (mais `0x9e0`); vários getters/predicados sobre eles. IDs em `this+0x7dc` (16 bytes) e `this+0x7ec` (12 bytes).
- **Helpers puros reutilizáveis**: 0x1406e81b0 (igual 128 bits), 0x1406e81e0 (igual 96 bits), 0x1406e9e10 / 0x1406e9e30 (Id zerado), 0x1404a1170 (predicado sobre `obj+0x150`), 0x1404a0290 / 0x1404a01a0 (id com default), 0x1403e3d70 e 0x140214e90 (busca em hashmap/hashset), 0x140175420 (FNV).
- **Hash inline** com multiplicadores `0xff51afd7ed558ccd` / `0xc4ceb9fe1a85ec53` (finalizador do MurmurHash3 de 64 bits) em vários lookups.
- **Singleton** 0x1405db520 (`[0x141672fa0]+0x20`): quem passa por ele não valida só por ponteiro.
- Motivos das incertas por marcador: `vcall` 30, `temp+global` 11, `vcall+global` 5, `vcall+temp` 4, `temp+callee` 3, `callee` 2, `alloc?` 2, `global` 2, `temp` 2, `callee+temp` 2, `callback` 1, `global+vcall indireta` 1, `alloc temp` 1, `relógio` 1, `alloc temp+vcall` 1, `vcall+relógio` 1, `temp+alloc` 1, `alloc` 1, `callee+global` 1.

## Riscos para o trilho 3a

- Globais 0x14107a158, 0x14107a14c (ids default) e 0x1416f2ac8 foram tratados como constantes; há muitas xrefs e não conferi se alguma escreve. Confirmar antes de validar offline.
- Puras com hashmap/ponteiros encadeados exigem snapshot do grafo de objetos, não só dos bytes de `this`.
- 0x1407ee1e0 faz assert fatal se a chave não existe: validar só com chaves presentes.
- 0x1405dd110 usa o stack cookie global (0x141415000) e tem rcx ignorado; a saída é determinística.

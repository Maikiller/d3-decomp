# Piloto Fase 2: escopo da leitura de arquivos (D3 2.8.0 x64)

Só análise, nada decompilado para o fonte. Ferramenta: análise estática (Ghidra 12.1.4, sha256 `753d5f79…`).
**[PROVA]** = lido no pseudo-código, bytes ou strings pelo REA. **[SUPOSIÇÃO]** = inferência minha.

## Resumo

- O leitor de arquivo é **reflexivo**: a struct vem pronta no blob e o descritor de tipos só converte `SerializeData {offset,size}` em ponteiros (slot de vtable `+0xf0`). Não há um `Parse<Formato>` por formato.
- O código mais "puro" do grupo `dados-serializacao` (decodificador bit-packed, "outside of MinMax bounds") é de **rede, não de arquivo**.
- Lote 1 proposto: **26 funções** (20 puras, 6 não) do fixup. Só **cerca de 11 têm lógica de verdade**; as demais são getters e predicados de 3 a 22 bytes. O alvo de "20–40 puras com substância" não existe no caminho de arquivo.

## Entradas achadas

| # | Função | O que faz | Classe |
|---|---|---|---|
| E1 | `0x1406feae0` | Carga de asset: pega o descritor pelo id do grupo (`0x1408c70f0`), copia a struct do arquivo (`0x1406ded30`) e chama `+0xf0` | [PROVA]. Estática (E/S) |
| E2 | `0x1406fec70` | Variante em memória: monta `ctx={0, base, size, cb, lista}` e chama `+0xf0` | [PROVA] |
| E3 | `0x1406fa2c0` | `+0xf0` de struct: percorre os campos e recursa | [PROVA] |
| E4 | `0x14071c550`, `0x140782200`, `0x1407d6510` | Loaders de `LevelAreaServerData`, `GlobalServerData`, `WorldServerData` (nomes lidos no descritor). Chamam E1 e depois abrem um `.svr` (`0x1406fed40`) | [PROVA]. Estáticas |
| E5 | `0x1406f7e30` (slot `+0x108`) e `0x1408a6200` | Decodificador de bits. `0x1408a6200` usa `XDecoder` e loga "incoming network packet" | [PROVA]. **Rede** |

Outros chamadores diretos de E1: `0x1401b3440`, `0x1401b7920`, `0x140567860` (pós-carga específica). [PROVA]

`.gam`: não há essa string no exe (busca `\.gam`). "GameBalance" existe como nome de grupo. Que as tabelas `.gam` passem por E1 é **[SUPOSIÇÃO]**: não rastreei o loader de GameBalance. `ReadSerializedData<T>(recordSize)`, citado na memória, é do servidor C# (porta blizzless), não deste exe. [SUPOSIÇÃO]

## Vtable dos TypeDescriptor (51 classes, 40 slots, 501 funções distintas, 492 em `dados-serializacao`)

| slot | papel | evidência |
|---|---|---|
| `+0x10` | tamanho do tipo | [PROVA] constantes |
| `+0x60` / `+0x68` | "precisa do passo X?" (`+0x68` guarda o fixup) | [PROVA] |
| `+0x78` | calcula flags do tipo (`0x140188e10`) | [PROVA] |
| `+0xf0` | **fixup de carga** (offset→ponteiro) | [PROVA] |
| `+0xf8` | liberar | [PROVA] no array variável |
| `+0xe8`, `+0xd0` | escrever a struct num buffer (gravação/cook) | [SUPOSIÇÃO], lido no pseudo-código |
| `+0x100` / `+0x108` / `+0x110` | codificar bits / decodificar bits / preencher aleatório | [PROVA] |
| `+0x90`, `+0x98`, `+0xa0`, `+0xa8`, `+0xb8`–`+0xe0` | percursos, texto, cópia, init | [SUPOSIÇÃO] parcial; não classificados um a um |

## Subárvore do fixup

```
0x1406feae0 (E/S) ─ 0x1406ded30 (lê) ─ +0xf0 do tipo raiz
 0x1406fa2c0 struct ─┬ 0x1406fa3d0 array fixo ─ +0xf0 elemento
                     ├ 0x1406fa490 opcional   ─ +0xf0 elemento
                     ├ 0x1406fa4f0 array variável/cstring ─ 0x140733a40 ─ (memcpy | aloca | lê)
                     ├ 0x1406fa7e0 variante
                     ├ 0x1407315a0 fórmula ─ 0x1408cdfd0 (bytecode BBE)
                     ├ 0x1407331d0 string+fórmula ─ 0x1407339c0
                     ├ 0x1407329d0 tagmap (hash, aloca)
                     └ 0x140113190 nada (40 tipos)
```

As chamadas são **virtuais**. `work/chamadas.tsv` e `procedure_callers` não as mostram (`0x1406fa2c0` tem 0 chamadores diretos). A árvore foi montada pela vtable RTTI.

## Pura × estática (o que foi lido e classificado)

| Conjunto | Puras | Estáticas/condicionais |
|---|---|---|
| Lote 1 (26 linhas) | 20 | 6: `6fa2c0`, `6fa4f0`, `733a40`, `181d80`, `185200`, `181c10` |
| Fixup deixado para depois | 0 | `07315a0`, `07331d0`, `07329d0`, `188e10` |
| Carga e loaders (E1, E2, E4) | 0 | 5 |

"Pura" vale para o **corpo** da função. `6fa3d0`, `6fa490` e `6fa7e0` fazem chamadas virtuais que podem chegar às condicionais.
Os 867 do grupo **não** foram classificados um a um.

As 6 não puras ficam **determinísticas** se o runner fixar: `ctx+0x00=0` (zero-copy), `ctx+0x20=0` (sem hash), `0x14146f1c8/1cc/dce0=0` e flags dos descritores já calculadas. Com isso `0x140733a40` é só `return base+offset`, sem checar limites. [PROVA]

## Por que este lote é coeso e conferível

- É um caminho completo: blob + descritor → struct com ponteiros, para struct, array fixo, array variável, cstring, opcional, variante e escalares.
- Conferência: copiar o blob em duas arenas **no mesmo endereço base** (os ponteiros gravados são absolutos), rodar original × nossa e comparar byte a byte.
- Dependências: fechadas, exceto CRT e os ramos que a configuração acima não executa (alocação, E/S, hash) e `0x140188e10` (fica original).

### Riscos para o runner (decidir antes de decompilar)

1. **Descritores são montados em runtime.** Na imagem, a tabela de campos (`desc+0x18`) é zero; inicializadores como `0x14005af40` a preenchem. [PROVA] O runner precisa **(a)** rodar esses inicializadores, ou **(b)** fabricar descritores sintéticos apontando para as vtables originais (`0x140fce978` etc.). Recomendo (b): campos `0x08` tipo, `0x10` offset, `0x30` flags, `0x38` elemento, `0x44` contagem, `0x40` posição do SerializeData, `0x60/0x78` variante. Que (b) baste é [SUPOSIÇÃO].
2. **Funções de 3 e 6 bytes** não aceitam `jmp` de 5 bytes com folga e são compartilhadas entre classes (ICF). Na DLL, manter as originais; a troca real são as ~11 com lógica.
3. **Hooks:** a armadilha conhecida de registradores voláteis (otimização entre funções) vale aqui; usar thunk ASM.
4. Os tamanhos em `lote1.csv` vêm do `procedure_info` do REA.

## Alternativa (se o objetivo for exercitar o molde, não "arquivo")

O decodificador de bits é mais puro e substancial: `0x140189ca0` (lê N bits), `0x140189d40`, `0x140189c80`, `0x140189bc0` (half→float), `0x140189db0` (string), `0x140188b80` (int com MinMax), `0x1401889a0` (float) e a família do slot `+0x108` (28 funções distintas). Entrada e saída são bytes→struct.
Ressalvas: é **protocolo de rede**; `189ca0`/`189d40` têm refill virtual no stream; há log via `0x140170df0` no erro. **Trocar o alvo do piloto é decisão do orquestrador/mantenedor**; não montei `lote1.csv` para ele.

## Lotes seguintes

- **L2:** fórmula, string+fórmula e tagmap (`07315a0`, `0x1408cdfd0`, `07331d0`, `0x1407339c0`, `07329d0`) e o cálculo de flags (`0x140188e10` + slots `+0x128`/`+0x138`).
- **L3:** carga completa (`6feae0`, `6fec70`, `6ded30`) e pós-cargas/loaders `.svr`. Precisa do jogo.
- **L4:** decodificador/codificador de bits (rede).
- **L5:** `arquivos-patch` (118). Só olhei os nomes no CSV (V2Patch, LegacyPatch, PatchOnDemand, Version::*): parecem atualização/instalação [SUPOSIÇÃO]. Os leitores `tact*`/CASC vistos no RTTI são biblioteca.

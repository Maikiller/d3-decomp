# Trilha CATÁLOGO: funções-folha a partir de alvos de referência

**Resultado: 472 candidatos, 472 aceitos, 0 rejeitados.** O catálogo passa de 59.680 para **60.152** funções.

Binário `D3_280_x64.exe` (sha256 `753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4`),
`.text` lido pela análise estática e desmontado localmente com capstone 5.0.7.

## Candidatos

| fonte | endereços | fora do catálogo |
|---|---|---|
| `func-em-tabela.txt` | 19.953 | 0 |
| `func-em-tabela-rva.txt` | 7.459 | 0 |
| nomeia-tab (`f1-ref-func-nomeadas-tab.csv`) | 3.523 distintos | **472** |

Todos os candidatos vêm do nomeia-tab. As outras duas listas já estavam inteiras no catálogo.

## Regra de aceite (`leaf.py`)

1. Antes do alvo: `CC`, `C3`, `nop` de alinhamento, ou (alvo alinhado em 16 / `jmp` imediato) um `jmp` que termina a função anterior.
2. Fora das faixas `R` do catálogo.
3. Fluxo seguido a partir do alvo: tudo desmonta, todo caminho termina em `ret`/`jmp`/`int3`, sem invadir a função
   seguinte do catálogo, sem sobreposição com outra folha aceita.

## Números (prova: leitura do binário)

| item | valor |
|---|---|
| precedidos por `CC` | 344 |
| precedidos por `C3` | 115 |
| precedidos por `jmp rel32` (`E9`) | 12 |
| precedidos por `jmp [rip+d]` (`48 FF 25`) | 1 (`0x1400464b0`) |
| alinhados em 16 | 471 |
| último byte do corpo: `jmp` / `ret` (maior endereço) | 275 / 197 |
| tamanho mín / mediana / máx | 8 / 19 / 451 bytes |
| total de bytes | 13.223 |
| com `call` / que mexem em `rsp` ou fazem `push` | 0 / 0 (folhas de fato) |
| corpos com lacuna | 0 |
| **aceitos entre as 4.163 órfãs** | **0** |

O zero nas órfãs é esperado: `sem-chamador.txt` só tem funções que já estão no catálogo (0 das 21.747 fora dele).
Estas 472 são funções novas, então não reduzem o número de órfãs.

`0x1400464b0` foi rejeitado na 1ª execução, porque a regra não previa `jmp` indireto antes do alvo.
Acrescentei o caso, já que o alvo é alinhado em 16 e o `jmp` encerra a função anterior.

## Prova: bytes antes do alvo e primeiras instruções

```
0x14002c490  antes: cc cc cc cc cc cc
  48 8d 0d 81 9e 43 01            lea rcx, [rip+0x1439e81]
  e9 14 96 0f 00                  jmp 0x140125ab0                 fim 0x14002c49c
0x14002c2f0  antes: 28 e9 84 4e c4 00   (jmp rel32 da função anterior)
  48 8d 0d 19 cc f8 00            lea rcx, [rip+0xf8cc19]
  e9 78 4e c4 00                  jmp 0x140c71174                 fim 0x14002c2fc
0x1400464b0  antes: ff 25 f8 c1 f7 00   (jmp indireto da função anterior)
  48 8d 0d b9 0c 45 01            lea rcx, [rip+0x1450cb9]
  e9 34 e3 1a 00                  jmp 0x1401f47f0                 fim 0x1400464bc
0x140046790  antes: 05 ad 80 5e 01 c3
  48 8b 0d 29 82 3a 01            mov rcx, [rip+0x13a8229]
  48 c7 c0 ff ff ff ff            mov rax, -1
  66 90                           nop
  48 ff c0                        inc rax
  80 3c 01 00                     cmp byte ptr [rcx+rax], 0
  75 f7                           jne 0x1400467a0                 fim 0x1400467b0
0x140fc0980  antes: e9 61 52 1b ff c3
  48 b8 00 00 00 00 00 00 00 80   movabs rax, 0x8000000000000000
  48 85 05 8f 6e 46 00            test [rip+0x466e8f], rax
  75 0c                           jne 0x140fc099f
  48 8b 0d 76 6e 46 00            mov rcx, [rip+0x466e76]
  e9 41 52 1b ff                  jmp (cauda)
  c3                              ret                             fim 0x140fc09a0
```

Conferência no Ghidra (`inspect_native_instruction` e `resolve_containing_procedure`), em `0x14002c490`,
`0x140046790`, `0x1400464b0` e `0x140fc0980`: a primeira instrução decodifica igual e não há procedimento no endereço.
É uma amostra de 4, não dos 472.

## Saídas

- `leaf-novas.txt`: 472 linhas `inicio fim` (fim exclusivo).
- `ghidra-v2.txt`: catálogo antigo com as 472 `F`/`R` inseridas em ordem. Nenhuma linha antiga se perdeu (o script confere).
- `leaf.py`: reproduz tudo com `python3 -I work/cat/leaf.py`.

## Limites (suposição x prova)

- **Suposição:** o "fim" vem do fluxo estático; não há `.pdata` para confirmá-lo.
- **Sem arestas:** não gerei linhas `C`/`J` para as funções novas.
- **Fora do escopo, não adicionados:** seis destinos de `jmp` de cauda dessas folhas também não estão no catálogo:
  `0x140125ab0`, `0x14012f8a0`, `0x1404f9c40`, `0x1404fe4d0`, `0x140a86bd0`, `0x140ad1810`.
  Nenhum cai em faixa `R`. São candidatos para uma próxima rodada; não os validei.
- `func-em-tabela-abs.txt` não estava nas entradas do briefing; conferi que também não tem endereço fora do catálogo.

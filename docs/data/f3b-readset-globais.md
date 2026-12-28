# F3b — Read-set de globais dos handlers capturados

Globais que cada handler **LÊ** para decidir/computar (além da msg), extraídos do
disasm do exe (`D3_280_x64.exe`), seguindo 1–2 níveis de subcall. Insumo para o
**fecho de ponteiros da captura** (equipe): adicionar esses globais como RAÍZES faz o
PRÉ conter o read-set → handlers stateful viram replayáveis.

Dados em `f3b-readset-globais.csv`. Colunas: `opcode, global_va, tipo, profundidade, instr, obs`.

## Como foi extraído
- `objdump -d -M intel` sobre o exe mapeado em 0x140000000.
- Limites de função exatos via `.pdata` (tabela de exceções x64) — evita vazar para funções adjacentes.
- A partir da entrada do handler, segue `call` (sempre) e `jmp` para início de função (tailcall), profundidade ≤ 2, orçamento 40 funções.
- Registra leituras RIP-relative (`mov reg,[rip]`, `test/cmp [rip]`, `movss/movups [rip]`, `lea`), resolvendo o VA absoluto.
- **Só `.data` (gravável)** entra aqui — são candidatos a raiz de estado. Constantes de `.rdata` (floats, strings, tabelas RO) foram excluídas (não mudam, não precisam ser raiz).
- Script: `scratchpad/readset2.py`.

## Tipos
- `ptr`  — carga de QWORD de `.data` = ponteiro para objeto. **Raiz principal**: o fecho deve seguir o deref (o objeto e seus campos são o read-set real).
- `flag` — `test/cmp/and/or` sobre o global = bit/valor de decisão (branch). Incluir a região no snapshot.
- `dado` — carga pequena/vetor direto de `.data` = estado escalar/vetor lido direto. Incluir a região.

## Leitura (singletons-raiz)
Dois singletons dominam o read-set:
- **`0x1416f5250`** — lido por op50, op159, op211, op151. Manager "global/mundo" (op50 chega ao container em `[+0xa20]`; o lookup acha a entidade alvo).
- **`0x141707b10`** — por trás do getter `0x14073f020` (op210, op55; também aparece no op50). Manager de herói/jogador keyado por id da msg.

Outros ptr a seguir: `0x1417657d0` (op50, prof.2), `0x141475b90` (op50), `0x141415000`/`0x141672fa0`/`0x14152db90` (op151).

## Branch do op50 (o caso que não era replayável)
A escrita condicional do op50 (+0xe4=4 vs +0xd4=u16) depende da **flag `0x1416f5280`**
(`test DWORD [0x1416f5280], 0x40000000`, prof.2) e de campos da entidade achada no
container `0x1416f5250`. Com esses dois no PRÉ (flag + objeto do container), o reimpl
passa a ter os inputs do branch → op50 vira determinístico/replayável.

## Caveats
- Profundidade ≤ 2: estado lido mais fundo (ex. dentro das subfunções de float do op50) não está listado; subir a profundidade se faltar input.
- O read-set "real" do op50 é a **entidade** achada pelo lookup no container — não é um global fixo, é alcançada dinamicamente a partir de `0x1416f5250`. Por isso a solução é o fecho seguir ponteiros a partir dessas raízes, não listar endereços fixos.
- op23/op474 caem no **case default** (0x1405ba5e1 = stub de log) — não são handlers reais; ficaram fora.

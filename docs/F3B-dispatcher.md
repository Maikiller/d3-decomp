# F3B — Dispatcher de recv e ponto de captura-em-lote (24/12/2026)

Autor: equipe . Confirmado por objdump no nosso `D3_280_x64.exe`. Fundamenta a DLL de captura dos handlers.

## Mecânica do dispatch (confirmada byte-a-byte)
No corpo do dispatcher de recv, a seleção do handler é uma jump-table MSVC x64:

```
1405b2de4  cmp eax,0x22d                      ; opcode em eax; > 0x22d (557) -> default
1405b2de9  ja  0x1405ba5e1
1405b2def  cdqe                               ; rax = opcode
1405b2df1  lea rsi,[0x140000000]              ; base da imagem
1405b2df8  mov ecx,[rsi+rax*4+0x5ba910]       ; RVA (DWORD) do handler na tabela
1405b2dff  add rcx,rsi                        ; rcx = base + RVA = VA do handler
1405b2e02  mov r13d,1
1405b2e08  jmp rcx                            ; TAIL-CALL pro handler
```

- **Tabela opcode->handler**: VA `0x1405ba910`, `0x22e` (558) entradas, cada uma DWORD = RVA relativo a `0x140000000`. É a FONTE DA VERDADE do mapeamento (melhor que o relatório blizzless, que misturava RVA/VA).
- Opcodes sem handler apontam pro default `0x1405ba5e1`. RVAs distintos != default = nº de handlers reais (bate com ~175 únicos da triagem).
- Primeiras entradas conferidas: op0=0x1405b2e7e, op2=0x1405b99e3, op3=0x1405b9a02, op4=0x1405b9a26...

## Ponto de captura-em-lote (CORRIGIDO — hook no prólogo de F2, não no jmp)
O dispatch vive em DUAS funções: F1 `0x1405b2940`–`0x5b2d89` (prep) e **F2 (a função do dispatcher) começa em `0x1405b2d90`**, contém o `jmp` da jump-table em `0x5b2ddc`/`0x5b2e08` e todos os cases até `~0x5ba900`.

F2 tem prólogo MSVC padrão, hookável como qualquer função (igual ao `msg_ler` que o `seq_capture` já hooka):
```
1405b2d90  mov rax,rsp                 ; prólogo (sem branch nos 1os bytes -> MinHook ok)
1405b2d93  mov [rax+0x10],rbx ...      ; salva não-voláteis
1405b2daf  sub rsp,0x3e0               ; frame + stack cookie
...
1405b2dcf  mov r12,rcx                 ; r12 = rcx = MSG decodificada
1405b2ddc  mov eax,[r12+0x4]           ; opcode = [msg+4]
```

**Convenção de entrada de F2**: `rcx` = ponteiro da msg decodificada; **opcode em `[rcx+4]`** (mesmo layout que o `seq_capture` do `msg_ler`). F2 roda o case + o handler e retorna — é CALL normal, então um hook de prólogo vê entrada E retorno (pré/pós natural), SEM precisar converter jmp→call.

**Portanto: um único hook no prólogo de F2 (`0x1405b2d90`) captura TODOS os opcodes.** O detour lê opcode de `[rcx+4]`, tira snapshot pré da msg, chama a original (roda case+handler), captura `ret_final`/efeito pós, grava um registro por dispatch. É o espelho exato do `msgler_seq_detour` (src/win/seq_capture.cpp), trocando o alvo por F2 — reusa hook_engine, thunk, report, gatilho.

(O hook no `jmp rcx` interno `0x5b2e08` foi descartado: é tail-jmp de 2 bytes no meio da função, inviável de instrumentar sem sobrescrever o case vizinho.)

## O que falta pra fechar a DLL
- **Contrato**: o FORMATO do traço (args + subcalls + efeito) vem do equipe em `docs/F3B-traco-formato.md` (Fase 2). A mecânica de interceptação acima independe dele; só o encoding do que se grava espera o contrato.
- Reusar do pipeline de getters: gatilho pós-login (não travar handshake), `copia_segura` (VirtualQuery), flush periódico (o traço dos getters truncou sem flush -> evitar).
- Captura-em-lote arma o hook único; filtra por lista de opcodes de interesse (da triagem) pra traço menor por sessão.

## Estrutura real dos cases (refinamento 24/12 — corrige a leitura de "326 handlers")
A tabela aponta pra **355 cases ativos** (não-default), NÃO pra handlers. Cada case é um bloco no corpo do dispatcher que lê os campos da msg de `[r12+off]` (r12 = msg desserializada) e, no fim, `jmp 0x1405ba655` (epílogo comum). A forma do case é **heterogênea**:
- **109 cases = trampolim simples**: 1 único `call` externo = o handler real (ex. op2 0x1405b99e3 → `call 0x140253e30`). Aí "opcode→handler" é limpo.
- **232 cases = lógica inline**: 2..54 `call`s (helpers de desserialização/validação + o trabalho). Nesses o "handler" está inline no próprio case; não há um call único que seja "o handler".

Por isso NÃO existe um número único limpo de "handlers": 175 (nomes do blizzless) / 341 cases-com-call / 158 (1º call/case) / 542 (todos os calls) medem coisas diferentes. **O número estável e sem ambiguidade é 355 OPCODES ATIVOS.**

### Recomendação de arquitetura (pro replay do equipe)
Validar no nível do **OPCODE** (case + subchamadas), não tentar isolar "handler vs helper":
- O hook único em `0x1405b2e08` já captura por opcode (rax). A unidade natural é o case inteiro.
- O replay reproduz o case dado r12 (a msg) + subcalls stubadas, e compara o efeito. Cobre os 355 sem classificar call interno.
- Os 175 com nome (blizzless) são os opcodes documentados; os ~180 restantes são válidos mas anônimos — nomear é opcional.
- Material entregue: `docs/data/f3b-opcode-handler-real.csv` (opcode, 1º call externo, n_calls/case) — útil pros 109 trampolins simples; pros 232 inline, a unidade é o case.

## Estado
Análise pronta e independente do formato. Próximo passo meu: esqueleto do detour (hook no 0x1405b2e08, tail-call->call+captura) assim que o equipe fixar o formato. Até lá, captura-plano + esta análise cobrem minha frente.

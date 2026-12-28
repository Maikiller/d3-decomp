# Fase 3b — §Efeito: captura dinâmica de escritas (v2)

Objetivo: validar byte-a-byte o EFEITO de cada handler de rede (o que o case do
dispatcher F2 escreve na memória do jogo), não só a mensagem de entrada. Sem isso,
o traço estável (v1) só prova entrada+retorno; os ~232 handlers "complexo" (que mutam
estado) não dá pra validar.

## Por que NÃO page-guard / write-watch
- `GetWriteWatch` só funciona em memória alocada com `MEM_WRITE_WATCH` — o heap do jogo não é.
- Page-guard (`PAGE_GUARD`) + VEH sobre o heap vivo é intrusivo: faltas por página em
  toda a sessão, risco de performance, corrida com outras threads e possível gatilho de
  verificação de integridade. O PC é a máquina de trabalho do mantenedor → risco inaceitável.

## Mecanismo adotado: fecho de ponteiros, SÓ-LEITURA
Por amostra (até `efeito_k=16` por opcode), em volta da chamada original do handler:

1. **Raízes**: a msg (`rcx`, `msg_tam`) e os ~10 singletons conhecidos (globais que
   guardam ponteiro de estado — `singleton_va` da triagem).
2. **Fecho (BFS, profundidade 3)**: varre as regiões por valores de 8 bytes que pareçam
   ponteiro para memória COMMIT gravável (`VirtualQuery`), e segue até um teto
   (`≤48 regiões`, `≤48 KB` por amostra, janela `0x100`/objeto, `0x200`/singleton).
3. **PRÉ**: fotografa cada região (via `copia_segura` — nunca deref cru).
4. Roda a **original** (o handler escreve no que quiser).
5. **PÓS**: refotografa as MESMAS regiões; `diff` revela as alteradas.
6. Emite `Snap{base_ptr, len, pré, pós}` só das regiões que mudaram.

Garantia de segurança: **nada é escrito/protegido na memória do jogo** — só `VirtualQuery`
e cópias de leitura. Não dá pra corromper estado nem derrubar o jogo; o pior caso (ler
endereço inválido) é barrado por `copia_segura`/`VirtualQuery`.

## Ruído de outras threads
O jogo é multithread: durante a janela da original, outra thread pode escrever numa
região do fecho → `Snap` espúrio. Mitigação no replay: com `efeito_k` amostras por opcode,
vota-se os bytes que mudam em TODAS as amostras (efeito determinístico do handler) vs os
que mudam só em algumas (ruído). Por isso `efeito_k` importa além do custo.

## Cobertura e limites
- Cobre qualquer handler cujo efeito seja alcançável da msg/singletons em ≤3 saltos — a
  maioria dos recv (objeto derivado de id na msg, ou singleton conhecido).
- Falso-negativo: escrita em objeto fora do fecho (não alcançável) → `Snap` não aparece.
  Medível pelos cross-checks de alvo conhecido (ver abaixo); se faltar, aumenta a
  profundidade/raízes ou adiciona o alvo estático do opcode.
- `Evento` (sub-chamadas do case) fica para v2.1 (hook do `handler_real` dos trampolins,
  grava args[4]+ret) — complementa o Snap para handlers return-only.

## Cross-check de corretude (prova o fecho)
4 opcodes têm alvo de escrita conhecido estaticamente (triagem). O `Snap` do fecho TEM de
conter esse alvo:
- op 159 `recv_EndOfTickMessage` → singleton `0x1401c96b0`, escreve `+0x120` (4B)
- op 211 `recv_WorldStatusMessage` → singleton `0x140778500`, escreve `+0x40` (4B)
- op 210 `recv_KillCountMessage` → singleton `0x14073f020`, escreve `+0x60/+0x64/+0x68`
- op 256 `recv_TimedEventStartedMessage` → singleton `0x140172fc0`, várias

Se o diff do fecho bate com esses offsets, o mecanismo está provado; o reimpl de cada um
(lado replay) então valida pós-original vs pós-nosso byte-a-byte.

## Limitação descoberta (op50, 25/12) — read-set, não só write-set
A captura de EFEITO (write-set) sozinha NÃO basta para validar handler complexo. Caso op50:
- Efeito data-dependent: 12/15 amostras escrevem `+0xe4=4`; 3/15 escrevem u16 em `+0xd4`
  (valor variável), sem tocar `+0xe4`. ≥2 caminhos dependentes de dado.
- O branch e os valores dependem de estado que o traço NÃO contém: flags lidas (ex.
  `test [rax+0x2c],0x400000`, `test [0x1416f5280],0x40000000`), resultado de lookup em
  container, entradas de subcalls de float. Esse é o **read-set** do handler.
- Logo, não dá pra derivar o PÓS a partir de (msg + pré do write-set) sozinho: reproduzir
  exigiria modelar esse estado — vira reescrever a mecânica, não um reimpl verificável.

Consequência: um reimpl DETERMINÍSTICO só é validável se a captura fotografar os INPUTS
que o handler leu. Só os setters FLAT (leem apenas a msg) são validáveis com o write-set
atual — e esses quase não disparam em gameplay. Para os complexos, duas saídas:
  (a) capturar o READ-SET (instrumentar as leituras do handler — record/replay de memória),
      pesado e intrusivo (decidir com o mantenedor, toca o PC vivo); ou
  (b) decode manual completo da mecânica, handler a handler (decomp real, grande).
Decisão de rumo é do mantenedor. A ferramenta de captura+replay está provada; o gargalo é a
natureza stateful dos handlers de gameplay.

## Formato (contrato)
`include/d3priv/trace_hdlr.hpp`, cabeçalho `versao=2`, `efeito_k=16`. Por registro:
`HdlrReg` → `msg_tam` bytes (pré da msg) → `n_eventos×Evento(48B)` →
`n_snaps×(SnapCab 16B + len pré + len pós)`. O traço v2 grava SÓ as amostras (compacto).

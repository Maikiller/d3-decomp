# F3b — Formato do traço de captura de opcode (contrato captura ↔ replay)

Contrato entre a **captura no jogo** (version.dll/gatilho, lado equipe) e o **replay/validação
offline** (tools/*_runner, lado equipe). A captura grava EXATAMENTE neste layout; o replay lê,
alimenta a nossa reimpl e compara. Little-endian, empacotado.

## Decisões de arquitetura que o formato assume
- **Unidade = OPCODE (o CASE inteiro)**, não "handler vs helper" (ref. docs/F3B-dispatcher.md):
  355 opcodes ativos; 109 cases são trampolim p/ um handler standalone, 232 têm lógica inline.
  Validar no nível do opcode cobre os dois sem classificar call interno.
- **Ponto de captura único:** hook no **prólogo da função do dispatcher F2 = `0x1405b2d90`**
  (prólogo MSVC padrão; ref. docs/F3B-dispatcher.md, seção corrigida em a011761). F2 é chamada
  normal e RETORNA, então um hook de prólogo vê entrada E retorno (pré/pós natural), SEM truque
  jmp→call. Espelha o `msgler_seq_detour`, trocando o alvo por F2. Na entrada: `rcx`=ponteiro da
  msg decodificada, **opcode em `[rcx+4]`** (mesmo layout que o seq_capture já conhece). Um
  registro por dispatch (por opcode).
- **Validação por SEQUÊNCIA DE SUBCHAMADAS** (estende o trilho do msg_ler): a reimpl é validada se,
  dados a mesma msg de entrada e os mesmos retornos de folha gravados, ela reproduz a MESMA
  sequência de subcalls com os MESMOS args, MAIS o mesmo efeito de escrita direta (ver §Efeito).

## Atalho offline (NÃO usa este traço)
Os opcodes cujo case é trampolim p/ um **handler standalone** (função com prólogo próprio,
chamável) podem ser validados por **diferencial offline puro** — mmap do exe, stub do get_singleton,
chamar o original via ms_abi, comparar com a reimpl (ver tools/handlers_runner.cpp, Fase 1). Esses
NÃO precisam de captura no jogo. A captura/este formato focam os **cases inline** e handlers que
ramificam no valor de retorno de folha (precisam dos retornos gravados).

## Cabeçalho (uma vez, no início do arquivo)
```
char       magic[8];      // "D3HDLR\0\0"
uint32     versao;        // 1
uint32     _reservado;
uint8      sha_exe[32];   // SHA-256 do exe capturado (replay confere se != 0)
uint64     base_imagem;   // 0x140000000 (normalização de VAs)
uint32     janela_snap;   // tamanho fixo (bytes) de cada janela de snapshot de objeto
uint32     _reservado2;
```

## Registro (um por opcode disparado)
Capturado no prólogo de F2 (`0x1405b2d90`): `rcx` = ponteiro da msg; opcode lido de `[rcx+4]`.
```
uint32     opcode;        // de [rcx+4]
uint32     _reservado;
uint64     msg_ptr;       // rcx na entrada = ponteiro da msg (p/ normalizar escritas em [msg_ptr+off])
uint32     msg_tam;       // bytes do snapshot PRÉ da msg que seguem
uint32     n_eventos;     // subcalls externas do case, em ordem
uint32     n_snaps;       // objetos com snapshot pré/pós (ver §Efeito)
int32      ret_final;     // retorno de F2 (eax) no retorno do hook
// seguem, nesta ordem:
//   msg_tam bytes      — snapshot PRÉ da msg (de msg_ptr)
//   n_eventos eventos  — struct Evento
//   n_snaps snaps      — struct Snap
```
(Sem `handler_va`: com o hook em F2, o alvo é fixo; a identidade do case é o `opcode`.)

### Evento (uma subchamada externa do case)
```
uint64     alvo_va;       // VA normalizada do alvo do call
uint64     args[4];       // rcx, rdx, r8, r9 no momento do call
uint64     ret;           // rax no retorno (p/ get_singleton = ponteiro do objeto)
```

## §Efeito — snapshots pré/pós (v1 PROPOSTA, a validar com dados reais)
O efeito de escrita DIRETA do case (ex.: o `mov [base+off],val` dos setters finos) não aparece nos
eventos. Captura-se por snapshot pré/pós das regiões que o case pode escrever: a msg (`[msg_ptr]`,
pós no fim do registro) e cada **ponteiro devolvido por uma subcall** (candidato a objeto escrito).

```
struct Snap {
  uint64   base_ptr;      // ponteiro real no processo (de um Evento.ret ou msg_ptr)
  uint8    pre[janela_snap];
  uint8    pos[janela_snap];
}
```
O replay: dá à reimpl o `pre` em um arena no lugar de `base_ptr`, os args e os `ret` das folhas
stubadas; roda; compara o arena com `pos`. 0-dif em TODOS os snaps + msg pós + sequência de eventos
= opcode validado.

**A FINALIZAR com os primeiros cases inline reais** (por isso `versao`=1 e `janela_snap` no
cabeçalho): (a) tamanho da janela por tipo de objeto; (b) se ponteiros fora de {ret, r12} precisam
de snapshot (globais escritos direto) — se sim, a captura adiciona Snaps com `base_ptr` do global;
(c) cases que alocam/inserem em coleção (podem precravar de mais que janela fixa). Decidimos isso
quando o detour trouxer os primeiros registros de um grupo inline, não antes.

## Estado
- Fase 1 (finos standalone): validada por atalho offline, SEM este traço (commit a903321).
- Fase 2 (cases inline/stateful): usa este formato. Cabeçalho + Registro + Evento = estáveis;
  §Efeito a fechar com dados reais.

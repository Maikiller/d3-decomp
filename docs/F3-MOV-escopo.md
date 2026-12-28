# Fase 3 — escopo das folhas puras de movimento-fisica (só análise)

Data: 2026-12-24. Binário: `D3_280_x64.exe`, sha256 `753d5f79…3cc4` (o mesmo da análise estática).
Lista completa: `mov-puras.csv` (132 do grupo + 21 helpers de fora).

## Método (desvio do briefing)

- **[PROVA]** A análise estática respondia `/estado = pronto`, mas as chamadas a ferramentas estouravam o tempo
  (>600 s na primeira; depois 100 s e 60 s).
- **[SUPOSIÇÃO]** A causa é a fila presa num `decompile` do Ghidra (usuário `d3rea`, ~2 h de vida, ~20 GB).
  Não mexi no processo.
- Por isso **não usei pseudo-código**: li o exe (só leitura, como root, o arquivo é 0400 de `d3rea`) com
  `.pdata` + capstone e revisei o assembly à mão.
- Varredura automática: segue o fecho de chamadas diretas e marca impuro quem tem chamada ou salto indireto,
  import, `gs:`, `lock`/`rdtsc`/`cpuid`/`int`, leitura ou escrita em `.data`. Leitura de `.rdata` é aceita.
- O filtro **não vê ponteiro dentro de struct**. Por isso cada candidata foi lida à mão.

## Contagem

| Conjunto | Puras | Estado |
|---|---|---|
| 132 de movimento-fisica | 16 | 116 |
| Helpers de fora, listados | 18 | 3 |

- Das 116 de estado, 87 têm marca própria e 29 caem só por causa de uma callee impura.
  Essas 29 são **[SUPOSIÇÃO]** conservadora: não foram lidas à mão.
- Marcas entre as 132 (uma função pode ter várias): `.data` 68, chamada indireta 48, import/indireta por
  memória 24, salto indireto 12, `lea` de `.data` 3.
- **[PROVA]** Os métodos de `CActorMovement`/`ActorMovement` são todos de estado: vtable e globais em BSS
  (ex.: `0x1416f5250`, sem valor no arquivo).
- As 16 puras do grupo: 11 no lote 1, 3 no lote 2 e 2 fora (flag trivial e getter de 7 bytes).
- Os helpers de fora **não são todas as puras do exe**: só os relevantes que apareceram no fecho de chamadas.

## Lote 1 proposto (22 funções: 11 do grupo, 11 helpers)

| Família | Funções | Gerador |
|---|---|---|
| Escalar/ângulo (5) | `17d5e0` atan2, `18c760` normaliza, `4e3f60` diferença, `5ac9e0` aproxima, `7e5ad0` raiz | genérico + faixa de ±60 |
| Vetor (4) | `5aefd0` normaliza4, `7e7c90` normaliza2, `7ebb60` limita a 50, `7e8530` reflete | genérico |
| Quaternion (4) | `3aa220` mul, `18c7b0` rotaciona vec3, `5ad180` vel. angular, `18b8f0` interpola | `quat` (já existe) |
| Transform/matriz (4) | `4dcd10` compõe, `eac880` interpola, `eaca30` para mat4, `18cac0` mat4 mul | transform (novo), genérico |
| Geometria (5) | `eaf6f0` segmento×triângulo, `eaece0` raio×triângulo, `eaee20` raio×círculo, `eb3c10` união de esferas, `834da0` igualdade | dirigidos (novos) |

(Endereços com prefixo `0x140` omitido; `17d5e0` = `0x14017d5e0`, `eac880` = `0x140eac880`.)

### Por que é validável

- Entradas e saídas são escalares ou `float[N]` planos, sem ponteiro aninhado.
- Todas têm no máximo 4 argumentos, o limite de `tools/gen.py` e do thunk.
- Não há global mutável, heap, IO nem vtable no fecho; só constantes de `.rdata`.
- Os laços de `±2π` são limitados pelo clamp em ±16π, então NaN/inf não travam o runner.
- Dependências: `5ad180`→`3aa220`; `eac880`→`18b8f0`→`quat_dot_sinal`+`quat_nlerp` (já portadas);
  `eaece0`→`eaf6f0`. Ordem de porte: folhas primeiro.

## Cuidados para quem portar

1. Aliasing: `4dcd10` e `18cac0` leem entradas depois de começar a escrever `out`. Manter a ordem.
2. `834da0`: `ucomiss`+`jne` trata NaN como igual. `a == b` em C++ divergiria.
3. Argumentos ignorados no 1º slot (`5ac9e0`, `7e8530`): declarar como `i64` para não deslocar os demais.
4. Saída escrita só quando há acerto (`eaf6f0`, `eaece0`, `eaee20`): o runner deve comparar o buffer inteiro
   pré-preenchido igual nos dois lados.
5. Funções curtas (`5ac9e0`, 29 bytes) podem não aceitar gancho na DLL. **[SUPOSIÇÃO]** não conferi o motor.
6. Com floats de bits aleatórios, raio×triângulo quase nunca acerta. Sem gerador dirigido, "0 difs" só
   cobriria o caminho de erro.
7. A tabela `funcoes.lista` pede ainda o prólogo de 32 hex de cada função; não levantei.

## Lote 2 (puras, mas pedem ajuste)

- 5 argumentos ou mais: `589d20`, `589b10`, `eb60b0`, `8e5890`. Exige estender o gerador e o thunk.
- Struct opaco ou grade: `5b1310`, `5841a0`, `3aa3f0`, `3c6060`, `837a60`, `8cd940` (`idiv`: divisor 0
  derruba o runner).

## Pendências

- Nomes são sugestões (**[SUPOSIÇÃO]**); a semântica dos campos de transform `[quat, pos, escala]` também.
- Assinaturas vêm da leitura de registradores no assembly. Confirmar no pseudo-código quando a ponte voltar.

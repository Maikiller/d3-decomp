# P1: propagação de grupo pela aresta de referência

**Tudo aqui é HIPÓTESE.** Uma aresta de referência não prova execução nem autoria.

## Resultado
Das **7.603** funções "nao sei" com âncora, **263 ganharam grupo** (3,5%).

| grupo | por `lea` | por tabela (`data`) | total |
|---|---|---|---|
| jogo | 126 | 0 | **126** |
| biblioteca | 111 | 26 | **137** |
| gerado | 0 | 0 | **0** |
| **total** | 237 | 26 | **263** |

| sem grupo novo | funções |
|---|---|
| ambíguas (detalhe abaixo) | 6.125 |
| sem aresta `lea` nem `data` (só `call`/`outro`) | 1.215 |
| **total** | **7.340** |

### As 6.125 ambíguas, por motivo
| motivo | funções |
|---|---|
| `lea`: todos os referenciadores são "nao sei" | 3.212 |
| `data`: tabela sem consumidor/nome que dê grupo | 2.827 |
| `lea`: referenciador fora do catálogo (com ou sem "nao sei") | 50 |
| `lea`: grupo misturado (entre si, com "nao sei", fora do catálogo ou "compartilhada") | 36 |

## Regras aplicadas
- **`lea`:** o `referenciador` das arestas é o endereço da **instrução**, não o início da função, como dizia o briefing. A função dona foi achada por `endereco`+`tamanho` do `funcoes-v1.csv`. Só há grupo se todos os referenciadores `lea` concordam em jogo, biblioteca ou gerado.
- **`data`:** só duas famílias de tabela têm nome que identifica a dona: `Curl_ssl` (libcurl) e `freetype_tbl_*` (FreeType). A segunda é a mais fraca, porque o nome vem de strings vizinhas.
- **RTTI:** nenhum slot `data` das 7.603 cai em vtable de `tabelas-rtti.csv`. A regra "RTTI de jogo => jogo" não se aplicou a nenhuma.
- Passagem única, sobre os grupos do v1. Não houve iteração a partir dos grupos recém-atribuídos.

## Decisão pendente: array `CRT$XC`
A maior parte das ambíguas por `data` vem de inicializadores estáticos. O consumidor do array é o `_initterm` da CRT, que apenas os executa. Herdar o grupo dele marcaria código do D3 como biblioteca, então **não foi atribuído grupo**.

Funções das 7.603 ainda sem grupo que têm nome em `func-nomeadas-tab.csv`:

| prefixo | funções |
|---|---|
| `atexit_*` | 982 |
| `reg_type_*` | 730 |
| `fields_*` | 686 |
| `dyn_init_*` | 294 |
| `init_*` | 220 |
| `kern_*` | 48 |
| `tbl_*` | 17 |
| `lazybind_*` | 1 |

(`atexit_*` e parte das demais entram pelo nome e não necessariamente pela tabela.)

**Candidato a uma próxima rodada:** `reg_type_*` e `fields_*` (**1.416** funções) registram descritores do sistema de reflexão do jogo. O `classes.csv` já marca `ComplexTypeDescriptor` e `TypeDescriptorClass_DT_*` como **jogo**. Classificá-las como `jogo` (ou `gerado`) pelo nome é defensável, mas foge da regra do briefing e precisa de decisão do orquestrador.

`kern_*` ficou de fora porque "FMOD" é só suposição em `tabelas-nomeadas.md`. `tbl_*` e `lazybind_*` não têm biblioteca ou grupo identificado.

## Reproduzir
Na raiz do repositório: `python3 work/cat/p1-propaga.py`. Lê as arestas e tabelas de `work/ref/`, sem usar a ponte.

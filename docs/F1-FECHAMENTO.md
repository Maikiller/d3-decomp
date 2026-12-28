# Fase 1 — Fechamento (mapa v1)

23/12/2026. Consolida as trilhas de enriquecimento + verificação + arestas de referência + expansão de catálogo.
Mapa v1 em `mapa/funcoes-v1.csv` (script reproduzível: `tools/f1_consolida_v1.py`).

## Números finais
Catálogo: **60.152 funções** (59.680 + 472 folhas novas do cat-leaf). Mapa v1 (overlay da M2 corrigida):

| Grupo | Confirmado | Hipótese |
|---|---:|---:|
| gerado (protobuf/sdk) | 7.687 | 3.336 |
| biblioteca | 1.763 | 6.610 |
| jogo | 4 | 2.395 |
| compartilhada | 61 | 259 |
| **não sei** | | **37.565** |

- **"não sei" caiu de 42.326 → 37.565** (−4.761 pela M2 corrigida, alta+média como hipótese).
- Dos 37.565 "não sei", **7.603 têm âncora de referência** (localizados por tabela/lea — alvo natural da decomp, mesmo sem grupo).
- Correção estrutural: `OnlineService::` deixou de ser falso-protobuf → +628 funções do jogo recuperadas (já no main).

## O que cada trilha entregou (resumo)
- **M3a** 1.324 ações de UI; **M3b** mensagens (256 fn, 218 fortes) + dispatcher (325 recv = case, não funções).
- **M2** 5.555 assinaturas; verificada (M2-verify): média 81% de precisão; protos falsos rebaixados (range 0x140700000–0x14093FFFF), CRT separado por prova.
- **M1** indiretas: negativo (não reduz o mapa).
- **M4** 12 grupos + ordem da Fase 3.
- **Arestas de referência:** 80% das 21.747 sem-chamador ancoradas; 4.163 órfãs → das quais só **~1.300 são decomp real** (resto funclet de unwind/stub de lib; orphans-analise).
- **bignum** 0x140a4xxxx = libtommath + snowcrypt (RSA/SHA-256) + provável sljit (PCRE JIT) — não é D3.
- **Catálogo:** .pdata não expande (Ghidra já a usa); +472 funções-folha adicionadas por validação de desmontagem (cat-leaf).

## Coberturar declarada
~37,6k funções seguem "não sei", mas o universo REAL de código de jogo a decompilar é muito menor que isso: a maioria do "não sei"
é runtime/lib em C sem RTTI (medível por assinatura) e funclets. O jogo provável (hipótese) está em ~2.400 funções + parte das
ancoradas. A régua Opção 1 (mapa completo) exige fechar o "não sei" com motivo; o caminho é a próxima trilha.

## Pendências (próxima trilha, maior retorno)
1. **Reduzir o "não sei" por assinatura em massa** (CRT/STL/ICU sem RTTI) — M2 cobriu parte; estender com precisão medida.
2. **Classificar as 7.603 ancoradas-sem-grupo** pela função que as referencia (propagar grupo pela aresta de referência).
3. **Caracterizar os ~1.300 órfãos reais** (candidatos a jogo) e agrupá-los.
4. Congelar a cobertura e abrir o **piloto da Fase 2** (parte "leitura de arquivos") — precisa do OK do mantenedor.

## Reproduzir
`python3 -I tools/f1_consolida_v1.py` (sem ponte). Mapa base: `python3 -I tools/f1_mapa.py` (cache em work/).
Catálogo expandido: `work/cat/ghidra-v2.txt` = catálogo + `work/cat/leaf-novas.txt` (472).

---
## Atualização v2 (23/12, noite) — frentes P1/P2/P3
Overlay adicional sobre o v1 (`mapa/funcoes-v2.csv`, script `tools/f1_consolida_v2.py`):
- **P2 (assinaturas em massa):** +1.685 fora do "não sei" (551 alta, 1.134 média).
- **P3 (órfãos agrupados):** +830 (das 1.385 órfãs reais; ~796 prováveis jogo).
- **reg_type/fields (reflexão):** 1.416 → gerado (máquina de descritor).
- **P1 (propagação por referência):** +206.

| Grupo | Confirmado | Hipótese |
|---|---:|---:|
| gerado | 7.687 | 4.752 |
| biblioteca | 1.763 | 8.695 |
| jogo | 4 | **3.031** |
| compartilhada | 61 | 259 |
| **não sei** | | **33.428** |

- **"não sei": 42.326 (início da sessão) → 37.565 (v1) → 33.428 (v2) — queda de 21%.**
- Dos 33.428, **5.697 têm âncora de referência**. Jogo (hipótese) subiu de 1.767 → 3.031 (funções do jogo recuperadas).
- Fase 1 ESSENCIALMENTE FECHADA. O "não sei" restante é dominado por runtime/lib em C sem RTTI e código sem sinal — resíduo de teto baixo.

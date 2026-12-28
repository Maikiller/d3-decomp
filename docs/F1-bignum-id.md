# Identificação do grupo bignum 0x140a4xxxx (D3 2.8.0 x64)

## Veredito
- **Não é código do D3 nem protobuf.** O bignum é **libtommath** (confiança alta, ~95%), usado por **snowcrypt** (nome lido no RTTI) para verificar RSA com SHA-256.
- **libtomcrypt: sem evidência.** Não afirmar.
- Nenhuma string "tommath", "Tom St Denis", "LibTomCrypt" ou "LTC_" no exe (`strings` ASCII; UTF-16 só para tommath/tomcrypt). A identificação da libtommath vem de constantes e formato do código, não de nome.
- Versão ~1.2.x: **suposição** (`mp_init_size` com mínimo 3 + `calloc`; não comparado com o fonte).

## Faixas (catálogo work/ghidra.txt; 198 funções em 0x140a40000-0x140a50000)
| faixa | funções | o que é | base |
|---|--:|---|---|
| 0x140a40000-0x140a4308f | 33 | provável **sljit** (JIT do PCRE) | suposição forte |
| 0x140a43090-0x140a45e1f | 32 | SHA-256 + RSA (snowcrypt) | constantes lidas |
| 0x140a45e20-0x140a4bccf | 72 | libtommath | constantes e formato |
| 0x140a4bcd0-0x140a4ffff | 61 | resto: bgs-sdk/telemetria (protobuf) e sem rótulo | mapa/strings |

Os limites entre as faixas vêm do grafo de chamadas e de amostras; nem toda função foi aberta.

## Lido do exe (prova)
libtommath:
- `0x140a4bb60`: dígito de 28 bits (`and 0xfffffff`, `shr 0x1c`), dígitos de 32 bits; limites `0x200` (512) e `0x100` (256); chama `0x140a47390` no caminho comba. É o formato de `s_mp_mul_digs` (a M2 chamou de `mp_mul`).
- `mp_int` = used@0, alloc@4, sign@8, dp@0x10 (`0x140a45f20`, `0x140a45e60`).
- `0x140a45f20`: mínimo 3 dígitos, `calloc(n,4)`, erro `-2` (= `MP_MEM`). Formato de `mp_init_size`.
- `0x140a45e60`: zera `alloc*4` bytes, `free`, zera a struct (`mp_clear`).
- `0x140a49de0` (`mp_clamp`), `0x140a4a420` (`mp_exch`): corpo confere.
- `0x140a4a5f0`: base 2^28 e multiplicação por -3 (formato de `mp_div_3`).
- `0x140a4b6c0`: `CryptAcquireContext` com "Microsoft Base Cryptographic Provider v1.0" (string em `0x1411582a0`), flags `0xf0000020`/`0xf0000028`, `CryptGenRandom`: gerador de aleatórios do Windows, como o da libtommath.

SHA-256 / RSA / snowcrypt:
- `0x140a43110`: IV do SHA-256 (`6a09e667`...`5be0cd19`).
- `0x140a43b90` (7300 bytes): rotações do SHA-256; `0x140a45820`: `pshufb`/`paddd` com as constantes K em `0x141157b50-0x141157c4f`; `0x140a45d70`: `cpuid`.
- `0x141157b10`: prefixo DigestInfo SHA-256 de PKCS#1 v1.5 (`30 31 30 0d 06 09 60 86 48 01 65 03 04 02 01 05 00 04 20`), devolvido com tamanho 19 por `0x140a43460`.
- RTTI `.?AVRSAPublicKey@snowcrypt@@` (vtable `0x14106e4e0`): construtor `0x140a43480`, destrutor `0x1405dc9a0`.
- Usuário: `OnlineService::Warden3ClientImpl` (`0x1405dd3b0` monta a chave, o DigestInfo e chama `0x140a43630`); `0x1405dd110` chama o SHA-256 `0x140a43090`. O rótulo de Warden vem do mapa. Que isso valide a assinatura dos módulos do Warden é **suposição**.

sljit (fora do pedido, mas muda a faixa):
- `0x140a40a20`/`0x140a40cd0`: saem cedo se o campo de erro em `[rcx]` não é zero; alocador em blocos de `0xff0` (`0x140a3a5a0`); os chamadores ficam em `0x140a2xxxx-0x140a3xxxx`.
- Strings do PCRE em `0x140a1ec8d+` ("argument not compiled in 8 bit mode", "missing capturing bracket"), na função que chama `0x140a42c90`.

## Sugestão para o mapa (não aplicada)
- `0x140a45e20-0x140a4bccf`: biblioteca / libtommath.
- `0x140a43090-0x140a45e1f`: biblioteca / snowcrypt (SHA-256, RSA).
- `0x140a40000-0x140a4308f`: biblioteca / PCRE (sljit), confirmar antes.

## Método
- Ponte REA 7816: estado "pronto", mas `search_strings` e `procedure_pseudo_code` não responderam a tempo (timeout de 300 s). Análise feita com `strings` e `objdump` direto no exe (só leitura) e com `work/chamadas*.tsv`.

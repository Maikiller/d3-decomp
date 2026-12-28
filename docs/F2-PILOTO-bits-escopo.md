# Piloto Fase 2: Lote 1 das primitivas de leitura de bits (D3 2.8.0 x64)

Só análise, nada decompilado para o fonte. Ponte REA 7812 (Ghidra 12.1.4, sha256 `753d5f79…`).
**[PROVA]** = lido em pseudo-código, assembly ou bytes pelo REA. **[SUPOSIÇÃO]** = inferência.

## Resumo

- Lote 1: **11 funções** (`bits-lote1.csv`): as 7 pedidas, mais `189ea0`, `189ed0`, `189fa0` (mesmo nível, achadas entre os chamadores de `ca0`/`d40`) e o init `18a040`. Acrescentar as 4 é decisão do orquestrador.
- O stream concreto existe no exe: **`XDecoder`**, vtable `0x14105af38`. O "refill" dele é `0x140170dd0` = `mov eax,1; ret`. **Não há refill de verdade nem IO**: fim do buffer só devolve 1. [PROVA]
- Não há byteswap nem clz: as dependências fecham dentro do lote, fora o log.
- Só `half_para_float` é "pura" no sentido estrito; as outras mudam `s->pos`. Todas são determinísticas.

## Interface mínima do stream [PROVA]

```c
struct BitStream {              // 0x20 bytes
    const BitStreamVtbl* vtbl;  // +0x00  XDecoder: 0x14105af38
    const uint8_t* dados;       // +0x08
    uint64_t limite_bits;       // +0x10  n_bytes * 8
    uint64_t pos_bits;          // +0x18
};
struct BitStreamVtbl {
    void* (*dtor)(BitStream*, int);   // +0x00  não usado pelo lote
    int   (*refill)(BitStream*);      // +0x08  0 = segue lendo; !=0 = erro (retornado)
};
```

Não há acumulador de bits nem contador: tudo sai de `pos_bits`.
`XEncoder` usa o mesmo layout, mas o `+0x08` dele (`0x14018a090`) aborta.

### `CampoDesc` (só o que o lote lê) [PROVA]

| off | tipo | uso |
|---|---|---|
| `+0x20` | int32 ou float | mínimo |
| `+0x28` | int32 ou float | máximo |
| `+0x30` | byte | `0x10` = tem MinMax; `0x80` = half (só float) |
| `+0x4c` | int16 (com sinal) | número de bits |

## Pseudo-resumo

Retornos: `0` ok, `1` fim do buffer (valor do refill), `2` valor inválido.

- **`18a040` iniciar:** grava `dados`, `limite = n*8`, `pos = 0`. Não grava a vtable.
- **`189c80` alinhar:** `pos = (pos+7) & ~7`; retorna 0.
- **`189ca0` ler N bits:** `*out = 0`. Enquanto `n > 0`: se `pos >= limite`, chama refill (≠0: sai com o código). `k = min(8-(pos&7), n)`; `n -= k`; `*out |= ((dados[pos>>3] >> (pos&7)) & ((1<<k)-1)) << n`; `pos += k`.
- **`189d40` ler bytes BE:** `*out = 0`. Enquanto `n != 0`: mesma checagem; `*out = (*out<<8) | dados[pos>>3]`; `pos += 8`; `n -= 8`.
- **`189ea0` bool:** `ca0(1)`; em sucesso grava int32 0/1.
- **`189fa0` 64 bits:** `*out = 0`; em pedaços `k = min(n,32)`: `*out = (*out<<k) | ca0(k)`.
- **`189ed0` blob:** alinha; `bits = n*8`; enquanto `bits >= 32` lê `d40(32)` e grava os 4 bytes do mais alto ao mais baixo; o resto (8/16/24) idem.
- **`189db0` string:** alinha; enquanto `len > 4` (estrito) lê `d40(32)` e grava byte a byte; resto com `d40(8)`; qualquer byte 0 retorna 2; no fim grava `\0` e retorna 0.
- **`189bc0` half→float:** se `h == 0` → 0.0f; senão bits = `(((h>>10)&0x1f)<<23) + 0x38000000 | (h&0x3ff)<<13 | (h&0x8000)<<16`. Assim `0x8000` vira -2^-15 e expoente 31 vira número finito.
- **`188b80` int:** `ca0(d->bits)`; com flag `0x10`: `v += min` (soma com wrap); se `v < min || v > max` (com sinal): log, retorna 2 sem gravar.
- **`1889a0` float:** `ca0(d->bits)`; com `0x80` converte os 16 bits baixos com `bc0`; sem, reinterpreta os 32 bits. Com `0x10`, pelo assembly (`comiss/jc`, `comiss/jbe`), aceita **se e só se** `v >= min && !(v > max)`. Logo `v` NaN ou `min` NaN é rejeitado e `max` NaN é aceito.

### Armadilhas

1. **NaN em `1889a0`:** o pseudo-C do Ghidra aceita `v` NaN; o assembly rejeita. Escrever pelo assembly. [PROVA]
2. **Escrita parcial no erro:** `ca0`, `d40`, `fa0`, `db0`, `ed0` deixam lixo parcial na saída. Reproduzir.
3. **Domínio de `n`:** em `ca0`/`d40` acima de 32 o deslocamento de 32 bits dá a volta. Em `d40`, `n` fora de múltiplo de 8 faz o contador estourar e ler até o fim do buffer (termina com 1).
4. **vtable no portável:** não usar `virtual` do C++. No ABI Itanium (runner Linux) o destrutor ocupa 2 slots e o refill sairia de `+0x08`. Usar tabela explícita de ponteiros com `ms_abi`.

## Harness

Runner novo e escrito à mão (`tools/bits_runner.cpp`), reaproveitando `Arena`, `Rng` e `Stats` de `tools/orig_runner.cpp`. O gerador `gen.py`/`funcoes.lista` não descreve argumentos struct, e as funções têm `call`, fora da classe `NATIVO` atual.

1. **Carga:** mapear o exe em `0x140000000` (igual `Arena::carrega`). Antes do `mprotect`, desviar `0x140170f40` (66 bytes) para um stub `ms_abi` que conta a chamada e retorna 0. Assim `170df0` nunca roda nem se lê global de log. A nossa versão chama um gancho equivalente e compara a contagem.
2. **Stream:** `vtbl` = `0x14105af38` original (refill original, sem stub), para os dois lados. Cada lado recebe **sua própria** `BitStream`, apontando para o **mesmo** buffer (só leitura).
3. **Buffer:** bytes aleatórios, `n_bytes` de 0 a 64, alocado com folga. Encostar o fim numa página `PROT_NONE` numa passada separada para pegar leitura além do limite.
4. **Estado inicial:** `pos` aleatório em `0..limite+16` (cobre desalinhado, borda e além do fim).
5. **Saídas:** duas áreas preenchidas com o mesmo padrão (`0xA5`), maiores que o necessário.
6. **Comparação:** retorno (só `eax`; `void` em `18a040`), saída inteira byte a byte, os 4 campos do stream, buffer intacto e nº de chamadas de log. Float por bits (`memcmp`).
7. **Sequências:** além de chamadas isoladas, programas de 1 a 16 operações sorteadas sobre o mesmo stream, comparando após cada uma.

| Função | Entradas |
|---|---|
| `ca0` | `n` 0..32 |
| `d40` | `n` ∈ {0,8,16,24,32}; passada extra com não múltiplos |
| `fa0` | `n` 0..64 |
| `ed0`, `db0` | `len` 0..32; saída ≥ `len+1`; para `db0`, viés sem zeros e com zero plantado |
| `bc0` | exaustivo, 65536 valores |
| `188b80` | `bits` 0..32; min/max aleatórios e de borda; flags aleatórias |
| `1889a0` | `bits` 32 (cru) ou 16 (half); min/max/valor do pool de especiais (NaN, ±inf, ±0) |

Ordem sugerida: `18a040`, `c80`, `ca0`, `d40`, `bc0`, depois as compostas.
Nas compostas o original chama as originais e a nossa chama as nossas, então valide as folhas primeiro.

Na DLL: as 11 têm ≥ 19 bytes, comportam `jmp` de 5. [PROVA] Vale a regra de thunk ASM do projeto para registradores voláteis. [SUPOSIÇÃO] que algum chamador dependa disso.

## Fica para L2 ou depois

- **Família do slot `+0x108`** (28 funções): `6f7eb0`, `6f7ed0`, `6f7f60`, `6f8000`, `6f8090`, `6f8190`, `6f81f0`, `6f8290`, `6f82b0`, `6f8330`, `6f8370`, `6f8460`, `732150` etc. Vários são wrappers ou clones de `188b80`/`1889a0` por largura.
- **Quantizadores com parâmetros no objeto:** `1408c03a0`, `1408c0430`, `1408c0480`, `1408c0510` (outra família de vtable [SUPOSIÇÃO]).
- **Codificadores (espelho):** `18a060` (define pos), `18a070` (alinha), `18a0d0` (grava N bits), `188c20` e afins. Servem de teste ida-e-volta.
- **Camada de pacote:** `1408a6200` (cabeçalho de 32 bits: tamanho 24 bits + flags; descompressão/cifra [SUPOSIÇÃO]) e `1408a6aa0` (chama `ed0`).
- Fora: `189c10`, `189c30` (RNG) e `189ae0`, `189b20` (tabela de símbolos), vizinhos sem relação.

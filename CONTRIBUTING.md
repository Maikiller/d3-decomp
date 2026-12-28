# Como contribuir

> **English:** short guide below in Portuguese. The project's docs are in Portuguese;
> issues and PRs in English are welcome. The gist: pick a function from the registry
> that is not yet `exact`, write C that compiles to the same bytes, prove it, and open a PR.

Obrigado pelo interesse! Este é um projeto de decompilação *matching* sem fins
comerciais. Toda ajuda é bem-vinda — desde casar uma função até melhorar as
ferramentas ou a documentação.

## Antes de começar

1. Leia o [README](README.md) e o método em [`docs/MATCHING.md`](docs/MATCHING.md).
2. Você precisa da **sua própria cópia** do cliente `Diablo III 2.8.0 x64`
   (SHA-256 no README). **Nenhum byte do jogo entra no repositório.**
3. Para o *matching* de verdade é preciso um Windows com o **MSVC 19.42.34435
   (VS 2022 17.12)**, acessível por SSH. O núcleo portável e os testes, porém,
   compilam em qualquer Linux x86_64 (veja o CI).

## Escolher uma função (evite trabalho duplicado)

- O registro é [`docs/data/matched.csv`](docs/data/matched.csv). Só conta o que
  está lá com `exact` na coluna de prova.
- Pegue uma função que **ainda não é `exact`** (sem registro, ou `struct`).
- **Abra uma issue dizendo qual endereço você vai atacar** antes de começar, para
  duas pessoas não moerem a mesma função. Comente na issue quando terminar.
- As funções pequenas já foram quase todas feitas; as que sobram são, em média,
  maiores e mais difíceis.

## O ciclo de matching

1. Escreva o `.c` em `src/matched/sub_<VA>.c` (o endereço virtual vai no nome).
2. Compile e compare byte a byte:
   ```sh
   export D3_BUILD_HOST=usuario@host D3_BUILD_PASS=...
   tools/match/try_match.sh meunick 0x140001000 6 src/matched/sub_140001000.c "/O2 /GS-"
   ```
   O resultado é `EXACT`, `STRUCT` ou `NOMATCH`.
3. `STRUCT` (instruções iguais, referências ainda não provadas) **não conta como
   pronto**. Para promover a `exact`, prove o relink com
   [`tools/match/relink_check.py`](tools/match/relink_check.py).
4. Registre o resultado em `docs/data/matched.csv`.

## Regras

- **Nada do jogo no repositório:** nenhum `.exe`, `.dll`, `.obj`, `.bin` ou asset.
  O `.gitignore` já barra esses; confira antes de commitar.
- As reimplementações portáveis em `src/portable/` são comparadas com a original
  por testes diferenciais — mantenha o padrão (seeds, 0 diferenças).
- Um PR por frente/assunto, com uma descrição do que foi provado e como.
- Antes de abrir o PR, rode `ctest` (o que não precisa do exe tem que passar).

## Licença da sua contribuição

Ao contribuir, você concorda que o seu trabalho original entra sob a licença
[MIT](LICENSE), com os limites de [NOTICE.md](NOTICE.md).

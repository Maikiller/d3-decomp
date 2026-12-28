# Frente geom (0x8e0000-0x8fffff): resultado

Binario `D3_280_x64.exe`. Enderecos sem o prefixo `0x140`.

## Veredito
**61 enderecos portados, todos com 0 diferencas** nas seeds 1, 2 e 0x5eed1234
(N=300000 + 150000 extremos = 450000 casos por funcao e por seed). Nenhuma funcao portada ficou com diferenca.
Geometria de verdade sao 7; o resto sao conteineres, inicializadores, construtores e variante, quase todos minusculos.

## Arquivos
`include/d3priv/geom.hpp`, `src/portable/geom.cpp`, `tools/geom_runner.cpp`. CMakeLists nao foi tocado.

## Funcoes
| RVA | nome | assinatura | difs (s1/s2/s3) | nan_only max |
|---|---|---|---|---|
| `8e4a80` | `circulo_contra_caixa_orientada` | `i32(a,obj,b,pos,raio,w,cone,v,cone_estreito,escala,dur,out)` | 0/0/0 | 7 |
| `8e5890` | `desliza_contra_plano_2d` | `i32(a,b,pos,raio,cone_estreito,n,cone,dur,v,out)` | 0/0/0 | 46 |
| `8e72f0` | `angulo_oscila` | `void(obj)` | 0/0/0 | 0 |
| `8f47c0` | `circulo_varre_ret2d` | `i32(circ,delta,comp,dir,mn,mx,mask,t,out)` | 0/0/0 | 0 |
| `8f4e80` | `segmento_ret2d` | `i32(o,d,mn,mx,t,out)` | 0/0/0 | 0 |
| `8f4ed0` | `segmento_ret2d_lados` | `i32(o,d,mn,mx,mask,t,out)` | 0/0/0 | 0 |
| `8f6ef0` | `obb_aabb` | `void(out6,obb)` | 0/0/0 | 129 |
| `8e2ad0` | `slots_proximo` | `u8*(c,idx,cur)` | 0/0/0 | 0 |
| `8e2b30` | `slots_proximo_it` | `u8*(c,it)` | 0/0/0 | 0 |
| `8e30e0` | `arvore_tem_chave` | `i32(chave,obj)` | 0/0/0 | 0 |
| `8e1120` | `zera_8e1120` | `void(p)` | 0/0/0 | 0 |
| `8e1130` | `zera_8e1130` | `void(p)` | 0/0/0 | 0 |
| `8e7ad0` | `marca_bit1_8e7ad0` | `void(p)` | 0/0/0 | 0 |
| `8ed860` | `zera_8ed860` | `void(p)` | 0/0/0 | 0 |
| `8ed880` | `zera_8ed880` | `void(p)` | 0/0/0 | 0 |
| `8ed8a0` | `zera_8ed8a0` | `void(p)` | 0/0/0 | 0 |
| `8ed8c0` | `zera_8ed8c0` | `void(p)` | 0/0/0 | 0 |
| `8f2f50` | `zera_8f2f50` | `void(p)` | 0/0/0 | 0 |
| `8f2f70` | `zera_8f2f70` | `void(p)` | 0/0/0 | 0 |
| `8f39f0` | `texto_fixo_inicia` | `void*(p)` | 0/0/0 | 0 |
| `8f3cd0` | `grava_u32_indireto` | `void(p,u32)` | 0/0/0 | 0 |
| `8f3ce0` | `le_u64_60` | `u64(p)` | 0/0/0 | 0 |
| `8f3cf0` | `constante_250` | `u32()` | 0/0/0 | 0 |
| `8f3d00` | `le_u64_30` | `u64(p)` | 0/0/0 | 0 |
| `8f51a0` | `inicia_8f51a0` | `void(p)` | 0/0/0 | 0 |
| `8f5800` | `tem_bits_23` | `u8(p)` | 0/0/0 | 0 |
| `8f6670` | `inicia_8f6670` | `void(p)` | 0/0/0 | 0 |
| `8f6bf0` | `inicia_8f6bf0` | `void*(p,u32,u32,u64)` | 0/0/0 | 0 |
| `8f6c10` | `inicia_8f6c10` | `void*(p)` | 0/0/0 | 0 |
| `8f6e30` | `copia_vec3_raio30` | `void(src,dst) (original: r8,r9)` | 0/0/0 | 0 |
| `8e8cd0` | `constroi_8e8cd0` | `void*(p)` | 0/0/0 | 0 |
| `8e8da0` | `constroi_8e8da0` | `void*(p)` | 0/0/0 | 0 |
| `8e8e00` | `constroi_8e8e00` | `void*(p)` | 0/0/0 | 0 |
| `8e8e50` | `constroi_8e8e50` | `void*(p)` | 0/0/0 | 0 |
| `8e8eb0` | `constroi_8e8eb0` | `void*(p)` | 0/0/0 | 0 |
| `8e8f10` | `constroi_8e8f10` | `void*(p)` | 0/0/0 | 0 |
| `8ee440` | `constroi_8ee440` | `void*(p)` | 0/0/0 | 0 |
| `8ee490` | `constroi_8ee490` | `void*(p)` | 0/0/0 | 0 |
| `8ef7a0` | `constroi_8ef7a0` | `void*(p)` | 0/0/0 | 0 |
| `8ef7f0` | `constroi_8ef7f0` | `void*(p)` | 0/0/0 | 0 |
| `8ef840` | `constroi_8ef840` | `void*(p)` | 0/0/0 | 0 |
| `8ef890` | `constroi_8ef890` | `void*(p)` | 0/0/0 | 0 |
| `8f52c0` | `constroi_8f52c0` | `void*(p)` | 0/0/0 | 0 |
| `8f5320` | `constroi_8f5320` | `void*(p)` | 0/0/0 | 0 |
| `8fd4a0` | `constroi_8fd4a0` | `void*(p,i32 tipo)` | 0/0/0 | 0 |
| `8fd280` | `variante_grava` | `void(tipo,val,extra,dst)` | 0/0/0 | 0 |
| `8fd2b0` | `variante_para_tipo1` | `u8(src,dst)` | 0/0/0 | 0 |
| `8fd2d0` | `variante_le_tipo1` | `u8(src,dst)` | 0/0/0 | 0 |
| `8fd500` | `variante_para_tipo2` | `u8(src,dst)` | 0/0/0 | 0 |
| `8fd540` | `variante_le_tipo2` | `u8(src,dst)` | 0/0/0 | 0 |
| `8fd5b0` | `variante_le_tipo2_64` | `u8(src,dst)` | 0/0/0 | 0 |
| `8fd620` | `variante_tipo` | `u32(v)` | 0/0/0 | 0 |
| `8fd630` | `variante_vazia` | `u8(v)` | 0/0/0 | 0 |
| `8fd670` | `variante_vazia_thunk` | `u8(v) (salto para 8fd630)` | 0/0/0 | 0 |
| `8fd6d0` | `ref32_valida` | `u8(v)` | 0/0/0 | 0 |
| `8fd730` | `ref32_valida_thunk` | `u8(v) (salto para 8fd6d0)` | 0/0/0 | 0 |
| `8fd6f0` | `ref64_valida` | `u8(v)` | 0/0/0 | 0 |
| `8fe3e0` | `campo18_se_bit1` | `u8(v,out)` | 0/0/0 | 0 |
| `8fe400` | `campo18_se_tipo2` | `u8(v,out)` | 0/0/0 | 0 |
| `8fe680` | `campo48_se_bit7` | `u8(v,out)` | 0/0/0 | 0 |
| `8fe6a0` | `campo18_se_tipo6` | `u8(v,out)` | 0/0/0 | 0 |

## Deduplicadas (ja portadas antes)
`8e5b80` `8e6f00` `8f4260` `8f4340` `8f43b0` `8f4530` `8f4d50` `8f5100`

## Puras pelo fecho que NAO foram portadas (33)
Nao sao falhas de diferencial: ficaram de fora por classificacao.
- Protobuf / codigo gerado (parse, serializacao, ByteSize e afins), 29: `8e0120` `8e03a0` `8e0420` `8e04b0` `8e0560` `8e8c50` `8e9470` `8e9560` `8e9600` `8e97b0` `8ed0f0` `8ed200` `8ed2b0` `8ed490` `8ef720` `8efdf0` `8efe80` `8eff50` `8efff0` `8f00b0` `8f2b60` `8f2c00` `8f2d00` `8f2db0` `8f2e80` `8f5480` `8f55d0` `8f6400` `8f6560`.
  A classificacao e por amostra e pelos helpers chamados (varint etc.), nao leitura de cada uma **[SUPOSICAO]**.
- Cifra: `8fcf70` `8fd0c0`.
- Leem ponteiro global em `.data` (instancia padrao): `8fe380` `8fe3b0` `8fe620` `8fe650`.
- Deteccao de CPU (`8ff6d0`, strings GenuineIntel) e chamada de CRT (`8f9ff0`): `8ff6d0` `8f9ff0`.

## Harness e limites
- ms_abi + mmap em 0x140000000; compara o buffer inteiro e o retorno. NaN com bits diferentes so e tolerado em saida float.
- Fecho de pureza: o cookie (`141415000` e `c70de0`, __security_check_cookie) foi aceito.
- `8f47c0`/`8f4ed0` usam tabelas em `.data` (`14140d2d0..d358`), copiadas como constantes no porte
  **[SUPOSICAO: nao sao alteradas em execucao]**.
- Construtores e `8f6bf0`/`8f6c10` gravam VAs fixos da imagem (vtables). Numa DLL com imagem realocada
  seria preciso somar a base do modulo.
- `slots_proximo`, `arvore_tem_chave`: structs sinteticas com so os campos lidos; ate 8 slots e 3x3 nos.
- Nomes e semantica sao **[SUPOSICAO]**.

## Sensibilidade
Mutantes no fonte (script temporario, fora do repo), um ou mais por funcao. Todos os que mudam comportamento foram
acusados. Um sobreviveu por ser equivalente: em `8e4a80` o 2o ponto de cada par e transformado e nunca relido.

## Reproduzir
```
cmake -S . -B bld3b && cmake --build bld3b --target geom_runner
./bld3b/geom_runner D3_280_x64.exe --seed 1
```
Nada commitado.

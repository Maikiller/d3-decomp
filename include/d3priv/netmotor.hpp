#pragma once

// Fase 3b (rede): motor de (des)serialização de mensagem dirigido por descritor.
//
// O motor é um ORQUESTRADOR: chama GetMessageInfo, monta o CampoDesc raiz, chama
// o decode do tipo (vtbl+0x108, caixa-preta já 0-dif / às vezes import) e trata
// casos especiais com bits_ler_blob / attr_ler. Ele NÃO roda offline por execução
// (o decode pode ser import não resolvido; a msg precisa vir construída).
//
// Por isso as folhas são INJETADAS (MotorFolhas): em produção são as reais; na
// validação por "sequência de sub-chamadas" são stubs que conferem ordem/args e
// devolvem o retorno capturado. Ver docs/F3b-rede-motor.md.

#include "d3priv/abi.hpp"
#include "d3priv/attr.hpp"
#include "d3priv/bits.hpp"

#include <cstdint>

namespace d3priv {

// Folhas que o motor chama. Cada ponteiro: a função real (produção) ou um stub
// (replay). `decode` já recebe o tipo e resolve vtbl+0x108 internamente.
struct MotorFolhas {
    int (*get_message_info)(int opcode, const void** tipo, std::int32_t* tam, const char** nome);
    void*(D3_MSABI* field_reader_raiz)(void* r, const void* tipo, const void* extra);
    int (*decode)(const void* tipo, void* msg, void* campo, BitStream* s);
    int (*bits_ler_blob)(BitStream* s, std::uint8_t* out, std::uint64_t n_bytes);
    int (*attr_ler)(BitStream* s, AttrVal* v);
};

// Folhas reais (chamam d3priv:: e o decode via vtable). Produção e captura.
const MotorFolhas& motor_folhas_reais();

// 0x1408a6aa0 — recv: lê a mensagem do stream para `out`, via as folhas dadas.
// Retorno: 0 ok; 2 opcode sem tipo / sem espaço; != 0 propagado do decode.
int msg_ler_com(const MotorFolhas& f, int opcode, void* out, int a3_ignorado, BitStream* stream);

// Atalho de produção: usa motor_folhas_reais(). ABI igual à original.
int D3_MSABI msg_ler(int opcode, void* out, int a3_ignorado, BitStream* stream);

// --- lado de envio (msg_gravar) ----------------------------------------------
// Espelho de msg_ler: opcode vem de msg[+4]; monta o CampoDesc raiz; grava o
// corpo via vtbl+0x100 (ENCODE); trata os mesmos casos especiais, mas gravando
// (bits_gravar_blob / attr_gravar). No erro faz ROLLBACK de pos_bits.
struct MotorFolhasGravar {
    int (*get_message_info)(int opcode, const void** tipo, std::int32_t* tam, const char** nome);
    void*(D3_MSABI* field_reader_raiz)(void* r, const void* tipo, const void* extra);
    int (*encode)(const void* tipo, void* msg, void* campo, BitStream* s);  // vtbl+0x100
    void (*bits_gravar_blob)(BitStream* s, const std::uint8_t* src, std::uint64_t n);
    int (*attr_gravar)(BitStream* s, const AttrVal* v);
};

// Folhas reais (encode via vtable + d3priv::bits_gravar_blob/attr_gravar).
const MotorFolhasGravar& motor_folhas_gravar_reais();

// 0x1408a6c60 — send: grava a mensagem `msg` no stream, via as folhas dadas.
// Retorno: 1 ok; 0 falha (encode 0 ou sem espaço p/ blob -> rollback de pos_bits);
// 2 opcode sem tipo (não testado pela original — mantido só p/ robustez); senão o
// código propagado do encode/attr.
int msg_gravar_com(const MotorFolhasGravar& f, void* msg, BitStream* stream);

// Atalho de produção: usa motor_folhas_gravar_reais(). ABI igual à original.
int D3_MSABI msg_gravar(void* msg, BitStream* stream);

}  // namespace d3priv

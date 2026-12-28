#pragma once

// Phase 3b (network): descriptor-driven message (de)serialization engine.
//
// The engine is an ORCHESTRATOR: it calls GetMessageInfo, builds the root CampoDesc, calls
// the type's decode (vtbl+0x108, black box already 0-diff / sometimes import) and handles
// special cases with bits_ler_blob / attr_ler. It does NOT run offline by execution
// (decode may be an unresolved import; the msg has to come already built).
//
// That is why the leaves are INJECTED (MotorFolhas): in production they are the real ones; in
// validation by "sub-call sequence" they are stubs that check order/args and
// return the captured return value. See docs/F3b-rede-motor.md.

#include "d3priv/abi.hpp"
#include "d3priv/attr.hpp"
#include "d3priv/bits.hpp"

#include <cstdint>

namespace d3priv {

// Leaves the engine calls. Each pointer: the real function (production) or a stub
// (replay). `decode` already receives the type and resolves vtbl+0x108 internally.
struct MotorFolhas {
    int (*get_message_info)(int opcode, const void** tipo, std::int32_t* tam, const char** nome);
    void*(D3_MSABI* field_reader_raiz)(void* r, const void* tipo, const void* extra);
    int (*decode)(const void* tipo, void* msg, void* campo, BitStream* s);
    int (*bits_ler_blob)(BitStream* s, std::uint8_t* out, std::uint64_t n_bytes);
    int (*attr_ler)(BitStream* s, AttrVal* v);
};

// Real leaves (call d3priv:: and decode via vtable). Production and capture.
const MotorFolhas& motor_folhas_reais();

// 0x1408a6aa0 — recv: reads the message from the stream into `out`, via the given leaves.
// Return: 0 ok; 2 opcode without type / no space; != 0 propagated from decode.
int msg_ler_com(const MotorFolhas& f, int opcode, void* out, int a3_ignorado, BitStream* stream);

// Production shortcut: uses motor_folhas_reais(). ABI equal to the original.
int D3_MSABI msg_ler(int opcode, void* out, int a3_ignorado, BitStream* stream);

// --- send side (msg_gravar) ----------------------------------------------
// Mirror of msg_ler: opcode comes from msg[+4]; builds the root CampoDesc; writes the
// body via vtbl+0x100 (ENCODE); handles the same special cases, but writing
// (bits_gravar_blob / attr_gravar). On error does a ROLLBACK of pos_bits.
struct MotorFolhasGravar {
    int (*get_message_info)(int opcode, const void** tipo, std::int32_t* tam, const char** nome);
    void*(D3_MSABI* field_reader_raiz)(void* r, const void* tipo, const void* extra);
    int (*encode)(const void* tipo, void* msg, void* campo, BitStream* s);  // vtbl+0x100
    void (*bits_gravar_blob)(BitStream* s, const std::uint8_t* src, std::uint64_t n);
    int (*attr_gravar)(BitStream* s, const AttrVal* v);
};

// Real leaves (encode via vtable + d3priv::bits_gravar_blob/attr_gravar).
const MotorFolhasGravar& motor_folhas_gravar_reais();

// 0x1408a6c60 — send: writes message `msg` to the stream, via the given leaves.
// Return: 1 ok; 0 failure (encode 0 or no space for blob -> pos_bits rollback);
// 2 opcode without type (not tested by the original — kept only for robustness); otherwise the
// code propagated from encode/attr.
int msg_gravar_com(const MotorFolhasGravar& f, void* msg, BitStream* stream);

// Production shortcut: uses motor_folhas_gravar_reais(). ABI equal to the original.
int D3_MSABI msg_gravar(void* msg, BitStream* stream);

}  // namespace d3priv

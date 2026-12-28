#pragma once

// Phase 3b — format of the message engine's "sub-call sequence" trace.
// One record per msg_ler call: the header, followed by n_eventos events
// in the order the engine called the leaves. A DEC event is followed, in the stream, by
// `dec_tam` bytes: the snapshot of the msg struct right after decode (so the replay can
// rebuild the state that feeds the special cases).
//
// Little-endian, packed. Shared between the capturer (DLL) and the replay.

#include <cstdint>

namespace d3priv::trace {

enum EvTipo : std::uint8_t {
    // Read side (msg_ler, version 1). The DEC event carries, in the stream, dec_tam bytes.
    kEvGMI = 0,   // get_message_info: a=tipo_va, b=tam, c=ret_gmi, d=nome_va
    kEvFRR = 1,   // field_reader_raiz: a=tipo_va, b=extra_va
    kEvDEC = 2,   // decode: a=tipo_va, b=r, c=pos_bits_pos, d=dec_tam (msg bytes follow)
    kEvBLOB = 3,  // bits_ler_blob: a=offset_out, b=n_bytes, c=pos_bits_depois, d=ret
    kEvATTR = 4,  // attr_ler: a=offset_out, b=pos_bits_depois, c=ret
    // Send side (msg_gravar, version 2). The input msg comes in the snapshot at the
    // start of the record (SeqReg.msg_tam bytes right after the SeqReg); the send
    // events carry no bytes. The offsets are positions INSIDE that msg.
    kEvENC = 5,    // encode (vtbl+0x100): a=tipo_va, b=r, c=pos_bits_pos
    kEvWBLOB = 6,  // bits_gravar_blob: a=offset_src, b=n_bytes, c=pos_bits_depois
    kEvWATTR = 7,  // attr_gravar: a=offset_src, b=pos_bits_depois, c=ret
};

#pragma pack(push, 1)

// Magic of the sequence file: "D3SEQ\0\0\0".
struct SeqCabecalho {
    char magic[8];           // "D3SEQ\0\0\0"
    std::uint32_t versao;    // 1 = read (msg_ler); 2 = send (msg_gravar)
    std::uint32_t _reservado;
    std::uint8_t sha_exe[32];
    std::uint64_t base_imagem;  // canonical base used in normalization (0x140000000)
};

// One record = one call of msg_ler (v1) or msg_gravar (v2).
// v2: right after the SeqReg come msg_tam bytes = snapshot of the input msg; then the
// events. v1: msg_tam is 0 (the snapshot comes embedded in the DEC event).
struct SeqReg {
    std::uint32_t opcode;
    std::int32_t ret_final;
    std::uint64_t pos_bits_ini;
    std::uint64_t pos_bits_fim;
    std::uint64_t limite_bits;  // of the stream (constant in the call); to reproduce bytes_livres
    std::uint32_t n_eventos;
    std::uint32_t msg_tam;  // v2: input msg bytes after the SeqReg; v1: 0
};

// One event (leaf called at the engine level). Fields interpreted according to `tipo`.
struct SeqEvento {
    std::uint8_t tipo;  // EvTipo
    std::uint8_t _pad[7];
    std::uint64_t a;
    std::uint64_t b;
    std::uint64_t c;
    std::uint64_t d;
};

#pragma pack(pop)

static_assert(sizeof(SeqCabecalho) == 56, "SeqCabecalho");
static_assert(sizeof(SeqReg) == 40, "SeqReg");
static_assert(sizeof(SeqEvento) == 40, "SeqEvento");

}  // namespace d3priv::trace

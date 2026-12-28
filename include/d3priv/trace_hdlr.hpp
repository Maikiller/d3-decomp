#pragma once

// Phase 3b: format of the per-opcode capture trace (D3HDLR). Contract SHARED
// between the in-game capture (src/win/hdlr_capture.cpp) and the offline replay/validation
// (team side). See docs/F3B-traco-formato.md. Little-endian, packed.

#include <cstdint>

namespace d3priv::trace {

#pragma pack(push, 1)

// Once, at the start of the file.
struct HdlrCabecalho {
    char magic[8];             // "D3HDLR\0\0"
    std::uint32_t versao;      // 1 = stable only (without §Effect); 2 = with events/snaps
    std::uint32_t _reservado;
    std::uint8_t sha_exe[32];  // exe SHA-256 (0 = not filled)
    std::uint64_t base_imagem; // 0x140000000
    std::uint32_t efeito_k;    // sampling: max records WITH effect per opcode (0 = stable trace)
    std::uint32_t _reservado2;
};

// One per fired opcode. Right after it, in this order:
//   1) msg_tam bytes  — PRE snapshot of the msg (rcx)
//   2) n_eventos × Evento (48B each)
//   3) n_snaps  × (SnapCab 16B + len PRE bytes + len POST bytes)
struct HdlrReg {
    std::uint32_t opcode;      // [msg+4]
    std::uint32_t _reservado;
    std::uint64_t msg_ptr;     // rcx on entry to F2 (normalizes offsets)
    std::uint32_t msg_tam;     // bytes of the msg snapshot (cap 0x400; NOT the size of the type)
    std::uint32_t n_eventos;
    std::uint32_t n_snaps;
    std::int32_t ret_final;    // return (eax) of F2
};

// §Effect: one external sub-call of the case (v1: trampolines, 1 call).
struct Evento {
    std::uint64_t alvo_va;     // VA of the called function (handler_real), canonical base
    std::uint64_t args[4];     // rcx, rdx, r8, r9 on entry (win64 int-regs)
    std::uint64_t ret;         // rax on return
};

// §Effect: a memory region the handler changed (dynamic capture by pointer
// closure). Followed by len PRE bytes and len POST bytes. base_ptr is the game's runtime
// VA (NOT normalized: it is heap; replay matches by correspondence, not by fixed offset).
struct SnapCab {
    std::uint64_t base_ptr;    // region address in the captured process
    std::uint32_t len;         // bytes (2*len follow: pre, then post)
    std::uint32_t _reservado;
};

#pragma pack(pop)

static_assert(sizeof(HdlrCabecalho) == 64, "HdlrCabecalho");
static_assert(sizeof(HdlrReg) == 32, "HdlrReg");
static_assert(sizeof(Evento) == 48, "Evento");
static_assert(sizeof(SnapCab) == 16, "SnapCab");

}  // namespace d3priv::trace

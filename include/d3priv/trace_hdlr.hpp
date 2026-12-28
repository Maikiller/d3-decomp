#pragma once

// Fase 3b: formato do traço de captura por opcode (D3HDLR). Contrato COMPARTILHADO
// entre a captura no jogo (src/win/hdlr_capture.cpp) e o replay/validação offline
// (lado equipe). Ver docs/F3B-traco-formato.md. Little-endian, empacotado.

#include <cstdint>

namespace d3priv::trace {

#pragma pack(push, 1)

// Uma vez, no início do arquivo.
struct HdlrCabecalho {
    char magic[8];             // "D3HDLR\0\0"
    std::uint32_t versao;      // 1 = só estável (sem §Efeito); 2 = com eventos/snaps
    std::uint32_t _reservado;
    std::uint8_t sha_exe[32];  // SHA-256 do exe (0 = não preenchido)
    std::uint64_t base_imagem; // 0x140000000
    std::uint32_t efeito_k;    // amostragem: máx de registros COM efeito por opcode (0 = traço estável)
    std::uint32_t _reservado2;
};

// Um por opcode disparado. Logo após ele, nesta ordem:
//   1) msg_tam bytes  — snapshot PRÉ da msg (rcx)
//   2) n_eventos × Evento (48B cada)
//   3) n_snaps  × (SnapCab 16B + len bytes PRÉ + len bytes PÓS)
struct HdlrReg {
    std::uint32_t opcode;      // [msg+4]
    std::uint32_t _reservado;
    std::uint64_t msg_ptr;     // rcx na entrada de F2 (normaliza offsets)
    std::uint32_t msg_tam;     // bytes do snapshot da msg (teto 0x400; NÃO é o tamanho do tipo)
    std::uint32_t n_eventos;
    std::uint32_t n_snaps;
    std::int32_t ret_final;    // retorno (eax) de F2
};

// §Efeito: uma sub-chamada externa do case (v1: trampolins, 1 call).
struct Evento {
    std::uint64_t alvo_va;     // VA da função chamada (handler_real), base canônica
    std::uint64_t args[4];     // rcx, rdx, r8, r9 na entrada (win64 int-regs)
    std::uint64_t ret;         // rax no retorno
};

// §Efeito: uma região de memória que o handler alterou (captura dinâmica por fecho
// de ponteiros). Seguem len bytes PRÉ e len bytes PÓS. base_ptr em VA de runtime do
// jogo (NÃO normalizada: é heap; o replay casa por correspondência, não por offset fixo).
struct SnapCab {
    std::uint64_t base_ptr;    // endereço da região no processo capturado
    std::uint32_t len;         // bytes (seguem 2*len: pré, depois pós)
    std::uint32_t _reservado;
};

#pragma pack(pop)

static_assert(sizeof(HdlrCabecalho) == 64, "HdlrCabecalho");
static_assert(sizeof(HdlrReg) == 32, "HdlrReg");
static_assert(sizeof(Evento) == 48, "Evento");
static_assert(sizeof(SnapCab) == 16, "SnapCab");

}  // namespace d3priv::trace

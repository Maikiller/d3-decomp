#pragma once

// Fase 3b — formato do traço de "sequência de sub-chamadas" do motor de mensagem.
// Um registro por chamada de msg_ler: o cabeçalho, seguido de n_eventos eventos
// na ordem em que o motor chamou as folhas. Um evento DEC é seguido, no fluxo, por
// `dec_tam` bytes: o snapshot da struct msg logo após o decode (para o replay
// reconstruir o estado que alimenta os casos especiais).
//
// Little-endian, empacotado. Compartilhado entre o capturador (DLL) e o replay.

#include <cstdint>

namespace d3priv::trace {

enum EvTipo : std::uint8_t {
    // Lado de leitura (msg_ler, versao 1). O evento DEC traz, no fluxo, dec_tam bytes.
    kEvGMI = 0,   // get_message_info: a=tipo_va, b=tam, c=ret_gmi, d=nome_va
    kEvFRR = 1,   // field_reader_raiz: a=tipo_va, b=extra_va
    kEvDEC = 2,   // decode: a=tipo_va, b=r, c=pos_bits_pos, d=dec_tam (bytes de msg seguem)
    kEvBLOB = 3,  // bits_ler_blob: a=offset_out, b=n_bytes, c=pos_bits_depois, d=ret
    kEvATTR = 4,  // attr_ler: a=offset_out, b=pos_bits_depois, c=ret
    // Lado de envio (msg_gravar, versao 2). A msg de entrada vem no snapshot no
    // inicio do registro (SeqReg.msg_tam bytes logo apos o SeqReg); os eventos de
    // envio nao carregam bytes. Os offsets sao posicoes DENTRO dessa msg.
    kEvENC = 5,    // encode (vtbl+0x100): a=tipo_va, b=r, c=pos_bits_pos
    kEvWBLOB = 6,  // bits_gravar_blob: a=offset_src, b=n_bytes, c=pos_bits_depois
    kEvWATTR = 7,  // attr_gravar: a=offset_src, b=pos_bits_depois, c=ret
};

#pragma pack(push, 1)

// Magic do arquivo de sequência: "D3SEQ\0\0\0".
struct SeqCabecalho {
    char magic[8];           // "D3SEQ\0\0\0"
    std::uint32_t versao;    // 1 = leitura (msg_ler); 2 = envio (msg_gravar)
    std::uint32_t _reservado;
    std::uint8_t sha_exe[32];
    std::uint64_t base_imagem;  // base canônica usada na normalização (0x140000000)
};

// Um registro = uma chamada de msg_ler (v1) ou msg_gravar (v2).
// v2: logo após o SeqReg vêm msg_tam bytes = snapshot da msg de entrada; depois os
// eventos. v1: msg_tam é 0 (o snapshot vem embutido no evento DEC).
struct SeqReg {
    std::uint32_t opcode;
    std::int32_t ret_final;
    std::uint64_t pos_bits_ini;
    std::uint64_t pos_bits_fim;
    std::uint64_t limite_bits;  // do stream (constante na chamada); p/ reproduzir bytes_livres
    std::uint32_t n_eventos;
    std::uint32_t msg_tam;  // v2: bytes da msg de entrada após o SeqReg; v1: 0
};

// Um evento (folha chamada no nível do motor). Campos interpretados por `tipo`.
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

#pragma once

// Fase 3b (rede): helpers de serializacao de mensagem. Puros: operam na struct
// recebida e apenas LEEM um global do exe (VA canonico, base 0x140000000).

#include "d3priv/abi.hpp"

#include <cstdint>

namespace d3priv {

// 0x140189920: zera os campos do leitor. Bytes 0x14-0x17, 0x34-0x37, 0x64-0x67
// e 0x7d-0x7f NAO sao escritos (ficam como estavam).
void D3_MSABI field_reader_init(void* r);

// 0x140189640: init + nome em +0x7c (string, ate 63 chars + NUL) + tipo em +8.
// Com extra != nullptr, r precisa ter pelo menos 0xbc bytes.
void* D3_MSABI field_reader_raiz(void* r, const void* tipo, const void* extra);

}  // namespace d3priv

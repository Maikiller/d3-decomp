// GetMessageInfo (RVA 0x8a6e00): opcode de rede -> descritor de tipo, tamanho e nome.
#pragma once

#include <cstdint>

namespace d3priv {

// Devolve 1 se o opcode tem tipo. Senão devolve 0, zera *out_tipo e *out_tam e
// NÃO toca *out_nome. out_tipo/out_nome são endereços do exe (base 0x140000000).
int get_message_info(int opcode, const void** out_tipo, std::int32_t* out_tam,
                     const char** out_nome) noexcept;

}  // namespace d3priv

// GetMessageInfo (RVA 0x8a6e00): network opcode -> type descriptor, size and name.
#pragma once

#include <cstdint>

namespace d3priv {

// Returns 1 if the opcode has a type. Otherwise returns 0, zeroes *out_tipo and *out_tam and
// does NOT touch *out_nome. out_tipo/out_nome are exe addresses (base 0x140000000).
int get_message_info(int opcode, const void** out_tipo, std::int32_t* out_tam,
                     const char** out_nome) noexcept;

}  // namespace d3priv

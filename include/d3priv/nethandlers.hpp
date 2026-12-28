#pragma once

// Network "recv handlers" of the thin setter type (Diablo III 2.8.0 x64).
//
// Each original is "call get_singleton; MOV [rax+off], value; RET". Here the singleton
// arrives ready in `base`: only the 4-byte write is reimplemented.
// The meaning of the fields is still unknown.

#include <cstdint>

namespace d3priv {

// 0x1401ca030  getter 0x1401c96b0, dword [base+0x120] = value (RCX in the original)
void recv_endoftick(std::uint8_t* base, std::uint32_t valor) noexcept;

// 0x1401c2330  getter 0x14073f020, dword [base+0xd694] = value (RDX in the original)
void recv_playerintval(std::uint8_t* base, std::uint32_t valor) noexcept;

// 0x140261860  getter 0x140778500, dword [base+0x40] = value (RDX in the original)
void recv_worldstatus(std::uint8_t* base, std::uint32_t valor) noexcept;

}  // namespace d3priv

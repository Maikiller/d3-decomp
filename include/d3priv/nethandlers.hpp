#pragma once

// "Recv handlers" de rede do tipo setter fino (Diablo III 2.8.0 x64).
//
// Cada original é "call get_singleton; MOV [rax+off], valor; RET". Aqui o singleton
// chega pronto em `base`: só a escrita de 4 bytes é reimplementada.
// O significado dos campos ainda é desconhecido.

#include <cstdint>

namespace d3priv {

// 0x1401ca030  getter 0x1401c96b0, dword [base+0x120] = valor (RCX no original)
void recv_endoftick(std::uint8_t* base, std::uint32_t valor) noexcept;

// 0x1401c2330  getter 0x14073f020, dword [base+0xd694] = valor (RDX no original)
void recv_playerintval(std::uint8_t* base, std::uint32_t valor) noexcept;

// 0x140261860  getter 0x140778500, dword [base+0x40] = valor (RDX no original)
void recv_worldstatus(std::uint8_t* base, std::uint32_t valor) noexcept;

}  // namespace d3priv

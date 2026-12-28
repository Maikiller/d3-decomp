// Recv handlers setter fino. Contrato e proveniência: include/d3priv/nethandlers.hpp.

#include "d3priv/nethandlers.hpp"

#include <cstring>

namespace d3priv {

// 0x1401ca030
void recv_endoftick(std::uint8_t* base, std::uint32_t valor) noexcept {
    std::memcpy(base + 0x120, &valor, sizeof valor);
}

// 0x1401c2330
void recv_playerintval(std::uint8_t* base, std::uint32_t valor) noexcept {
    std::memcpy(base + 0xd694, &valor, sizeof valor);
}

// 0x140261860
void recv_worldstatus(std::uint8_t* base, std::uint32_t valor) noexcept {
    std::memcpy(base + 0x40, &valor, sizeof valor);
}

}  // namespace d3priv

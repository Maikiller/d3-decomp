// Getters de OnlineService::. Contrato e proveniência: include/d3priv/online_svc.hpp.

#include "d3priv/online_svc.hpp"

#include <cstddef>
#include <cstring>

namespace d3priv {
namespace {

template <class T>
T le_campo(const unsigned char* self, std::size_t off) noexcept {
    T v;
    std::memcpy(&v, self + off, sizeof v);
    return v;
}

}  // namespace

// 0x1402551a0
std::uint32_t os_party_campo_958(const unsigned char* self) noexcept {
    return le_campo<std::uint32_t>(self, 0x958);
}

// 0x140573040
std::uint32_t os_service_campo_438(const unsigned char* self) noexcept {
    return le_campo<std::uint32_t>(self, 0x438);
}

// 0x14061fa60
std::uint32_t os_party_campo_7f8(const unsigned char* self) noexcept {
    return le_campo<std::uint32_t>(self, 0x7f8);
}

// 0x140693640
std::uint32_t os_groups_campo_688(const unsigned char* self) noexcept {
    return le_campo<std::uint32_t>(self, 0x688);
}

// 0x1407ee8a0
std::uint8_t os_achievements_campo_d0(const unsigned char* self) noexcept {
    return le_campo<std::uint8_t>(self, 0xd0);
}

// 0x1404a2b10
bool os_client_campo_164_eq0(const unsigned char* self) noexcept {
    return le_campo<std::uint32_t>(self, 0x164) == 0;
}

// 0x1405ede30
bool os_chat_arg_campo_8_eq2(const unsigned char* obj) noexcept {
    return le_campo<std::uint32_t>(obj, 0x8) == 2;
}

// 0x14061ef40
bool os_party_campo_9e0_ne0(const unsigned char* self) noexcept {
    return le_campo<std::uint64_t>(self, 0x9e0) != 0;
}

// 0x14061ef80
bool os_party_campo_9f8_ne0(const unsigned char* self) noexcept {
    return le_campo<std::uint64_t>(self, 0x9f8) != 0;
}

// 0x14061fa50
bool os_party_campo_a08_ne0(const unsigned char* self) noexcept {
    return le_campo<std::uint64_t>(self, 0xa08) != 0;
}

// 0x1406201f0
bool os_party_campo_a00_ne0(const unsigned char* self) noexcept {
    return le_campo<std::uint64_t>(self, 0xa00) != 0;
}

// 0x14056fe10
std::uint64_t os_service_campo_c68(const unsigned char* self) noexcept {
    return le_campo<std::uint64_t>(self, 0xc68);
}

// 0x14051e660 (callee 0x1406e9e30 inline)
bool os_social_campo_b0_3dw_ne0(const unsigned char* self) noexcept {
    return le_campo<std::uint32_t>(self, 0xb0) != 0 && le_campo<std::uint32_t>(self, 0xb4) != 0 &&
           le_campo<std::uint32_t>(self, 0xb8) != 0;
}

// 0x140677430 (callee 0x1406e9e10 inline)
bool os_guild_campo_10_eq0_ou_2f8_ne0(const unsigned char* self) noexcept {
    if (le_campo<std::uint64_t>(self, 0x10) == 0) return true;
    return le_campo<std::uint32_t>(self, 0x2f8) != 0 || le_campo<std::uint32_t>(self, 0x2fc) != 0 ||
           le_campo<std::uint32_t>(self, 0x300) != 0 || le_campo<std::uint32_t>(self, 0x304) != 0;
}

// 0x140616100  lea rax,[rcx+0xa40]; ret
const void* os_party_ptr_a40(const unsigned char* self) noexcept { return self + 0xa40; }

// 0x14063a1c0  lea rax,[rcx+0x568]; ret
const void* os_social_ptr_568(const unsigned char* self) noexcept { return self + 0x568; }

// 0x1406b2fc0  lea rax,[rcx+0x2f0]; ret
const void* os_store_ptr_2f0(const unsigned char* self) noexcept { return self + 0x2f0; }

}  // namespace d3priv

#pragma once

// Pure getters (scalars and predicates) of OnlineService:: (Diablo III 2.8.0 x64).
//
// Each scalar getter is "MOV(ZX) EAX, [RCX+off]; RET" (offset and width confirmed in the
// pseudocode and in the instructions). `self` is the object, treated as opaque.
// The simple predicates are "CMP [reg+off], k; SETZ/SETNZ AL; RET"; the compound ones
// carry the condition in each one's comment.
// The meaning of the fields is still unknown: the name carries class + offset.

#include <cstdint>

namespace d3priv {

// 0x1402551a0  OnlineService::BnetParty, dword [this+0x958]
[[nodiscard]] std::uint32_t os_party_campo_958(const unsigned char* self) noexcept;

// 0x140573040  OnlineService::BnetService, dword [this+0x438]
[[nodiscard]] std::uint32_t os_service_campo_438(const unsigned char* self) noexcept;

// 0x14061fa60  OnlineService::BnetParty, dword [this+0x7f8]
[[nodiscard]] std::uint32_t os_party_campo_7f8(const unsigned char* self) noexcept;

// 0x140693640  OnlineService::BnetGroups, dword [this+0x688]
[[nodiscard]] std::uint32_t os_groups_campo_688(const unsigned char* self) noexcept;

// 0x1407ee8a0  OnlineService::Achievements, byte [this+0xd0]
[[nodiscard]] std::uint8_t os_achievements_campo_d0(const unsigned char* self) noexcept;

// 0x1404a2b10  OnlineService::ClientService, dword [this+0x164] == 0
[[nodiscard]] bool os_client_campo_164_eq0(const unsigned char* self) noexcept;

// 0x1405ede30  OnlineService::BnetChat, dword [rdx+0x8] == 2
// `this` (RCX) is ignored; the object read is the 2nd argument (RDX).
[[nodiscard]] bool os_chat_arg_campo_8_eq2(const unsigned char* obj) noexcept;

// 0x14061ef40  OnlineService::BnetParty, qword [this+0x9e0] != 0
[[nodiscard]] bool os_party_campo_9e0_ne0(const unsigned char* self) noexcept;

// 0x14061ef80  OnlineService::BnetParty, qword [this+0x9f8] != 0
[[nodiscard]] bool os_party_campo_9f8_ne0(const unsigned char* self) noexcept;

// 0x14061fa50  OnlineService::BnetParty, qword [this+0xa08] != 0
[[nodiscard]] bool os_party_campo_a08_ne0(const unsigned char* self) noexcept;

// 0x1406201f0  OnlineService::BnetParty, qword [this+0xa00] != 0
[[nodiscard]] bool os_party_campo_a00_ne0(const unsigned char* self) noexcept;

// 0x14056fe10  OnlineService::BnetService, qword [this+0xc68]
[[nodiscard]] std::uint64_t os_service_campo_c68(const unsigned char* self) noexcept;

// 0x14051e660  OnlineService::BnetSocial, the 3 dwords at [this+0xb0..0xbb] != 0
[[nodiscard]] bool os_social_campo_b0_3dw_ne0(const unsigned char* self) noexcept;

// 0x140677430  OnlineService::BnetGuild, qword [this+0x10] == 0, or any of the 4 dwords
// at [this+0x2f8..0x307] != 0
[[nodiscard]] bool os_guild_campo_10_eq0_ou_2f8_ne0(const unsigned char* self) noexcept;

// Getters that return the ADDRESS this+off (lea rax,[rcx+off]; ret). The replay validates
// the offset, not the absolute pointer.
// 0x140616100  OnlineService::BnetParty  -> this+0xa40
[[nodiscard]] const void* os_party_ptr_a40(const unsigned char* self) noexcept;
// 0x14063a1c0  OnlineService::BnetSocial -> this+0x568
[[nodiscard]] const void* os_social_ptr_568(const unsigned char* self) noexcept;
// 0x1406b2fc0  OnlineService::BnetStore  -> this+0x2f0
[[nodiscard]] const void* os_store_ptr_2f0(const unsigned char* self) noexcept;

}  // namespace d3priv

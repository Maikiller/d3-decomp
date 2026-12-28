#pragma once

// Diablo III 2.8.0 (x64) CRC-32.
//
// OFFSET: 0x140c24b70  (statically confirmed: the only routine that references the
//                       standard 256-entry table at 0x141184a10, generated with the
//                       reflected polynomial 0xEDB88320).
// Name: HYPOTHESIS "crc32" until REA confirms the prototype, the callers and the exact
//        variant (input/output inversion and what it does with size 0 / null pointer).
//
// Prototype observed in the prologue (push rdi; lea rdi,[table]; mov r11,r8; mov r10,rdx):
//   rcx = current crc (seed), rdx = data pointer, r8 = size in bytes.
//   Return (eax) = updated crc. The routine appears to be a chainable "update".
//
// The table is generated at compile time by the code itself (public knowledge
// of the algorithm); no byte of the executable is copied into the repository.

#include <cstddef>
#include <cstdint>

namespace d3priv {

// zlib form, identical to the original routine: inverts the seed on input, processes
// with the reflected table and inverts on output. Chainable like zlib: the return of
// one chunk goes in as the seed of the next (starting at 0).
[[nodiscard]] std::uint32_t crc32_update(std::uint32_t seed, const void* data, std::size_t len) noexcept;

// CRC-32 of a buffer (zlib convention: initial seed 0). Convenience.
[[nodiscard]] std::uint32_t crc32(const void* data, std::size_t len) noexcept;

}  // namespace d3priv

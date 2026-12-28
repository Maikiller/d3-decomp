#pragma once

// Phase 3b (network): message serialization helpers. Pure: they operate on the received
// struct and only READ one global of the exe (canonical VA, base 0x140000000).

#include "d3priv/abi.hpp"

#include <cstdint>

namespace d3priv {

// 0x140189920: zeroes the reader fields. Bytes 0x14-0x17, 0x34-0x37, 0x64-0x67
// and 0x7d-0x7f are NOT written (they stay as they were).
void D3_MSABI field_reader_init(void* r);

// 0x140189640: init + name at +0x7c (string, up to 63 chars + NUL) + type at +8.
// With extra != nullptr, r needs to have at least 0xbc bytes.
void* D3_MSABI field_reader_raiz(void* r, const void* tipo, const void* extra);

}  // namespace d3priv

#pragma once

// ABI portability between the runners (Linux, g++/clang) and version.dll
// (Windows, MSVC). The core code calls exe pointers with the Win64 convention
// ("ms_abi"): on GCC/Clang that needs the attribute; on MSVC x64 it is already the
// native convention, so the macro is empty.

#if defined(_MSC_VER)
#define D3_MSABI
#else
#define D3_MSABI __attribute__((ms_abi))
#endif

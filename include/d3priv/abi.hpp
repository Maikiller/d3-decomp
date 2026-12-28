#pragma once

// Portabilidade de ABI entre os runners (Linux, g++/clang) e a version.dll
// (Windows, MSVC). O código do núcleo chama ponteiros do exe na convenção Win64
// ("ms_abi"): no GCC/Clang isso exige o atributo; no MSVC x64 essa já é a
// convenção nativa, então a macro fica vazia.

#if defined(_MSC_VER)
#define D3_MSABI
#else
#define D3_MSABI __attribute__((ms_abi))
#endif

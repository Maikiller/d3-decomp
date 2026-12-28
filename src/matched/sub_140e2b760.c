typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
#pragma code_seg(".aux")
struct S{ u64 v; char f; ~S(); __forceinline S(u64 x):v(x),f(1){} };
#pragma code_seg()
S sub_140e2b760(u64 *a){ return S(*a); }

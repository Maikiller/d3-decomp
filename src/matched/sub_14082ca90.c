typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Q { u64 a, b, c; int d; __forceinline Q() : a(0), b(0), c(0), d(0) {} ~Q(); };
struct S { u64 pad; Q q; S(); };
#pragma code_seg()
S::S() {}

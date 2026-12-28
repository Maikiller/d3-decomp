typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Li { void *b, *c; __forceinline Li() : b(this), c(this) {} ~Li(); };
struct S { Li i; S(); };
#pragma code_seg()
S::S() {}

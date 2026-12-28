typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct L { L *p, *n; __forceinline void init() { p = this; n = this; } };
struct Z { u64 a, b; L l; __forceinline Z() : a(0), b(0) { *(u64 volatile *)&l.n = 0; l.init(); } ~Z(); };
struct S { Z z; S(); };
#pragma code_seg()
S::S() {}

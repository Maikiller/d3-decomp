typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Mi { u64 n; void *a, *b; __forceinline Mi() : n(8) { b = 0; a = 0; } ~Mi(); };
struct M { Mi i; float f; __forceinline M() { f = 1.0f; } ~M(); };
struct S { M a, b, c, d, e; u64 x; M g; S(); };
#pragma code_seg()
S::S() : x(0) {}

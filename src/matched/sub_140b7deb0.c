typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
struct V16 { float f[4]; };
#pragma code_seg(".aux")
struct L { L *p, *n; __forceinline L() { p = this; n = this; } ~L(); };
struct S { u64 a; u64 p8, p10; L l; u64 f28, f30, f38, f40, f48, f50, f58, f60, f68; V16 v70; u64 f80, f88; u32 f90, f94; u8 f98, f99, f9a, f9b;
  S(u64 x, V16 *r8, u8 r9, u64 a5, u32 a6, u64 a7, u64 *a8, u64 *a9, u64 a10, u8 a11, u8 a12, u32 a13, u64 a14, u64 a15, u64 a16); };
#pragma code_seg()
S::S(u64 x, V16 *r8, u8 r9, u64 a5, u32 a6, u64 a7, u64 *a8, u64 *a9, u64 a10, u8 a11, u8 a12, u32 a13, u64 a14, u64 a15, u64 a16)
    : a(0), l(), f28(x), f30(a5), f38(a7), f40(a16), f48(0), f50(a10), f60(a14), f68(a15), v70(*r8), f80(*a8), f88(*a9), f90(a6), f94(a13), f98(r9), f99(a12), f9a(a11 | 2), f9b(1) {}

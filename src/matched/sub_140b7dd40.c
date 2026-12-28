typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
struct V16 { float f[4]; };
struct V40 { V16 a, b; double c; };
#pragma code_seg(".aux")
struct L { L *p, *n; __forceinline L() { p = this; n = this; } ~L(); };
struct S { u64 a; u64 p8, p10; L l; u64 f28, f30; V40 v38;  u64 f60, f68; V16 v70; u64 f80, f88; u32 f90, f94; u8 f98, f99, f9a, f9b;
  S(u64 x, V16 *r8, u8 r9, u64 a5, u32 a6, u64 *a7, u64 *a8, V40 *a9, u8 a10, u8 a11, u32 a12, u64 a13, u64 a14); };
#pragma code_seg()
S::S(u64 x, V16 *r8, u8 r9, u64 a5, u32 a6, u64 *a7, u64 *a8, V40 *a9, u8 a10, u8 a11, u32 a12, u64 a13, u64 a14)
    : a(0), l(), f28(x), f30(a5), v38(*a9), f60(a13), f68(a14), v70(*r8), f80(*a7), f88(*a8), f90(a6), f94(a12), f98(r9), f99(a11), f9a(a10), f9b(3) {}

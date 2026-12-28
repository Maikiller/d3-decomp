typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#pragma code_seg(".aux")
struct Str { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str() { size = 0; p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
struct S { u32 id; u64 a0,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11,a12,a13; Str s; u32 n; u32 n2; bool b1; u8 p1[7]; bool b2; u8 p2[7]; bool b3; u8 p3[7]; u32 x; u32 y; u64 c, d, e; S(); };
#pragma code_seg()
S::S() : id(0xffffffff), a0(0),a1(0),a2(0),a3(0),a4(0),a5(0),a6(0),a7(0),a8(0),a9(0),a10(0),a11(0),a12(0),a13(0), n(0), b1(0), b2(0), b3(0), x(0xffffffff), y(0), c(0), d(0), e(0) {}

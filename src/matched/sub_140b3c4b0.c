typedef unsigned __int64 u64; typedef unsigned char u8;
#pragma code_seg(".aux")
struct Str { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str() { size = 0; p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
struct Str0 { char *p; u64 size; struct C { u64 cap:63, top:1; } c; char buf[16]; __forceinline Str0() { size = 0; p = buf; c.cap = 15; c.top = 1; buf[0] = 0; } ~Str0(); };
#pragma code_seg()
struct S { Str0 s0; Str s1,s2,s3,s4; u64 a0,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11; S(); };
S::S() :  a0(0), a1(0), a2(0), a3(0), a4(0), a5(0), a6(0), a7(0), a8(0), a9(0), a10(0), a11(0) {}  /* sub_140b3c4b0 */

typedef unsigned __int64 u64; typedef unsigned char u8;
#pragma code_seg(".aux")
struct Str { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str() { size = 0; p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
#pragma code_seg()
struct S { int h, g; Str s0,s1,s2,s3,s4,s5,s6,s7,s8; u8 b; S(); };
S::S() : h(1), g(0), b(0) {}  /* sub_140b22160 */

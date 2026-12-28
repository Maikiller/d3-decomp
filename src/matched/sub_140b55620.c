typedef unsigned __int64 u64; typedef unsigned char u8;
#pragma code_seg(".aux")
struct Str { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str() { size = 0; p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
#pragma code_seg()
struct S { int type; u64 v; Str s; u64 a, b, c; S(); };
S::S() : type(0), s(), a(0), b(0), c(0) {}  /* sub_140b55620 */

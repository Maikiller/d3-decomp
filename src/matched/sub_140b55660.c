typedef unsigned __int64 u64; typedef unsigned char u8;
#pragma code_seg(".aux")
struct Str { char *p; u64 size; u64 cap; char buf[16]; __forceinline Str() { size = 0; p = buf; cap = 0x800000000000000fULL; buf[0] = 0; } ~Str(); };
#pragma code_seg()
struct S { int type; union { u8 v; u64 q; }; Str s; u64 a, bb, c; S(u8 x); };
S::S(u8 x) : type(1), v(x), s(), a(0), bb(0), c(0) {}  /* sub_140b55660 */

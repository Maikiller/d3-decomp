typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Str { u64 cap; char *p; char buf[0x400];
  __forceinline Str() : p(buf) { cap = 0x400; } ~Str(); };
struct V { Str s; u64 len; __forceinline V() { len = 0; *s.p = 0; } ~V(); };
struct T { V v; int a; u64 b; T(); };
#pragma code_seg()
T::T() : a(0), b(0) {}

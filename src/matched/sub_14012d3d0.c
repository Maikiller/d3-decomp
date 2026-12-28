typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <string.h>
#pragma code_seg(".aux")
struct Str { char buf[16]; u64 size; u64 cap; __forceinline Str() { memset(buf, 0, 16); size = 0; cap = 15; buf[0] = 0; } ~Str(); };
struct S { u64 v; Str s; S(); };
#pragma code_seg()
S::S() : v(0), s() {}

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <string.h>
void sub_1403c47d0(char *o) { D(o,0xb58) = -1; memset(o+0xb68, 0, 8); Q(o,0xb60) = ~0ULL; }

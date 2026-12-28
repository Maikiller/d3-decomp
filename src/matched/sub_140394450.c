typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <string.h>
int sub_140394450(void *u, char *o) { D(o,0x10) = 0x400; memset(o+8, 0, 8); D(o,0x14) = 0x300; D(o,0x18) = 0x400; D(o,0x1c) = 0x300; D(o,0x20) = 0x400; D(o,0x24) = 0x300; Q(o,0x2c) = 0x20; return 1; }

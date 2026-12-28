typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <string.h>
void sub_140175490(void*,int);
void sub_140568710(void *a, char *p){ sub_140175490(p,0xa8); D(p,0x14)=0x41200000; memset(p+0xc,0,8); D(p,0x18)=0x428c0000; D(p,0x1c)=0x3f800000; D(p,0x20)=1; Q(p,0x5c)=1; D(p,0x88)=0x78; D(p,0x2c)=0xc0400000; }

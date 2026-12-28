typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <string.h>
void sub_140175490(void*,int);
void sub_1405a1c20(void *a, char *p){ sub_140175490(p,0x44); D(p,0xc)=0x20004; memset(p+0x20,0,4); D(p,0x10)=3; D(p,0x14)=0x3e99999a; Q(p,0x18)=0x3dcccccd; D(p,0x24)=0x3c23d70a; *(u16*)(p+0x28)=0xffbf; }

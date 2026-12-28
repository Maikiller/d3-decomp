typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#include <stdlib.h>
int sub_1401eb750(void *c, int *d)
{
 int t=I(c,0x4b8);
 if(t>0 && abs(d[0]-I(c,0x4b0))<=t) return abs(d[1]-I(c,0x4b4))>t;
 return 1;
}

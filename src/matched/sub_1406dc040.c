typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void *sub_1406dc040(u64 *p){ p[0]=~0ULL; F(u32,p,0x14)=0; p[3]=0; p[4]=0; p[1]=~0ULL; F(u32,p,0x10)=0xffffffff; return p; }

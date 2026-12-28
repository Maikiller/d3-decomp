typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void *sub_1407366f0(char *p){ F(u16,p,0)=0xffff; F(u64,p,8)=0; return p; }

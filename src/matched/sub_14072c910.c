typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_14072c910(char *p){ F(int,p,0x18)=-1; F(u32,p,0x14)=0; *(volatile int*)(p+0x1c)=0; F(u32,p,0x24)=0; F(int,p,0x20)=-1; *(volatile u32*)(p+0x10)=0; }

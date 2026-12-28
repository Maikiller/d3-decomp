typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_14072cc20(char *p){ F(u64,p,0x14)=0; F(u32,p,0x1c)=0; F(u64,p,0x20)=0; F(u32,p,0x28)=0; F(u32,p,0x10)=0; }

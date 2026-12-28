typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void *sub_1406d7dd0(char *o, u64 *d, u64 *c, u32 *e, u32 *f){ F(u64,o,0)=*d; F(u32,o,0xc)=*f; F(u32,o,0x10)=*e; F(u64,o,0x18)=*c; return o; }

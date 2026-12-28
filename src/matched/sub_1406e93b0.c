typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_1406e93b0(char *o, char *s){ F(u64,o,0)=F(u64,s,0x40); F(u64,o,8)=F(u64,s,0x48); F(u32,o,0x10)=F(u32,s,0x34); }

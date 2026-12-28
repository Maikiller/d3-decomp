typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d291f0(u8*c){F(u32,c,0x3c)=(F(u32,c,0x3c)&0xffffff6f)|0x40;return 0;}

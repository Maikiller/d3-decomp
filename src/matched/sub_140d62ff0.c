typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u32 sub_140d62ff0(u8**c){u8*p=*c;return p[0xe]|(p[0xf]<<8)|(p[0x10]<<16)|(p[0x11]<<24);}

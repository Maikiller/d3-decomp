typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u8*sub_140cbad70(u8*c){F(u64,c,0x34)=0x3f800000;F(u64,c,0)=0;F(u64,c,8)=0;F(u64,c,0x10)=0;F(u64,c,0x18)=0;F(u32,c,0x20)=0;F(u32,c,0x30)=0;F(u64,c,0x48)=0;F(u32,c,0x68)=0;F(float,c,0x50)=1.0f;F(u64,c,0x60)=0x3f800000;return c;}

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d59540(u8*c){F(u32,c,0x228)=0xffffffff;F(u64,c,0x238)=0;F(u32,c,0x210)=0;F(u64,c,0x220)=0;F(u64,c,0x218)=0;F(u32,c,0xa4)=0;F(u64,c,0x48)=0;F(u64,c,0x40)=0;F(u64,c,0x20)=0;F(u64,c,0x18)=0;F(u64,c,0x10)=0;F(u64,c,8)=0;F(u8,c,0x50)=0;F(u16,c,0x30)=0;F(u64,c,0x38)=0;F(u32,c,0x2c)=0x100000;F(u32,c,0x28)=0x100000;}

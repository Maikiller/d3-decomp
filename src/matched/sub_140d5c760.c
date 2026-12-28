typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d5c760(u8*c){F(u32,c,0x40)=0x67452301;F(u32,c,0x54)=0;F(u64,c,0x58)=0;F(u64,c,0x60)=0;F(u32,c,0x44)=0xefcdab89;F(u32,c,0x48)=0x98badcfe;F(u64,c,0x4c)=0x10325476;}

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d14a80(u8*c,u64 d){F(u64,c,0x248)=0x7fffffff;F(u32,c,0x244)=0;F(u64,c,0x220)=0;F(u64,c,0x210)=d;}

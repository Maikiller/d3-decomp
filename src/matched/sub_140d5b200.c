typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d5b200(u8*c){F(u64,c,0)=0;F(u64,c,8)=0;F(u32,c,0x10)=0;}

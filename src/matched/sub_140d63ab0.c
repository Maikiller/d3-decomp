typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d63ab0(u8*c){if(F(int,c,8)<0)return -1;F(u64,c,0xc)=0;F(u64,c,0x14)=0;F(u32,c,0x1c)=0;return 0;}

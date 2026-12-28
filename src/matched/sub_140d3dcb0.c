typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
s64 sub_140d3dcb0(u8*c){if(F(int,c,0x80)<2)return -131;return F(s64,c,0x10);}

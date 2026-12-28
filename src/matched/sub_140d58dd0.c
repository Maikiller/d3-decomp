typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d58dd0(u8*c,u8*out){if(F(u16,c,0x5c)&0x400)*out=F(int,c,0x228)==0;else *out=F(u32,F(u8*,c,0xb0),0x11628)>=F(u32,c,0x228);return 0;}
int zz2(u8*c,u64*out){if(!out)return 0x1f;*out=F(u64,c,0x238);return 0;}

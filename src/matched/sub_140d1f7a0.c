typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u16*sub_140d1f7a0(u16*d,u16*s,int n){u16*r=d;while(n--&&(*d++=*s++)!=0);return r;}

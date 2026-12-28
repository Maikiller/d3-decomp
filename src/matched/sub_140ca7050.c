typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u8*sub_140ca7050(u8*s){u8*p=s;while(*p){if((s8)*p>='a'&&(s8)*p<='z')*p-=0x20;p++;}return s;}

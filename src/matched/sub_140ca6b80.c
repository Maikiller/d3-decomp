typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
u8*sub_140ca6b80(u8*p){while(*p){if(*p!=0x20&&(u8)(*p-9)>1)break;p++;}return p;}

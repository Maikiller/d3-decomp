typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140ca5a80(u8*c,int d,u64*r){u64 v=((u64*)(c+0x3b8))[d];if(v){*r=v;return 0;}return 0x36;}

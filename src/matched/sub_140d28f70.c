typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d28f70(u8*c){int*p=F(int*,c,0x10);F(u64,c,0x48)=0;if(p)p[1]++;return 0;}
int zz2(u8*c,u8*o){if(!o)return 0x1f;*o=(F(u32,c,0x3c)>>5)&1;return 0;}
int zz3(u8*c,u64*o){if(!o)return 0x1f;*o=F(u64,c,0x48);return 0;}

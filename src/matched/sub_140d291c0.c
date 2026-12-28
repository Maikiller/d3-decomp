typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d291c0(u8*c,u8 d){u32 v=F(u32,c,0x3c);F(u32,c,0x3c)=d?(v|0x20):(v&0xffffffdf);return 0;}

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d2a420(u8*c,u32 i){if(i<=0x7e&&**(int**)c==9){((int*)(F(u8*,c,8)+0x340))[(int)i]=1;if(i==2)F(u64,F(u8*,c,8),0x548)=0;return 1;}return 0;}

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d28fd0(u8*c,int d,u64 e,u64 f){F(u32,c,0x54)=0xffffffff;F(u64,c,0x28)=0;F(u64,c,0x38)=0;F(u64,c,0x48)=0;F(u32,c,0x50)=0;F(u64,c,0x20)=f;F(u64,c,8)=e;F(int,c,0x40)=d;}
int zz2(u8*c,u8*o){if(!o)return 0x1f;*o=(F(u8,c,0x3c)&0x50)!=0;return 0;}
int zz3(u8*c,u8*o){if(!o)return 0x1f;*o=0;return 0;}

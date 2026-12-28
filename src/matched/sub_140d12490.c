typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
void sub_140d12490(u8*c,u8*n){u32 f=F(u32,n,0x18);u8*p;if(f&0x400)return;F(u32,n,0x18)=f|0x400;F(u8*,n,0x48)=F(u8*,c,0x18);F(u8*,c,0x18)=n;p=F(u8*,n,0x48);if(p)F(u8*,p,0x30)=n;F(u32,n,0x18)|=0x20;F(u64,n,0x30)=0;}

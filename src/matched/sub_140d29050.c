typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d29050(u8*c,u32 d,int n){u8*p=F(u8*,c,0x28);if(p){u32 l=F(u32,p,0x44);if(d<l&&d+n<=l){F(u32,c,0x58)=d;F(int,c,0x5c)=n;return 0;}}return 0x1f;}

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d0cf50(u8*c,int*d){if(!d)return 0x1f;{int v=F(int,c,0x180);F(u8,c,0x3c)=0;*d=v;*d=v-F(int,c,0x18c);}return 0;}

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d30b50(u8*c,int d){if(d){if(F(int,c,0x18)+d>F(int,c,0x1c))return -131;}F(int,c,0x18)+=d;return 0;}

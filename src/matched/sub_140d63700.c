typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
int sub_140d63700(u8*c){if(c&&F(u64,c,0)){F(u32,c,0x164)=0xffffffff;F(u64,c,0xc)=0;F(u64,c,0x2c)=0;F(u32,c,0x34)=0;F(u64,c,0x154)=0;F(u32,c,0x15c)=0;F(u64,c,0x168)=0;F(u64,c,0x170)=0;return 0;}return -1;}

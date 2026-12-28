typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
u8 sub_1408fd6d0(char *p)
{
 u32 n=U(p,0x20);
 return !(n&0xffffff00) && n && D(p,0x1c) && D(p,0x18);
}
u8 sub_1408fd6f0(char *p)
{
 u32 n=U(p,0x24);
 return !(n&0xffffff00) && n && D(p,0x20) && Q(p,0x18);
}

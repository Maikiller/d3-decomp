typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
void sub_14086a340(char *p)
{
 Q(p,0x14)=0;
 Q(p,0x1c)=0;
 Q(p,0x24)=0;
 Q(p,0x2c)=0;
 Q(p,0x34)=0;
 D(p,0x3c)=0;
 D(p,0x10)=0;
}

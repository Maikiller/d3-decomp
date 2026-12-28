typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
void sub_14086a3d0(char *p)
{
 Q(p,0x10)=0;
 D(p,0x80)=0;
 Q(p,0x18)=0;
 Q(p,0x20)=0;
 Q(p,0x28)=0;
 Q(p,0x48)=0;
 Q(p,0x68)=0;
 Q(p,0x70)=0;
 Q(p,0x78)=0;
}

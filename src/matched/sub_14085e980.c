typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
void sub_14085e980(char *p)
{
 Q(p,0x128)=0;
 Q(p,0x18)=0;
 Q(p,0x20)=0;
 Q(p,0x58)=0;
 Q(p,0x28)=0;
 Q(p,0x30)=0;
 Q(p,0x38)=0;
 Q(p,0x40)=0;
 Q(p,0x48)=0;
 Q(p,0x50)=0;
 Q(p,0x60)=0;
 Q(p,0x68)=0;
 Q(p,0x70)=0;
 Q(p,0x78)=0;
 Q(p,0x80)=0;
 Q(p,0x88)=0;
 Q(p,0x98)=0;
 Q(p,0x90)=0;
 Q(p,0xa0)=0;
 Q(p,0xb0)=0;
 Q(p,0xa8)=0;
 Q(p,0xc8)=0;
 Q(p,0xd0)=0;
 Q(p,0xd8)=0;
 Q(p,0xe0)=0;
 Q(p,0x110)=0;
 Q(p,0x10)=0;
}

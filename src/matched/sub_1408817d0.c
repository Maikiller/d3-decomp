typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(volatile u8*)((char*)(p)+(o)))
#define W(p,o) (*(volatile u16*)((char*)(p)+(o)))
#define D(p,o) (*(volatile int*)((char*)(p)+(o)))
#define U(p,o) (*(volatile u32*)((char*)(p)+(o)))
#define Q(p,o) (*(volatile u64*)((char*)(p)+(o)))
#define P(p,o) (*(char*volatile*)((char*)(p)+(o)))
#define F(p,o) (*(volatile float*)((char*)(p)+(o)))
void sub_1408817d0(char *p)
{
 Q(p,0x10)=0; Q(p,0x18)=0; D(p,0x28)=0; Q(p,0x20)=0; D(p,0x2c)=-1; Q(p,0x48)=0; D(p,0x50)=0;
}
void sub_1408817f0(char *p)
{
 Q(p,0x10)=0; W(p,0x20)=0; Q(p,0x18)=0;
}

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
void sub_1401f9e10(char *p, float *o)
{
 o[0]=F(p,0x498); o[1]=F(p,0x49c); o[2]=F(p,0x4a0); o[3]=F(p,0x4a4);
 o[0]+=F(p,0xc60)+F(p,0xba0); o[1]+=F(p,0xc64)+F(p,0xba4); o[2]-=F(p,0xc68)+F(p,0xba0); o[3]-=F(p,0xc6c)+F(p,0xba4);
 o[1]+=F(p,0xc1c); o[3]+=F(p,0xc1c);
}

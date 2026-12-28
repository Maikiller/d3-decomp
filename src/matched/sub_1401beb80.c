typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
int sub_1401beb80(char *c)
{
 u64 n=Q(c,0x28)-Q(c,0x20);
 if(n>Q(c,0x40)){ ((char*)Q(c,0x38))[n]=0; Q(c,0x40)=n; }
 return 0;
}

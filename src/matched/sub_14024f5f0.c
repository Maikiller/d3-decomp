typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
char *sub_14024f5f0(char *p, int h)
{
 if(h!=-1 && (u16)h<U(p,0x100)){ char *e=(char*)Q(p,0x120)+(u64)(u16)h*0x898; if(I(e,0x38)!=h) e=0; return e; }
 return 0;
}

typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u32* f(u32*p){*(u64*)(p+1)=0; Q(p,0x18)=0; Q(p,0xc)=0; Q(p,0x20)=0; D(p,0x14)=0; D(p,0x28)=0; p[0]=0; return p;}

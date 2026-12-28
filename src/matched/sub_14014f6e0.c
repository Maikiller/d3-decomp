typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u32 f(char*c,char*d,u32 fl){u32 fm=D(d,0x18); u32 r=0; if(fm&0xff00){ if(fm&0x1000000) r=0xc; else r=(u32)((Q(d,0x10)-1)/D(c,0x138))*4+0xc; } if((fl&0x20000) && r>0xc) r=0; return r;}

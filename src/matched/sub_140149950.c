typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u64 g(void*); u8 f(char*s){ if(PP(s,0x30) && !Q(s,0x330) && g(PP(s,0x30))) return (D(s,0x134)>>4)&1; return 0;}

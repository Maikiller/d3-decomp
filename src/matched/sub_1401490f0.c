typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u32 g(void*); void h(void*); u8 f(char*s){u32 r; if(D(s,0x70)>0) return 0; r=g(s); if(D(s,0x40)<r){D(s,0x40)=r; h(s);} return 1;}

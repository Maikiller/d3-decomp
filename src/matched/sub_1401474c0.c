typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
void g(u64); void h(void*); void k(void*); void d(void*,u64);
void f(char*s){g(Q(s,0x18)); if(PP(s,0x30)){h(PP(s,0x30)); {char*t=PP(s,0x30); if(t){k(t); d(t,8);}}}}

typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
u8 g(void*); u8 f(char*s){char*p=*(char**)PP(s,0x30); while(p){ if(!g(p)) return 0; {char*q=PP(p,0xd0); if(!q) break; q=PP(q,0x30); if(!q) return 0; p=*(char**)q;}} return 1;}

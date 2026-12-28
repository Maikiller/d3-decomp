typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
void cb(void); typedef void (*fn)(void*,u64,u64,u64); void f(void**p,u64 a,u64 b,u64 c){Q(p[1],0x78)=(u64)cb; ((fn)Q(p[0],8))(p,a,b,c);}

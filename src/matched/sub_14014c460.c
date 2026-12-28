typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
typedef struct N{void*d;u64 a,b;struct N*next;}N; void d(void*,u64); void g(void*); void f(void*u,N*p){while(p){N*c=p; p=c->next; g(c->d); d(c,0x20);}}

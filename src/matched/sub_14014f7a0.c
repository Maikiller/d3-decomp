typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define PP(p,o) (*(char**)((char*)(p)+(o)))
typedef struct{u32*b,*e,*c;}V; void g(V*,u32*,u32*); u8 f(char*s,u32 x){V*v=(V*)(s+8); if(v->e!=v->c){*v->e=x; v->e++; return 1;} g(v,v->e,&x); return 1;}

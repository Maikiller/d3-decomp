typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct N{struct N*a,*b;}N;
int sub_140ca33f0(u8*c,u8*d){N*n=(N*)(d+0x238),*h=(N*)(c+0x250);n->b=h->b;n->a=h;h->b=n;n->b->a=n;F(u8*,d,0x248)=d;return 0;}

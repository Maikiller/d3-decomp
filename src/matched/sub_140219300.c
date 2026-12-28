typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
typedef struct N { u64 pc; struct N *a; struct N *b; } N;
void sub_140219300(N **root, N *x)
{
 N *y=x->b, *t;
 x->b=y->a;
 t=y->a; if(t){ t->pc&=1; t->pc|=(u64)x; }
 y->pc^=(y->pc^x->pc)&~1ULL;
 if(x==*root) *root=y;
 else { N *p=(N*)(x->pc&~1ULL); if(x==p->a) p->a=y; else p->b=y; }
 y->a=x; x->pc&=1; x->pc|=(u64)y;
}

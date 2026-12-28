typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
typedef struct N { u64 pc; struct N *a; struct N *b; } N;
N *sub_140219980(N *x)
{
 N *y;
 if(x->b){ x=x->b; while(x->a) x=x->a; }
 else { y=(N*)(x->pc&~1ULL);
  while(x==y->b){ x=y; y=(N*)(y->pc&~1ULL); }
  if(x->b!=y) x=y; }
 return x;
}

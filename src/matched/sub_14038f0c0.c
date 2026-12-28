typedef unsigned u32; typedef unsigned long long u64;
void F(void*,int);
struct S { u32 a,b,c,d,e; };
struct O { u64 p; char q[0x10]; u32 w,h,w2,h2,n,x,y; };
int f(struct S* s, struct O* o){ F(o,0x34); o->p=0; o->w=s->a; o->h=s->b; o->w2=s->a; o->h2=s->b; o->n=s->c/s->d; if(s->e!=0x1c){ o->x=0; return 0; } *(u64*)&o->x=0x20; return 1; }

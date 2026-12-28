typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int a,b,c;} T; struct S{u64 q; int pad; T t; u8 c; u64 r;};
struct S* sub_140609300(struct S* s, u64* a, u64* b, u8* c, T* d){ s->q=*a; s->t.a=d->a; s->t.b=d->b; s->t.c=d->c; s->c=*c; s->r=*b; return s; }

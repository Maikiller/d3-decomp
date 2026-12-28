typedef __int64 s64;
#pragma pack(push,4)
typedef struct { s64 x,y; } P;
typedef struct { s64 a,b,c; int d; s64 e; int f; P g; char h,i; } T;
#pragma pack(pop)
typedef struct { void *a; void *b; T t; } O;
void *g1(void*); void *g2(void*); void *g3(void*);
char f(T **obj, O *out){ T *s; out->a=g1(obj); out->b=g2(obj); if(!out->b) out->b=g3(obj); s=*obj;
 out->t.a=s->a; out->t.b=s->b; out->t.c=s->c; out->t.d=s->d; out->t.e=s->e; out->t.f=s->f; out->t.g=s->g; out->t.h=s->h; out->t.i=s->i; return 1; }

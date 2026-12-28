typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct O O;
typedef struct V { void *a; char (*f)(O *, u64 *, int *); } V;
struct O { V *vt; };
typedef struct S { O *o; u64 p; int n; int total; char err; } S;
char sub_140af82d0(S *s)
{
    u64 t;
    if (s->o->vt->f(s->o, &t, &s->n)) {
        s->p = t;
        s->total += s->n;
        return 1;
    }
    s->err = 1;
    s->p = 0;
    s->n = 0;
    return 0;
}

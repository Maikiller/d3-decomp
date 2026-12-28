typedef unsigned __int64 u64;
typedef struct O O;
typedef struct V { void *a; void (*f)(O *, int, float); } V;
struct O { V *vt; };
char sub_140aa7f40(char *p, O *o)
{
    if (!p[0x14]) return 0;
    o->vt->f(o, 1, *(float *)(p + 8));
    return 1;
}

typedef struct O O;
typedef struct { void *a; void (*f)(O *, int, int); } V;
struct O { V *v; };
typedef struct { char pad[0x48]; O *p; int x; } S;
void sub_140de6d30(S *t, int x)
{
    if (t->p) {
        t->p->v->f(t->p, t->x, x);
        t->x = x;
    }
}

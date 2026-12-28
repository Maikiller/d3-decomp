struct O; struct V { void *p0,*p1,*p2; void (*f)(struct O*, void*); };
struct O { struct V *v; };
struct G { char pad[0x58]; struct O *o; };
extern struct G *g_1756f0;
void sub_1401756f0(void *a, struct O *b)
{
    if (a && g_1756f0) {
        if (!b) b = g_1756f0->o;
        b->v->f(b, a);
    }
}

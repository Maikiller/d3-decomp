struct G { char p[0x54]; int t; };
extern struct G *g_mgr;
struct T { int a; int b; int c; int d; int e; int f; __int64 g; int h; };
struct T *sub_1401bfac0(struct T *s, int a, int d) {
    s->a = a;
    s->b = g_mgr->t;
    s->c = 0;
    s->d = d;
    s->e = 0;
    s->f = -1;
    s->g = 0;
    s->h = 0;
    return s;
}

struct S { int a,b,c,d; __int64 e; int f,g; int h[11]; };
struct G { char pad[0x6c0]; S s; };
extern "C" G* g141672a68;
extern "C" S* f14035c910(S* out, void* a);
extern "C" void sub_14035d890(void* a)
{
    if (g141672a68) {
        S t;
        S* r = f14035c910(&t, a);
        G* g = g141672a68;
        g->s.a = r->a;
        g->s.b = r->b;
        g->s.c = r->c;
        g->s.d = r->d;
        g->s.e = r->e;
        g->s.f = r->f;
        g->s.g = r->g;
        S* q = r;
        g->s.h[0] = q->h[0];
        g->s.h[1] = q->h[1];
        g->s.h[2] = q->h[2];
        g->s.h[3] = q->h[3];
        g->s.h[4] = q->h[4];
        g->s.h[5] = q->h[5];
        g->s.h[6] = q->h[6];
        g->s.h[7] = q->h[7];
        g->s.h[8] = q->h[8];
        g->s.h[9] = q->h[9];
        g->s.h[10] = q->h[10];
    }
}

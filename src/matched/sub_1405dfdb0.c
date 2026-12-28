typedef struct { void *f, *e, *d, *c, *b; } S;
extern void *f_1f7cd0(void *a, S *s);
extern void *f_2c08d0(void *a, void *t);
extern void *f_569da0(void *a, void *t);
extern void *f_387a20(void *a, void *t);
extern void *f_569d90(void *a, void *t);
extern void *f_10e1b0(void *a, void *t);
extern void f_5df8f0(void *a, void *b, void *c, void *d, void *e, void *g, void *h);
void f(char *o, void *b, void *c, void *d, void *e, void *g)
{
    union { S s; char t; } u;
    void *r1, *r2, *r3, *r4, *r5;
    u.s.f = g;
    u.s.e = e;
    u.s.d = d;
    u.s.c = c;
    u.s.b = b;
    r1 = f_1f7cd0(o + 8, &u.s);
    r2 = f_2c08d0(o + 9, &u);
    r3 = f_569da0(o + 10, &u);
    r4 = f_387a20(o + 11, &u);
    r5 = f_569d90(o + 12, &u);
    f_5df8f0(*(void **)o, f_10e1b0(o + 16, &u), r5, r4, r3, r2, r1);
}

#include <string.h>
struct A { int a; __int64 b; int c; int d; void *e; A() : a(0), b(1), c(1), d(1), e(0) {} };
struct H { __int64 n; void *a; void *b; float f; H() : n(8), a(0), b(0), f(1.0f) {} };
struct Z { char z[0x60]; Z() { memset(z, 0, 0x60); } };
struct S {
    union { char z[0x60]; struct { char p[0x30]; char a[0x20]; } s; };
    void *q0, *q1, *q2, *q3;
    H h;
    void *q4;
    S();
};
inline void *operator new(size_t, void *p) { return p; }
S::S() : q0(0), q1(0), q2(0), q3(0), q4(0)
{
}
S *sub_14053e180(S *s)
{
    memset(s->z, 0, 0x60);
    new (s->s.a) A();
    s->q0 = 0; s->q1 = 0; s->q2 = 0; s->q3 = 0;
    new (&s->h) H();
    s->q4 = 0;
    return s;
}

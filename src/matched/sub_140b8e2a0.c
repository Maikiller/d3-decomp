extern "C" void sub_140b8e270(void *, void *, int);
extern "C" void *sub_140b8e240(void *, void *, int);
struct Src { void *a, *b; int c; };
struct M { __int64 v; __forceinline M(void *p, int n) { sub_140b8e270(this, p, n); } ~M(); };
struct sub_140b8e2a0 { M m; void *s; int n; sub_140b8e2a0(const Src &x); };
sub_140b8e2a0::sub_140b8e2a0(const Src &x) : m(x.a, x.c)
{
    s = sub_140b8e240(s, x.b, x.c);
    n = x.c;
}

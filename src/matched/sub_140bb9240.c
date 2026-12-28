extern "C" void sub_140bb9210(void *, void *, int);
extern "C" void *sub_140b85ee0(void *, void *, int);
struct Src { void *a, *b; int c; };
struct M { __int64 v; __forceinline M(void *p, int n) { sub_140bb9210(this, p, n); } ~M(); };
struct sub_140bb9240 { M m; void *s; int n; sub_140bb9240(const Src &x); };
sub_140bb9240::sub_140bb9240(const Src &x) : m(x.a, x.c)
{
    s = sub_140b85ee0(s, x.b, x.c);
    n = x.c;
}

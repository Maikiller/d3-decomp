extern "C" void sub_140b8d390(void *, void *, int);
extern "C" void *sub_140b8d210(void *, void *, int);
struct Src { void *a, *b; int c; };
struct M { __int64 v; __forceinline M(void *p, int n) { sub_140b8d390(this, p, n); } ~M(); };
struct sub_140b8d3c0 { M m; void *s; int n; sub_140b8d3c0(const Src &x); };
sub_140b8d3c0::sub_140b8d3c0(const Src &x) : m(x.a, x.c)
{
    s = sub_140b8d210(s, x.b, x.c);
    n = x.c;
}

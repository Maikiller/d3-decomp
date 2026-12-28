extern "C" void sub_140b8d2d0(void *, void *, int);
extern "C" void *sub_140b8d0c0(void *, void *, int);
struct Src { void *a, *b; int c; };
struct M { __int64 v; __forceinline M(void *p, int n) { sub_140b8d2d0(this, p, n); } ~M(); };
struct sub_140b8d300 { M m; void *s; int n; sub_140b8d300(const Src &x); };
sub_140b8d300::sub_140b8d300(const Src &x) : m(x.a, x.c)
{
    s = sub_140b8d0c0(s, x.b, x.c);
    n = x.c;
}

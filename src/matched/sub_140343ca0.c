struct K { unsigned c; __int64 b; };
struct E { int a; int pad; __int64 b; unsigned c; unsigned d; };
static __forceinline bool klt(const E &x, const E &y)
{
    if (x.c < y.c) return true;
    if (x.c != y.c) return false;
    return x.b < y.b;
}
static __forceinline bool keq(const E &x, const E &y) { return x.c == y.c && x.b == y.b; }
static __forceinline bool lt(const E &x, const E &y)
{
    if (x.a < y.a) return true;
    if (x.a != y.a) return false;
    if (klt(x, y)) return true;
    if (!keq(x, y)) return false;
    return x.d < y.d;
}
void sub_140343ca0(E *first, E *last)
{
    for (E *i = first + 1; i != last; ++i) {
        E v = *i;
        E *h = i;
        while (h != first && lt(v, h[-1])) { *h = h[-1]; --h; }
        *h = v;
    }
}

struct E { int a; int pad; __int64 b; unsigned c; unsigned d; };
static __forceinline bool lt(const E &x, const E &y)
{
    if (x.a < y.a) return true;
    if (x.a != y.a) return false;
    if (x.c < y.c) return true;
    if (x.c != y.c) return false;
    if (x.b < y.b) return true;
    if (x.b != y.b) return false;
    return x.d < y.d;
}
void sub_140344120(E *first, __int64 top, __int64 hole, E *val)
{
    for (__int64 i = (hole - 1) >> 1; hole > top; i = (hole - 1) >> 1) {
        if (!lt(first[i], *val)) break;
        first[hole] = first[i];
        hole = i;
    }
    first[hole] = *val;
}

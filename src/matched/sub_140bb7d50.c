struct E { unsigned a, x, c, d; bool f; };
static __forceinline bool lt(const E &a, const E &b)
{
    if (a.f && !b.f) return true;
    if (!a.f && b.f) return false;
    return a.x < b.x;
}
void sub_140bb7d50(E *first, __int64 top, __int64 hole, E *val)
{
    for (__int64 i = (hole - 1) >> 1; hole > top; i = (hole - 1) >> 1) {
        E &p = first[i];
        if (!lt(p, *val)) break;
        first[hole] = p;
        hole = i;
    }
    first[hole] = *val;
}

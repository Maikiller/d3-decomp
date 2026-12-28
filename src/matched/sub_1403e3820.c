struct It { void *cur; void **b; void **e; __forceinline It(){} };
struct M {
    unsigned __int64 n; void **bk;
    It begin();
};
It M::begin()
{
    It it;
    if (bk) {
        it.cur = *bk; it.b = bk; it.e = bk + n;
        if (!it.cur) {
            for (it.b++; it.b < it.e; it.b++) {
                it.cur = *it.b;
                if (it.cur) break;
            }
        }
    } else {
        It r; r.cur = 0; r.b = bk + n; r.e = bk + n; return r;
    }
    return it;
}

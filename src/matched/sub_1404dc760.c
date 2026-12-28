typedef unsigned long long u;
u *sub_1404dc760(u *a, u *b, u *c)
{
    if (*a < *b) {
        if (*b < *c)
            return b;
        if (*a < *c)
            return c;
        return a;
    }
    if (*a < *c)
        return a;
    return *b < *c ? c : b;
}

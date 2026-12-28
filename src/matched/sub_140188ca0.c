struct D { char pad[0x20]; unsigned int lo; char p1[4]; unsigned int hi; char p2[4]; unsigned int flags; char p3[0x18]; short bits; };
extern "C" unsigned int sub_140189c10(void *);
static __forceinline unsigned int rnd(void *r, unsigned int lo, unsigned int hi)
{
    unsigned int n = hi + 1;
    unsigned int v = sub_140189c10(r);
    return ((n & hi) ? v % n : v & hi) + lo;
}
extern "C" void sub_140188ca0(unsigned int *out, D *d, void *r)
{
    if (d->flags & 0x10)
        *out = rnd(r, d->lo, d->hi);
    else
        *out = sub_140189c10(r);
}

extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *);
extern "C" char g_140fd1b10[];
extern "C" int sub_140189ca0(void *, void *, __int64);
struct D { char pad[0x20]; int lo; char p1[4]; int hi; char p2[4]; unsigned int flags; char p3[0x18]; short bits; };
extern "C" int sub_140188b80(int *out, D *d, void *r)
{
    int v;
    int e = sub_140189ca0(r, &v, d->bits);
    if (e)
        return e;
    if (d->flags & 0x10) {
        v += d->lo;
        if (v < d->lo || v > d->hi) {
            if (sub_140170f40(2, 3, 0))
                sub_140170df0(2, 3, 0, g_140fd1b10);
            return 2;
        }
    }
    *out = v;
    return 0;
}

extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *);
extern "C" char g_140fd1b10[];
extern "C" int sub_140189ca0(void *, void *, __int64);
struct D { char pad[0x20]; float lo; char p1[4]; float hi; char p2[4]; unsigned int flags; char p3[0x18]; short bits; };
extern "C" float sub_140189bc0(unsigned short *);
extern "C" int sub_1401889a0(float *out, D *d, void *r)
{
    union { float f; unsigned int u; } v;
    int e = sub_140189ca0(r, &v, d->bits);
    if (e)
        return e;
    if (d->flags & 0x80) {
        unsigned short h = (unsigned short)v.u;
        v.f = sub_140189bc0(&h);
    }
    if (d->flags & 0x10) {
        if (!(v.f >= d->lo && v.f <= d->hi)) {
            if (sub_140170f40(2, 3, 0))
                sub_140170df0(2, 3, 0, g_140fd1b10);
            return 2;
        }
    }
    *out = v.f;
    return 0;
}

#include <string.h>
struct B { char *sub_14017dce0(); };
struct D { char pad[0x20]; int lo; char p1[4]; int hi; char p2[4]; unsigned char flags; };
extern "C" void sub_1401102a0(char *, unsigned __int64, const char *, ...);
extern "C" int sub_140115440(const char *, unsigned __int64, int);
extern "C" char g_140fd1af0[];
extern "C" char g_140fc78c0[];
extern "C" void sub_1401888e0(B *s, D *d, int *h)
{
    char buf[0x100];
    if (d->flags & 0x10)
        sub_1401102a0(buf, 0x100, g_140fd1af0, s->sub_14017dce0(), d->lo, d->hi);
    else
        sub_1401102a0(buf, 0x100, g_140fc78c0, s->sub_14017dce0());
    *h = sub_140115440(buf, strlen(buf), *h);
}

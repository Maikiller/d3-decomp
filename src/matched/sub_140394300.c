typedef struct { int w, h, one, fmt; } Desc;
extern "C" int f_eac530(int fmt);
extern "C" void *f_1757a0(int size, int a, int b, int c);
extern "C" void f_1754a0(void *dst, Desc *src, int n);
static __forceinline int isComp(int fmt)
{
    if (fmt == 9 || fmt == 10 || fmt == 11 || fmt == 12 || fmt == 43)
        return 1;
    return 0;
}
int f(void *unused, void **out, int fmt, int dim)
{
    Desc d;
    int sz;
    void *p;
    d.fmt = fmt;
    d.w = dim;
    d.h = dim;
    d.one = 1;
    sz = f_eac530(fmt) * dim * dim;
    p = f_1757a0((isComp(fmt) ? (unsigned)sz >> 4 : sz) + 0x10, 4, 0, 0);
    *out = p;
    f_1754a0(p, &d, 0x10);
    return 1;
}

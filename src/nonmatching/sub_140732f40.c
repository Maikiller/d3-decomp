struct Sb { int conv(char *buf, int n, __int64 *out); };
extern __int64 sub_14017e180(void *s);
extern void *sub_1401757a0(int n, int sz, void *a, int z);
extern Sb *sub_14017dce0(void *s);
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
typedef struct { char *p0; char *p8; int x10; int f14; int x18; int f1c; } Out;

static __forceinline int conv(void *c, char *buf, int n)
{
    __int64 m = -1;
    return sub_14017dce0(c)->conv(buf, n, &m);
}

int sub_140732f40(void *a, void *b, void *c, Out *d)
{
    int n = (int)sub_14017e180(c) + 1;
    d->p0 = (char *)sub_1401757a0(n, 4, 0, 1);
    d->p8 = (char *)sub_1401757a0(0x400, 4, 0, 1);
    strcpy(d->p0, (const char *)sub_14017dce0(c));
    d->f1c = conv(c, d->p8, 0x400);
    d->f14 = n;
    return 1;
}

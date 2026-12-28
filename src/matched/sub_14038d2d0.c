typedef int (*VF)(void *);
typedef void (*VG)(void *, void *, __int64);
void sub_14038d2d0(char *self, unsigned int t, char *c)
{
    unsigned __int64 k = t;
    int i = (*(VF **)self)[102](self);
    void *d = *(void **)(c + 0x18);
    char *p = self + (__int64)i * 0x30a0;
    void *o = *(void **)(p + 0x908);
    (*(VG **)o)[47](o, d, *(__int64 *)(*(char **)(p + k * 8 + 0x930) + 0x18));
}

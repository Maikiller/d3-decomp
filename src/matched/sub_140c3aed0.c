extern "C" int sub_140c3ca30(int);
typedef int (*Fn)(void *, void *, void *, void *, void *);
extern "C" char *g_141414a30;
extern "C" int sub_140c3aed0(void *a, void *b, void *c, void *d, void *e)
{
    if (sub_140c3ca30(0))
        return 0x2;
    return (*(Fn *)(g_141414a30 + 0xe0))(a, b, c, d, e);
}

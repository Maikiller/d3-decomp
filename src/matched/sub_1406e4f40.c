extern void *g_1413f87b8;
extern void sub_1406dc330(void *, void *, unsigned *);
int sub_1406e4f40(unsigned *p, void *x)
{
    if (*p != 0xdeadbeef) return 0;
    sub_1406dc330(g_1413f87b8, x, p);
    return 1;
}

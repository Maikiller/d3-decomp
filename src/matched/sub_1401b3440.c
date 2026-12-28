extern void sub_1406feae0(void *, void *, void *, void *, int, int, void *);
extern void sub_140175490(void *, int);
extern void sub_1401b5680(void *, void *, void *, void *, int);
extern void *g_141470d80;
void sub_1401b3440(void *a, void *b, void **c, void *d, int e, int f, void *g)
{
    char *o;
    sub_1406feae0(a, b, c, d, e, f, g);
    o = (char *)*c;
    sub_140175490(o + 0x240, 8);
    if (g_141470d80)
        sub_1401b5680(o, d, 0, 0, 0);
}

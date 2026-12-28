extern "C" void sub_14017dbf0(void *, void *);
extern "C" void sub_1401891c0(int *p, void *a, int n)
{
    sub_14017dbf0(p + 2, a);
    *p = n;
    p[8] = 2;
}

extern "C" void sub_14017dbf0(void *, void *);
extern "C" void sub_140189190(int *p, void *a, int n)
{
    sub_14017dbf0(p + 2, a);
    *p = n;
    p[8] = 1;
}

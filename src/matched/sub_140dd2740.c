extern "C" void sub_140dd7eb0(int, void *, void *, int *, void *);
extern "C" void sub_140dd2740(int *p, void *a, void *b)
{
    __int64 n = *p;
    if ((int)n != 1)
        sub_140dd7eb0((int)n, a, *(void **)(p + 2), *(int **)(p + 2) + n, *(void **)(p + 4));
}

extern char g_140fe86a8;

void sub_1401d3ab0(char *p)
{
    *(char **)p = &g_140fe86a8;
    void *q = *(void **)(p + 32);
    if (q) {
        (**(void (***)(void *, int))q)(q, 5);
        *(void **)(p + 32) = 0;
    }
}

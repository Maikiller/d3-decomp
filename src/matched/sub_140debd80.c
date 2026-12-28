typedef void (*F)(int, void *, void *);
void sub_140debd80(char *t, int *a, void **b)
{
    F f = *(F *)(t + 8);
    if (f)
        f(*a, *b, t + 0x18);
}

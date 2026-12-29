extern "C" int sub_140ddddf0(void *, void *, void **, int, void *);
extern "C" void sub_140dca750();
extern "C" int sub_140ddcfb0(void *a, void *b, void **arr, int *flags, int n)
{
    int k = 0;
    for (int i = 0; i < n; i++)
        if (flags[i])
            arr[k++] = arr[i];
    if (!k)
        return 0;
    return sub_140ddddf0(a, b, arr, k, sub_140dca750);
}

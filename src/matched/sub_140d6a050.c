extern "C" int sub_140d6a310(void *, void *, void *, void **, int, void *);
extern "C" void sub_140d62060();
extern "C" int sub_140d6a050(void *a, void *b, void *c, void **arr, int *flags, int n)
{
    int k = 0;
    for (int i = 0; i < n; i++)
        if (flags[i])
            arr[k++] = arr[i];
    if (!k)
        return 0;
    return sub_140d6a310(a, b, c, arr, k, sub_140d62060);
}

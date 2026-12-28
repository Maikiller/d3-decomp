typedef bool (*Callback)(__int64, __int64, __int64, int);
bool f(__int64 *a, __int64 *b) {
    if (!a[0] || !*((char *)a + 88)) return true;
    __int64 block = *((int *)a + 11);
    return ((Callback *)b)[16](b[13], a[1], a[12], (int)((block - 1 + a[12]) / block) * 16);
}

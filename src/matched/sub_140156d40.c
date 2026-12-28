extern void sub_140110950(void *, void *, __int64);
bool f(char **a, void *dst, __int64 offset, int n) {
    if (offset + (__int64)n > *(int *)(a+4) || offset < 0) return false;
    sub_140110950(dst, a[3] + (int)offset, n);
    return true;
}

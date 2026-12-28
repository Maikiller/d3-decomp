extern void sub_140158f80(__int64, unsigned);
bool f(void *a, __int64 **b) {
    __int64 n = (__int64)b[10];
    if (n > 0xffffffffLL) return false;
    sub_140158f80(**(__int64 **)(b[1] + 22), (unsigned)n);
    return true;
}

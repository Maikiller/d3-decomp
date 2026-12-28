int sub_140c492d0(void *, void *, __int64);
char sub_140c708b0(void *p, __int64 n, void *q, __int64 m) {
    if (n != m) return 0;
    return sub_140c492d0(p, q, n) != 0;
}

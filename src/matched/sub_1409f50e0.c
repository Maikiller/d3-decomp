typedef int (*Check)(void *);
int sub_1409f4740(void *);
int sub_1409f50e0(char *p, __int64 n) {
    *(__int64 *)(p + 0xa0) += n;
    void *q = *(void **)(p + 8);
    int r = (*(Check **)q)[8](q);
    if (r == 1) return sub_1409f4740(p);
    return r;
}

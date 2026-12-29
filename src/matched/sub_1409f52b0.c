typedef int (*Method)(void *);
__int64 sub_1409f52b0(char *p) {
    void *obj = *(void **)(p + 0x8);
    if ((*(Method **)obj)[0x40 / sizeof(Method)](obj) == 2) return 0;
    return *(__int64 *)(p + 0x78) - *(__int64 *)(p + 0x80);
}

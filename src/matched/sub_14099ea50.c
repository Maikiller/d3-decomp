extern "C" void sub_140523580(void *), sub_140af70a0(void **);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" void sub_14099ea50(char *p) {
    *(int *)(p + 0x20) = 0;
    sub_140523580(p + 0x30);
    memset(p + 0x10, 0, 4);
    void **base = (void **)(p + 0x8);
    if (*base)
        sub_140af70a0(base);
}

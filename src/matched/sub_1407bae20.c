extern void sub_140af9710(int, int, void *), sub_140b04570(void **, void *);
void sub_1407bae20(char *p, void *out) {
    if (p[0x10] & 1)
        sub_140af9710(1, *(int *)(p + 0x18), out);
    void **base = (void **)(p + 0x8);
    if (*base && *(void **)((char *)*base + 0x8))
        sub_140b04570(base, out);
}

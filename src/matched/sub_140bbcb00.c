char sub_140bbcb00(void *p, void *a, int b, int c) {
    void *q = *(void **)((char *)p + 0x20);
    if (!q) return 6;
    return (*(char (**)(void *, void *, int, int, int))((char *)*(void **)q + 0x60))(q, a, b, 0, c);
}

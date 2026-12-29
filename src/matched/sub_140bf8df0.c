int sub_140bf1e80(void *, void *, void *, void *, void *);
int sub_140bf1db0(void *, void *, void *, void *, void *);
int sub_140bf8df0(char *p, void *a, void *b, void *c, void *d) {
    char *obj = *(char **)p;
    if (*(unsigned char *)(p + 0x10a8)) return sub_140bf1e80(obj + 0x58, a, b, c, d);
    return sub_140bf1db0(obj + 0x58, a, b, c, d);
}

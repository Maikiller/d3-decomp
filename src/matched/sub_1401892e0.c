extern void sub_1401895e0(void *, const char *, void *, int, const char *, int);
char *sub_1401892e0(char *p, const char *name, void *value, int n, const char *source, void *a, void *b) {
    sub_1401895e0(p, name, value, n, source, 0x11);
    *(void **)(p+0x20) = a;
    *(void **)(p+0x28) = b;
    return p;
}

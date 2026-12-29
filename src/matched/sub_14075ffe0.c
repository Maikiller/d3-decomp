char *sub_14073ee90(int);

void *sub_14075ffe0(int *p, int i) {
    char *obj = sub_14073ee90(*p);
    if (!obj) return 0;
    return *(void **)(obj + 0x9d30 + (__int64)i * 24);
}

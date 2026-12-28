extern void sub_140ed5660(void *, char **, void *);
void *sub_140ed4fd0(void *p, void *key) {
    char *result[4];
    sub_140ed5660(p, result, key);
    return result[0] ? *(char **)(result[0] + 0x28) + 0x20 : 0;
}

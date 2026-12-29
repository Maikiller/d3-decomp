typedef int (*Check)(void *, void *, void *, int);
int sub_1409295c0(char *p, void *a, void *b) {
    void *obj = *(void **)(p + 0x70);
    if (obj) {
        int result = (*(Check **)obj)[6](obj, a, b, 1) != 0;
        return result;
    }
    return 1;
}

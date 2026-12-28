typedef int (*Method)(void *, unsigned char, unsigned char, int, void *);
int sub_140d08920(char *p, void *arg) {
    void *obj = *(void **)(p + 0x20);
    return (*(Method *)(*(char **)obj + 0x10))(obj, 0xa, 0xff, 0, arg);
}

void sub_140da2e30(char *, void *);
int sub_140da3320(char *obj) {
    void *key = *(void **)obj;
    sub_140da2e30(obj + 0x18, key);
    sub_140da2e30(obj + 0x48, key);
    *(int *)((char *)obj + 0x8) = 0;
    *(void **)obj = 0;
    return 0;
}

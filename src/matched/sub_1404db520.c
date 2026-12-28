char *sub_1404db550(void *, int *);
char *sub_1404db520(void *p, int *v) {
    char *obj = sub_1404db550(p, v);
    if (obj) {
        *(int *)(obj + 0x2c) = v[0];
        *(int *)(obj + 0x30) = v[1];
        *(int *)(obj + 0x34) = v[2];
    }
    return obj;
}

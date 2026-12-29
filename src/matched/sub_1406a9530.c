extern char *sub_140175460(__int64);
char *sub_1406a9530(void *unused, __int64 *src) {
    char *p = sub_140175460(0x28);
    *(__int64 *)(p + 0) = 0;
    *(int *)(p + 0x10) = 1;
    *(__int64 *)(p + 0x18) = src[0];
    *(__int64 *)(p + 0x20) = src[1];
    return p;
}

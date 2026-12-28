extern void sub_1409fdc60(void *);
void *sub_1409fdc80(char *p) {
    sub_1409fdc60(p);
    *(int *)(p + 0x18) = 0;
    *(__int64 *)(p + 0x20) = 0;
    *(__int64 *)(p + 0x28) = 0;
    return p;
}

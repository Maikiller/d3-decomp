void *sub_140175880(void *, int, __int64, int);
void sub_14039fe10(char *p) {
    int count = (*(int *)(p + 0x18) += 4);
    *(void **)(p + 0x8) = sub_140175880(*(void **)(p + 0x8), 0, (__int64)count * 0x1c0, 4);
}

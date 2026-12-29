__int64 sub_140b9ed60(void *, void *, void *, void *, unsigned char, int);
__int64 sub_140b85460(char *p, void *a, void *b, unsigned char *flag, char *q) {
    *flag = 0;
    int count = *(int *)(q + 0x18);
    unsigned char mode = q[0x44];
    return sub_140b9ed60(*(void **)(p + 0x10), a, b, q + 0x20,
        mode, count);
}

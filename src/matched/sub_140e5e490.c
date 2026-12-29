void sub_140e53a80(void *, void *, int, unsigned char);

void sub_140e5e490(char *p, char *ctx) {
    sub_140e53a80(ctx + 0x58, *(void **)(p + 0x38), *(int *)(p + 0x34) << 5, 1);
    *(void **)(p + 0x38) = 0;
}

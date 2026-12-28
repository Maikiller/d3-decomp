extern void *sub_1408b1ca0(void), *sub_1407523a0(void);

void sub_14074a7b0(char *p) {
    *(void **)(p + 0x18) = sub_1408b1ca0();
    *(void **)(p + 0x20) = sub_1408b1ca0();
    *(void **)(p + 0x48) = sub_1407523a0();
}

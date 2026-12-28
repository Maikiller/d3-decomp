extern void *sub_1408f30c0(void), *sub_1408f30f0(void);

void sub_1408f05e0(char *p) {
    *(void **)(p + 0x18) = sub_1408f30c0();
    *(void **)(p + 0x20) = sub_1408f30c0();
    *(void **)(p + 0x28) = sub_1408f30f0();
}

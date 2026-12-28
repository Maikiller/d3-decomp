extern void *sub_1408b1dc0(void);
extern void *sub_1408b1ca0(void);
extern void *sub_1407522e0(void);
extern void *sub_1407522b0(void);

void sub_14074a800(char *p) {
    *(void **)(p + 0x18) = sub_1408b1dc0();
    *(void **)(p + 0x20) = sub_1408b1ca0();
    *(void **)(p + 0x28) = sub_1408b1dc0();
    *(void **)(p + 0x40) = sub_1407522e0();
    *(void **)(p + 0x48) = sub_1407522b0();
}

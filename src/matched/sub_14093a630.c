extern void *sub_14094d0b0(void), *sub_14094d1a0(void), *sub_14094d170(void), *sub_14094d380(void);
void sub_14093a630(char *p) {
    *(void **)(p + 0x18) = sub_14094d0b0();
    *(void **)(p + 0x20) = sub_14094d1a0();
    *(void **)(p + 0x28) = sub_14094d170();
    *(void **)(p + 0x30) = sub_14094d380();
}

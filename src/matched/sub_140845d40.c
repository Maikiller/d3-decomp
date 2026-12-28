extern void *sub_14084f440(void), *sub_14086a7e0(void), *sub_14089a940(void), *sub_1408b1cd0(void);
void sub_140845d40(char *p) {
    *(void **)(p + 0x18) = sub_14084f440();
    *(void **)(p + 0x20) = sub_14086a7e0();
    *(void **)(p + 0x28) = sub_14089a940();
    *(void **)(p + 0x30) = sub_1408b1cd0();
}

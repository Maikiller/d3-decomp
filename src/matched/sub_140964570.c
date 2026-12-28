extern void *sub_1409301c0(void), *sub_1409301f0(void);

void sub_140964570(char *p) {
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x20) = sub_1409301c0();
    *(void **)(p + 0x30) = sub_1409301f0();
}

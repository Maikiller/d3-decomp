extern void *sub_1409301c0(void), *sub_1409301c0(void), *sub_14094cf90(void), *sub_14094cfc0(void);
void sub_140f01c40(char *p) {
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x20) = sub_1409301c0();
    *(void **)(p + 0x28) = sub_14094cf90();
    *(void **)(p + 0x30) = sub_14094cfc0();
}

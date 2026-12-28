extern "C" void *sub_1408b1ca0();
extern "C" void *sub_1408e1780();
extern "C" void sub_140796e20(char *p) {
    *(void **)(p + 0x18) = sub_1408b1ca0();
    *(void **)(p + 0x28) = sub_1408e1780();
    *(void **)(p + 0x30) = sub_1408b1ca0();
}

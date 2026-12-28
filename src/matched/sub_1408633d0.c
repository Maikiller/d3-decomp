extern "C" void *sub_1408b1ca0();
extern "C" void *sub_140874880();
extern "C" void sub_1408633d0(char *p) {
    *(void **)(p + 0x18) = sub_1408b1ca0();
    *(void **)(p + 0x38) = sub_140874880();
    *(void **)(p + 0x98) = sub_1408b1ca0();
}

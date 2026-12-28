extern void *sub_140808290(void), *sub_140808320(void), *sub_140808230(void), *sub_1408081a0(void);
void sub_1407fbd50(char *p) {
    *(void **)(p + 0x38) = sub_140808290();
    *(void **)(p + 0x48) = sub_140808320();
    *(void **)(p + 0x50) = sub_140808230();
    *(void **)(p + 0x70) = sub_1408081a0();
}

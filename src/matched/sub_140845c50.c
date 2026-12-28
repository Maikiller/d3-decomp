extern void *sub_14085f080(void), *sub_14085ef30(void), *sub_14085ef00(void), *sub_1408b1ca0(void);
void sub_140845c50(char *p) {
    *(void **)(p + 0x18) = sub_14085f080();
    *(void **)(p + 0x38) = sub_14085ef30();
    *(void **)(p + 0x40) = sub_14085ef00();
    *(void **)(p + 0x48) = sub_1408b1ca0();
}

extern void *sub_1409301c0(void), *sub_14095aca0(void), *sub_140961d90(void), *sub_14094cd80(void);
void sub_140ee6ee0(char *p) {
    *(void **)(p + 0x18) = sub_1409301c0();
    *(void **)(p + 0x38) = sub_14095aca0();
    *(void **)(p + 0x40) = sub_140961d90();
    *(void **)(p + 0x48) = sub_14094cd80();
}

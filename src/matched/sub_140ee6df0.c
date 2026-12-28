extern void *sub_140961cd0(void), *sub_14095aca0(void), *sub_140961d90(void), *sub_14094cd80(void);
void sub_140ee6df0(char *p) {
    *(void **)(p + 0x18) = sub_140961cd0();
    *(void **)(p + 0x20) = sub_14095aca0();
    *(void **)(p + 0x28) = sub_140961d90();
    *(void **)(p + 0x30) = sub_14094cd80();
}

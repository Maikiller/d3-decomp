extern void *sub_1409301c0(void);
extern void *sub_140961d60(void);
extern void *sub_14095aca0(void);
extern void *sub_140961d90(void);
extern void *sub_14094cd80(void);
void sub_140ee6e30(char *self) {
    *(void **)(self + 0x18) = sub_1409301c0();
    *(void **)(self + 0x20) = sub_140961d60();
    *(void **)(self + 0x38) = sub_14095aca0();
    *(void **)(self + 0x40) = sub_140961d90();
    *(void **)(self + 0x48) = sub_14094cd80();
}

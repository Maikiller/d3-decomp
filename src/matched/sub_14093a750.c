extern void *sub_1409301c0(void);
extern void *sub_14094cd20(void);
extern void *sub_14094cd50(void);
extern void *sub_14094cf90(void);
extern void *sub_14094cfc0(void);
void sub_14093a750(char *self) {
    *(void **)(self + 0x20) = sub_1409301c0();
    *(void **)(self + 0x28) = sub_14094cd20();
    *(void **)(self + 0x30) = sub_14094cd50();
    *(void **)(self + 0x38) = sub_14094cf90();
    *(void **)(self + 0x40) = sub_14094cfc0();
}

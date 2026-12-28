extern void *sub_1408f66c0(void);
extern void *sub_1407f2590(void);
extern void *sub_140874730(void);
extern void *sub_140874700(void);
extern void *sub_140874760(void);
void sub_140863400(char *self) {
    *(void **)(self + 0x20) = sub_1408f66c0();
    *(void **)(self + 0x28) = sub_1407f2590();
    *(void **)(self + 0x30) = sub_140874730();
    *(void **)(self + 0x50) = sub_140874700();
    *(void **)(self + 0x90) = sub_140874760();
}

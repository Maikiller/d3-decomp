extern void *sub_14086a720(void);
extern void *sub_1408ef120(void);
extern void *sub_14086a7b0(void);
extern void *sub_140752340(void);
extern void *sub_14086a690(void);
extern void *sub_140874550(void);

void sub_140863440(void *p) {
    *(void * *)((char *)p + 0x18) = sub_14086a720();
    *(void * *)((char *)p + 0x20) = sub_1408ef120();
    *(void * *)((char *)p + 0x28) = sub_14086a7b0();
    *(void * *)((char *)p + 0x48) = sub_140752340();
    *(void * *)((char *)p + 0x70) = sub_14086a690();
    *(void * *)((char *)p + 0x78) = sub_140874550();
}

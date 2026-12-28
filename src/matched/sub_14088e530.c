extern void *sub_1408ef120(void);
extern void *sub_140752340(void);
extern void *sub_1408bf9a0(void);
extern void *sub_1408b1ca0(void);
extern void *sub_140752250(void);
extern void *sub_14089a790(void);

void sub_14088e530(void *p) {
    *(void * *)((char *)p + 0x18) = sub_1408ef120();
    *(void * *)((char *)p + 0x20) = sub_140752340();
    *(void * *)((char *)p + 0x28) = sub_1408bf9a0();
    *(void * *)((char *)p + 0x38) = sub_1408b1ca0();
    *(void * *)((char *)p + 0x50) = sub_140752250();
    *(void * *)((char *)p + 0x58) = sub_14089a790();
}

extern void *sub_14094cd80(void);
extern void *sub_14094cff0(void);
extern void *sub_1409b2720(void);
void sub_14095ce10(char *p) {
    *(void **)(p + 0x18) = sub_14094cd80();
    *(void **)(p + 0x20) = sub_14094cff0();
    *(void **)(p + 0x28) = sub_1409b2720();
}

extern void *sub_1409b2720(void);
extern void *sub_1409bb010(void);
extern void *sub_1409bb0a0(void);
void sub_1409b62d0(char *p) {
    *(void **)(p + 0x18) = sub_1409b2720();
    *(void **)(p + 0x20) = sub_1409bb010();
    *(void **)(p + 0x30) = sub_1409bb0a0();
}

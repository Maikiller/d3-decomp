extern void *sub_1409b2720(void);
extern void *sub_1409b2720(void);
extern void *sub_1409bb040(void);
extern void *sub_1409bb130(void);
extern void *sub_1409bb130(void);
void sub_1409b6300(char *self) {
    *(void **)(self + 0x18) = sub_1409b2720();
    *(void **)(self + 0x20) = sub_1409b2720();
    *(void **)(self + 0x28) = sub_1409bb040();
    *(void **)(self + 0x30) = sub_1409bb130();
    *(void **)(self + 0x48) = sub_1409bb130();
}

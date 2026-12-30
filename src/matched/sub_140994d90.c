extern void *sub_1409301f0(void);
extern void *sub_1409301c0(void);
extern void *sub_14096a550(void);
void sub_140994d90(char *p) {
    *(void **)(p + 0x18) = sub_1409301f0();
    *(void **)(p + 0x20) = sub_1409301c0();
    *(void **)(p + 0x28) = sub_14096a550();
}

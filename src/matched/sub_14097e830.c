extern void *sub_14097b0a0(void);
extern void *sub_140983060(void);
extern void *sub_14094cff0(void);
void sub_14097e830(char *p) {
    *(void **)(p + 0x18) = sub_14097b0a0();
    *(void **)(p + 0x20) = sub_140983060();
    *(void **)(p + 0x40) = sub_14094cff0();
}

void *sub_14097b0a0(void);
void *sub_14097ada0(void);
void *sub_14097ae30(void);
void sub_14097e800(char *p) {
    *(void **)(p + 0x18) = sub_14097b0a0();
    *(void **)(p + 0x20) = sub_14097ada0();
    *(void **)(p + 0x28) = sub_14097ae30();
}

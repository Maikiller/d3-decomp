extern void *sub_1409da350(void), *sub_1409da6b0(void), *sub_1409da560(void);
extern void **g_141809ce0;
void sub_1409cf6a0(char *p) {
    *(void **)(p + 0x18) = sub_1409da350();
    *(void **)(p + 0x20) = sub_1409da6b0();
    *g_141809ce0 = sub_1409da560();
}

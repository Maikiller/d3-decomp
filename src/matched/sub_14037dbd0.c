extern char* g_1416f5250;
extern void sub_1401a8a10(int);

void sub_14037dbd0(void) {
    char *p = *(char **)(g_1416f5250 + 0xaf0);
    unsigned i = *(unsigned *)(p + 0x41c);
    sub_1401a8a10(((int *)(p + 0x408))[i]);
    *(int *)(p + 0x414) = 0;
}

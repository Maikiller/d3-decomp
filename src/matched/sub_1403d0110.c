extern char *g_1416f5250;
extern void sub_1401a8970(int);
extern void sub_1401a9d00(int);
void sub_1403d0110(void) {
    char *p = *(char **)(g_1416f5250 + 0xa60);
    sub_1401a8970(*(int *)(p + 0x3a4));
    *(volatile int *)(p + 0x3a4) = -1;
    sub_1401a9d00(*(volatile int *)(p + 0x3a8));
}

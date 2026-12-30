extern char *g_1416f5250;
extern void sub_1403c9ac0(int);
void sub_1404c7960(char *p) {
    if (*(int *)(p + 0xf8) != -1) {
        sub_1403c9ac0(*(int *)(p + 0xf8));
        *(int *)(p + 0xf8) = -1;
        *(int *)(p + 0x10c) = *(int *)(g_1416f5250 + 0x60);
    }
}

extern char *g_1416f5250;
void sub_1404c6850(int);
void sub_14024d670(void **);

void sub_1404c68d0(void) {
    sub_1404c6850(-1);
    void **slot = (void **)(g_1416f5250 + 0xa70);
    if (*slot) sub_14024d670(slot);
}

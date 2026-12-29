extern char *g_1416f5250;
extern int sub_140113ee0(void);

void sub_1403ce170(int value) {
    char *p = *(char **)(g_1416f5250 + 0xa60);
    *(int *)(p + 0x193e8 + 4LL * sub_140113ee0()) = value;
}

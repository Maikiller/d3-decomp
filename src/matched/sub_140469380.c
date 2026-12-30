extern char *g_1416c5cb8;
extern void sub_14036fb10(void);
extern void sub_1404693c0(int);
extern void sub_140467b30(char *, int);
void sub_140469380(void) {
    if (g_1416c5cb8) {
        sub_14036fb10();
        if (*(int *)(g_1416c5cb8 + 0x70)) sub_1404693c0(0);
        else sub_140467b30(g_1416c5cb8, 0);
    }
}

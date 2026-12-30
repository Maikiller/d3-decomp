extern int g_1416f1094;
extern int sub_140687290(void);
extern char *sub_14036fb10(void);
extern void sub_1404a0130(void *, int);
void sub_14066af00(void) {
    if (g_1416f1094 && !sub_140687290()) {
        sub_1404a0130(*(void **)(sub_14036fb10()+0x20), g_1416f1094);
        g_1416f1094 = 0;
    }
}

extern char g_1416c6430[];
void sub_140175490(char *, int);
void sub_1404f0340(void), sub_1404eff30(void);
void sub_140c71174(void (*)(void));

int sub_1404efaa0(void)
{
    sub_140175490(g_1416c6430, 0x18);
    sub_1404f0340();
    sub_140c71174(sub_1404eff30);
    return 1;
}

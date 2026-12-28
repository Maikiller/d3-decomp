extern char *state;
int sub_140113ee0(void);
extern unsigned mode;
int sub_1406ebbe0(int);
int sub_14018e410(void)
{
    if (mode - 5 > 1 && !sub_1406ebbe0(17)) return *(int *)(state + 0x4008LL * sub_140113ee0() + 0x3f8);
    return 0;
}

extern char *state;
int sub_140113ee0(void);
void sub_14018e910(int *a, int *b)
{
    char *p = state + 0x4008LL * sub_140113ee0();
    *a = *(int *)(p + 0x436c);
    *b = *(int *)(p + 0x4368);
}

extern char *state;
int sub_140113ee0(void);
void sub_1401b0a50(int x)
{
    char *base = state;
    *(int *)(base + 0x4008LL * sub_140113ee0() + 0xaf8) = x;
}

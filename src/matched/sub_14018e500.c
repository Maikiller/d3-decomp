extern char *state;
int sub_140113ee0(void);
void sub_14018e500(int x)
{
    *(int *)(state + 0x4008LL * sub_140113ee0() + 0x3f8) = x;
}

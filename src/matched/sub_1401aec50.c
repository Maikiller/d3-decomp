extern char *state;
int sub_140113ee0(void);
void sub_1401aec50(int x, int y)
{
    char *p = state;
    p += 0x4008LL * sub_140113ee0();
    *(int *)(p + 0x468) = y;
    *(int *)(p + 0x464) = x;
}

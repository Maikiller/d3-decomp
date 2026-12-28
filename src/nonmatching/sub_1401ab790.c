extern char *state;
int sub_140113ee0(void);
int *F(int i)
{
    char *base = state;
    int *p = *(int **)(base + 0x4008LL * sub_140113ee0() + 0x4290) + i;
    return *p == -1 ? 0 : p;
}

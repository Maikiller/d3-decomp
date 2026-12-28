extern char *state;
int sub_1401915b0(void)
{
    if (!state) return 1;
    if (!*(int *)(state + 16)) return 0;
    int *p = *(int **)(state + 8);
    if (!p) return 0;
    return p[1] == 1;
}

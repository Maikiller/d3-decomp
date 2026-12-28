extern char *g_1416f5250;

int sub_1401de810(char *p, int i)
{
    if (i == -1) return 1;
    return ((unsigned *)(p + 0xde58))[i] < *(unsigned *)(g_1416f5250 + 84);
}

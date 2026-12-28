extern char *g_1416f5250;

int sub_1401dc030(char *p)
{
    if (!p || *(int *)(p + 0xe494) == -1) return 1;
    return *(unsigned *)(p + 0xd994) <= *(unsigned *)(g_1416f5250 + 84);
}

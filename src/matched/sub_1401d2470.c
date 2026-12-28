extern char *g_1416f5250;

char * sub_1401d2470(int index)
{
    char *base = *(char **)(g_1416f5250 + 0xb10);
    if (index == -1) index = *(int *)(base + 0x13d4);
    return base + (__int64)index * 0x234;
}

extern char *g_1416f5250;

int sub_1401d2420(int index)
{
    char *base = *(char **)(g_1416f5250 + 0xb10);
    if (index == -1) index = *(int *)(base + 0x13d4);
    return *(int *)(base + (__int64)index * 0x234);
}

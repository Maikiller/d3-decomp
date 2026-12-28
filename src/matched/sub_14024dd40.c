extern char * g_1416f5250;

int sub_14024dd40(void)
{
    if (g_1416f5250) {
        char *p = *(char **)(g_1416f5250 + 0xb40);
        if (p)
            return *(int *)(p + 24);
    }
    return -1;
}

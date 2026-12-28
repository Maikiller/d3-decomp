extern char g_140fe86a8;

char *sub_1401d3870(char *p, char *source)
{
    *(char **)(p + 24) = source;
    *(char **)p = &g_140fe86a8;
    *(void **)(p + 32) = 0;
    *(int *)(p + 40) = -1;
    *(void **)(p + 8) = *(void **)(source + 8);
    *(int *)(p + 16) = *(int *)(source + 0x418);
    return p;
}

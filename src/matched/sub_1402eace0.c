extern char g_1415d8230[];
int sub_14019cd20(void *);
char *sub_140197f00(void *);
int sub_1402eace0(void)
{
    if (sub_14019cd20(g_1415d8230))
        return *(int *)(sub_140197f00(g_1415d8230) + 0xab8);
    return -1;
}

extern char g_14161b8e0;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_140353030(void)
{
    if (!sub_14019cd20(&g_14161b8e0)) return 0;
    return (sub_1401983c0(&g_14161b8e0)[24] >> 2) & 1;
}

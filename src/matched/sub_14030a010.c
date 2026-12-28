extern char g_1415d2560;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_14030a010(void)
{
    if (!sub_14019cd20(&g_1415d2560)) return 0;
    return (sub_1401983c0(&g_1415d2560)[24] >> 2) & 1;
}

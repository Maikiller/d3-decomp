extern char g_1415ee700;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1404265c0(void)
{
    if (!sub_14019cd20(&g_1415ee700)) return 0;
    return (sub_1401983c0(&g_1415ee700)[24] >> 2) & 1;
}

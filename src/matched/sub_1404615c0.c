extern char g_141585e50;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1404615c0(void)
{
    if (!sub_14019cd20(&g_141585e50)) return 0;
    return (sub_1401983c0(&g_141585e50)[24] >> 2) & 1;
}

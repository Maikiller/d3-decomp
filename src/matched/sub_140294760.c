extern char g_141522c40;
extern unsigned char *sub_1401983c0(char *);
extern int sub_14019cd20(char *);

int sub_140294760(void)
{
    if (!sub_14019cd20(&g_141522c40))
        return 0;
    return (sub_1401983c0(&g_141522c40)[24] >> 2) & 1;
}

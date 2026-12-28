extern char g_141623080;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1404f9fb0(void)
{
    if (!sub_14019cd20(&g_141623080)) return 0;
    return (sub_1401983c0(&g_141623080)[24] >> 2) & 1;
}

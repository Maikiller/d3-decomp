extern char g_141521590;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_140345660(void)
{
    if (!sub_14019cd20(&g_141521590)) return 0;
    return (sub_1401983c0(&g_141521590)[24] >> 2) & 1;
}

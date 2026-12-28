extern char g_14161bd00;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_140355410(void)
{
    if (!sub_14019cd20(&g_14161bd00)) return 0;
    return (sub_1401983c0(&g_14161bd00)[24] >> 2) & 1;
}

extern char g_1415cccb0;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_140335940(void)
{
    if (!sub_14019cd20(&g_1415cccb0)) return 0;
    return (sub_1401983c0(&g_1415cccb0)[24] >> 2) & 1;
}

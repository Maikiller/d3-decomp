extern char g_1414e1690;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1403e7b00(void)
{
    if (!sub_14019cd20(&g_1414e1690)) return 0;
    return (sub_1401983c0(&g_1414e1690)[24] >> 2) & 1;
}
